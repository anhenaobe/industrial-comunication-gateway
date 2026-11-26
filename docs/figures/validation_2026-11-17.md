# PoC M0–M4 validation — 2026-11-17

Hardware: NUCLEO-F429ZI / STM32F429ZIT6, Zephyr 4.3.0. PC Ethernet
`192.0.2.1/24`, board `192.0.2.2/24`, UDP `4242`. ST-LINK console COM8;
USB-UART CH340 observed as COM12. No product-level reliability claim is made.

## Commands and evidence

### Build and host tests

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File firmware\poc\build.ps1 -Profile static
& C:\dev\tools\gateway-zephyr-venv\Scripts\python.exe -B -m unittest discover -s scripts/tests -v
```

- Target build PASS: `zephyr.elf`, HEX and BIN generated; 82,304 B flash and
  36,608 B RAM; no CCM use; no application compiler warning.
- Effective configuration: DHCP off, local `192.0.2.2`, destination
  `192.0.2.1:4242`, USART interrupt API on, frame timeout 100 ms, queue depth 4.
- Host tests PASS: 16 tests, including CRC vector `123456789 → 0x29B1`, valid,
  bad CRC, truncated, oversized, corrupted SOF, partial/back-to-back, sequence
  discontinuity/duplicate/wrap, empty payload, nested-candidate resynchronization
  and forwarded UDP decoding.
- Target parser self-test PASS on the MCU, including the independent CRC vector,
  valid `TEST123`, bad CRC rejection and recovery/draining of two complete frames
  embedded after a corrupted candidate.
- Native CMake/Ninja and PlatformIO `nucleo_f429zi_static` builds both PASS.

### M1 physical

- OpenOCD detected `STLINK V2J37M26`, target voltage 3.23 V, programmed,
  verified and reset the ELF.
- Boot console identified `Industrial Gateway PoC v0.2.0`, 100 Mb full-duplex,
  IPv4 `192.0.2.2`, UDP destination `192.0.2.1:4242` and socket creation.
- Windows Realtek NIC was connected at 100 Mbps with `192.0.2.1/24`; ping to
  `192.0.2.2` returned 3/3 and ARP resolved `02-80-E1-DD-9F-06`.
- The documented Python receiver physically received final-ELF heartbeat
  sequences 9–14 from version 0.2.0 with increasing uptime. M1 PASS.

### M2 physical

```powershell
python scripts/poc_rs485_sender.py --port COM12 --raw-test --repeat 3 --interval 0.5
```

- USART6 initialized as PG9 RX, 115200 8N1, RX-only; USART3 console remained live.
- COM12 wrote `54 45 53 54 31 32 33` (`TEST123`) three times.
- No USART6 byte/burst was observed. Therefore the actual MAX485/level-shifter
  path is not validated and M2 is BLOCKED, not PASS.

### M3 and M4

- M3 software PASS: both target builds, target C self-test and all focused host
  parser/CRC tests passed.
- M3 physical BLOCKED: it depends on the unresolved M2 electrical path; no valid
  target frame acceptance or target CRC rejection was observed.
- M4 software PASS at build/codec level: fixed queue, copied ownership, UDP
  serialization and receiver discrimination compile and host decoding tests pass.
- M4 physical BLOCKED: no RS-485 frame reached the MCU, so no physical forwarded
  `GWUD` datagram or disconnect/reconnect frame test can be claimed.

## Milestone status

| Milestone | Build | Software tests | Physical tests | Final status |
|---|---|---|---|---|
| M0 | PASS | Heartbeat loop preserved | LED and console heartbeat observed | PASS |
| M1 | PASS | Static config/ELF verified | UDP heartbeat received by PC | PASS |
| M2 | PASS | Driver/config compiled | COM12 sent; MCU received 0 bytes | BLOCKED |
| M3 | PASS | 11 focused protocol tests PASS | Valid/corrupt target tests not reachable | SOFTWARE PASS / PHYSICAL BLOCKED |
| M4 | PASS | Codec/receiver tests PASS | End-to-end and recovery not reachable | SOFTWARE PASS / PHYSICAL BLOCKED |

## Next physical action

With power removed, verify continuity and direction only on the receive chain:
MAX485 receiver `/RE=0`, transmitter end `DE=1`, common ground, WCMCU-0108
`HV=5 V`, `LV=3.3 V`, direction `RO → PG9`, and CN10 pin 16 actually connected.
Then power the bench and rerun the single `--raw-test` command; the expected console
line is `RS-485 RX burst bytes=7 ... hex=54 45 53 54 31 32 33`.
