from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
readme = root / 'README.md'
cmake = (root / 'CMakeLists.txt').read_text(encoding='utf-8')
commands = sorted((root / 'src/commands').glob('*Command.cpp'))
targets = re.findall(r'(?m)^\s*add_mirka_test\s*\(\s*(\w+)', cmake)
if not targets:
    targets = re.findall(r'(?m)^\s*add_test\s*\(\s*NAME\s+\S+\s+COMMAND\s+(\w+)', cmake)
if not targets or not commands:
    raise SystemExit('No commands or registered tests found; check source layout and CMake.')
start, end = '<!-- MIRKA:BEGIN -->', '<!-- MIRKA:END -->'
s = readme.read_text(encoding='utf-8')
if s.count(start) != 1 or s.count(end) != 1 or s.index(start) > s.index(end):
    raise SystemExit('Invalid README inventory markers')
body = '\n'.join([start, f'- Command implementations: **{len(commands)}**', f'- Registered CTest targets: **{len(targets)}**', '- Targets: ' + ', '.join(f'`{t}`' for t in targets), end])
readme.write_text(s[:s.index(start)] + body + s[s.index(end)+len(end):], encoding='utf-8')
