"""Outline OPL3 labels with the project's licensed Liberation Sans Bold."""
import math
from pathlib import Path
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.transformPen import TransformPen

font = TTFont('specs/assets/012/fonts/LiberationSans-Bold.ttf')
glyphs = font.getGlyphSet()
cmap = font.getBestCmap()


def lettering(x, y, text, size, color):
    letters = [glyphs[cmap[ord(c)]] for c in text]
    scale = size / font['head'].unitsPerEm
    start = x - sum(g.width for g in letters)*scale/2
    pen = SVGPathPen(glyphs, ntos=lambda n: str(round(n, 2)))
    for glyph in letters:
        glyph.draw(TransformPen(pen, (scale, 0, 0, -scale, start, y)))
        start += glyph.width*scale
    return f'<path fill="{color}" d="{pen.getCommands()}"/>'


def draw(single, dark):
    width, left, count = (300, 150, 1) if single else (1170, 270, 6)
    model = 'Operator262' if single else 'Voice262'
    suffix = '-dark' if dark else ''
    bg, card, ink, accent = (('#090A0D', '#15171C', '#F2F2F5', '#70E9BE')
                             if dark else ('#E6E9EE', '#D5DBE2', '#11141C', '#006458'))
    line = "#646A77" if dark else "#818996"
    svg = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="380" viewBox="0 0 {width} 380">',
           f'<rect width="{width}" height="380" fill="{bg}"/>']

    def rect(x, y, w, h, color=card):
        svg.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="5" fill="{color}"/>')

    def label(x, y, text, size=10, color=ink):
        svg.append(lettering(x, y, text, size, color))

    def rule(x, y, w, color=line, h=1):
        svg.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" fill="{color}"/>')

    def row(x, y, step, names, offset=20):
        for i, name in enumerate(names.split()):
            label(x+i*step, y-offset, name)

    def caption(x, y, text, width):
        gap = len(text)*3.4 + 5
        rule(x-width, y-4, width-gap)
        rule(x+gap, y-4, width-gap)
        label(x, y, text, 10, accent)

    def outputs(x, y, w, h):
        rect(x, y, w, h, line)
        rect(x+1, y+1, w-2, h-2, bg)

    if single:
        label(150, 16, 'OPERATOR 262', 21, accent)
        label(150, 28, 'YMF262   /   OPL3', 10)
        rule(149, 38, 2, ink, 314)
        row(29, 75, 46, 'TUNE FB LEVEL')
        row(29, 125, 46, 'AM VIB PM')
        row(29, 207, 46, 'V/OCT GATE RETR', 17)
        row(29, 257, 46, 'FB LEVEL PM', 17)
        outputs(51, 285, 48, 62)
        label(75, 305, 'AUDIO', 11)
    else:
        label(135, 18, 'VOICE 262', 22, accent)
        caption(135, 32, 'YMF262   /   OPL3', 123)
        row(25, 69, 44, 'TUNE FB LEVEL AM VIB MODE')
        row(25, 115, 44, 'V/OCT GATE RETR FB LEVEL ALG', 17)
        row(25, 161, 44, '2-OP 4-OP BUS BD')
        rect(4, 179, 260, 131)
        rule(134, 184, 1, line, 80)
        row(25, 209, 44, 'BD H+S T+C BD H+S T+C')
        row(25, 253, 44, 'BD H+S T+C', 17)
        label(199, 239, 'TUNE   /   BUS', 11, accent)
        label(199, 255, 'V/OCT   /   GATES', 10, accent)
        row(47, 295, 44, 'KICK SNARE TOM CYM HAT', 17)
        outputs(7, 314, 254, 42)
        row(69, 337, 44, 'A B C D', 14)
        label(29, 340, 'OUT', 11)
    drums = ['BD MOD', 'BD CARRIER', 'HI-HAT', 'SNARE', 'TOM', 'CYMBAL']
    for i in range(count):
        x = left + i*150
        if not single:
            rule(x-1, 16, 2, ink, 345)
            label(x+75, 26, f'OP {i+1}   /   {drums[i]}', 12, accent)
            rule(x+10, 33, 130)
            label(x+75, 222, str(i+1), 220, card)
        for j, fields in enumerate(['Wave Mult TL', 'Attack Decay Sustain',
                                    'Release Hold KSL', 'KSR AM Vib']):
            row(x+29, 75+j*50, 46, fields)
        caption(x+75, 249, 'CV', 65)
        row(x+29, 285, 46, 'WAVE MULT TL', 17)
        row(x+24, 333, 34, 'AR DR SL RR', 17)
    logo = Path(f'res/Voice2151{suffix}.svg').read_text().split('<g id="ArhythmeticUnits"')[1].split('</g>\n</g>\n</g>')[0]
    svg.append('<g id="ArhythmeticUnits"' + logo.rstrip().replace('395.7951', str(width/2-54.2049)) + '\n</g>\n</g>\n</g>')
    Path(f'res/{model}{suffix}.svg').write_text('\n'.join(svg) + '\n</svg>\n')


for single in (True, False):
    for dark in (True, False):
        draw(single, dark)


def frame(name, width, height, content):
    model = 'Voice262' if name.startswith('route') else 'Operator262'
    folder = Path(f'res/{model}_frames')
    folder.mkdir(exist_ok=True)
    (folder / f'{name}.svg').write_text(
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}">\n'
        + '\n'.join(content) + '\n</svg>\n')


def routing(index, chains):
    """Horizontal links modulate. Vertical taps mix carriers on the lower rail."""
    parts = []
    taps = []
    x = 40 - (sum(map(len, chains))*18 - 18)/2
    for chain in chains:
        for op in chain:
            parts.append(f'<rect x="{x-7}" y="8" width="14" height="15" fill="#70E9BE"/>')
            parts.append(lettering(x, 20, op, 13, '#090A0D'))
            if op != chain[-1]:
                parts.append(f'<path d="M{x+7} 15h4" stroke="#70E9BE" stroke-width="2"/>')
            else:
                taps.append(x)
            x += 18
    path = ''.join(f'M{tap} 23V30' for tap in taps)
    path += f'M{min(40, *taps)} 30H{max(40, *taps)}M40 30v5h6'
    parts.append(f'<path d="{path}" fill="none" stroke="#70E9BE" stroke-width="2"/>')
    frame(f'route{index}', 80, 42, parts)


# Selector order in Module262: melodic pairs, linked pairs, then bass drum.
for index, chains in enumerate(['12', '1 2', '1234', '1 234', '12 34', '1 23 4', '12', '2']):
    routing(index, chains.split())


def waves(t):
    """Normalized shapes over one cycle, in OPL3 waveform register order."""
    sine = math.sin(math.tau*t)
    double = math.sin(2*math.tau*t)
    return (sine, max(0, sine), abs(sine), abs(sine) if t % .5 < .25 else 0,
            double if t < .5 else 0, abs(double) if t < .5 else 0,
            1 if t < .5 else -1, 2**(-32*t) if t < .5 else -2**(-32*(1-t)))


for index in range(8):
    points = ' '.join(f'{5+i/2},{16-10*waves(i/240)[index]:.2f}' for i in range(240))
    frame(f'wave{index}', 130, 32, [
        '<path d="M5 16H125M35 5V27M65 5V27M95 5V27" stroke="#23463D"/>',
        f'<polyline points="{points}" fill="none" stroke="#70E9BE" stroke-width="2"/>'])
