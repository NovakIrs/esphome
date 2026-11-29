#!/usr/bin/env python3
"""Read a serial port without resetting the board and print timestamped lines (or hex).

Usage: serial-log.py [--port /dev/ttyUSB0] [--baud 115200] [--hex] [--seconds N] [--out FILE]

The port is opened without touching the DTR/RTS lines beyond what the kernel does on open, and
HUPCL is cleared so closing the port does not drop them; ESP32 dev boards are not reset by this.
Uses only the standard library (no pyserial).
"""

import argparse
import os
import select
import sys
import termios
import time

BAUD_RATES = {
    9600: termios.B9600,
    57600: termios.B57600,
    115200: termios.B115200,
    230400: termios.B230400,
    460800: termios.B460800,
    921600: termios.B921600,
}


def open_port(port: str, baud: int) -> int:
    fd = os.open(port, os.O_RDONLY | os.O_NOCTTY | os.O_NONBLOCK)
    attrs = termios.tcgetattr(fd)
    iflag, oflag, cflag, lflag, _, _, cc = attrs
    iflag = 0
    oflag = 0
    lflag = 0
    cflag = (cflag & ~(termios.CSIZE | termios.PARENB | termios.CSTOPB | termios.CRTSCTS | termios.HUPCL)) | (
        termios.CS8 | termios.CREAD | termios.CLOCAL
    )
    speed = BAUD_RATES[baud]
    cc[termios.VMIN] = 0
    cc[termios.VTIME] = 0
    termios.tcsetattr(fd, termios.TCSANOW, [iflag, oflag, cflag, lflag, speed, speed, cc])
    return fd


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--port", default=os.environ.get("SERIAL_PORT", "/dev/ttyUSB0"))
    parser.add_argument("--baud", type=int, default=int(os.environ.get("SERIAL_BAUD", "115200")))
    parser.add_argument("--hex", action="store_true", help="print raw bytes as hex, one chunk per line")
    parser.add_argument("--seconds", type=float, default=0, help="stop after N seconds (0 = until Ctrl+C)")
    parser.add_argument("--out", help="also append output to this file")
    args = parser.parse_args()

    try:
        fd = open_port(args.port, args.baud)
    except PermissionError:
        print(f"No access to {args.port}; add the user to the dialout group and log in again", file=sys.stderr)
        return 1
    out = open(args.out, "a", encoding="utf-8") if args.out else None
    end = time.monotonic() + args.seconds if args.seconds > 0 else None
    pending = b""

    def emit(text: str) -> None:
        line = f"{time.strftime('%H:%M:%S')}.{int(time.time() * 1000) % 1000:03d} {text}"
        print(line, flush=True)
        if out:
            out.write(line + "\n")

    try:
        while end is None or time.monotonic() < end:
            ready, _, _ = select.select([fd], [], [], 0.2)
            if not ready:
                if pending and not args.hex:
                    emit(pending.decode("utf-8", "replace"))
                    pending = b""
                continue
            data = os.read(fd, 4096)
            if not data:
                continue
            if args.hex:
                emit(data.hex(" ").upper())
                continue
            pending += data
            *lines, pending = pending.split(b"\n")
            for raw in lines:
                emit(raw.rstrip(b"\r").decode("utf-8", "replace"))
    except KeyboardInterrupt:
        pass
    finally:
        os.close(fd)
        if out:
            out.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
