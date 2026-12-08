# Embedded Ultrasonic Occupancy Mapping

## TL;DR

I built an Arduino Uno R3 scanner that uses an HC-SR04 ultrasonic sensor to map nearby obstacles. Its 30 × 30 grid stores occupancy, visibility, and a confidence counter in 900 bytes (one byte per cell, not total static random-access memory).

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
  <a href="results/figures/ground-truth-comparison.png"><img src="results/figures/ground-truth-comparison.png" alt="Photo-derived reference map, ultrasonic map, and cell-by-cell comparison" width="640"></a>
</p>

| Occupied-cell metric | Result |
| --- | ---: |
| Precision | 32.5% |
| Recall | 65.0% |
| Intersection over union | 27.7% |
| Cells compared | 716 |

Overall cell agreement was 90.5%, but this is dominated by free-space cells. The occupied-cell metrics are more informative for evaluating obstacle detection.

The comparison uses estimated image alignment from one trial. The photo labels visible obstacle footprints, while the ultrasonic grid records returns at sensor height, so the two measurements are not identical.

<p align="center">
  <a href="results/figures/visibility.webp"><img src="results/figures/visibility.webp" alt="Recorded visibility map showing unobserved, free, and occupied cells" width="640"></a>
</p>

<p align="center">
  <a href="results/figures/confidence.webp"><img src="results/figures/confidence.webp" alt="Recorded confidence map showing measurement agreement by cell" width="640"></a>
</p>

[Physical test and full comparison](results/README.md) · [Photo-derived reference CSV](results/ground-truth.csv) · [Technical notes](TECHNICAL_NOTES.md)

## Repository

- `firmware/` — main and short-range Arduino sketches
- `hardware/` — wiring, KiCad schematic, printable mounts, and build photos
- `visualization/` — Python serial viewer and dependencies
- `results/` — arena photo, demonstration, recorded maps, reference grid, and comparison
- [Technical notes](TECHNICAL_NOTES.md) — mapping logic, cell encoding, and implementation details
