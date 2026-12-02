# Attribution and license scope

## Project contributions

Copyright © 2026 KDR. Original project code, documentation, and original musical compositions are licensed under the root [MIT License](LICENSE). That grant is limited to rights held by the contributor.

The Final Mile Labs portrait was supplied from KDR's portfolio and converted to native Game Boy Color tiles. Final Mile Labs branding and the portrait are included for this game's presentation; the code license does not grant trademark or personality rights. Replace the branding when making an unrelated project.

## Disney fan content

*Wreck-It Ralph*, *Fix-It Felix*, Ralph, Felix, their likenesses, and related character designs, names, logos, and other protected material belong to Disney and their respective rights holders. No claim of ownership is made over Disney's intellectual property, and no license to it is granted here.

The game's pixel graphics were authored for this prototype with those characters and the fictional arcade game's layout as references. That does not make the underlying Disney character or design rights MIT-licensed. Screenshots and the ROM contain this fan content. This project is unofficial and is not affiliated with, sponsored by, or endorsed by Disney. The fan-project notice does not imply permission from Disney.

## Engine and tools

| Component | Attribution / license |
| --- | --- |
| [GB Studio](https://github.com/chrismaltby/gb-studio/tree/v4.3.2), project scaffold and engine | Chris Maltby and contributors; [retained MIT notice](LICENSES/GB-Studio-MIT.txt) |
| GBVM engine | Toxa and contributors; [retained MIT notice](LICENSES/GBVM-MIT.txt) |
| GBDK runtime used by the build | [GPL v2 with linking exception](LICENSES/GBDK-GPL-2.0-with-linking-exception.txt); upstream [gbdk-2020](https://github.com/gbdk-2020/gbdk-2020) |
| SDCC toolchain/runtime | [Upstream notices](LICENSES/SDCC-notices.txt), including its runtime linking exception |

These notices are retained from the installed GB Studio 4.3.2 build tools. Compiler executables, GB Studio, browser emulator runtimes, Pillow, and the ModRetro plugin are not redistributed in this repository. They remain under their respective upstream licenses. Generated ROMs link engine/runtime code and should be distributed with the relevant notices.

## Audio

The title, gameplay and celebration tracks are original note sequences in `game/tools/generate_audio.py`, played through the Game Boy sound channels. The title arrangement takes inspiration from upbeat synth-pop; it does not include an Owl City recording or a transcription of “When Can I See You Again?”.

The short “I can fix it” sample was synthesized with the macOS Fred voice, then converted to an 8,192 Hz WAV and native 4-bit wave-channel data. No film dialogue recording was used. Apple's voice technology is third-party material; the MIT grant does not license that technology or override applicable Apple terms. The supplied speech asset and its sample data are excluded from the project's blanket MIT grant.

## Names and marks

Game Boy and Game Boy Color are Nintendo marks. Chromatic and ModRetro are marks of their respective owners. OpenAI and Codex are marks of OpenAI. References identify target hardware or development tools; they do not imply endorsement or affiliation.
