# DubSauce for the Seed3 Desktop DevKit

The default firmware combines a monophonic siren, four Synare voices, shared tape delay and mono reverb. The audio rate is 32 kHz. Eight sound slots live in QSPI flash. The shared FX settings stay global.

## Build

Use GNU Make and the Arm GNU embedded toolchain. Build the bundled libraries from the repository root. Keep the local libDaisy modifications.

    make -C libDaisy
    make -C DaisySP
    make clean
    make

The production binary is `build/DubSauce.bin`. With the external DFU bootloader already installed and the board in its application update mode, use `make program-dfu` with dfu-util installed. This replaces the current app. Keep the bootloader in place.

| Command | Target | Entry point |
|---|---|---|
| `make` or `make -f Makefile.dubsauce` | DubSauce | src/main_dubsauce.cpp |
| `make -f Makefile.siren` | Standalone siren with SD presets | src/main.cpp |
| `make -f Makefile.synare` | Standalone drum | src/main_synare.cpp |

Clean between targets. For a bench build, use the same `-f` flag for flashing. The PDF manuals describe earlier versions.

## Combined controls

- SW17 selects the edit engine. Tap S9 to cycle the three sound pages, FX and presets. Edit global FX with the siren selected.
- S1 or Gate In 1 triggers the selected engine. SW18 up is momentary or a single hit. Down latches the siren or rolls the drum.
- DEEP VR8 sets volume on both engines. The bottom-right edit LED breathes for siren and blinks for Synare.
- On the preset page with SW18 up or down, hold S9 and tap a top pad to overwrite that slot. Tap a saved pad to play. Hold over 400 ms for temporary performance controls.
- External line audio passes through the mix with fixed sends. The output includes dry audio.
