# Building and editing

## Rebuild with GB Studio

1. Install **[GB Studio 4.3.2](https://github.com/chrismaltby/gb-studio/releases/tag/v4.3.2)**, the version used for this project.
2. Clone with Git LFS and run `git lfs pull` before opening the project.
3. Open `game/project.gbsproj`. Keep the sibling `project/`, `assets/`, and `plugins/` directories together.
4. Use **Play** to build and preview, or **Export → Export ROM** to create a cartridge file under `game/build/rom/`. Keep the supplied color-only and cartridge settings.

See the [official build/export documentation](https://www.gbstudio.dev/docs/build/). GB Studio supplies its engine and compiler; a separate GBDK install is not required for the normal editor workflow. The `4.2.0` value inside the `.gbsproj` file is its saved project-format version, not the recommended editor version.

The editor scene is a small bootstrap for a custom `FELIX` C scene. Most gameplay edits belong in the engine plugin rather than the visual event editor.

## Source map

| File under `game/` | Purpose |
| --- | --- |
| `plugins/fix-it-felix/engine/src/felix.c` | Game loop, hazards, camera, rounds, UI and cutscenes |
| `plugins/fix-it-felix/engine/src/felix_scores.c` | Three-letter top ten and battery-RAM persistence |
| `plugins/fix-it-felix/engine/src/felix_assets.c` | Generated background and sprite data |
| `plugins/fix-it-felix/engine/src/felix_brand.c` | Generated Final Mile Labs splash |
| `plugins/fix-it-felix/engine/src/felix_audio.c` | Generated chiptune sequences and sound driver |
| `plugins/fix-it-felix/engine/src/felix_voice.c` | Generated native wave-channel speech data/player |
| `tools/generate_art.py` and `tools/brand_art.py` | Pixel art, tile conversion, palettes and branding |
| `tools/generate_audio.py` | Music/effect source |
| `tools/generate_voice.py` | Pack the included WAV into 4-bit wave-channel data |

Generated C assets are committed so a normal build requires no Python dependencies. If changing a generated file, change its generator too so the next regeneration preserves the edit. `art/felix/` contains source/previews; `docs/screenshots/` contains emulator captures.

## Regenerate assets (optional)

From the repository root, create a Python environment and install the pinned Pillow version:

```sh
python3 -m venv .venv
# macOS / Linux:
.venv/bin/python -m pip install -r game/requirements-art.txt
.venv/bin/python game/tools/generate_art.py
.venv/bin/python game/tools/generate_audio.py
.venv/bin/python game/tools/generate_voice.py
```

On Windows use `.venv\Scripts\python.exe` in place of `.venv/bin/python`. Audio and voice generators use only Python's standard library. The voice generator repacks the supplied 8,192 Hz, unsigned 8-bit mono WAV; it does not require macOS text-to-speech to build. Run the art generator to update both the game tiles and the portfolio-icon splash conversion.

## Optional command-line build

For an existing checkout of the official GB Studio CLI, the included wrapper accepts its JavaScript entry point. Obtain/build the CLI from the [official GB Studio repository](https://github.com/chrismaltby/gb-studio/tree/v4.3.2), using that version's own development instructions.

```sh
python3 scripts/build.py rom --cli /path/to/gb-studio/out/cli/gb-studio-cli.js
python3 scripts/build.py web --cli /path/to/gb-studio/out/cli/gb-studio-cli.js
```

Alternatively set `GB_STUDIO_CLI` to that path. Node must be on `PATH` (or pass `--node /path/to/node`). This wrapper calls the official CLI's `make:rom` / `make:web` commands. It writes only to `game/build/`, leaving the bundled ROM unchanged.

## Browser export

Use **Export → Export Web** in the editor, or the CLI command above. Then, from the repository root:

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory game/build/web
```

Open [the local preview](http://127.0.0.1:8000/) in your browser. The export runs the actual cartridge in an emulator; it is not a JavaScript rewrite of the game. Generated web runtimes are not vendored in this repository.

## Updating the bundled ROM

Playtest the newly exported ROM, then replace `roms/fix-it-felix.gbc` intentionally and update `roms/SHA256SUMS` with its SHA-256. Run `python3 scripts/verify.py` and refresh the screenshots if visuals changed. Different export modes can add different build signatures, so an otherwise equivalent rebuilt ROM may have a different hash.

`.gitattributes` tracks ROMs, image/audio files and other binary media with Git LFS. C, Python, JSON, `.gbsproj`, `.gbsres`, and documentation stay ordinary Git text. After adding changes, `git lfs ls-files` shows tracked assets. Keep local saves, test fixtures and build intermediates out of commits.
