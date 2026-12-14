# MAX98357A I2S mono speaker amplifier module

![Front of my received MAX98357A amplifier board](images/max98357a-received-front.jpeg)

![First page of a MAX98357 module technical manual supplied with the listing](images/max98357-manual-page-1.webp)

![Seller image of purple MAX98357A boards and a speaker](images/max98357-product-listing.jpeg)

## Identification and evidence

- **One received amplifier board is now photographed from front and back.** Its front says `MAX98357A I2S Amp` and has a green two-screw speaker terminal. Its back says `MAX98357A V914`, `4–8Ω 3W`, `vin: 2.5–5.5V`, and `Default 9db Gain & (L+R)/2 out`. These are board markings; output power and default behavior have not been measured. Total number of received boards remains unconfirmed.
- The supplied Thai product description, manual pages, and product image are **seller material**. The product image shows two purple boards and one speaker; those pictured quantities are not proof of the quantity received.
- On the **received board**, with the green terminal at the top and seven header pads at the bottom, the labels read left to right: `LRC`, `BCLK`, `DIN`, `GAIN`, `SD`, `GND`, `VIN`. The terminal is marked `−` on the left and `+` on the right in the front photo. Match these printed labels again while holding the board; orientation reverses if turned over.
- This chip accepts digital audio over I2S, converts it internally, and drives **one passive speaker** through a **Class D** output stage. “Class AB performance” in the description refers to audio performance; the amplifier itself is **Class D**. [Analog Devices datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)
- The **MAX98357A** accepts standard I2S; the **MAX98357B** accepts left-justified data. This received PCB is marked `MAX98357A`, though the tiny IC top marking is not readable enough to independently confirm it. [Analog Devices datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)

## Useful specifications

These are **chip-level** specifications from Analog Devices, not measurements of my particular breakout board.

| Property | Value / meaning |
| --- | --- |
| Supply | 2.5–5.5 V for the IC; listing recommends 3.3–5 V for its board |
| Digital input | I2S `BCLK`, `LRCLK`/`LRC`, and `DIN`; no MCLK required |
| Sample rates | Supported LRCLK rates: 8, 16, 32, 44.1, 48, 88.2, and 96 kHz; 16-, 24-, or 32-bit I2S samples. 11.025, 12, 22.05, and 24 kHz are **not supported**. |
| Output | Mono bridge-tied speaker output (`OUT+` and `OUT−`) |
| Speaker load | Received board is marked `4–8Ω`; seller claims the supplied speaker is 4 Ω, but the speaker itself is unmarked |
| Rated output example | Up to 3.2 W into 4 Ω at 5 V **at 10% THD+N**; up to 1.8 W into 8 Ω under datasheet conditions |
| Gain options | 3, 6, 9, 12, or 15 dB selected by `GAIN` / `GAIN_SLOT` configuration; IC floating default is 9 dB |
| Protection | Chip-level short-circuit and thermal protection |

Source: [Analog Devices MAX98357A/B datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf). The 3.2 W figure is a high-distortion rating, not a promise of clean continuous output at that power.

## Pinout shown in the supplied module manual

![Manual diagram of the seven-pin header and speaker pads](images/max98357-manual-pinout.webp)

The manual numbers the header from **1 `LRC`** through **7 `VCC`**. Its board drawing places the pins from bottom to top as `LRC`, `BCLK`, `DIN`, `GAIN`, `SD`, `GND`, `VCC`, with separate `OUT+` and `OUT−` speaker pads. The **received board** labels the supply pin **`VIN`** instead of `VCC` and uses a screw terminal for the speaker. Use its front silkscreen to confirm orientation before connecting power.

| Manual pin | Label | Meaning |
| ---: | --- | --- |
| 1 | `LRC` | I2S left/right word clock (`LRCLK` / `WS`) |
| 2 | `BCLK` | I2S bit clock |
| 3 | `DIN` | I2S audio data input |
| 4 | `GAIN` | Gain selection |
| 5 | `SD` | Shutdown and mono channel selection |
| 6 | `GND` | Power and signal ground |
| 7 | `VCC` (`VIN` in product photo) | Positive supply, 2.5–5.5 V per manual and pictured board marking |
| — | `OUT+`, `OUT−` | Both speaker terminals; neither is ground |

