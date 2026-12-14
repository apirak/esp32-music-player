# Breadboard power supply module

![My breadboard power module, photographed from above](images/breadboard-power-module-received.jpeg)

## What is confirmed

- I have one black breadboard power module. My photo shows a barrel connector marked `DC-in`, a USB-A socket, a white switch/connector, and yellow jumpers beside `3.3V`, `5V`, and `OFF` markings.
- This is a **power module**, not the MAX98357A audio amplifier. The amplifier is the small board with the green two-screw speaker terminal.
- The photo does not establish the safe input voltage, USB-A direction/current rating, jumper output behavior, or polarity of every connector.

## Place in the music player

Keep this module **unconnected for the first equipment check**. The ESP32 can be powered through its USB-C connector while we verify the amplifier supply separately. Do not infer that the ESP32's `VIN` or `3V3` pin can power a loudspeaker from the presence of this board.

The previously supplied warning for this module says **do not use an input above 9 V**. Its exact model and circuit remain unverified, so do not select an input supply or connect its rails until its markings and polarity are checked.

## Still to verify

- Clear view of the underside/model marking and any printed input range.
- Which jumper settings energize each breadboard rail, checked with a meter before other boards are attached.
- USB-A socket direction and current capacity.

## Close-up photo (2026-12-12)

- Silkscreen reads **`HW-131`**. The regulators are marked `AMS1117 3.3` and `1117 5.0`. Each rail has a jumper with `5V / OFF / 3.3` positions, and both rails were set to `5V` in the photo.
- The white part next to `DC-in` is a latching **power on/off switch** for the whole module. It cannot serve as an ESP32 input button. For play/pause, use the small push buttons instead (lesson 7).
- A later lesson could use this switch to turn the whole player on and off, by feeding the module's 5 V rail to ESP32 `VIN`. Never power from this module and USB at the same time.
