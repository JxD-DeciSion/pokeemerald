#!/usr/bin/env python3
"""Import maps from a pokefirered checkout into this repository.

usage: tools/kanto/import_maps.py <pokefirered> MapName [MapName...]

Writes layouts, tilesets, map.json files and wild encounters. Scripts are not
converted: every map gets an empty scripts.inc if it has none yet. Maps that
already have a map.json are left alone, because they are edited by hand.

Tilesets: FireRed has 640 tiles/metatiles and 7 palettes in the primary tileset,
Emerald has 512 and 6. Tile and metatile ids are global in both games, so the
last 128 of the primary tileset are put in front of the secondary tileset, and
the seventh palette is stored with the secondary one. Ids and map data stay as
they are, and the field engine needs no changes.
"""
import json, os, re, struct, sys
from PIL import Image

FR = os.path.abspath(sys.argv[1])
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FR_PRIMARY, EM_PRIMARY, TOTAL = 640, 512, 1024
FR_PRIMARY_PALS = 7

# FireRed metatile behaviors with another number or meaning in Emerald.
# 0 means that the behavior has no counterpart yet.
BEHAVIORS = {
    0x1A: 0x15, 0x1B: 0x15,              # unused water, cycling road water: ocean water
    0x20: 0, 0x23: 0x20, 0x2A: 0,        # strength button, ice, rock stairs
    0x2B: 0x21,                          # sand in caves: sand
    0x54: 0, 0x55: 0, 0x56: 0, 0x57: 0, 0x58: 0,  # spin tiles
    0x6C: 0x62, 0x6D: 0x63, 0x6E: 0x62, 0x6F: 0x63,  # stairs: arrow warps
    0x71: 0,                             # union room warp
    0x81: 0xE1, 0x82: 0xE5,              # bookshelf, shop shelf
    0x9A: 0xE4, 0x93: 0xE6,              # trash can, blueprints
    0xD0: 0, 0xD1: 0x02,                 # cycling road
}
for b in list(range(0x84, 0x90)) + list(range(0x90, 0xA4)):
    BEHAVIORS.setdefault(b, 0)

# People without a counterpart in Emerald get the closest one.
GRAPHICS = {
    'OLD_MAN_1': 'EXPERT_M', 'OLD_MAN_2': 'OLD_MAN', 'FISHER': 'FISHERMAN',
    'COOLTRAINER_F': 'WOMAN_5', 'MAN': 'MAN_3', 'SCIENTIST': 'SCIENTIST_1', 'CUT_TREE': 'CUTTABLE_TREE',
    'CLERK': 'MART_EMPLOYEE', 'CABLE_CLUB_RECEPTIONIST': 'TEALA',
    'MG_DELIVERYMAN': 'MYSTERY_GIFT_MAN', 'WORKER_F': 'WOMAN_2', 'BOY': 'BOY_1',
    'WOMAN_1': 'WOMAN_1', 'WOMAN_2': 'WOMAN_4',
}

def fr(*p): return os.path.join(FR, *p)
def em(*p): return os.path.join(ROOT, *p)
def load(p):
    with open(p) as f: return json.load(f)
def save(p, d):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'w') as f: f.write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')
def snake(s): return re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', s).lower()

def convert_attributes(data):
    out = []
    for (a,) in struct.iter_unpack('<I', data):
        behavior, encounter, layer = a & 0x1FF, (a >> 24) & 7, (a >> 29) & 3
        behavior = BEHAVIORS.get(behavior, behavior)
        # Emerald derives wild encounters from the behavior
        if encounter == 1 and behavior == 0: behavior = 0x08     # MB_CAVE
        elif encounter == 0 and behavior == 0x08: behavior = 0   # MB_NORMAL
        assert behavior < 0xF0
        out.append(behavior | layer << 12)
    return struct.pack('<%dH' % len(out), *out)

