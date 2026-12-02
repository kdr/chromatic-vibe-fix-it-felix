# Fix-It Felix · Chromatic

**How many stories can you save?**

A small, unofficial *Wreck-It Ralph* fan game for Game Boy Color and ModRetro Chromatic, by **Final Mile Labs / KDR**. Grab your hammer, repair the windows, dodge Ralph's bricks, and save the building before time runs out. Built with GB Studio and the ModRetro Chromatic plugin for Codex.

Short arcade runs. Two hearts. A 30-second starting clock. No campaign to keep up with—just one more try at the high-score table.

| Title | Rooftop |
| :---: | :---: |
| ![Animated Fix-It Felix title screen](docs/screenshots/title.png) | ![Ralph and the residents above the repair floors](docs/screenshots/rooftop.png) |
| **Final Mile Labs** | **Ground-floor entrance** |
| ![Final Mile Labs pixel portrait splash](docs/screenshots/splash.png) | ![Felix outside the lobby with its awning and planters](docs/screenshots/lobby.png) |

Native emulator screenshots, enlarged with nearest-neighbor scaling.

## Play

Install [Git LFS](https://git-lfs.com/) before cloning; the ROM, art, audio, and screenshots use LFS.

```sh
git clone https://github.com/kdr/chromatic-vibe-fix-it-felix.git
cd chromatic-vibe-fix-it-felix
git lfs install --local
git lfs pull
python3 scripts/verify.py
```

Open **[roms/fix-it-felix.gbc](roms/fix-it-felix.gbc)** in a Game Boy Color emulator, or follow the **[Chromatic installation guide](docs/INSTALL.md)** to write a supported homebrew cartridge. A compiler is only needed if you want to change the game.

Use a Git clone with LFS rather than GitHub's **Download ZIP**: source archives may contain tiny pointer files instead of the actual assets. See [GitHub's LFS archive documentation](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/managing-repository-settings/managing-git-lfs-objects-in-archives-of-your-repository).

## Controls

| Game Boy / Chromatic | ModRetro browser preview | Action |
| --- | --- | --- |
| D-pad | Arrow keys | Move and climb |
| A | Z | Swing / hold to repair |
| B | X | Sound on / off |
| Start | Enter | Start / pause / resume |
| Start, then Select | Enter, then P | Restart from 1-1 |

For a qualifying score, choose three initials with the D-pad, use A to advance, and Start to save. High scores use battery-backed cartridge RAM or the emulator's save storage. Restarting a run keeps them.

## Inside the building

- Scroll from the lobby to the roof through randomized damage and hammer pickups.
- Lose your hammer when hit; take heart damage when unarmed. A temporary recovery heart can appear near the top.
- Dodge white window-breaking bricks and faster flaming bricks. Hit an ordinary or flaming brick twice to volley it into Ralph.
- Clear three rounds for a rooftop party, a medal, and a taller building with a new brick color. Later rounds throw harder challenges at you.
- Animated intros, day/night skies, a voiced entrance, original chiptunes, timeout defeat, and a scrolling top-ten attract screen.

The starting building has five repair floors above its lobby. Each rescued building adds a floor, up to ten, and ten seconds to the timer, up to eighty. [Full game rules](docs/GAMEPLAY.md).

## Build and edit

Open **[game/project.gbsproj](game/project.gbsproj)** in **[GB Studio 4.3.2](https://github.com/chrismaltby/gb-studio/releases/tag/v4.3.2)**, then choose **Export → Export ROM**. The included `FELIX` engine plugin contains the actual gameplay. All generated C assets are checked in; Python/Pillow is optional unless you regenerate the art.

**[Build instructions](docs/BUILD.md)** · **[Hardware and install guide](docs/INSTALL.md)** · **[Validation notes](docs/VALIDATION.md)**

```text
game/                   GB Studio project, native C plugin, art and generators
roms/                   Playable GBC ROM and SHA-256 checksum
docs/screenshots/       Native emulator screenshots
scripts/                Optional CLI build and repository verification
LICENSES/               Retained third-party license notices
```

This is a **GBC-only, 128 KiB MBC5 ROM with 32 KiB battery-backed RAM**. The build has been checked in native and browser emulators; physical Chromatic testing for this version is still pending.

## License and fan-project notice

The project's original code, documentation, and original music are available under the **[MIT License](LICENSE)**. Third-party components retain their own licenses; see **[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)**.

**Fix-It Felix, Wreck-It Ralph, Ralph, Felix, their likenesses, and related Disney names, characters, logos, and designs belong to Disney and their respective rights holders. No ownership of Disney's intellectual property is claimed.** This is an unofficial fan project, not affiliated with, sponsored by, or endorsed by Disney, ModRetro, Nintendo, or OpenAI. MIT covers only rights the contributor can grant; it does not grant rights to third-party characters, branding, artwork, or other protected material.
