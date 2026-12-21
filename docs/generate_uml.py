"""Generate a UML-style SVG from Doxygen's C++ XML model."""
import html
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

xml_dir = Path(sys.argv[1])
output = Path(sys.argv[2])
classes = {}
for item in ET.parse(xml_dir / 'index.xml').getroot().findall('compound'):
    if item.get('kind') not in ('class', 'struct'):
        continue
    ref = item.attrib['refid']
    node = ET.parse(xml_dir / (ref + '.xml')).getroot().find('compounddef')
    if node is not None:
        classes[ref] = node
if not classes:
    raise SystemExit('No classes found; check Doxygen input paths')

def esc(s):
    return html.escape(s, quote=True)

def txt(node):
    return ''.join(node.itertext()).strip() if node is not None else ''

def ident(ref):
    return '"' + ref.replace('"', '\\"') + '"'

lines = ['digraph UML {', 'graph [rankdir=BT, bgcolor="transparent", pad=0.25, nodesep=0.35, ranksep=0.65];', 'node [shape=plain, fontname="DejaVu Sans"];', 'edge [color="#64748b", arrowsize=0.8];']
edges = set()
for ref, node in sorted(classes.items()):
    members = {'variable': [], 'function': []}
    for member in node.findall('./sectiondef/memberdef'):
        kind = member.get('kind')
        if kind not in members:
            continue
        access = {'public': '+', 'protected': '#', 'private': '-'}.get(member.get('prot'), '~')
        name = txt(member.find('name'))
        typ = txt(member.find('type'))
        args = txt(member.find('argsstring')) if kind == 'function' else ''
        members[kind].append(f'{access} {name}{args}' + (f' : {typ}' if typ else ''))
        if kind == 'variable':
            for target in member.findall('./type/ref'):
                dest = target.get('refid')
                if dest in classes and dest != ref:
                    edges.add((ref, dest, 'association'))
    for base in node.findall('basecompoundref'):
        dest = base.get('refid')
        if dest in classes:
            edges.add((ref, dest, 'inheritance'))
    rows = [f'<TR><TD BGCOLOR="#c4b5fd"><B>{esc(txt(node.find("compoundname")))}</B></TD></TR>']
    for kind in ('variable', 'function'):
        values = sorted(set(members[kind]))
        if values:
            body = '<BR ALIGN="LEFT"/>'.join(esc(v) for v in values)
            rows.append(f'<TR><TD ALIGN="LEFT" BGCOLOR="#f8fafc">{body}<BR ALIGN="LEFT"/></TD></TR>')
    lines.append(f'{ident(ref)} [label=<<TABLE BORDER="1" CELLBORDER="0" CELLSPACING="0" CELLPADDING="6" COLOR="#64748b">{"".join(rows)}</TABLE>>];')
for src, dst, kind in sorted(edges):
    attrs = 'arrowhead=empty' if kind == 'inheritance' else 'arrowhead=vee, style=dashed'
    lines.append(f'{ident(src)} -> {ident(dst)} [{attrs}];')
lines.append('}')
output.parent.mkdir(parents=True, exist_ok=True)
subprocess.run(['dot', '-Tsvg', '-o', str(output)], input='\n'.join(lines), text=True, check=True)
