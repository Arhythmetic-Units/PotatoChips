"""Build both OPM panels from the spec 012 font on macOS, from the repo root."""
import json
from pathlib import Path
import subprocess
import tempfile

source = Path('specs/assets/012')
shared = ['Algorithm', 'Feedback', 'Level', 'LFO', 'AMD', 'PMD',
          'Wave', 'AMS', 'PMS', 'Noise', 'Rate', 'Route']
rates = ['Attack Rate', 'Decay Rate', 'Sustain Rate', 'Release Rate']
tuning = ['Multiplier', 'Detune 1', 'Detune 2', 'Key Scale']
levels = ['Volume', 'Sustain Level', 'LFO AM']
performance = 'V/OCT GATE TRIG ALG FB LFO AMD PMD RATE LEVEL L R'.split()
operator_cv = 'AR D1 SR RR VOL SL MUL'.split()
envelope = 'AR TL DR SL SR RR'.split()
pitch = 'TUNE MUL DT1 DT2 FB PM LEVEL'.split()
modulation = 'RATE AMD PMD WAVE AM AMS PMS'.split()
labels = ['VOICE 2151', 'OPERATOR 2151', 'Tune', 'RETRIG', 'OUT', 'KS',
          'L', 'R', 'Both', 'LFO Rate'] + [f'OPERATOR {i}' for i in range(1, 5)]
labels += shared + rates + tuning + levels + performance + operator_cv
labels += envelope + pitch + modulation
with tempfile.TemporaryDirectory() as temp:
    rows = Path(temp) / 'labels.json'
    paths = Path(temp) / 'outlines.json'
    rows.write_text(json.dumps([dict(key=s, name=s, sub=s) for s in sorted(set(labels))]))
    subprocess.run(['swift', '-module-cache-path', Path(temp) / 'cache',
                    source / 'outline-titles.swift', source / 'fonts/LiberationSans-Bold.ttf',
                    rows, paths], check=True)
    outlines = json.loads(paths.read_text())['modules']


def label(text, x, y, scale=.1, color=None):
    glyph = outlines[text]['subtitle']
    x -= glyph['width'] * scale / 2
    y -= glyph['height'] * scale / 2
    svg.append(f'<path fill="{color or ink}" transform="translate({x:.3f},{y:.3f}) '
               f'scale({scale})" d="{glyph["d"]}"/>')


def line(x, y, dx, dy, weight=1, color=None):
    svg.append(f'<path stroke="{color or rule}" stroke-width="{weight}" '
               f'd="M{x} {y} l{dx} {dy}"/>')


def output(x, y, width):
    svg.append(f'<rect x="{x}" y="{y}" width="{width}" height="42" rx="4" '
               f'fill="none" stroke="{accent}"/>')


def voice():
    label('VOICE 2151', 90, 11, .158, accent)
    label('Tune', 148, 26)
    for i, name in enumerate(shared):
        label(name, 32 + 58 * (i % 3), 78 + 52 * (i // 3))
    for i, name in enumerate(['Both', 'R', 'L']):
        label(name, 166, 246 + 10 * i, .08)
    output(119, 322, 57)
    for i, name in enumerate(performance):
        label(name, 17 + 29 * (i % 6), 288 + 42 * (i // 6), .087,
              accent if i >= 10 else ink)
    for op in range(1, 5):
        left = 180 * op
        line(left, 16, 0, 352, 2.5, ink)
        label(f'OPERATOR {op}', left + 90, 12, .113, accent)
        for x in (32, 132):
            line(left + x, 12, 16, 0, 1.2, accent)
        for i in range(4):
            label(rates[i], left + 36, 30 + 66 * i, .096)
            label(tuning[i], left + 144, 30 + 66 * i)
        for i, name in enumerate(levels):
            label(name, left + 90, 63 + 66 * i)
        for i, name in enumerate(operator_cv):
            x = left + (24 if i < 4 else 46) + 44 * (i % 4)
            label(name, x, 288 + 42 * (i // 4), .093)


def operator():
    label('OPERATOR 2151', 210, 10, .158, accent)
    for i, name in enumerate(envelope):
        x = 36 + 58 * i
        label(name, x, 26)
        svg.append(f'<rect x="{x - 5}" y="34" width="10" height="78" rx="3" '
                   f'fill="none" stroke="{rule}" stroke-width=".8"/>')
        for j in range(9):
            length = 6 if j % 4 == 0 else 3
            line(x - 9 - length, 41 + 8 * j, length, 0)
            line(x + 9, 41 + 8 * j, length, 0)
        label(name, x, 118, .09)
    label('KS', 384, 45)
    line(10, 154, 400, 0, 1.5, ink)
    line(10, 258, 400, 0, 1.5, ink)
    for i, name in enumerate(pitch):
        x = 36 + 58 * i
        label(name, x, 166)
        label('V/OCT' if i == 0 else name, x, 222, .09)
        label('LFO Rate' if i == 0 else modulation[i], x, 269)
    output(367, 315, 34)
    for name, x in zip(['RATE', 'AMD', 'PMD', 'GATE', 'RETRIG', 'OUT'],
                       [36, 94, 152, 239, 297, 384]):
        label(name, x, 323, .09, accent if name == 'OUT' else ink)


for suffix, background, ink, accent, rule in [
        ('', '#E6E9EE', '#11141C', '#006458', '#536072'),
        ('-dark', '#090A0D', '#FAFAFC', '#70E9BE', '#9199A7')]:
    # Reuse the standard 90% wordmark from the rebranded panel set.
    panel = Path(f'res/SuperADSR{suffix}.svg').read_text()
    footer = panel[panel.index('<g id="ArhythmeticUnits"'):].split('</g>\n</g>\n</g>')[0]
    for model, width, draw in [('YM2151', 900, voice), ('YM2151Operator', 420, operator)]:
        svg = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="380" '
               f'viewBox="0 0 {width} 380">',
               f'<rect width="{width}" height="380" fill="{background}"/>']
        draw()
        svg.append(footer.replace('35.7951 ', f'{width / 2 - 54.2049:.4f} ', 1))
        svg.extend(['</g>', '</g>', '</g>', '</svg>'])
        Path(f'res/{model}{suffix}.svg').write_text('\n'.join(svg) + '\n')
