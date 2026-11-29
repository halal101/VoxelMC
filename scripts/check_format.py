#!/usr/bin/env python3
"""Run from repository root with clang-format 19.1.7 on PATH."""
from pathlib import Path
import subprocess

files = sorted(str(p) for root in ('engine', 'applications', 'tests', 'benchmarks')
               for p in Path(root).rglob('*') if p.suffix in ('.cpp', '.hpp'))
subprocess.run(['clang-format', '--dry-run', '--Werror', *files], check=True)
