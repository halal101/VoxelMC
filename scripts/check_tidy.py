#!/usr/bin/env python3
"""Analyze first-party runtime translation units using a configured build tree."""
import argparse
import json
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument('build', type=Path)
args = parser.parse_args()
commands = json.loads((args.build / 'compile_commands.json').read_text())
files = sorted({entry['file'] for entry in commands
                if any(part in Path(entry['file']).parts
                       for part in ('engine', 'applications', 'benchmarks'))
                and '_deps' not in Path(entry['file']).parts})
if not files:
    raise SystemExit('No first-party translation units found')
for file in files:
    subprocess.run(['clang-tidy', file, '-p', str(args.build), '--quiet',
                    '--warnings-as-errors=*'], check=True)
print(f'Analyzed {len(files)} first-party translation units')
