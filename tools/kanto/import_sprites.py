#!/usr/bin/env python3
"""Recolor overworld sprites of pokefirered with the closest NPC palette of Emerald.

usage: tools/kanto/import_sprites.py <pokefirered> <sprite.png> <source.pal> <target.png>
Prints the palette (1-4) to use as OBJ_EVENT_PAL_TAG_NPC_n.
"""
import os, sys
from PIL import Image
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
def pal(p): return [tuple(map(int, l.split())) for l in open(p).read().split('\n')[3:19]]
fr, sprite, source, target = sys.argv[1:]
img = Image.open(os.path.join(fr, 'graphics/object_events/pics', sprite))
src = pal(os.path.join(fr, 'graphics/object_events/palettes', source))
hist = img.histogram()[:16]
best = None
for n in range(1, 5):
    dst = pal(os.path.join(ROOT, 'graphics/object_events/palettes/npc_%d.pal' % n))
    dist = lambda a, b: 3 * (a[0] - b[0]) ** 2 + 6 * (a[1] - b[1]) ** 2 + (a[2] - b[2]) ** 2
    lut = [0] + [min(range(1, 16), key=lambda j: dist(src[i], dst[j])) for i in range(1, 16)]
    error = sum(hist[i] * dist(src[i], dst[lut[i]]) for i in range(1, 16))
    if best is None or error < best[0]: best = (error, n, lut, dst)
_, n, lut, dst = best
out = img.point(lut + [0] * 240)
out.putpalette([c for rgb in dst for c in rgb])
out.save(os.path.join(ROOT, 'graphics/object_events/pics', target), bits=4)
print(sprite, 'palette', n)
