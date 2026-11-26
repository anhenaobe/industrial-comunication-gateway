#!/usr/bin/env python3
"""Send raw M2 smoke bytes or PoC v1 frames through a PC serial adapter."""

import argparse
import time

import serial

from poc_protocol import build_frame


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True, help="USB-UART COM port; never the ST-LINK console")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--payload", default="TEST123")
    parser.add_argument("--sequence", type=lambda value: int(value, 0), default=1)
    parser.add_argument("--repeat", type=int, default=1)
    parser.add_argument("--interval", type=float, default=0.25)
    parser.add_argument("--raw-test", action="store_true", help="send literal TEST123 without framing")
    parser.add_argument("--corrupt-crc", action="store_true")
    args = parser.parse_args()
    if args.repeat < 1:
        parser.error("--repeat must be at least 1")
    payload = b"TEST123" if args.raw_test else args.payload.encode("utf-8")
    with serial.Serial(args.port, args.baud, bytesize=8, parity="N", stopbits=1,
                       timeout=1, write_timeout=1) as sender:
        for index in range(args.repeat):
            sequence = (args.sequence + index) & 0xFFFFFFFF
            data = payload if args.raw_test else build_frame(payload, sequence, corrupt_crc=args.corrupt_crc)
            written = sender.write(data)
            sender.flush()
            print(f"TX port={args.port} bytes={written} sequence={'raw' if args.raw_test else sequence} hex={data.hex(' ')}")
            if index + 1 < args.repeat:
                time.sleep(args.interval)


if __name__ == "__main__":
    main()
