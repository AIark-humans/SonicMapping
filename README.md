# Ultrasonic Occupancy Mapping

**Summary:** I built an Arduino Uno scanner that maps obstacles in 2D using an ultrasonic sensor and a servo. The 30 × 30 occupancy grid stores both occupancy and confidence in 900 bytes.

![Assembled scanner](https://github.com/AIark-humans/SonicMapping/blob/main/hardware/photos/scanner-assembly.jpg)

## Problem

I wanted to map the space around a small rover using an inexpensive sensor and the limited static random-access memory (SRAM) on an Arduino Uno.

## What I did

An SG90 servo sweeps an HC-SR04 sensor from 30° to 150°. The Uno updates cells within a 15° sector for each reading. I encode occupancy, visibility and a confidence counter in one byte per cell. A Python viewer displays the grid over serial.

![Circuit schematic](https://github.com/AIark-humans/SonicMapping/blob/main/hardware/kicad/circuit-schematic.png)

![Controller and breadboard](https://github.com/AIark-humans/SonicMapping/blob/main/hardware/photos/controller-and-breadboard.jpg)

![Capacitor wiring](https://github.com/AIark-humans/SonicMapping/blob/main/hardware/photos/capacitor-wiring.jpg)

[Hardware and wiring](https://github.com/AIark-humans/SonicMapping/blob/main/hardware/README.md) · [Firmware](https://github.com/AIark-humans/SonicMapping/blob/main/firmware/ultraSonic/ultraSonic.ino) · [Live viewer](https://github.com/AIark-humans/SonicMapping/blob/main/visualization/README.md)

## Results

![Physical test arena](https://github.com/AIark-humans/SonicMapping/blob/main/results/photos/test-arena-cropped.jpg)

![Occupancy map](https://github.com/AIark-humans/SonicMapping/blob/main/results/figures/visibility.webp)
![Confidence map](https://github.com/AIark-humans/SonicMapping/blob/main/results/figures/confidence.webp)

| Sketch | Cell size | Grid dimensions | Range limit |
| --- | ---: | ---: | ---: |
| Main | 5 cm | 1.5 × 1.5 m | 150 cm |
| Short-range variant | 2 cm | 0.6 × 0.6 m | 60 cm |

The prototype mapped obstacles in a physical arena. A photo-derived comparison covered 716 cells, with 32.5% occupied-cell precision and 65.0% recall under estimated alignment. The 900 bytes refer to grid storage, not total SRAM usage.

[Demo video](https://github.com/AIark-humans/SonicMapping/blob/main/results/demo/mapping-demo.mp4) · [Test details](https://github.com/AIark-humans/SonicMapping/blob/main/results/README.md) · [Ground-truth results](results/README.md#photo-derived-ground-truth) · [Technical notes](TECHNICAL_NOTES.md)