## Gain and mono channel selection

The manual and [Analog Devices datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf) agree on these gain settings in normal I2S mode:

| `GAIN` connection | Gain |
| --- | ---: |
| GND through 100 kΩ | 15 dB |
| GND directly | 12 dB |
| Unconnected | 9 dB |
| VCC directly | 6 dB |
| VCC through 100 kΩ | 3 dB |

`SD` / `SD_MODE` also selects what a **single speaker** plays: high selects left, an intermediate level selects right, a lower intermediate level selects the `(left + right) / 2` mono mix, and low shuts the chip down. The pictured board's back explicitly claims the **9 dB, mixed-mono default**. Its manual schematic appears to include an `SD` pull-up resistor for that mode; confirm the actual board behaves this way before changing `SD`. [Analog Devices SD_MODE table](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)

**Manual correction for 3.3 V ESP32 control logic:** the manual's right and mixed channel wiring pages show **69.8 kΩ** and **300 kΩ** and label them as examples for 3.3 V. Analog Devices specifies those resistor values for **1.8 V logic**. Its examples for **3.3 V logic** are approximately **210.2 kΩ for right** and **634 kΩ for mixed**. Check the actual board's `SD` bias before adding any resistor or GPIO connection. [Analog Devices, Table 6](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)

## Interface for the ESP32 music player

The [ESP32 board](esp32-devkit-v1-style-30-pin.md) can send I2S audio to this amplifier. This is a **signal map**, not a tested pin-by-pin connection to my unknown breakout:

| Amplifier label, if present | Connect to |
| --- | --- |
| `VIN` / `VCC` / `VDD` | A suitable regulated supply within the board's verified range; 5 V is needed for the quoted 3.2 W condition |
| `GND` | Supply ground and ESP32 ground |
| `BCLK` | An ESP32 I2S bit-clock GPIO |
| `LRC` / `LRCLK` / `WS` | An ESP32 I2S word-select GPIO |
| `DIN` | An ESP32 I2S data-output GPIO |
| `GAIN` | Leave in board default for first test; verify its bias before changing |
| `SD` / `SD_MODE` | Shutdown and mono channel selection; board default must be checked |
| `OUT+` and `OUT−` | The two terminals of one passive speaker |

The chip's speaker outputs are **bridge-tied**: neither speaker wire goes to ground. Do not connect either speaker output to the ESP32, a headphone jack, or another amplifier input. Do not assume a listing mention of a “3.5 mm board” means this module has a safe headphone output. [Analog Devices datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)

Plan amplifier power separately from the ESP32's `3V3` pin, whose spare current capacity is unknown. A regulated 5 V supply needs enough current for the chosen speaker level, with grounds joined. The ESP32's **3.3 V I2S logic** is compatible with the MAX98357A digital inputs. [Analog Devices datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)

For playback, start and stop `BCLK` and `LRC` together. The chip datasheet warns that stopping `LRC` while `BCLK` continues can produce a large DC output voltage. [Analog Devices digital audio interface notes](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)

## Supplied manual pages

- [Technical specifications](images/max98357-manual-specifications.webp)
- [Gain and SD settings](images/max98357-manual-gain-and-sd.webp)
- [Functional block diagram](images/max98357-manual-block-diagram.webp)
- [Left-channel wiring](images/max98357-manual-left-wiring.webp)
- [Right and mixed wiring](images/max98357-manual-right-mixed-wiring.webp) — resistor values require the correction above
- [Two-chip stereo wiring](images/max98357-manual-stereo.webp)
- [Board schematic and precautions](images/max98357-manual-schematic-precautions.webp)

## Details still to confirm

- Total quantity of amplifier boards. The speaker has no printed rating; its sale page claims 4 Ω, while its power-handling limit remains unknown.
- The actual IC top marking and the electrical behavior of the board's default `GAIN` and `SD_MODE` bias.
- Power connector and supply rating before selecting a 5 V source for the completed music player.
