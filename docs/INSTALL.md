# Playing on a computer or Chromatic

## Get the complete files

Install Git and [Git LFS](https://git-lfs.com/). On macOS with Homebrew, `brew install git-lfs` installs the latter; other platforms can follow [GitHub's installation guide](https://docs.github.com/en/repositories/working-with-files/managing-large-files/installing-git-large-file-storage).

```sh
git clone https://github.com/kdr/chromatic-vibe-fix-it-felix.git
cd chromatic-vibe-fix-it-felix
git lfs install --local
git lfs pull
python3 scripts/verify.py
```

On Windows, use `py -3` instead of `python3` if that is how Python is installed. Verification is optional for playing, but catches missing LFS objects and checks the bundled ROM's SHA-256 and cartridge header. The actual ROM is 131,072 bytes, not a short text file beginning with `version https://git-lfs.github.com/spec/v1`.

## Computer play

Load `roms/fix-it-felix.gbc` in a Game Boy Color emulator. Enable its normal save-RAM storage to retain high scores. Keyboard mappings depend on the emulator; the table in the [README](../README.md#controls) describes the ModRetro preview.

For the browser version, open `game/project.gbsproj` in GB Studio, choose **Export → Export Web**, and serve its output as described in [BUILD.md](BUILD.md#browser-export). Clicking the emulator or pressing Start may be necessary before the browser allows audio. The ModRetro plugin can also open its browser preview from this project.

## Required hardware for the official Codex Cartridge route

| Item | Official reference |
| --- | --- |
| Chromatic: Codex Edition, with its included programmable Codex Cartridge and Developer Mode activation | [Hardware bundle](https://openai.com/supply/co-lab/chromatic/) |
| USB-C **data** cable suitable for your computer, and a powered Chromatic | [Chromatic manual](https://support.modretro.com/en_us/chromatic-manual-S1cy8e_0Zx) |
| Computer running the supported MR Updater and Codex/ModRetro software | [Updater downloads and platform requirements](https://support.modretro.com/en_us/chromatic-firmware-updater-ryhoYnzCx) |

Already own a different Chromatic or cartridge? Check [ModRetro's console range](https://modretro.com/collections/chromatic-consoles) and [support center](https://support.modretro.com/) for the correct supported programming route. A standard retail cartridge is not automatically a writable homebrew cartridge, and this guide does not assume every Chromatic edition supports the Codex Edition activation path.

## Prepare the Chromatic once

Follow the official **[Chromatic: Codex Edition Quickstart](https://support.modretro.com/en_us/chromatic-codex-edition-quickstart-guide-By1iOlcMg)** for current setup details.

1. Install **MR Updater** from the [official updater page](https://support.modretro.com/en_us/chromatic-firmware-updater-ryhoYnzCx).
2. Power on the Chromatic, connect it using a USB data cable, and complete the firmware update offered by MR Updater. Keep power and USB connected until it finishes.
3. Activate **Developer Mode** in MR Updater using the code supplied with your Codex Edition. The documented activation shortcut is **Cmd-I** on macOS or **Ctrl-I** on Windows/Linux. Enter the code in the updater itself; it is not a repository setting.
4. Install/enable the **ModRetro Chromatic** plugin in Codex using the quickstart's instructions.

## Write this game to the homebrew cartridge

Writing a ROM replaces the selected cartridge's current game and may affect its saves. Back up anything you want to keep using the cartridge's supported backup workflow first.

1. Insert the supported homebrew/Codex Cartridge and connect the powered Chromatic over USB as directed by the quickstart.
2. Open this checkout in Codex with the ModRetro plugin enabled. Select `game/project.gbsproj`, or identify the supplied `roms/fix-it-felix.gbc` explicitly.
3. Ask the plugin to inspect and install **that ROM** on the connected Chromatic cartridge. For example: “Inspect `roms/fix-it-felix.gbc`, then install it on my connected Codex Cartridge.” If using a newly built preview instead, use its **Install on Chromatic** control and check that the displayed build is the intended one.
4. Confirm the intended device, cartridge, and overwrite when prompted. Let verification finish before disconnecting or powering off.
5. Start cartridge play following the [Chromatic manual](https://support.modretro.com/en_us/chromatic-manual-S1cy8e_0Zx). High scores depend on functioning persistent save RAM.

**Live demo streaming and cartridge installation are different.** Streaming is a connected computer session; writing the cartridge produces a game you can play without that computer. The [official hardware guide](https://openai.com/supply/co-lab/chromatic/) describes both modes.

This repository provides a native ROM, not Chromatic firmware. Its current build has emulator validation; physical cartridge gameplay has not yet been verified.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| ROM is a few lines of text / images do not open | Run `git lfs install --local` and `git lfs pull` inside the checkout. |
| Compiler reports invalid PNGs or missing assets | Fetch LFS assets before opening or building the project. |
| Chromatic is not detected | Check power, use a data-capable cable, and follow the updater's platform-specific driver instructions. |
| Installation control is unavailable | Verify firmware, Developer Mode activation, and a supported writable cartridge using the official quickstart. |
| Browser is silent | Interact with the emulator, then check browser sound permission and the game's B sound toggle. |
| Scores disappear | Check emulator save-RAM persistence or the cartridge's save hardware; private browser sessions may discard saves. |
