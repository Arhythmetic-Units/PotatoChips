#!/usr/bin/env python3
"""Original Voice 2151 panel compositions; lettering uses spec 012's pinned font."""
import json
from pathlib import Path
import subprocess
import sys
ROOT=Path(__file__).resolve().parents[3]
HERE=Path(__file__).resolve().parent
labels=['VOICE 2151','YAMAHA OPM','VOICE','OPERATOR 1','OPERATOR 2','OPERATOR 3','OPERATOR 4',
'TUNE','ALG','FB','LEVEL','LFO','AMD','PMD','AMS','PMS','WAVE','NOISE','RATE','ROUTE',
'AR','D1','SR','SL','RR','VOL','MUL','KS','DT1','DT2','AM','V/OCT','GATE','TRIG','L','R',
'1','2','3','4','OUT','ARHYTHMETIC UNITS']
source=HERE/'lettering.json'
source.write_text(json.dumps([dict(key=s,name=s,sub=s) for s in labels],indent=2)+'\n')
subprocess.run(['swift','-module-cache-path','/tmp/potatochips-swift-cache',str(ROOT/'specs/assets/012/outline-titles.swift'),str(ROOT/'specs/assets/012/fonts/LiberationSans-Bold.ttf'),str(source),str(HERE/'lettering-outlines.json')],check=True)
letters=json.loads((HERE/'lettering-outlines.json').read_text())['modules']
def text(s,x,y,size,color):
    o=letters[s]['title']; scale=size/100
    return f'<path fill="{color}" transform="translate({x-o["width"]*scale/2:.3f},{y-o["height"]*scale:.3f}) scale({scale})" d="{o["d"]}"/>'
# Voice and Operator share lettering, colors and footer placement.
subprocess.run([sys.executable, ROOT / 'specs/assets/013/panel.py'], cwd=ROOT, check=True)

# Original algorithm graphs in natural operator order. Output carriers are explicit.
links=[[(1,2),(2,3),(3,4)],[(1,3),(2,3),(3,4)],[(2,3),(1,4),(3,4)],[(1,2),(2,4),(3,4)],[(1,2),(3,4)],[(1,2),(1,3),(1,4)],[(1,2)],[]]
carriers=[[4],[4],[4],[4],[2,4],[2,3,4],[2,3,4],[1,2,3,4]]
folder=ROOT/'res/Voice2151_algorithms';folder.mkdir(exist_ok=True)
for alg in range(8):
    pos={1:(12,12),2:(36,12),3:(60,12),4:(84,12)}
    svg=['<svg xmlns="http://www.w3.org/2000/svg" width="100" height="40" viewBox="0 0 100 48">']
    for a,b in links[alg]:
        x,y=pos[a];u,v=pos[b]
        yy=25+(b-a)*3
        if b-a==1:
            svg.append(f'<path d="M{x+7},{y} H{u-7} M{u-10},{y-2} L{u-7},{y} L{u-10},{y+2}" fill="none" stroke="#63ddcd"/>')
        else:
            svg.append(f'<path d="M{x},{y+7} V{yy} H{u} V{v+7} M{u-2},{v+10} L{u},{v+7} L{u+2},{v+10}" fill="none" stroke="#63ddcd"/>')
    for op,(x,y) in pos.items():
        svg.append(f'<rect x="{x-7}" y="{y-7}" width="14" height="14" rx="2" fill="#294652"/>')
        svg.append(text(str(op),x,y+3,10,'#ffffff'))
        if op in carriers[alg]:svg.append(f'<path d="M{x+7},{y} H{x+10} V40 H50" fill="none" stroke="#ffcd74"/>')
    svg.append(text('OUT',50,47,7,'#ffcd74'))
    svg.append('</svg>');(folder/f'{alg}.svg').write_text('\n'.join(svg)+'\n')
