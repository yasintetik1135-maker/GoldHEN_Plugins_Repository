import struct
import zlib
import sys

w = h = 512
raw = b''.join(
    b'\x00' + b''.join(
        bytes((8, 18, 35, 255)) if x < 512 else bytes((8, 18, 35, 255))
        for x in range(w)
    )
    for y in range(h)
)

def chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)

png = b'\x89PNG\r\n\x1a\n'
png += chunk(b'IHDR', struct.pack(">2I5B", w, h, 8, 6, 0, 0, 0))
png += chunk(b'IDAT', zlib.compress(raw))
png += chunk(b'IEND', b'')

with open(sys.argv[1], "wb") as f:
    f.write(png)
