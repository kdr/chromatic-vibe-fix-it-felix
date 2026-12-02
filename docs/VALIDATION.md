# Validation notes

Packaged on **2026-12-02**. The bundled ROM is the current 30-second-base build, including the later-round hammer randomization and chiptune gameplay music.

## Packaged artifact

- File: `roms/fix-it-felix.gbc`
- Size: **131,072 bytes**
- SHA-256: `25f76fd27e22c8da9e2f1f5d9860d0caeff0161f4fec92b742a20ad9b2076430`
- Header: `FIXITFELIX`, **GBC-only**, MBC5 + rumble + RAM + battery, 128 KiB ROM / 32 KiB RAM. The mapper header advertises rumble; gameplay does not require a rumble motor.
- Header and global checksums validated. The copied project builds successfully with the official **GB Studio 4.3.2 CLI** from its repository layout.

`python3 scripts/verify.py` checks the bundled hash/header, that PNG/WAV files contain actual media rather than LFS pointers, and local documentation links. It does not play the game or contact physical hardware.

## Native emulator coverage

Development checks on the actual ROM covered the splash/title, opening slams, lobby entrance and voice, scrolling, repairs and score, hammer pickup/loss/recovery, two-heart damage, normal wins, and Start-then-Select restart.

Additional temporary fixtures exercised timeout defeat, all-windows-broken taunting with a stopped clock, recovery-heart collection/expiry, the third-round crowd throw, medal handoff and transition to a taller building. Fixtures, test SRAM, recordings and test ROMs are excluded from this repository. Sampled resident/party scenes stayed within the Game Boy's ten-sprites-per-scanline limit.

Score entry, SRAM persistence after reload, and the title → leaderboard → splash attract loop were checked. Ordinary input-driven play also volleyed a brick into Ralph and observed his pause and resumed throwing. Controlled checks covered flaming-brick speed, two separate hammer strikes and white-brick resistance.

Native APU captures checked the title and tense loops, mute/pause/resume, effects, the spoken entrance and restoration of music afterward. Later-round starts produced different reachable hammer positions. The current opening HUD starts at `030`.

## Browser and hardware

The current native web export has been opened successfully in Chrome through the ModRetro preview. Browser UI and native emulator checks are separate from physical testing.

**This version has not been playtested on a physical Chromatic or flashed cartridge.** Hardware compatibility, save retention on a particular cartridge, and on-device audio still need that check. See [INSTALL.md](INSTALL.md) for the official supported setup route.
