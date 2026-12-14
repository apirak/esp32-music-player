// Lesson 6: play a short song stored inside the ESP32's flash memory.
// song.h is made by music-player/tools/make_song_header.py.
#include <ESP_I2S.h>
#include "song.h"  // SONG_RATE, SONG_SAMPLES, song[]

// Pins match the lesson 2 wiring.
const int PIN_BCLK = 25;  // D25 -> amp BCLK
const int PIN_LRC  = 26;  // D26 -> amp LRC
const int PIN_DIN  = 27;  // D27 -> amp DIN

const int VOLUME_PERCENT = 10;  // 0-100; kept low because the amp runs on USB power

I2SClass i2s;

void setup() {
  Serial.begin(115200);
  i2s.setPins(PIN_BCLK, PIN_LRC, PIN_DIN);
  if (!i2s.begin(I2S_MODE_STD, SONG_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("I2S start failed");
    while (true) delay(1000);
  }
}

void playSong() {
  const uint32_t FRAMES = 256;
  int16_t buf[FRAMES * 2];  // left, right, left, right ...
  for (uint32_t n = 0; n < SONG_SAMPLES; n += FRAMES) {
    uint32_t count = min(FRAMES, SONG_SAMPLES - n);
    for (uint32_t i = 0; i < count; i++) {
      int16_t s = song[n + i] * VOLUME_PERCENT / 100;
      buf[2 * i] = s;
      buf[2 * i + 1] = s;
    }
    i2s.write((uint8_t *)buf, count * 2 * sizeof(int16_t));
  }
}

void loop() {
  Serial.printf("Playing song: %.1f seconds\n", (float)SONG_SAMPLES / SONG_RATE);
  playSong();
  delay(2000);  // pause, then play again
}
