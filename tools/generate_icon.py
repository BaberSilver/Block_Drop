"""Draws the Block Drop icon: assets/icon.png for the window and resources/icon.ico for Windows."""
import pathlib
import struct
import zlib

SIZE = 256
BLOCK = 60
ORIGIN = 38
CORNER_RADIUS = 48
BEVEL = 9
ROOT = pathlib.Path(__file__).resolve().parent.parent

TRANSPARENT = (0, 0, 0, 0)
BACKGROUND = (20, 22, 38, 255)
CYAN = (0, 220, 255)
PURPLE = (180, 80, 255)
YELLOW = (255, 220, 0)

# (column, row) on a 3x3 grid: a falling piece above the stack it will land on
BLOCKS = {(0, 0): PURPLE, (1, 0): PURPLE, (2, 0): PURPLE, (1, 1): PURPLE,
          (0, 2): CYAN, (1, 2): CYAN, (2, 2): YELLOW}


def is_inside_rounded_square(x, y):
    nearest_x = min(max(x, CORNER_RADIUS), SIZE - 1 - CORNER_RADIUS)
    nearest_y = min(max(y, CORNER_RADIUS), SIZE - 1 - CORNER_RADIUS)
    return (x - nearest_x) ** 2 + (y - nearest_y) ** 2 <= CORNER_RADIUS ** 2


def shade(color, y_in_block):
    if y_in_block < BEVEL:
        return tuple(int(c + (255 - c) * 0.4) for c in color) + (255,)
    if y_in_block >= BLOCK - BEVEL:
        return tuple(int(c * 0.6) for c in color) + (255,)
    return color + (255,)


def pixel(x, y):
    if not is_inside_rounded_square(x, y):
        return TRANSPARENT
    column, x_in_block = divmod(x - ORIGIN, BLOCK)
    row, y_in_block = divmod(y - ORIGIN, BLOCK)
    color = BLOCKS.get((column, row))
    is_gap = x_in_block < 2 or x_in_block >= BLOCK - 2
    return shade(color, y_in_block) if color and not is_gap else BACKGROUND


def png_chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))


def png_bytes():
    rows = b"".join(b"\x00" + bytes(v for x in range(SIZE) for v in pixel(x, y)) for y in range(SIZE))
    header = struct.pack(">IIBBBBB", SIZE, SIZE, 8, 6, 0, 0, 0)
    return (b"\x89PNG\r\n\x1a\n" + png_chunk(b"IHDR", header)
            + png_chunk(b"IDAT", zlib.compress(rows, 9)) + png_chunk(b"IEND", b""))


def ico_bytes(png):
    # A width and height of 0 mean 256 in the ICO format.
    directory = struct.pack("<HHH", 0, 1, 1)
    entry = struct.pack("<BBBBHHII", 0, 0, 0, 0, 1, 32, len(png), 22)
    return directory + entry + png


def main():
    png = png_bytes()
    (ROOT / "assets" / "icon.png").write_bytes(png)
    (ROOT / "resources" / "icon.ico").write_bytes(ico_bytes(png))


if __name__ == "__main__":
    main()
