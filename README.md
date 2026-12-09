# Embedded Ultrasonic Occupancy Mapping

I built an Arduino Uno R3 scanner that uses an HC-SR04 ultrasonic sensor to map nearby obstacles. The grid uses 900 bytes of memory. Each of its 30 × 30 cells uses one byte to store occupancy, visibility, and a confidence counter.

<p align="center">
  <img src="hardware/photos/scanner-assembly.jpg" alt="Assembled ultrasonic scanner" width="640">
</p>

## Problem

I wanted to map the space around a small rover using an inexpensive sensor and the limited memory of an Arduino Uno.

## What I did

An SG90 servo sweeps the sensor from 30° to 150° in 1° steps. Each reading updates cells in a 15° sector. The firmware sends the grid over Universal Serial Bus (USB) serial to a Python viewer, which displays the visibility and confidence maps.

[Hardware and wiring](hardware/README.md) · [Arduino firmware](firmware/ultraSonic/ultraSonic.ino) · [Live Python viewer](visualization/README.md)

## Results

I compared the recorded ultrasonic map with a reference grid traced from an overhead photograph of the test arena.

<p align="center">
  <a href="results/figures/ground-truth-comparison.png"><img src="results/figures/ground-truth-comparison.png" alt="Cell-by-cell comparison of the ultrasonic map and photo-derived reference" width="640"></a>
</p>

| Occupied-cell metric | Result |
| --- | ---: |
| Precision | 32.5% |
| Recall | 65.0% |
| Intersection over union | 27.7% |

The two maps agreed on 90.5% of the 716 cells compared. Most of those cells were free. The scanner detected 26 of the 40 cells the photo labeled occupied. It also flagged 54 cells the photo labeled free.

These results describe one trial with estimated photo-to-grid alignment. The photo shows the obstacles’ footprints on the floor. The scanner measures echoes at sensor height.

<p align="center">
  <a href="results/figures/visibility.webp"><img src="results/figures/visibility.webp" alt="Recorded visibility map showing unobserved, free, and occupied cells" width="640"></a>
</p>

<p align="center">
  <a href="results/figures/confidence.webp"><img src="results/figures/confidence.webp" alt="Recorded confidence map showing measurement agreement by cell" width="640"></a>
</p>

[Physical test and full comparison](results/README.md) · [Reference grid (CSV)](results/ground-truth.csv)

## Sensor limitations

- The ultrasonic beam width limits angular resolution.
- Soft or angled surfaces may absorb or deflect sound, resulting in missed detections.
- Obstacles can block echoes from objects behind them.
- Small or thin objects may produce weak or undetectable echoes.
- Detection reliability decreases at longer distances.

## Repository

- [Firmware](firmware/) — main and short-range Arduino sketches
- [Hardware](hardware/) — wiring, KiCad schematic, printable mounts, and build photos
- [Visualization](visualization/) — Python serial viewer and dependencies
- [Results](results/) — arena photo, demonstration, recorded maps, reference grid, and comparison
- [Technical notes](TECHNICAL_NOTES.md) — mapping logic, cell encoding, and implementation details
