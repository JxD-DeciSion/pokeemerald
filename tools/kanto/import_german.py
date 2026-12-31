#!/usr/bin/env python3
"""Writes german/kanto_original.txt, the German dialogs of the Kanto maps.

    tools/kanto/import_german.py <pokefirered> <german FireRed ROM>

pokefirered has to be built. The scripts of both ROMs are the same except for
the pointers, so the nth text pointer in one belongs to the nth in the other.
"""
import os, re, struct, subprocess, sys

FR, ROM = sys.argv[1:3]
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PLACEHOLDERS = {1: '{PLAYER}', 2: '{STR_VAR_1}', 3: '{STR_VAR_2}', 4: '{STR_VAR_3}', 5: '{KUN}'}
# Would not make sense here: the guard was not given anything to drink
SKIP = {'Route6_NorthEntrance_Text_HiHowsItGoing'}

def read(*path):
    with open(os.path.join(ROOT, *path), encoding='utf-8') as f: return f.read()

english = open(os.path.join(FR, 'pokefirered.gba'), 'rb').read()
german = open(ROM, 'rb').read()
if german[0xAC:0xB0] not in (b'BPRD', b'BPGD'): sys.exit('Not a German FireRed or LeafGreen ROM')

symbols = {}
for line in subprocess.check_output(['arm-none-eabi-nm', os.path.join(FR, 'pokefirered.elf')], text=True).splitlines():
    parts = line.split()
    if len(parts) == 3: symbols[parts[2]] = int(parts[0], 16) - 0x8000000

def pointers(rom):
    """Pointers of msgbox and trainerbattle in the order of the ROM, each with the rest of the command"""
    out = []
    scripts = rom[0x160000:0x1D0000]
    for m in re.finditer(rb'\x0f\x00(...)\x08\x09(.)|\x5c(.)(..)\x00\x00(...)\x08(...)\x08', scripts, re.S):
        if m[1]: out.append((m[2], int.from_bytes(m[1], 'little')))
        else: out += [(m[3] + m[4], int.from_bytes(m[i], 'little')) for i in (5, 6)]
    return out

a, b = pointers(english), pointers(german)
if [x[0] for x in a] != [x[0] for x in b]: sys.exit('The scripts of the two ROMs do not match')
addresses = {x[1]: y[1] for x, y in zip(a, b)}

charmap = {0x53: '{PK}', 0x54: '{MN}', 0xFA: '\\l', 0xFB: '\\p', 0xFE: '\\n'}
for c, value in re.findall(r"^'(.)'\s*=\s*([0-9A-F]{2})\s*(?:@.*)?$", read('charmap.txt'), re.M):
    charmap.setdefault(int(value, 16), c)

def decode(rom, pos):
    out = ''
    while rom[pos] != 0xFF:
        if rom[pos] == 0xFD:
            pos += 1
            out += PLACEHOLDERS[rom[pos]]
        else: out += charmap[rom[pos]]
        pos += 1
    return out + '$'

def table(text):
    return re.findall(r'^EN "(.*)"\nDE "(.*)"$', text, re.M)

known = dict(table(read('german', 'original.txt'))) if os.path.exists(os.path.join(ROOT, 'german', 'original.txt')) else {}
lines = ['# Dialogs of the Kanto maps from the German FireRed. Written by tools/kanto/import_german.py, do not edit.']
for name in re.findall(r'maps/(\w+)/', read('data', 'event_scripts.s').split('@ Kanto')[1]):
    section = []
    for label, body in re.findall(r'^(\w+):\n((?:\t\.string ".*"\n)+)', read('data', 'maps', name, 'scripts.inc'), re.M):
        source = label if label in symbols else re.sub(r'^.*_Text_', 'Trade_Text_', label)
        if source not in symbols or label in SKIP:
            print('No German text for', label)
            continue
        en = ''.join(re.findall(r'\.string "(.*)"', body))
        assert decode(english, symbols[source]).replace('’', "'") == en, label
        de = decode(german, addresses[symbols[source]])
        # Only the same place if the text is used elsewhere with another translation
        if known.setdefault(en, de) != de: section.append(f'AT {label}#0')
        section += [f'EN "{en}"', f'DE "{de}"', '']
    if section: lines += ['', f'# {name}', ''] + section[:-1]
with open(os.path.join(ROOT, 'german', 'kanto_original.txt'), 'w', encoding='utf-8') as f:
    f.write('\n'.join(lines) + '\n')
