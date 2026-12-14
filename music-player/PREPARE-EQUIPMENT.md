# Prepare the music player equipment

Lay these parts out **without connecting power or wires yet**:

```text
ESP32 board  ──digital audio──>  MAX98357A amplifier  ──power──>  speaker
    USB-C                         green screw terminal          red/black lead
```

| Part | What we have verified | Next check |
| --- | --- | --- |
| [ESP32 board](../equipments/esp32-devkit-v1-style-30-pin.md) | One photographed 30-pin DevKit V1-style board on a breadboard | USB-C cable and a working upload connection |
| [MAX98357A amplifier](../equipments/max98357a-i2s-amplifier.md) | At least one photographed board; seven labeled I2S/power pins and a two-screw speaker terminal | Decide a suitable regulated supply before wiring |
| [Speaker](../equipments/speaker.md) | One photographed speaker with a two-pin plug; no printed rating; seller claims 4 Ω | Treat 4 Ω as provisional, keep first test quiet, and work out how the plug meets the screw terminal |
| Breadboard and jumper wires | Reported in the [inventory](../equipments/README.md); breadboard visible with the ESP32 | Confirm suitable wire ends and rail continuity |
| [Breadboard power module](../equipments/breadboard-power-module.md) | One photographed board | Keep aside until its input, output, and jumper behavior are verified |

The green ULN2003 board in the overall photo belongs to the stepper motor kit; it is not needed for the first music-player sound test.

## Ready for the powered sound test when

1. A USB-C cable and a few jumper wires are on the table.
2. We have a way to join the speaker's two-pin lead to the amplifier's screw terminal without an unreliable loose contact.
3. We have chosen and verified a power source for the amplifier. Its board says `VIN 2.5–5.5 V`; the ESP32 board's spare `3V3` current and `VIN` power path are still unverified.

The seller's 4 Ω speaker claim is already recorded. Because its W rating is unknown, keep the first test at low output level.

You can do [Lesson 2: connect the I2S signals without power](lessons/0002-connect-i2s-signals.html) now. For the later powered test, leave the breadboard power module out unless its ratings are confirmed.
