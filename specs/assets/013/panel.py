"""Rebuild the 28 HP light and dark panels from the spec 012 font on macOS."""
import json
from pathlib import Path
import subprocess
import tempfile
import xml.etree.ElementTree as ET

source = Path('specs/assets/012')
banks = ['TUNE MUL DT1 DT2 FB PM LEVEL', 'AR TL DR SL SR RR KS',
         'RATE AMD PMD WAVE AM AMS PMS']
labels = ['Operator 2151', 'V/OCT', 'GATE', 'RETRIG', 'OUT', 'LFO', 'CV']
labels += ' '.join(banks).split()
with tempfile.TemporaryDirectory() as temp:
    rows = Path(temp) / 'labels.json'
    paths = Path(temp) / 'outlines.json'
    rows.write_text(json.dumps([dict(key=s, name=s, sub=s) for s in labels]))
    subprocess.run(['swift', source / 'outline-titles.swift',
                    source / 'fonts/LiberationSans-Bold.ttf', rows, paths], check=True)
    outlines = json.loads(paths.read_text())['modules']


def panel(suffix, background, surface, ink, accent):
    svg = ET.Element('svg', xmlns='http://www.w3.org/2000/svg', width='420',
                     height='380', viewBox='0 0 420 380')

    def rect(x, y, w, h, color, radius=5):
        ET.SubElement(svg, 'rect', x=str(x), y=str(y), width=str(w),
                      height=str(h), fill=color, rx=str(radius))

    def label(text, x, y, color, scale=.145):
        glyph = outlines[text]['title']
        x -= glyph['width'] * scale / 2
        y -= glyph['height'] * scale / 2
        ET.SubElement(svg, 'path', fill=color, d=glyph['d'],
                      transform=f'translate({x:.3f},{y:.3f}) scale({scale})')

    rect(0, 0, 420, 380, background, 0)
    label('Operator 2151', 210, 15, accent, .23)
    for row, names in enumerate(banks):
        y = 66 + row * 110
        rect(5, y - 35, 410, 102, surface)
        for col, name in enumerate(names.split()):
            x = 36 + col * 58
            label(name, x, y - 24, accent if name in ('PM', 'RATE', 'AR', 'TUNE') else ink)
            if row == 0 or (row == 1 and col < 6) or (row == 2 and col < 3):
                label('V/OCT' if not row and not col else 'PM' if name == 'PM' else 'CV',
                      x, y + 23, ink, .12)
    rect(187, 300, 224, 50, background)
    rect(360, 300, 48, 50, accent)
    for name, x in [('GATE', 239), ('RETRIG', 297), ('OUT', 384)]:
        label(name, x, 309, background if name == 'OUT' else ink, .13)
    label('LFO', 210, 247, accent, .1)
    voice = Path(f'res/YM2151{suffix}.svg').read_text()
    footer = voice[voice.index('<g id="ArhythmeticUnits"'):].split('</g>\n</g>\n</g>')[0]
    svg.append(ET.fromstring(footer.replace('395.7951', '155.7951') + '</g></g></g>'))
    ET.indent(svg)
    Path(f'res/YM2151Operator{suffix}.svg').write_text(ET.tostring(svg, encoding='unicode') + '\n')


panel('', '#E6E9EE', '#F8F9FB', '#11141C', '#006458')
panel('-dark', '#090A0D', '#1B1D23', '#FAFAFC', '#70E9BE')
