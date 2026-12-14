# ESP32 development board (30-pin DevKit V1 style)

![Front of my ESP32 board on a breadboard](images/esp32-devkit-v1-style-30-pin.jpeg)

## Identification

- **What I have:** one ESP32 development board with two 15-pin headers, USB-C, `EN` and `BOOT` buttons, and an ESP32 Wi-Fi/Bluetooth module. Observed in my photo on 2026-12-12.
- **Board family:** the visible header labels match the [30-pin DOIT ESP32 DevKit V1 pinout](https://www.circuitstate.com/wp-content/uploads/2022/12/ESP32-DevKit-V1-Pinout-r0.1-CIRCUITSTATE-Electronics.pdf). Treat “DevKit V1 style” as a pinout description, not a confirmed manufacturer or board revision.
- **Module marking:** the metal shield reads `ESP-32` and `WiFi+BT SoC Inside`. It appears to be an ESP32-WROOM-32-style module, but the exact module variant and flash capacity are **unconfirmed**.
- **USB serial chip, voltage regulator, and onboard LED wiring:** **unconfirmed**; their markings are not readable in this photo.

## Seller description supplied later

The product description says this is an **ESP-WROOM-32-based** board with a **CP2102 USB-to-serial chip**, red power LED, blue status LED, reset and boot/program buttons, and **32 Mbit (4 MB) flash**. Those are seller claims for the purchased product; the board photo does not confirm the chip markings, LED functions, or flash capacity. The seller's “Halberd programming mode” appears to refer to the `BOOT` button/download mode, but that wording is unclear. An actual ESP32-WROOM-32 module is specified with dual-core processing up to 240 MHz, 4 MB flash, Wi-Fi/Bluetooth, and I2S among its peripherals. [Espressif module datasheet](https://documentation.espressif.com/esp32_wroom-32_datasheet_en.pdf)

The listing describes a **Micro USB** connector, while my photographed board visibly has **USB-C**. It also claims **5–12 V pin power** and **6.5 µA deep sleep**. Neither figure is verified for this particular assembled board: the first depends on its regulator and power path; the second may be a chip-level value rather than whole-board draw. Keep the `VIN` input limit **unverified** until the exact board circuit or markings are checked. Do not apply 12 V based on the listing alone.

| Other seller claim | How to use it |
| --- | --- |
| UART, SPI, SDIO, I²C, PWM, I2S, IR, ADC, DAC; Wi-Fi station/AP modes | ESP32-family capabilities, supported by the [module datasheet](https://documentation.espressif.com/esp32_wroom-32_datasheet_en.pdf); exposed pins and software support depend on this board and firmware. |
| 2.4 GHz range, 2412–2484 MHz | Matches the [module datasheet](https://documentation.espressif.com/esp32_wroom-32_datasheet_en.pdf). |
| 22 I/O ports | Seller's board-level count; verify against usable pins in the header map below. |
| 115200 baud default | Likely a firmware or example setting, not a fixed hardware limit. |
| 300 mA at 3.3 V | Seller's power figure; do not treat it as a measured peak, regulator rating, or budget for connected peripherals. |
| 52 × 29 × 15 mm; −20 to 85 °C operating | Seller's board specifications; not measured or verified for this unit. |
| Hall, temperature, and capacitive-touch sensing; OpenOCD, FreeRTOS, OTA support | Chip/software capabilities claimed by the seller; board-specific setup still needs verification. |

## Verified by esptool (2026-12-12)

Read over USB with `esptool flash-id` from the Arduino ESP32 core 3.3.12:

| Item | Result |
| --- | --- |
| Chip | ESP32-D0WD-V3, revision v3.1, dual core, 240 MHz, Wi-Fi + BT |
| Crystal | 40 MHz |
| Flash | **4 MB** (manufacturer ID 0x68, device 0x4016); flash voltage 3.3 V |
| RAM | 520 KB SRAM on chip (Espressif spec); Arduino reports 320 KB available for global variables |
| PSRAM | None reported (the D0WD chip has none built in) |

With the default partition scheme, a sketch can use 1.25 MB of the flash. The Huge APP scheme gives 3 MB.

## Header pin map

Read each column from the antenna/module end toward the USB-C connector. `D23` means **GPIO23** in this table; it is not Arduino Uno pin D23.

| Position | Left header label | Function | Right header label | Function |
| --- | --- | --- | --- | --- |
| 1 | EN | Chip enable/reset | D23 | GPIO23 |
| 2 | VP | GPIO36, input only | D22 | GPIO22 |
| 3 | VN | GPIO39, input only | TX0 | GPIO1, USB serial TX |
| 4 | D34 | GPIO34, input only | RX0 | GPIO3, USB serial RX |
| 5 | D35 | GPIO35, input only | D21 | GPIO21 |
| 6 | D32 | GPIO32 | D19 | GPIO19 |
| 7 | D33 | GPIO33 | D18 | GPIO18 |
| 8 | D25 | GPIO25, internal DAC | D5 | GPIO5, boot strapping pin |
| 9 | D26 | GPIO26, internal DAC | TX2 | GPIO17 |
| 10 | D27 | GPIO27 | RX2 | GPIO16 |
| 11 | D14 | GPIO14 | D4 | GPIO4 |
| 12 | D12 | GPIO12, boot strapping pin | D2 | GPIO2, boot strapping pin |
| 13 | D13 | GPIO13 | D15 | GPIO15, boot strapping pin |
| 14 | GND | Ground | GND | Ground |
| 15 | VIN (silkscreen on this board reads `VN`) | Board power input, likely 5 V; verify board circuit before external power | 3V3 | 3.3 V rail |

**Silkscreen gotcha (seen in photo 2026-12-12):** this board labels the power pin `VN`, not `VIN`. Two pins on the same header both read `VN`:
- The one at the USB-C/`1117` regulator end, next to `GND`, with a **square pad** = **VIN** (5 V from USB). Lesson 4 uses it to power the MAX98357A `Vin`.
- The one next to `VP` at the far end = **GPIO39**, input only. Never use it as power.

The pin order matches the [DevKit V1 pinout diagram](https://www.circuitstate.com/wp-content/uploads/2022/12/ESP32-DevKit-V1-Pinout-r0.1-CIRCUITSTATE-Electronics.pdf). The table also records labels visible in my photo.

## Using it safely

- ESP32 GPIO uses **3.3 V logic**. Do not connect a 5 V signal directly to a GPIO. The module's recommended supply range is 3.0–3.6 V; the development board has its own power circuitry. [ESP32-WROOM-32 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32_datasheet_en.pdf)
- Start by powering the board through USB-C. Before using `VIN` or `3V3` as an external power input, confirm this board's circuit and avoid driving it from two power sources at once.
- GPIO34, GPIO35, GPIO36 (`VP`), and GPIO39 (`VN`) are **input only** and have no internal pull-up/pull-down. [Espressif GPIO guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- GPIO0 (connected to `BOOT`), GPIO2, GPIO5, GPIO12, and GPIO15 affect startup. Avoid circuitry that forces them to the wrong level during reset. In particular, GPIO12 pulled high can select the wrong flash voltage. [Espressif hardware guide](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html), [esptool boot guide](https://docs.espressif.com/projects/esptool/en/latest/esp32/advanced-topics/boot-mode-selection.html)
- `TX0` and `RX0` are normally used for USB serial programming and logs. [Espressif GPIO guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- For analog input while Wi-Fi is active, prefer ADC1 pins (GPIO32–GPIO39); ADC2 is shared with Wi-Fi. [Espressif GPIO guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)

## Music player notes

- The photographed [MAX98357A amplifier](max98357a-i2s-amplifier.md) is the output stage for the passive speaker. Its pin labels are confirmed; the power source will be chosen before the powered test.
- This ESP32 has I2S peripherals for sending digital audio to the amplifier. I2S uses BCLK, WS/LRCLK, and data output. [Espressif I2S guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/i2s.html)
- GPIO25 and GPIO26 also expose the ESP32's internal **8-bit DAC** channels. They provide analog signals, not speaker power; use a suitable amplifier for a speaker. [Espressif DAC guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/dac.html)
- For an I2S audio module, GPIO21/22/23/18/19/16/17/25/26/27 are candidates depending on other connected parts. This is a planning list, **not a wiring diagram**.
- For the first [unpowered I2S wiring lesson](../music-player/lessons/0002-connect-i2s-signals.html), this project chooses `D25`/GPIO25 → amp `BCLK`, `D26`/GPIO26 → `LRC`, and `D27`/GPIO27 → `DIN`. Firmware must use the same pin assignment; these are project choices, not fixed hardware I2S pins. The lesson also joins `GND` to `GND` while leaving power disconnected.

## Details to verify later

- Photo of the back: board manufacturer/revision and any printed power information.
- Clear close-up of the USB serial and regulator chips: exact parts and driver needs.
- USB connection or firmware query: actual flash size and chip revision.
- Measurement or schematic: exact `VIN` behavior and available 3.3 V current for external modules.
