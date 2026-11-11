"""Write deterministic color bars as uncompressed AVI using only the standard library."""

import hashlib
from pathlib import Path
import struct
import sys


def chunk(tag, payload):
    return tag + struct.pack("<I", len(payload)) + payload + b"\0" * (len(payload) % 2)


def make_video(path):
    width, height, rate, count = 160, 90, 10, 20
    colors = [(255, 255, 255), (255, 255, 0), (0, 255, 255), (0, 255, 0),
              (255, 0, 255), (255, 0, 0), (0, 0, 255), (0, 0, 0)]
    row = b"".join(bytes((blue, green, red)) * (width // len(colors))
                   for red, green, blue in colors)
    frame = row * height
    main = struct.pack("<14I", 1_000_000 // rate, len(frame) * rate, 0, 0x10,
                       count, 0, 1, len(frame), width, height, 0, 0, 0, 0)
    stream = struct.pack("<4s4sIHH8I4h", b"vids", b"DIB ", 0, 0, 0,
                         0, 1, rate, 0, count, len(frame), 0xFFFFFFFF, 0,
                         0, 0, width, height)
    bitmap = struct.pack("<IiiHHIIiiII", 40, width, height, 1, 24, 0,
                         len(frame), 0, 0, 0, 0)
    headers = chunk(b"LIST", b"hdrl" + chunk(b"avih", main)
                    + chunk(b"LIST", b"strl" + chunk(b"strh", stream)
                            + chunk(b"strf", bitmap)))
    frames = b"".join(chunk(b"00db", frame) for _ in range(count))
    index = b"".join(struct.pack("<4sIII", b"00db", 0x10,
                                4 + index * (8 + len(frame)), len(frame))
                     for index in range(count))
    data = chunk(b"RIFF", b"AVI " + headers + chunk(b"LIST", b"movi" + frames)
                 + chunk(b"idx1", index))
    assert struct.unpack_from("<I", data, 4)[0] + 8 == len(data)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    print(f"{path}: {len(data)} bytes, SHA256 {hashlib.sha256(data).hexdigest()}")


if __name__ == "__main__":
    make_video(Path(sys.argv[1]))
