# microSD card contents

The firmware plays a spoken prompt for every character it shows or reads from the keyboard. Clips are read from the root of a FAT32 microSD card and decoded on the ESP32 (ESP8266Audio, AAC decoder) before going out over I2S to the MAX98357A amplifier.

`letters/` holds the source clips (`a.mp3` … `z.mp3`, `space.mp3`, `blank.mp3`). Convert them to AAC before copying them to the card, for example:

```bash
for f in letters/*.mp3; do ffmpeg -i "$f" -c:a aac -b:a 64k "sd/$(basename "${f%.mp3}").aac"; done
```

The firmware also expects these system prompts at the card root: `poweron.aac`, `brailleoutput.aac` (text-to-braille mode), `brailleinput.aac` (keyboard mode), `backspace.aac`, `clear.aac` and `end.aac`.
