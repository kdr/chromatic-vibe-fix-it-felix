"""Convert the supplied portfolio icon to seven legal GBC tile palettes."""
from PIL import Image
from collections import Counter


def make_brand(canvas_type, root):
    source = Image.open(root / 'art/felix/brand/avatar-16bit-icon.png').convert('RGB')
    icon = source.resize((64, 64), Image.Resampling.NEAREST)
    tiles = [list(icon.crop((x, y, x + 8, y + 8)).getdata())
             for y in range(0, 64, 8) for x in range(0, 64, 8)]
    counts = [Counter(tile) for tile in tiles]

    def palette(pixels):
        im = Image.new('RGB', (len(pixels), 1))
        im.putdata(pixels)
        reduced = im.quantize(colors=4, method=Image.Quantize.MEDIANCUT,
                              dither=Image.Dither.NONE)
        colors = reduced.getpalette()
        # RGB555 is the actual cartridge color precision.
        result = [tuple((v >> 3) << 3 for v in colors[i:i + 3])
                  for i in range(0, 12, 3)]
        return result

    def distance(a, b):
        return sum((x - y) ** 2 for x, y in zip(a, b))

    def error(count, colors):
        return sum(n * min(distance(rgb, c) for c in colors)
                   for rgb, n in count.items())

    candidates = [palette(tile) for tile in tiles]
    errors = [[error(count, pal) for count in counts] for pal in candidates]
    selected, best = [], [float('inf')] * len(tiles)
    for _ in range(7):
        index = min(range(len(candidates)),
                    key=lambda i: sum(min(a, b) for a, b in zip(best, errors[i])))
        selected.append(candidates[index])
        best = [min(a, b) for a, b in zip(best, errors[index])]
    # Refine shared palettes while keeping hard pixel edges and no dithering.
    for _ in range(5):
        assignments = [min(range(7), key=lambda i: error(c, selected[i])) for c in counts]
        for i in range(7):
            pixels = [rgb for tile, slot in zip(tiles, assignments) if slot == i for rgb in tile]
            if pixels:
                selected[i] = palette(pixels)
    assignments = [min(range(7), key=lambda i: error(c, selected[i])) for c in counts]

    screen = canvas_type()
    palettes = [[(8, 16, 24), (240, 248, 232), (136, 224, 208), (56, 88, 96)]] + selected
    for index, (pixels, slot) in enumerate(zip(tiles, assignments)):
        x, y = 48 + (index % 8) * 8, 16 + (index // 8) * 8
        screen.pal(x, y, 8, 8, slot + 1)
        for j, rgb in enumerate(pixels):
            color = min(range(4), key=lambda k: distance(rgb, selected[slot][k]))
            screen.im.putpixel((x + j % 8, y + j // 8), color)
    screen.center('FINAL MILE', 98, 1, 2)
    screen.center('LABS', 119, 2, 2)

    preview = Image.new('RGB', (160, 144))
    for y in range(144):
        for x in range(160):
            preview.putpixel((x, y), palettes[screen.a[y // 8][x // 8]][screen.im.getpixel((x, y))])
    preview.save(root / 'art/felix/brand/splash-native.png')
    return screen, palettes
