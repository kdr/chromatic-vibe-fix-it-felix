#!/usr/bin/env python3
"""Check the packaged ROM and required binary assets without external packages."""
import hashlib
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
errors = []

def check(condition, message):
    if not condition:
        errors.append(message)

rom_path = root / 'roms/fix-it-felix.gbc'
try:
    rom = rom_path.read_bytes()
    expected = (root / 'roms/SHA256SUMS').read_text().split()[0]
    check(hashlib.sha256(rom).hexdigest() == expected, 'Bundled ROM SHA-256 mismatch')
    check(len(rom) == 131072, 'ROM must be 131072 bytes; run git lfs pull if it is a pointer')
    if len(rom) == 131072:
        check(rom[0x143] == 0xC0, 'ROM must target GBC-only hardware')
        check(rom[0x147:0x14A] == bytes((0x1E, 0x02, 0x03)),
              'Expected MBC5+rumble+RAM+battery, 128 KiB ROM and 32 KiB RAM')
        checksum = 0
        for value in rom[0x134:0x14D]:
            checksum = (checksum - value - 1) & 255
        check(checksum == rom[0x14D], 'Invalid header checksum')
        total = (sum(rom) - rom[0x14E] - rom[0x14F]) & 65535
        check(total == int.from_bytes(rom[0x14E:0x150], 'big'), 'Invalid global checksum')
    for path in [*root.glob('game/**/*.png'), *root.glob('docs/screenshots/*.png')]:
        check(path.read_bytes().startswith(b'\x89PNG\r\n\x1a\n'),
              f'Invalid/missing LFS PNG: {path.relative_to(root)}')
    wav = (root / 'game/art/felix/audio/i-can-fix-it.wav').read_bytes()
    check(wav[:4] == b'RIFF' and wav[8:12] == b'WAVE', 'Invalid/missing LFS voice WAV')
    for doc in [root / 'README.md', root / 'THIRD_PARTY_NOTICES.md', *root.glob('docs/*.md')]:
        for target in re.findall(r'\]\(([^)]+)\)', doc.read_text()):
            if '://' not in target and not target.startswith('#'):
                check((doc.parent / target.split('#')[0]).exists(),
                      f'Broken local link in {doc.name}: {target}')
except (OSError, IndexError) as exc:
    errors.append(str(exc))

if errors:
    print('\n'.join('FAIL: ' + error for error in errors), file=sys.stderr)
    sys.exit(1)
print('OK: ROM checksum/header, binary assets, and local documentation links')
