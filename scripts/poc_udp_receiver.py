#!/usr/bin/env python3
"""Observe PoC UDP heartbeats and forwarded RS-485 frames."""

import argparse
from pathlib import Path
import re
import socket
import sys

SCRIPT_DIR = Path(__file__).resolve().parent
if str(SCRIPT_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPT_DIR))
from poc_protocol import decode_forwarded_udp


def port_number(value):
    port = int(value)
    if not 1 <= port <= 65535:
        raise argparse.ArgumentTypeError("port must be in 1..65535")
    return port


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bind", default="127.0.0.1", help="local IPv4; use the PC Ethernet IP for board tests")
    parser.add_argument("--port", type=port_number, default=4242)
    args = parser.parse_args()
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as receiver:
            receiver.bind((args.bind, args.port))
            receiver.settimeout(0.5)
            print(f"Listening on {args.bind}:{args.port}; Ctrl+C to stop", flush=True)
            while True:
                try:
                    data, sender = receiver.recvfrom(65535)
                except socket.timeout:
                    continue
                try:
                    forwarded = decode_forwarded_udp(data)
                except ValueError as error:
                    print(f"{sender[0]}:{sender[1]} forwarded=malformed error={error}", flush=True)
                    continue
                if forwarded is not None:
                    print(
                        f"{sender[0]}:{sender[1]} type=rs485 seq={forwarded['sequence']} "
                        f"duplicate={forwarded['duplicate']} discontinuity={forwarded['discontinuity']} "
                        f"payload={forwarded['payload']!r}", flush=True
                    )
                    continue
                message = data.decode("utf-8", errors="replace").rstrip("\r\n")
                match = re.search(r"(?:^|\s)seq=(\d+)(?=\s|$)", message)
                sequence = match.group(1) if match else "unavailable"
                # repr prevents control characters from manipulating the terminal.
                print(f"{sender[0]}:{sender[1]} type=heartbeat seq={sequence} message={message!r}", flush=True)
    except KeyboardInterrupt:
        print("\nReceiver stopped", flush=True)
    except OSError as error:
        parser.exit(1, f"UDP receiver: {error}\n")


if __name__ == "__main__":
    main()
