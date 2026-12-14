#!/usr/bin/env python3
"""Turn any audio file (mp3, m4a, wav...) into song.h for the play-song sketch.

Usage:
  python3 make_song_header.py my-song.mp3
  python3 make_song_header.py my-song.mp3 --seconds 60   # needs Partition Scheme "Huge APP"

Output: 16-bit mono PCM at --rate Hz, stored as a C array in ../code/play-song/song.h.
"""
import argparse
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_OUT = os.path.join(HERE, "..", "code", "play-song", "song.h")
# Room left for audio after the sketch itself (~350 KB), per partition scheme.
LIMITS = {"default": 850_000, "huge_app": 2_700_000}


def read_pcm(path):
    """Return the 'data' chunk of a WAV file (afconvert may write WAVE_FORMAT_EXTENSIBLE, which wave can't read)."""
    raw = open(path, "rb").read()
    assert raw[:4] == b"RIFF" and raw[8:12] == b"WAVE"
    pos = 12
    while pos < len(raw):
        cid, size = raw[pos:pos + 4], int.from_bytes(raw[pos + 4:pos + 8], "little")
        if cid == b"data":
            return raw[pos + 8:pos + 8 + size]
        pos += 8 + size + (size & 1)
    sys.exit("No audio data found")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("audio")
    ap.add_argument("--seconds", type=float, default=20)
    ap.add_argument("--rate", type=int, default=16000)
    ap.add_argument("--out", default=DEFAULT_OUT)
    a = ap.parse_args()

    with tempfile.TemporaryDirectory() as tmp:
        wav_path = os.path.join(tmp, "song.wav")
        # shortcut: afconvert is macOS-only; on other systems use ffmpeg for this step.
        subprocess.run(["afconvert", "-f", "WAVE", "-d", f"LEI16@{a.rate}", "-c", "1",
                        a.audio, wav_path], check=True)
        frames = read_pcm(wav_path)[:int(a.seconds * a.rate) * 2]

    samples = [int.from_bytes(frames[i:i + 2], "little", signed=True)
               for i in range(0, len(frames), 2)]
    size = len(samples) * 2
    print(f"{len(samples) / a.rate:.1f} s, {size / 1024:.0f} KB of audio")
    if size > LIMITS["huge_app"]:
        sys.exit("Too long even for Huge APP: use a smaller --seconds")
    if size > LIMITS["default"]:
        print('WARNING: in Arduino IDE pick Tools > Partition Scheme > "Huge APP (3MB No OTA/1MB SPIFFS)"')

    name = os.path.basename(a.audio).replace("*/", "")
    with open(a.out, "w") as f:
        f.write(f"// Made by tools/make_song_header.py from: {name}\n#pragma once\n#include <stdint.h>\n\n")
        f.write(f"const int SONG_RATE = {a.rate};\n")
        f.write(f"const uint32_t SONG_SAMPLES = {len(samples)};\n")
        f.write("const int16_t song[] = {\n")
        for i in range(0, len(samples), 20):
            f.write(",".join(map(str, samples[i:i + 20])) + ",\n")
        f.write("};\n")
    print("Wrote", os.path.normpath(a.out))


if __name__ == "__main__":
    main()
