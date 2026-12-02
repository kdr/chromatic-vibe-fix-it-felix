#!/usr/bin/env python3
"""Build this project using an existing official GB Studio CLI installation."""
import argparse
import os
from pathlib import Path
import subprocess

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('target', choices=('rom', 'web'))
parser.add_argument('--cli', default=os.environ.get('GB_STUDIO_CLI'),
                    help='path to official gb-studio-cli.js (or GB_STUDIO_CLI)')
parser.add_argument('--node', default='node', help='Node executable')
args = parser.parse_args()
if not args.cli or not Path(args.cli).expanduser().is_file():
    parser.error('provide --cli /path/to/gb-studio-cli.js or set GB_STUDIO_CLI')
cli = Path(args.cli).expanduser().resolve()
destination = root / 'game/build' / ('fix-it-felix.gbc' if args.target == 'rom' else 'web')
destination.parent.mkdir(parents=True, exist_ok=True)
subprocess.run([args.node, str(cli), 'make:' + args.target,
                str(root / 'game/project.gbsproj'), str(destination)], check=True, cwd=root)
print(f'Built {destination}')
