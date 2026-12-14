// Lesson 7: one button toggles play / pause. The song loops.
// song.h comes from music-player/tools/make_song_header.py (copy it here from play-song).
#include <ESP_I2S.h>
#include "song.h"  // SONG_RATE, SONG_SAMPLES, song[]

// Pins match the lesson 2 wiring.
const int PIN_BCLK = 25;  // D25 -> amp BCLK
const int PIN_LRC  = 26;  // D26 -> amp LRC
const int PIN_DIN  = 27;  // D27 -> amp DIN
const int PIN_BUTTON = 13;  // D13 -> button -> GND (lesson 7)

const int VOLUME_PERCENT = 10;  // 0-100; kept low because the amp runs on USB power

I2SClass i2s;
bool playing = true;
uint32_t pos = 0;  // next sample to play; kept while paused so play resumes here

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);  // reads HIGH; pressing connects it to GND -> LOW
  i2s.setPins(PIN_BCLK, PIN_LRC, PIN_DIN);
  if (!i2s.begin(I2S_MODE_STD, SONG_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("I2S start failed");
    while (true) delay(1000);
  }
  Serial.println("Playing. Press the button to pause.");
}

// True once per press. Ignores the contact "bounce" for 30 ms after each change.
bool buttonPressed() {
  static int last = HIGH;
  static uint32_t lastChange = 0;
  int now = digitalRead(PIN_BUTTON);
  if (now != last && millis() - lastChange > 30) {
    last = now;
    lastChange = millis();
    return now == LOW;
  }
  return false;
}

// Sends 256 samples (about 16 ms of sound) to the amp.
void playChunk() {
  const uint32_t FRAMES = 256;
  int16_t buf[FRAMES * 2];  // left, right, left, right ...
  uint32_t count = min(FRAMES, SONG_SAMPLES - pos);
  for (uint32_t i = 0; i < count; i++) {
    int16_t s = song[pos + i] * VOLUME_PERCENT / 100;
    buf[2 * i] = s;
    buf[2 * i + 1] = s;
  }
  i2s.write((uint8_t *)buf, count * 2 * sizeof(int16_t));
  pos += count;
  if (pos >= SONG_SAMPLES) pos = 0;  // end of song: start again
}

void loop() {
  if (buttonPressed()) {
    playing = !playing;
    Serial.println(playing ? "Play" : "Pause");
  }
  if (playing) playChunk();
  else delay(5);  // paused: the amp gets silence automatically
}
