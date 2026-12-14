# RC522 RFID reader module

![RC522 kit product screenshot](images/rc522-product-listing.jpeg)

## What I have

- **2 RC522 reader boards and 2 blue key tags**, confirmed by me on 2026-12-12.
- The image is a **seller listing**, not a close-up of my received boards. The boards shown are marked `RFID-RC522`; the listing also advertises 10 random-color Dupont wires, whose received quantity has not been confirmed.
- Exact board revision, chip authenticity, included header pins, and tag chip type remain **unverified** until photographed or tested.

## What it does

An MFRC522-based module reads compatible **13.56 MHz** ISO/IEC 14443 A, MIFARE, and NTAG tags. The common blue RC522 breakout uses **SPI** for ESP32 projects. `SDA` on this breakout usually means SPI **SS/NSS (chip select)**, not the ESP32 I²C data line. Confirm the silkscreen on my actual boards before wiring. [NXP MFRC522 datasheet](https://www.nxp.com/docs/en/data-sheet/MFRC522.pdf), [MFRC522 library guide](https://github.com/miguelbalboa/rfid/blob/master/README.rst)

## Electrical notes

- Power the reader from **3.3 V**, never from a 5 V breadboard rail. The MFRC522 IC is specified for a 2.5–3.3 V supply. [NXP MFRC522 datasheet](https://www.nxp.com/docs/en/data-sheet/MFRC522.pdf)
- Connect reader and ESP32 **GND** together.
- The blue key tags are passive; they do not need a battery. The exact tag type and usable memory are unknown from the listing image.

## Suggested ESP32 wiring for one reader

This is a **proposed** SPI connection for my [ESP32 board](esp32-devkit-v1-style-30-pin.md), not a record of a tested circuit. Verify the reader's actual pin labels first.

| RC522 pin | ESP32 board pin | Purpose |
| --- | --- | --- |
| 3.3V | 3V3 | Power |
| GND | GND | Common ground |
| SCK | D18 / GPIO18 | SPI clock |
| MISO | D19 / GPIO19 | Reader to ESP32 |
| MOSI | D23 / GPIO23 | ESP32 to reader |
| SDA / SS | D21 / GPIO21 | Chip select; configured in software |
| RST | D22 / GPIO22 | Reset; configured in software |
| IRQ | Not connected initially | Optional interrupt |

GPIO18/19/23 are the usual ESP32 VSPI clock/data pins. GPIO21 is selected here for SS to avoid using GPIO5, a boot strapping pin; software must use the chosen SS and RST GPIOs. [Espressif Arduino SPI guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/spi.html), [Espressif boot-pin guide](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html)

With two readers, they may share SCK, MISO, and MOSI; each reader needs its **own SS** GPIO. Choose the second SS pin after checking the rest of the project wiring. The [MFRC522 library](https://github.com/miguelbalboa/rfid/blob/master/README.rst) supports configuring chip select. If an SD card is added for the music player, plan its SPI chip select separately.

## Before use

- Photograph both sides of one received reader, including pin labels and chip marking.
- Confirm the key tags' type with a reader test; color and shape do not identify the tag chip.
- Check whether header pins are supplied loose and need soldering.
