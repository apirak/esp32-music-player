# ESP32 projects

This workspace collects my ESP32 projects, equipment references, and programming notes. I completed a flashlight project before starting this workspace. The next project is a **music player**.

## Folders

| Folder | Purpose |
| --- | --- |
| [`equipments/`](equipments/README.md) | Inventory, photos, specifications, pinouts, and ESP32 wiring notes for parts I have or am identifying |
| [`music-player/`](music-player/) | Music player project files as the design and build progress |
| [`programming/`](programming/) | Reusable setup, code, and debugging notes |

## Equipment references

- [Full inventory](equipments/README.md)
- [ESP32 development board, 30-pin DevKit V1 style](equipments/esp32-devkit-v1-style-30-pin.md)
- [MAX98357A I2S speaker amplifier](equipments/max98357a-i2s-amplifier.md)
- [Speaker](equipments/speaker.md)
- [Breadboard power module](equipments/breadboard-power-module.md)
- [RC522 RFID reader](equipments/rc522-rfid-reader.md)
- [28BYJ-48 stepper motor and ULN2003 driver kit](equipments/28byj-48-stepper-uln2003-kit.md)

Each reference distinguishes **my photographed hardware**, **seller or manual claims**, and **verified chip documentation**. An exact board revision or electrical limit stays marked unverified until its markings, circuit, or measurements confirm it.

## Music player status

The ESP32 board, one received MAX98357A I2S amplifier board, one speaker, and a breadboard power module are documented. The amplifier board's printed pin labels are visible. The seller claims the unmarked speaker is 4 Ω, but its W rating is unknown. The amplifier power source, audio source or storage, controls, and power budget still need to be confirmed before a final wiring plan. Start with the [equipment preparation checklist](music-player/PREPARE-EQUIPMENT.md).

## Adding a part

1. Send a clear photo of both sides, including printed markings and connectors. A product listing or manual is useful supporting evidence, but should be labeled as such.
2. Add or update its entry in the [inventory](equipments/README.md).
3. Create one Markdown file in `equipments/` with identification, pinout, voltage and current limits, ESP32 connection notes, source links, and unresolved questions.
