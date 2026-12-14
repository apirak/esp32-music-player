# 28BYJ-48 stepper motor and ULN2003 driver kit

![Product listing showing two stepper motors, two driver boards, and jumper wires](images/28byj-48-uln2003-product-listing.jpeg)

## Kit record

- The supplied listing describes **2 × 28BYJ-48 5 V geared stepper motors**, **2 × ULN2003 driver boards**, and **10 × male-to-female jumper wires**.
- The image is a **seller listing**, not a close-up of the received hardware. It visibly shows two motors marked `28BYJ-48 5V DC` and two driver boards with `ULN2003APG`-marked ICs. Actual received markings and counts have not yet been verified by a personal photo.
- The listing's “Windows 7” and “LPDDR4” fields do not describe this motor kit; they appear to be generic marketplace fields.

## Parts and operation

- A 28BYJ-48 5 V is a **four-phase, five-wire, unipolar geared stepper motor**. Its plug fits the matching five-pin socket on the driver board. A representative 28BYJ-48 datasheet specifies **5 V DC** and a nominal **1:64 gear reduction**; actual variants can differ. [28BYJ-48 datasheet](https://s3.amazonaws.com/snapeda/datasheet/STEP_MOTOR_5V_%2828BYJ-48-5V%29_mikroElektronika.pdf)
- The ULN2003A is a seven-channel Darlington transistor array used to switch motor coils. The breakout exposes four control inputs, commonly `IN1`–`IN4`, and indicator LEDs. [Texas Instruments ULN2003A](https://www.ti.com/product/ULN2003A)
- A motor makes discrete steps when the ESP32 changes the four input signals in sequence. Motor direction depends on the sequence order; speed depends on the delay between steps.

## ESP32 connection plan

This describes the interface; it is **not yet tested on my exact boards**.

| Connection | Where it goes |
| --- | --- |
| Motor's five-wire plug | Matching socket on its ULN2003 board |
| Driver `IN1`–`IN4` | Four ESP32 output GPIOs chosen for the specific project |
| Driver motor power `+` / `VCC` | Regulated **5 V** supply |
| Driver motor power `-` / `GND` | Supply ground and ESP32 ground |

The ULN2003A can be driven by **3.3 V logic**; TI's application circuit shows 3.3 V MCU inputs. The **motor still needs its own 5 V supply path**. Do not power a motor from the ESP32's `3V3` pin or drive its coils directly from GPIO. [TI ULN2003A datasheet](https://www.ti.com/lit/ds/symlink/uln2003a.pdf)

For two motors, use **one driver board per motor** and eight ESP32 output GPIOs. Choose pins after planning the complete project: the [ESP32 board reference](esp32-devkit-v1-style-30-pin.md) lists input-only and boot strapping pins, while the [RC522 reference](rc522-rfid-reader.md) reserves some GPIOs in its proposed RFID wiring. The breadboard power module's **maximum 9 V input warning** does not say how much 5 V current it can deliver; verify its output rating before using it to power motors.

## Verify on the received parts

- Photo of each motor label and both sides of a driver board, including power connector polarity and any jumper markings.
- Confirm the included wire count, the motor connector fit, and the driver board's exact power markings.
- Measure or obtain the power supply rating before operating both motors together.
