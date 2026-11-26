"""Focused PoC framing, CRC, resynchronization and sequence tests."""

import importlib.util
from pathlib import Path
import unittest

SPEC = importlib.util.spec_from_file_location(
    "protocol", Path(__file__).resolve().parents[1] / "poc_protocol.py"
)
protocol = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(protocol)


class ProtocolTest(unittest.TestCase):
    def test_valid_frame_and_known_crc(self):
        self.assertEqual(protocol.crc16_ccitt_false(b"123456789"), 0x29B1)
        parser = protocol.FrameParser()
        frames = parser.feed(protocol.build_frame(b"TEST123", 7), 1)
        self.assertEqual((frames[0].sequence, frames[0].payload), (7, b"TEST123"))

    def test_incorrect_crc_is_rejected(self):
        parser = protocol.FrameParser()
        self.assertEqual(parser.feed(protocol.build_frame(b"bad", 1, corrupt_crc=True), 1), [])
        self.assertEqual(parser.stats["crc_rejected"], 1)

    def test_truncated_frame_times_out(self):
        parser = protocol.FrameParser(timeout_ms=100)
        parser.feed(protocol.build_frame(b"cut", 1)[:-2], 10)
        parser.expire(110)
        self.assertEqual(parser.stats["timed_out"], 1)
        self.assertEqual(parser.buffer, bytearray())

    def test_oversized_payload_header_is_rejected(self):
        parser = protocol.FrameParser()
        oversized = protocol.SOF + bytes([1]) + (1).to_bytes(4, "big") + (257).to_bytes(2, "big")
        self.assertEqual(parser.feed(oversized, 1), [])
        self.assertEqual(parser.stats["malformed"], 1)

    def test_corrupted_sof_then_valid_resynchronizes(self):
        parser = protocol.FrameParser()
        frames = parser.feed(b"\x00\xA5\x00noise" + protocol.build_frame(b"ok", 2), 1)
        self.assertEqual([frame.payload for frame in frames], [b"ok"])

    def test_crc_failure_can_recover_complete_embedded_candidate(self):
        parser = protocol.FrameParser()
        valid = protocol.build_frame(b"", 2)
        crafted = protocol.SOF + bytes([1]) + (0).to_bytes(4, "big")
        crafted += len(valid).to_bytes(2, "big") + valid + b"\x00\x00"
        frames = parser.feed(crafted, 1)
        self.assertEqual([(frame.sequence, frame.payload) for frame in frames], [(2, b"")])
        self.assertEqual(parser.stats["crc_rejected"], 1)

    def test_crc_failure_drains_two_complete_embedded_frames(self):
        parser = protocol.FrameParser()
        inner = protocol.build_frame(b"", 2) + protocol.build_frame(b"", 3)
        crafted = protocol.SOF + bytes([1]) + (0).to_bytes(4, "big")
        crafted += len(inner).to_bytes(2, "big") + inner + b"\x00\x00"
        frames = parser.feed(crafted, 1)
        self.assertEqual([frame.sequence for frame in frames], [2, 3])
        self.assertEqual(parser.stats["crc_rejected"], 1)

    def test_multiple_consecutive_and_partial_frames(self):
        parser = protocol.FrameParser()
        data = protocol.build_frame(b"one", 1) + protocol.build_frame(b"two", 2)
        frames = parser.feed(data[:5], 1) + parser.feed(data[5:], 2)
        self.assertEqual([frame.payload for frame in frames], [b"one", b"two"])

    def test_sequence_duplicate_discontinuity_and_wrap(self):
        parser = protocol.FrameParser()
        states = []
        for sequence in (0xFFFFFFFE, 0xFFFFFFFF, 0, 0, 5):
            states.extend(frame.sequence_state for frame in parser.feed(protocol.build_frame(b"", sequence), 1))
        self.assertEqual(states, ["first", "in_order", "in_order", "duplicate", "discontinuity"])

    def test_zero_length_payload_is_permitted(self):
        parser = protocol.FrameParser()
        frame = parser.feed(protocol.build_frame(b"", 3), 1)[0]
        self.assertEqual(frame.payload, b"")

    def test_forwarded_udp_decode(self):
        data = b"GWUD" + bytes([1, 3]) + (9).to_bytes(4, "big") + (2).to_bytes(2, "big") + b"ok"
        decoded = protocol.decode_forwarded_udp(data)
        self.assertEqual(decoded["sequence"], 9)
        self.assertTrue(decoded["duplicate"] and decoded["discontinuity"])
        self.assertEqual(decoded["payload"], b"ok")


if __name__ == "__main__":
    unittest.main()
