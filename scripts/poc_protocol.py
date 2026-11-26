#!/usr/bin/env python3
"""PoC v1 framing and forwarded-UDP codec shared by the host tools."""

from dataclasses import dataclass

SOF = b"\xA5\x5A"
VERSION = 1
MAX_PAYLOAD = 256
HEADER_SIZE = 7
FORWARD_MAGIC = b"GWUD"
FORWARD_HEADER_SIZE = 12


def crc16_ccitt_false(data: bytes) -> int:
    crc = 0xFFFF
    for value in data:
        crc ^= value << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc


def build_frame(payload: bytes, sequence: int, *, corrupt_crc: bool = False) -> bytes:
    if len(payload) > MAX_PAYLOAD:
        raise ValueError("payload exceeds 256 bytes")
    if not 0 <= sequence <= 0xFFFFFFFF:
        raise ValueError("sequence must fit uint32")
    body = bytes([VERSION]) + sequence.to_bytes(4, "big") + len(payload).to_bytes(2, "big") + payload
    crc = crc16_ccitt_false(body)
    if corrupt_crc:
        crc ^= 0x0001
    return SOF + body + crc.to_bytes(2, "big")


@dataclass(frozen=True)
class Frame:
    version: int
    sequence: int
    payload: bytes
    sequence_state: str


class FrameParser:
    def __init__(self, timeout_ms: int = 100):
        self.timeout_ms = timeout_ms
        self.buffer = bytearray()
        self.last_byte_ms = 0
        self.last_sequence = None
        self.stats = {"accepted": 0, "crc_rejected": 0, "malformed": 0,
                      "timed_out": 0, "duplicates": 0, "discontinuities": 0}

    def _seek_sof(self):
        while self.buffer and not self.buffer.startswith(SOF):
            if self.buffer[-1:] == SOF[:1]:
                self.buffer[:] = SOF[:1]
                return
            del self.buffer[0]

    def feed(self, data: bytes, now_ms: int) -> list[Frame]:
        frames = []
        for value in data:
            self.buffer.append(value)
            self.last_byte_ms = now_ms
            while True:
                self._seek_sof()
                if len(self.buffer) < 2 + HEADER_SIZE:
                    break
                if self.buffer[2] != VERSION:
                    self.stats["malformed"] += 1
                    del self.buffer[0]
                    continue
                length = int.from_bytes(self.buffer[7:9], "big")
                if length > MAX_PAYLOAD:
                    self.stats["malformed"] += 1
                    del self.buffer[0]
                    continue
                expected = 2 + HEADER_SIZE + length + 2
                if len(self.buffer) < expected:
                    break
                received_crc = int.from_bytes(self.buffer[expected - 2:expected], "big")
                calculated_crc = crc16_ccitt_false(bytes(self.buffer[2:expected - 2]))
                if received_crc != calculated_crc:
                    self.stats["crc_rejected"] += 1
                    del self.buffer[0]
                    continue
                sequence = int.from_bytes(self.buffer[3:7], "big")
                if self.last_sequence is None:
                    state = "first"
                elif sequence == self.last_sequence:
                    state = "duplicate"
                    self.stats["duplicates"] += 1
                elif sequence == (self.last_sequence + 1) & 0xFFFFFFFF:
                    state = "in_order"
                else:
                    state = "discontinuity"
                    self.stats["discontinuities"] += 1
                if state != "duplicate":
                    self.last_sequence = sequence
                frames.append(Frame(VERSION, sequence, bytes(self.buffer[9:9 + length]), state))
                self.stats["accepted"] += 1
                del self.buffer[:expected]
        return frames

    def expire(self, now_ms: int):
        if self.buffer and now_ms - self.last_byte_ms >= self.timeout_ms:
            self.stats["timed_out"] += 1
            self.buffer.clear()


def decode_forwarded_udp(data: bytes):
    if len(data) < FORWARD_HEADER_SIZE or data[:4] != FORWARD_MAGIC:
        return None
    version = data[4]
    flags = data[5]
    sequence = int.from_bytes(data[6:10], "big")
    length = int.from_bytes(data[10:12], "big")
    if version != VERSION or length > MAX_PAYLOAD or len(data) != FORWARD_HEADER_SIZE + length:
        raise ValueError("malformed forwarded datagram")
    return {"version": version, "sequence": sequence, "duplicate": bool(flags & 1),
            "discontinuity": bool(flags & 2), "payload": data[12:]}
