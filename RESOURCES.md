# ESP32 music player resources

## Knowledge

- [ESP32 I2S programming guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/i2s.html)
  Primary source for the digital audio signals and future playback code.
- [Analog Devices MAX98357A/B datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf)
  Primary source for amplifier supply, I2S interface, speaker outputs, and channel selection; check the actual chip variant first.
- [Adafruit MAX98357 mono amplifier pinouts](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts)
  Beginner-friendly picture and explanation of BCLK, LRC, DIN, and the two speaker terminals; its breakout is an example, not necessarily this user's board.
- [Schemdraw pictorial elements](https://schemdraw.readthedocs.io/en/0.21/elements/pictorial.html) and [image-based elements](https://schemdraw.readthedocs.io/en/0.21/elements/images.html#images)
  Use for future diagrams that resemble real equipment, with local photos where possible.
- [Schemdraw solid-state gallery](https://schemdraw.readthedocs.io/en/0.21/gallery/solidstate.html#opamp-internal-schematic)
  Save the internal schematic style for a later electronics lesson.

## Gaps

- The seller claims the unmarked speaker is 4 Ω; a manufacturer datasheet or measurement would add confidence, and its power-handling rating is still missing. An amplifier power source must be verified before a final wiring lesson.
- Audio source and programming environment are still to be chosen with the learner.
