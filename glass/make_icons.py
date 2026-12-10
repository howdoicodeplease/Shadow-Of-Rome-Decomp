"""Generate the Tauri icon set: a small treemap motif on a dark rounded tile."""

import struct
import zlib
from pathlib import Path

SIZE = 256
ICONS = Path(__file__).resolve().parent / 'src-tauri' / 'icons'


def rounded_rect(pixels, x0, y0, x1, y1, radius, color):
    for y in range(max(0, y0), min(SIZE, y1)):
        for x in range(max(0, x0), min(SIZE, x1)):
            dx = max(x0 + radius - x, x - (x1 - 1 - radius), 0)
            dy = max(y0 + radius - y, y - (y1 - 1 - radius), 0)
            if dx * dx + dy * dy <= radius * radius:
                pixels[y][x * 4:x * 4 + 4] = bytes(color)


def gradient(pixels, x0, y0, x1, y1, c0, c1):
    for y in range(max(0, y0), min(SIZE, y1)):
        for x in range(max(0, x0), min(SIZE, x1)):
            t = ((x - x0) + (y - y0)) / max(1, (x1 - x0) + (y1 - y0))
            pixels[y][x * 4:x * 4 + 4] = bytes(round(c0[i] + (c1[i] - c0[i]) * t) for i in range(4))


def write_png(path, pixels, size):
    raw = b''.join(b'\x00' + bytes(row) for row in pixels)

    def chunk(kind, data):
        return (struct.pack('>I', len(data)) + kind + data
                + struct.pack('>I', zlib.crc32(kind + data) & 0xffffffff))

    payload = (b'\x89PNG\r\n\x1a\n'
               + chunk(b'IHDR', struct.pack('>IIBBBBB', size, size, 8, 6, 0, 0, 0))
               + chunk(b'IDAT', zlib.compress(raw, 9))
               + chunk(b'IEND', b''))
    path.write_bytes(payload)


def scaled(pixels, factor):
    out = []
    for y in range(SIZE // factor):
        row = bytearray()
        for x in range(SIZE // factor):
            row += pixels[y * factor][x * factor * 4:x * factor * 4 + 4]
        out.append(row)
    return out


def main():
    ICONS.mkdir(parents=True, exist_ok=True)
    pixels = [bytearray(SIZE * 4) for _ in range(SIZE)]
    gradient(pixels, 0, 0, SIZE, SIZE, (10, 14, 26, 255), (24, 20, 48, 255))
    tiles = [
        (28, 28, 132, 118, (55, 214, 122, 255), (22, 160, 92, 255)),
        (148, 28, 228, 78, (124, 92, 255, 255), (78, 58, 200, 255)),
        (148, 94, 228, 118, (76, 154, 255, 255), (40, 100, 210, 255)),
        (28, 134, 92, 228, (255, 184, 77, 255), (220, 130, 30, 255)),
        (108, 134, 188, 228, (55, 214, 122, 255), (40, 150, 100, 255)),
        (204, 134, 228, 228, (255, 92, 122, 255), (200, 50, 90, 255)),
    ]
    for x0, y0, x1, y1, c0, c1 in tiles:
        rounded_rect(pixels, x0, y0, x1, y1, 14, c0)
        gradient(pixels, x0 + 2, y0 + 2, x1 - 2, y1 - 2, (c0[0], c0[1], c0[2], 235),
                 (c1[0], c1[1], c1[2], 235))
    write_png(ICONS / 'icon.png', pixels, SIZE)
    for factor, name in ((2, '128x128.png'), (8, '32x32.png')):
        write_png(ICONS / name, scaled(pixels, factor), SIZE // factor)
    png = (ICONS / 'icon.png').read_bytes()
    header = struct.pack('<HHH', 0, 1, 1)
    entry = struct.pack('<BBBBHHII', 0, 0, 0, 0, 1, 32, len(png), 22)
    (ICONS / 'icon.ico').write_bytes(header + entry + png)
    print('icons written to', ICONS)


if __name__ == '__main__':
    main()
