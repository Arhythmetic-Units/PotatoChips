"""Outline OPL3 labels with the project's licensed Liberation Sans Bold."""
from pathlib import Path
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.transformPen import TransformPen

font = TTFont('specs/assets/012/fonts/LiberationSans-Bold.ttf')
glyphs = font.getGlyphSet()
cmap = font.getBestCmap()


def draw(single, dark):
    width, left, count = (300, 150, 1) if single else (1170, 270, 6)
    slug = 'YMF262Operator' if single else 'YMF262'
    suffix = '-dark' if dark else ''
    bg, card, ink, accent = (('#090A0D', '#1B1D23', '#F2F2F5', '#70E9BE')
                             if dark else ('#E6E9EE', '#F8F9FB', '#11141C', '#006458'))
    svg = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="380" viewBox="0 0 {width} 380">',
           f'<rect width="{width}" height="380" fill="{bg}"/>']

    def rect(x, y, w, h, color=card):
        svg.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="5" fill="{color}"/>')

    def label(x, y, text, size=10, color=ink):
        letters = [glyphs[cmap[ord(c)]] for c in text]
        scale = size / font['head'].unitsPerEm
        start = x - sum(g.width for g in letters)*scale/2
        pen = SVGPathPen(glyphs, ntos=lambda n: str(round(n, 2)))
        for glyph in letters:
            glyph.draw(TransformPen(pen, (scale, 0, 0, -scale, start, y)))
            start += glyph.width*scale
        svg.append(f'<path fill="{color}" d="{pen.getCommands()}"/>')

    def row(x, y, step, names, color=ink):
        for i, name in enumerate(names.split()):
            label(x+i*step, y-17, name, 10, color)

    label(width/2, 24, 'OPERATOR 262' if single else 'VOICE 262', 22, accent)
    rect(5, 32, left-10, 325)
    if single:
        label(75, 46, 'YMF262', 11, accent)
        row(29, 75, 46, 'TUNE FB LEVEL')
        row(29, 125, 46, 'AM VIB PM')
        rect(12, 155, 126, 122, bg)
        label(75, 173, 'INPUTS', 11, accent)
        row(29, 207, 46, 'V/OCT GATE RETR')
        row(29, 257, 46, 'FB LEVEL PM')
        label(75, 305, 'AUDIO', 12, accent)
    else:
        label(85, 21, 'YMF262   /   OPL3', 11, accent)
        row(25, 69, 44, 'TUNE FB LEVEL AM VIB MODE')
        row(25, 115, 44, 'V/OCT GATE RETR FB LEVEL ALG', accent)
        row(25, 161, 44, '2-OP 4-OP BUS BD')
        label(222, 151, 'CONNECTION', 10, accent)
        label(222, 165, '2 / 4 / BD', 10, accent)
        rect(11, 178, 248, 134, bg)
        row(25, 209, 44, 'BD H+S T+C BD H+S T+C')
        row(25, 253, 44, 'BD H+S T+C', accent)
        label(201, 238, 'TUNE  |  BUS', 11)
        label(201, 254, 'V/OCT + GATES', 11, accent)
        row(47, 295, 44, 'KICK SNARE TOM CYM HAT', accent)
        row(69, 337, 44, 'A B C D', accent)
        label(28, 341, 'OUT', 11, accent)
    drums = ['BD MOD', 'BD CARRIER', 'HI-HAT', 'SNARE', 'TOM', 'CYMBAL']
    for i in range(count):
        x = left + i*150
        rect(x+5, 32, 140, 325)
        label(x+75, 46, 'OPERATOR' if single else f'OP {i+1}   /   {drums[i]}', 11, accent)
        for j, fields in enumerate(['WAVE MULT TL', 'AR DR SL', 'RR HOLD KSL', 'KSR AM VIB']):
            row(x+29, 75+j*50, 46, fields)
        rect(x+10, 250, 130, 100, bg)
        row(x+29, 285, 46, 'WAVE MULT TL', accent)
        row(x+24, 333, 34, 'AR DR SL RR', accent)
    logo = Path(f'res/YM2151{suffix}.svg').read_text().split('<g id="ArhythmeticUnits"')[1].split('</g>\n</g>\n</g>')[0]
    svg.append('<g id="ArhythmeticUnits"' + logo.replace('395.7951', str(width/2-54.2049)) + '</g>\n</g>\n</g>')
    Path(f'res/{slug}{suffix}.svg').write_text('\n'.join(svg) + '\n</svg>\n')


for single in (True, False):
    for dark in (True, False):
        draw(single, dark)
