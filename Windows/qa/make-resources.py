#!/usr/bin/env python3
"""Build the fixed icon and PNG resource set on macOS/Linux without Zig's host RC."""
from pathlib import Path
import struct
import sys

root = Path(__file__).resolve().parents[1]

def entry(kind, name, blob, flags=0x1030):
    # Unnamed null entry starts an MS .res file. All entries use numeric IDs.
    head = struct.pack("<IIHHHHIHHII", len(blob), 32, 0xffff, kind,
                       0xffff, name, 0, flags, 0, 0, 0)
    return head + blob + bytes((-len(blob)) % 4)

parts = [entry(0, 0, b"", 0)]
ico = (root / "assets/LightCapture.ico").read_bytes()
reserved, kind, count = struct.unpack_from("<HHH", ico)
if (reserved, kind) != (0, 1) or not 1 <= count <= 64:
    raise ValueError("Unexpected icon directory")
group = bytearray(struct.pack("<HHH", 0, 1, count))
for i in range(count):
    header = 6 + i*16
    size, offset = struct.unpack_from("<II", ico, header+8)
    if offset + size > len(ico):
        raise ValueError("Icon entry is truncated")
    parts.append(entry(3, i+1, ico[offset:offset+size]))
    group.extend(ico[header:header+12] + struct.pack("<H", i+1))
parts.append(entry(14, 101, group))
for i, label in enumerate(("SupportWeChatPay", "SupportAlipay", "SupportOKXPay"), start=201):
    parts.append(entry(10, i, (root / "assets" / "support" / f"{label}.png").read_bytes()))
Path(sys.argv[1]).write_bytes(b"".join(parts))
