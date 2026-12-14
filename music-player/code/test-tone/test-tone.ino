// Lesson 5: beep a 440 Hz test tone through the MAX98357A.
// Needs the "esp32 by Espressif Systems" board package 3.x (provides ESP_I2S.h).
#include <ESP_I2S.h>

// Pins match the lesson 2 wiring.
const int PIN_BCLK = 25;  // D25 -> amp BCLK
const int PIN_LRC  = 26;  // D26 -> amp LRC
const int PIN_DIN  = 27;  // D27 -> amp DIN

const int SAMPLE_RATE = 22050;
const int16_t VOLUME = 1000;  // max 32767; kept low because the amp runs on USB power

I2SClass i2s;

void setup() {
  Serial.begin(115200);
  i2s.setPins(PIN_BCLK, PIN_LRC, PIN_DIN);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("I2S start failed");
    while (true) delay(1000);
  }
  Serial.println("Playing 440 Hz beep: 0.5 s on, 0.5 s off");
}

// Plays freq Hz for ms milliseconds. freq 0 = silence.
void playTone(float freq, int ms) {
  const int FRAMES = 256;
  int16_t buf[FRAMES * 2];  // left, right, left, right ...
  int total = SAMPLE_RATE * ms / 1000;
  for (int n = 0; n < total; n += FRAMES) {
    for (int i = 0; i < FRAMES; i++) {
      int16_t s = VOLUME * sinf(2 * PI * freq * (n + i) / SAMPLE_RATE);
      buf[2 * i] = s;      // left
      buf[2 * i + 1] = s;  // right: same sound, the amp mixes L+R
    }
    i2s.write((uint8_t *)buf, sizeof(buf));
  }
}

void loop() {
  playTone(440, 500);
  playTone(0, 5000);
}