def tiles(img, first, count):
    """Cut tiles out of a 16 tiles wide image, padded with empty tiles."""
    out = Image.new('P', (128, (count + 15) // 16 * 8))
    out.putpalette(img.getpalette())
    for i in range(count):
        x, y = (first + i) % 16 * 8, (first + i) // 16 * 8
        if y < img.height:
            out.paste(img.crop((x, y, x + 8, y + 8)), (i % 16 * 8, i // 16 * 8))
    return out

def fr_tileset_dir(symbol):
    name = symbol.removeprefix('gTileset_')
    src = open(fr('src/data/tilesets/metatiles.h')).read()
    return os.path.dirname(re.search(r'gMetatiles_%s\[\] = INCBIN_U16\("([^"]+)"' % name, src)[1])

def append_once(path, marker, text):
    old = open(path).read()
    if marker not in old:
        with open(path, 'w') as f: f.write(old.rstrip('\n') + '\n\n' + text)

def write_tileset(symbol, primary):
    """primary: symbol of the primary tileset if this is a secondary one"""
    name = 'Kanto' + symbol.removeprefix('gTileset_')
    src = fr(fr_tileset_dir(symbol))
    kind = 'secondary' if primary else 'primary'
    rel = 'data/tilesets/%s/%s' % (kind, snake(name))
    os.makedirs(em(rel, 'palettes'), exist_ok=True)
    img = Image.open(os.path.join(src, 'tiles.png'))
    meta = open(os.path.join(src, 'metatiles.bin'), 'rb').read()
    attr = convert_attributes(open(os.path.join(src, 'metatile_attributes.bin'), 'rb').read())
    if primary:
        psrc = fr(fr_tileset_dir(primary))
        pimg = Image.open(os.path.join(psrc, 'tiles.png'))
        extra = FR_PRIMARY - EM_PRIMARY
        out = Image.new('P', (128, (TOTAL - EM_PRIMARY) // 16 * 8))
        out.putpalette(img.getpalette())
        out.paste(tiles(pimg, EM_PRIMARY, extra), (0, 0))
        out.paste(tiles(img, 0, TOTAL - FR_PRIMARY), (0, extra // 16 * 8))
        pmeta = open(os.path.join(psrc, 'metatiles.bin'), 'rb').read().ljust(FR_PRIMARY * 16, b'\0')
        pattr = convert_attributes(open(os.path.join(psrc, 'metatile_attributes.bin'), 'rb').read()).ljust(FR_PRIMARY * 2, b'\0')
        meta = pmeta[EM_PRIMARY * 16:FR_PRIMARY * 16] + meta
        attr = pattr[EM_PRIMARY * 2:FR_PRIMARY * 2] + attr
    else:
        out = tiles(img, 0, EM_PRIMARY)
        meta, attr = meta[:EM_PRIMARY * 16], attr[:EM_PRIMARY * 2]
    out.save(em(rel, 'tiles.png'), bits=4)
    open(em(rel, 'metatiles.bin'), 'wb').write(meta)
    open(em(rel, 'metatile_attributes.bin'), 'wb').write(attr)
    for i in range(16):
        base = psrc if primary and i < FR_PRIMARY_PALS else src
        pal = open(os.path.join(base, 'palettes', '%02d.pal' % i), 'rb').read()
        open(em(rel, 'palettes', '%02d.pal' % i), 'wb').write(pal)

    pals = ''.join('\tINCGFX_U16("%s/palettes/%02d.pal", ".gbapal"),\n' % (rel, i) for i in range(16))
    append_once(em('src/data/tilesets/graphics.h'), 'gTilesetTiles_%s[' % name,
        'const u32 gTilesetTiles_%s[] = INCGFX_U32("%s/tiles.png", ".4bpp.lz");\n\n'
        'const u16 gTilesetPalettes_%s[][16] =\n{\n%s};\n' % (name, rel, name, pals))
    append_once(em('src/data/tilesets/metatiles.h'), 'gMetatiles_%s[' % name,
        'const u16 gMetatiles_%s[] = INCBIN_U16("%s/metatiles.bin");\n'
        'const u16 gMetatileAttributes_%s[] = INCBIN_U16("%s/metatile_attributes.bin");\n' % (name, rel, name, rel))
    callback = 'InitTilesetAnim_KantoGeneral' if name == 'KantoGeneral' else 'NULL'
    append_once(em('src/data/tilesets/headers.h'), 'gTileset_%s ' % name,
        'const struct Tileset gTileset_%s =\n{\n    .isCompressed = TRUE,\n    .isSecondary = %s,\n'
        '    .tiles = gTilesetTiles_%s,\n    .palettes = gTilesetPalettes_%s,\n    .metatiles = gMetatiles_%s,\n'
        '    .metatileAttributes = gMetatileAttributes_%s,\n    .callback = %s,\n};\n'
        % (name, 'TRUE' if primary else 'FALSE', name, name, name, name, callback))
    return 'gTileset_' + name

tileset_pairs = {}
def tileset(symbol, primary=None):
    # A secondary tileset contains a part of its primary one, so the pair must be unique
    assert tileset_pairs.setdefault(symbol, primary) == primary, symbol
    return write_tileset(symbol, primary)

def import_layout(layout):
    path = em('data/layouts/layouts.json')
    layouts = load(path)
    new = layout['id'].replace('LAYOUT_', 'LAYOUT_KANTO_')
    if any(l.get('id') == new for l in layouts['layouts']): return new
    assert layout['border_width'] == layout['border_height'] == 2, 'border size of ' + new
    folder = 'Kanto_' + layout['name'].removesuffix('_Layout')
    os.makedirs(em('data/layouts', folder), exist_ok=True)
    for key, file in (('border_filepath', 'border.bin'), ('blockdata_filepath', 'map.bin')):
        open(em('data/layouts', folder, file), 'wb').write(open(fr(layout[key]), 'rb').read())
    layouts['layouts'].append({
        'id': new, 'name': folder + '_Layout', 'width': layout['width'], 'height': layout['height'],
        'primary_tileset': tileset(layout['primary_tileset']),
        'secondary_tileset': tileset(layout['secondary_tileset'], layout['primary_tileset']),
        'border_filepath': 'data/layouts/%s/border.bin' % folder,
        'blockdata_filepath': 'data/layouts/%s/map.bin' % folder,
    })
    save(path, layouts)
    return new

def import_map(name, ids):
    src = load(fr('data/maps', name, 'map.json'))
    layout = next(l for l in load(fr('data/layouts/layouts.json'))['layouts'] if l.get('id') == src['layout'])
    layout_id = import_layout(layout)
    if not os.path.exists(em('data/maps', name, 'map.json')):
        def missing(kind, dest): print('%s: dropped %s to %s, which is not imported' % (name, kind, dest))
        d = {k: src[k] for k in ('id', 'name', 'layout', 'music', 'region_map_section', 'requires_flash', 'weather',
             'map_type', 'allow_cycling', 'allow_escaping', 'allow_running', 'show_map_name', 'battle_scene')}
        d['layout'] = layout_id
        d['music'] = src['music'].replace('MUS_', 'MUS_RG_')
        d['connections'] = [c for c in src['connections'] or [] if c['map'] in ids or missing('connection', c['map'])] or None
        d['object_events'] = []
        for o in src['object_events']:
            o = {k: v for k, v in o.items() if k != 'type'}
            g = o['graphics_id'].removeprefix('OBJ_EVENT_GFX_')
            o['graphics_id'] = 'OBJ_EVENT_GFX_' + GRAPHICS.get(g, g)
            d['object_events'].append(o)
        d['warp_events'] = src['warp_events']
        for w in src['warp_events']:
            if w['dest_map'] not in ids: missing('NOTHING, check warp', w['dest_map'])
        d['coord_events'] = src['coord_events']
        d['bg_events'] = [{k: v for k, v in b.items() if k not in ('quantity', 'underfoot')} for b in src['bg_events']]
        save(em('data/maps', name, 'map.json'), d)
    if not os.path.exists(em('data/maps', name, 'scripts.inc')):
        with open(em('data/maps', name, 'scripts.inc'), 'w') as f: f.write('%s_MapScripts::\n\t.byte 0\n' % name)
    append_once(em('data/event_scripts.s'), 'data/maps/%s/scripts.inc' % name, '\t.include "data/maps/%s/scripts.inc"\n' % name)

    path = em('data/maps/map_groups.json')
    groups = load(path)
    order = load(fr('data/maps/map_groups.json'))
    group = next(g for g in order['group_order'] if name in order[g]).replace('gMapGroup_', 'gMapGroup_Kanto')
    if group not in groups:
        at = list(groups).index(groups['group_order'][-1]) + 1
        items = list(groups.items())
        groups = dict(items[:at] + [(group, [])] + items[at:])
        groups['group_order'].append(group)
    if name not in groups[group]: groups[group].append(name)
    save(path, groups)
    return src['id']

RATES = {'land_mons': [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1], 'water_mons': [60, 30, 5, 4, 1],
         'rock_smash_mons': [60, 30, 5, 4, 1], 'fishing_mons': [70, 30, 60, 20, 20, 40, 40, 15, 4, 1]}
FISHING_RODS = [range(0, 2), range(2, 5), range(5, 10)]

def merge(kind, red, green, where):
    """Split the slots that differ between the versions so that both species appear."""
    out, chances = [], RATES[kind]
    split = {}
    order = sorted(range(len(red)), key=lambda i: -chances[i])
    pick = {}
    for i in order:
        a, b = red[i]['species'], green[i]['species']
        if a == b: pick[i] = red[i]; continue
        rod = next(n for n, r in enumerate(FISHING_RODS) if i in r) if kind == 'fishing_mons' else 0
        weight = split.setdefault((rod, frozenset((a, b))), {a: 0, b: 0})
        chosen = red[i] if weight[a] <= weight[b] else green[i]
        weight[chosen['species']] += chances[i]
        pick[i] = chosen
    merged = [pick[i] for i in range(len(red))]
    lost = ({m['species'] for m in red} | {m['species'] for m in green}) - {m['species'] for m in merged}
    if lost: print('%s %s: lost %s, place them by hand' % (where, kind, ', '.join(sorted(lost))))
    return merged

def import_encounters(ids):
    path = em('src/data/wild_encounters.json')
    data = load(path)
    target = data['wild_encounter_groups'][0]['encounters']
    have = {e.get('map') for e in target}
    source = load(fr('src/data/wild_encounters.json'))['wild_encounter_groups'][0]['encounters']
    for red in source:
        if red['map'] not in ids or red['map'] in have or not red['base_label'].endswith('_FireRed'): continue
        label = red['base_label'].removesuffix('_FireRed')
        green = next(e for e in source if e['base_label'] == label + '_LeafGreen')
        entry = {'map': red['map'], 'base_label': 'g' + label[1:]}
        for kind in RATES:
            if kind in red:
                entry[kind] = {'encounter_rate': red[kind]['encounter_rate'],
                               'mons': merge(kind, red[kind]['mons'], green[kind]['mons'], label)}
        target.append(entry)
    save(path, data)

names = sys.argv[2:]
ids = {load(fr('data/maps', n, 'map.json'))['id'] for n in names}
for n in names: import_map(n, ids)
import_encounters(ids)
