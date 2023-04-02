# Refreshable Braille Display with Braille Keyboard

**Six hobby servos, one braille cell.** This project is a working, single-cell refreshable braille display built around one ESP32. Its six dots are raised by SG90 micro servos, each several times larger than the cell it serves. A custom 3D-printed rack-and-pinion mechanism routes six independent motions into one 3×2 cell built to **standard braille dimensions**, with dots 2.5 mm apart.

The same ESP32 also runs:
- a Wi-Fi access point and web server for text input from any phone
- a six-key braille keyboard on an I²C GPIO expander
- spoken feedback decoded from a microSD card
- capacitive touch sensing that knows when the reader has finished a character

The design was peer reviewed and published at IEEE ICONAT 2023.

[![IEEE ICONAT 2023](https://img.shields.io/badge/IEEE-ICONAT%202023-00629B)](https://doi.org/10.1109/ICONAT57137.2023.10080314)
[![DOI](https://img.shields.io/badge/DOI-10.1109%2FICONAT57137.2023.10080314-blue)](https://doi.org/10.1109/ICONAT57137.2023.10080314)

> **Interactive Educational Device for the Visually Impaired**
> Vivek Agarwal, Vajjhala Keertana, Ishan Krishna, Mahim S P, Pavitra Y J
> *2023 International Conference for Advancement in Technology (ICONAT)*, Goa, India, 24–26 January 2023, pp. 1–5.
> [IEEE Xplore](https://ieeexplore.ieee.org/document/10080314) · DOI [10.1109/ICONAT57137.2023.10080314](https://doi.org/10.1109/ICONAT57137.2023.10080314)

| Top view: six racks converging on one cell | Inside: servos, racks and printed housings | The finished top panel |
|---|---|---|
| ![](docs/images/prototype2-top.jpg) | ![](docs/images/prototype2-rack-pinion.jpg) | ![](docs/images/final-top-panel.jpg) |

## Authors

| | |
|---|---|
| **Vivek Agarwal** | Department of ECE, PES University, Bengaluru |
| **Vajjhala Keertana** | Department of ECE, PES University, Bengaluru |
| **Ishan Krishna** | Department of ECE, PES University, Bengaluru |
| **Mahim S P** | Department of ECE, PES University, Bengaluru |
| **Prof. Pavitra Y J** (project guide) | Department of ECE, PES University, Bengaluru |

Undergraduate capstone project (N22), B.Tech Electronics & Communication Engineering, PES University, January–December 2022.

## Why this is hard

A braille cell is tiny. The standard puts dots about **2.5 mm apart**, each about **1.5 mm** across and **0.6–0.9 mm** high, so all six dots fit under one fingertip. Commercial refreshable displays reach that density with piezoelectric bimorph actuators. Those cost tens of dollars per cell and need drive electronics of a hundred volts or more.

An SG90 micro servo is cheap and low-voltage, but its body alone is roughly **22 × 12 mm**, wider than three braille characters side by side. It also rotates instead of moving up and down.

The central challenge was to make six of these raise six dots at standard braille spacing, so the cell reads like real embossed braille instead of an enlarged imitation.

| Requirement | What it rules out |
|---|---|
| Six dots set independently, in any of the 64 patterns | Single-actuator designs, such as rotating braille wheels, which must reset between characters |
| Pin hold force above normal reading force (0.049–0.147 N) | Weak electrostatic actuators, and latch designs that a resting finger pushes down |
| Low power, so the device can run from USB | Solenoids, which draw current for as long as a dot is raised |
| Readable with one fingertip | Placing six servos side by side under the cell |
| Low cost | Piezoelectric cells |

The literature survey covered eight published designs: solenoid cells, a flip-latch electromagnetic array, servo-lever cells, stepper-driven pins, rotary braille wheels, and the piezoelectric and electrostatic approaches. None met all five requirements at once. The mechanism below does.

## The mechanism: six motions into one cell

![Rack geometries](docs/images/rack-corner-offset-cad.jpg)

- **Rotary to linear.** Each servo turns a printed pinion ([`hardware/cad/pinion_gear.stl`](hardware/cad/pinion_gear.stl)) that drives a rack straight up and down. A 60° turn of the servo raises or lowers a dot.
- **The servos sit around the cell, not under it.** The six servos are mounted around a central column in custom printed holders. Only the slim racks reach the middle.
- **Two rack geometries.** The middle-row dots (2 and 5) use straight racks. The corner dots (1, 3, 4 and 6) use a **stepped, Z-shaped rack** (above) that offsets the pin sideways, from the servo's gear line to its place in the grid. This is how six actuators that are each wider than the whole cell end up in one 3×2 pattern at the standard 2.5 mm spacing.
- **Every servo has its own calibration.** Facing servos turn in opposite directions to raise a dot, so the firmware stores a separate up angle and down angle for each servo instead of one global value.
- **The pin heads double as a touch sensor.** A conductive wire is threaded through every rack to its top, and all six pin heads connect to one ESP32 capacitive touch channel. That single wire serves two purposes:
  - The device knows when a finger is on the cell and advances to the next character automatically.
  - It became a timing instrument for measuring response time and refresh rate, with no external equipment.

| Middle-row racks (dots 2 and 5) | All six racks, sliced | Servo holder | 3D printing the parts |
|---|---|---|---|
| ![](docs/images/racks-dots-2-5-sliced.jpg) | ![](docs/images/racks-sliced.jpg) | ![](docs/images/cura-servo-housing.jpg) | ![](docs/images/printing-housing.jpg) |

Every mechanical part was modelled in SketchUp, sliced in Ultimaker Cura and printed in PLA on an FDM printer at 0.2 mm layers. Infill ranged from 15 % to 30 %, depending on the load each part carries. The printed parts include:
- the housing and lid
- the racks, pinions and servo holders
- the keyboard panel and key caps

## One ESP32, pushed to its limit

The final firmware ([`firmware/src/main.cpp`](firmware/src/main.cpp)) runs all of these at once on a single ESP32:

| Subsystem | Peripheral | GPIO |
|---|---|---|
| Wi-Fi access point and HTTP server (`192.168.4.1`) | 802.11 radio | — |
| Six servo channels | LEDC PWM | 2, 12, 13, 14, 27, 33 |
| Audio clips from a microSD card | SPI | 5, 18, 19, 23 |
| AAC decoding in software, streamed to the MAX98357A amplifier | I²S | 22, 25, 26 |
| Ten keyboard and navigation keys through an SX1509 expander | I²C on a second, remapped bus | 4, 15 |
| Backspace key | GPIO, input-only pin | 35 |
| Touch sensing on the pin heads | Capacitive touch | 32 |

That is 17 signal pins. They include four boot-strapping pins (2, 5, 12, 15) and an input-only pin, because nothing else was left on the DevKit. The usual I²C pins were also unavailable, since GPIO 22 carries I²S data. The keyboard therefore sits on an **SX1509 16-channel expander** connected to a second I²C controller remapped to GPIO 4 and 15.

## Electronics: breadboard to perfboard to custom PCB

The circuit was first built on a soldered perfboard, then moved to a single-sided PCB designed in KiCad and fabricated for the project.

- The SX1509 breakout had no KiCad part, so a **custom symbol and footprint** were drawn for it.
- The microSD and MAX98357A modules were also missing from the library, so their connections were placed by hand.
- The single copper layer means every trace had to route without crossings.

| Perfboard build | Fabricated single-sided PCB | KiCad layout | Custom SX1509 footprint |
|---|---|---|---|
| ![](docs/images/perfboard-wiring.jpg) | ![](docs/images/pcb-fabricated.jpg) | ![](docs/images/pcb-layout.jpg) | ![](docs/images/kicad-sx1509-footprint.jpg) |

## How it is used

**Reading (text to braille)**
1. A teacher or the user joins the device's own Wi-Fi network (`Braille`) and opens `192.168.4.1`. No app or internet connection is needed.
2. The firmware parses the submitted string from the HTTP `GET /?text=` request.
3. For each character it looks up a 6-bit pattern in one shared table, moves the six servos and plays the spoken letter.
4. Touching the cell advances to the next character, and the forward and back keys step through the text manually.

**Writing (braille keyboard)**
1. The user presses a chord on six dot keys laid out like the cell. Each key cap is labelled in braille.
2. **Enter** decodes the chord, raises it on the cell and speaks it, so the user both feels and hears what they typed.
3. **Backspace** deletes the last letter, or clears the current chord if it is pressed before any dot key.
4. **Enter** with no dots adds a space. Two spaces in a row finish the input and send the typed text back to the browser.

![Block diagram](docs/images/block-diagram.png)

## Measured results

The finished device was tested against a published single-cell solenoid display: Bettelani *et al.*, IEEE Trans. Haptics 2020 [1].

| Metric | How it was measured | This device | Solenoid reference [1] |
|---|---|---|---|
| Cell geometry | Built to the braille standard | **2.5 mm dot spacing**, standard-size cell | — |
| Pin hold force | Weights stacked on a raised rack until it slipped (174 g) | **1.71 N**, about 11.6× the upper bound of normal reading force | — |
| Pin response time | From command to the rising pin reaching the touch contact | **137 ms** (100 ms of servo travel plus 37 ms in the gear train) | — |
| Refresh rate | Full up-and-down cycle on the touch contact (274 ms) | **3.64 Hz** | 0.16–5 Hz |
| Power | 5 V supply, 80–90 mA measured with an ammeter | **0.425 W** | 1 W |
| Temperature after 30 min at 75 % duty | LM35 sensor, 26 °C room | **33 °C** peak | 52 °C |
| Cost of the display core | ESP32, 6× SG90, microSD module | **Rs 969 (≈ $11.21)** | ≈ $42.74 |

![Temperature over 30 minutes](docs/images/temperature-test.jpg)

## Design evolution

| Stage | Hardware | What changed |
|---|---|---|
| Feasibility (Mar 2022) | — | Piezoelectric actuation was proposed first, then rejected on cost and drive voltage after the literature survey |
| Prototype 1 | Arduino Uno and six servos driving the pins directly | Proved the six-dot concept, but the pins swung in an arc and the dots sat far apart |
| Prototype 2 | ESP32 and printed rack and pinion | Straight pin travel, servos placed around the cell, text input over Wi-Fi from a phone |
| Final (Dec 2022) | ESP32, SX1509, MAX98357A and microSD on a custom PCB, with a printed housing and keyboard | Standard-dimension braille cell, braille keyboard, spoken feedback, touch auto-advance, scroll keys |

| Prototype 1 | Prototype 2 wiring (simulated) | Final wiring |
|---|---|---|
| ![](docs/images/prototype1-servos.jpg) | ![](docs/images/prototype2-wokwi.jpeg) | ![](docs/images/final-circuit.jpg) |

## Documents
- [`docs/publication/paper-author-draft.pdf`](docs/publication/paper-author-draft.pdf): the authors' draft of the paper. The published version is on [IEEE Xplore](https://ieeexplore.ieee.org/document/10080314).
- [`docs/publication/poster.pdf`](docs/publication/poster.pdf): the project poster.

## Repository layout
```
firmware/                Final PlatformIO firmware (src/main.cpp) and microSD audio assets
prototypes/              Sketches from each prototype stage
tests/                   Response-time and thermal test sketches, hardware bring-up programs
hardware/cad/            Pinion gear (STL)
docs/images/             CAD, prints, PCB, prototypes, circuits and test results
docs/publication/        Paper draft and poster
media/                   Device demo and phone interface recordings
```

## Build and flash
```bash
cd firmware
pio run -t upload && pio device monitor
```
Copy the audio prompts to a FAT32 microSD card first (see [`firmware/sd-card/README.md`](firmware/sd-card/README.md)). Then join the `Braille` network (password `12345678`, the device's own access point) and open `http://192.168.4.1`.

## Citation
```bibtex
@inproceedings{agarwal2023braille,
  title     = {Interactive Educational Device for the Visually Impaired},
  author    = {Agarwal, Vivek and Keertana, Vajjhala and Krishna, Ishan and S P, Mahim and Y J, Pavitra},
  booktitle = {2023 International Conference for Advancement in Technology (ICONAT)},
  address   = {Goa, India},
  pages     = {1--5},
  year      = {2023},
  doi       = {10.1109/ICONAT57137.2023.10080314}
}
```

## References
1. G. C. Bettelani *et al.*, "Design and Validation of the Readable Device: A Single-Cell Electromagnetic Refreshable Braille Display," *IEEE Trans. Haptics*, 13(1), 2020. doi:10.1109/TOH.2020.2970929
2. J. Kim *et al.*, "Braille Display for Portable Device Using Flip-Latch Structured Electromagnetic Actuator," *IEEE Trans. Haptics*, 13(1), 2020. doi:10.1109/TOH.2019.2963858
3. A. M. M. Rahman *et al.*, "A Portable Braille Refreshable Display Using Micro Servos," ICIEV/icIVPR 2018. doi:10.1109/ICIEV.2018.8641028
4. R. D. Sutariya *et al.*, "Refreshable Braille Display for the Visually Impaired," INDICON 2017. doi:10.1109/INDICON.2017.8487232
5. F. S. Apu *et al.*, "Text and Voice to Braille Translator for Blind People," ACMI 2021. doi:10.1109/ACMI53878.2021.9528283
6. H. Gautam and P. Gaur, "DRISHYAM: Real-Time Text to Braille Conversion and Realisation," INDICON 2020. doi:10.1109/INDICON49873.2020.9342522
