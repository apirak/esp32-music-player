# Equipment inventory

Counts below come from my reported inventory or supplied product listings; notes identify listing-only quantities. Detailed references are linked when available. Keep this list updated as parts are used or added.

## Boards and modules

| Quantity | Item | Reference / note |
| ---: | --- | --- |
| 1 | ESP32 development board | [30-pin DevKit V1 style](esp32-devkit-v1-style-30-pin.md), identified from photo |
| 1 | Breadboard power supply module | [Photographed module](breadboard-power-module.md). **Do not use an input voltage higher than 9 V**, per supplied warning; exact model and polarity remain unverified. |
| 2 | RC522 RFID reader modules | [RC522 reference](rc522-rfid-reader.md); ownership confirmed |
| 2 | Blue RFID key tags | Supplied with RC522 readers; tag type unverified |
| 2 | 28BYJ-48 5 V geared stepper motors | [Stepper kit reference](28byj-48-stepper-uln2003-kit.md); quantity from listing, received parts not yet photographed |
| 2 | ULN2003 stepper driver boards | Included in [stepper kit](28byj-48-stepper-uln2003-kit.md); quantity from listing |
| ≥1 | MAX98357A I2S speaker amplifier board | [Amplifier reference](max98357a-i2s-amplifier.md); one received board photographed from front and back, total quantity unconfirmed |
| 1 | Speaker for amplifier | [Speaker reference](speaker.md); no unit marking, seller claims 4 Ω, speaker power rating unknown |
| 1 | 830 tie-point breadboard | Size reported; brand and rail continuity unverified |

## Wires and connectors

| Quantity | Item | Note |
| ---: | --- | --- |
| 65 | Jumper wires | Exact connector types and lengths unverified |
| 140 | Solderless jumper wires | As listed; exact assortment unverified |
| 20 | Female-to-male Dupont wires | As listed |
| 2 | Pin headers, 40 pins each | As listed; pitch and breakaway style unverified |

The RC522 product screenshot advertises 10 random-color Dupont wires, but their received quantity is not yet confirmed, so they are not included above.

The stepper kit listing advertises 10 more male-to-female jumper wires. They are not added to the 20 already listed because it is not yet clear whether that would double-count them.

## Sensors, controls, and sound

| Quantity | Item | Detail to verify from photo |
| ---: | --- | --- |
| 1 | Precision potentiometer | Resistance and adjustment style |
| 2 | Photoresistors | Part markings / resistance range |
| 1 | Thermistor | NTC/PTC type and resistance |
| 1 | Active buzzer | Voltage and polarity |
| 1 | Passive buzzer | Voltage and polarity |
| 10 | Small push buttons | Pin arrangement |

## Semiconductors and ICs

| Quantity | Item | Note |
| ---: | --- | --- |
| 5 | 1N4007 rectifier diodes | As listed |
| 5 | PN2222 NPN transistors | Confirm actual case marking and pinout before wiring |
| 1 | 4N35 optocoupler IC | As listed |
| 1 | 74HC595 shift-register IC | As listed |

## Capacitors

| Quantity | Item | Note |
| ---: | --- | --- |
| 10 | 22 pF ceramic capacitors | As listed |
| 10 | `104` ceramic capacitors | Common marking for 100 nF; verify parts |
| 5 | 10 µF, 50 V electrolytic capacitors | Observe polarity |
| 5 | 100 µF, 50 V electrolytic capacitors | Observe polarity |

## LEDs

| Quantity | Item |
| ---: | --- |
| 10 | White LEDs |
| 10 | Yellow LEDs |
| 10 | Blue LEDs |
| 10 | Green LEDs |
| 10 | Red LEDs |
| 1 | RGB LED; common anode/cathode unverified |

## Resistors

Each value has **10 pieces**, as reported.

| Value | Quantity |
| ---: | ---: |
| 10 Ω | 10 |
| 100 Ω | 10 |
| 220 Ω | 10 |
| 330 Ω | 10 |
| 1 kΩ | 10 |
| 2 kΩ | 10 |
| 5.1 kΩ | 10 |
| 10 kΩ | 10 |
| 100 kΩ | 10 |
| 1 MΩ | 10 |

## Next documentation

For each newly photographed part, add one Markdown reference with its visible markings, pinout, electrical limits, ESP32 wiring notes, and source links. Do not infer the exact board revision or electrical rating from a product image alone.
