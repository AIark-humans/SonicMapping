# Embedded Ultrasonic Occupancy Mapping

I developed an ultrasonic occupancy mapping system that maintains a 30 × 30 grid using 900 bytes of grid storage and less than 1.2 kB of memory for mapping. An Arduino Uno R3 and HC-SR04 ultrasonic sensor map nearby obstacles, with one byte per cell storing occupancy, visibility, and a confidence counter.

<p align="center">
  <a href="results/figures/visibility.webp"><img src="results/figures/visibility.webp" alt="Recorded visibility map showing unobserved, free, and occupied cells" width="640"></a>
</p>

## Problem

I wanted to map the space around a small rover using an inexpensive sensor and the limited memory of an Arduino Uno.

## What I did

An SG90 servo sweeps the sensor from 30° to 150° in 1° steps. Each reading updates cells in a 15° sector. The firmware sends the grid over Universal Serial Bus (USB) serial to a Python viewer, which displays the visibility and confidence maps.

<p align="center">
  <img src="hardware/photos/scanner-assembly.jpg" alt="Assembled ultrasonic scanner" width="640">
</p>

[Hardware and wiring](hardware/README.md) · [Arduino firmware](firmware/ultraSonic/ultraSonic.ino) · [Live Python viewer](visualization/README.md)

## PCB extension

I designed a 60 × 61 mm Arduino Nano carrier board to replace the breadboard wiring with a more compact and reliable assembly.

- **Arduino Nano:** I chose the Nano for its smaller footprint and compatibility with the existing Arduino Uno code.
- **Two-layer PCB:** I used two copper layers to simplify signal routing and reduce the board's footprint.
- **External buck-boost regulator:** I used an external regulator to maintain a stable 5 V supply as the battery voltage fluctuates.
- **Dedicated sensor and servo connectors:** I added connectors for the HC-SR04 and SG90 to simplify assembly and component replacement.
- **Pin assignments:** I retained D10 for trigger, D11 for echo, and D5 for servo control so the existing mapping software could run without modification.

The board is currently at revision 1.0. The arena results below were recorded using the original Arduino Uno breadboard prototype.

### Schematic

![Schematic for the Arduino Nano carrier board](hardware/kicad/UltraSonicMappingPCB/schematic.png)

### Board preview

<p align="center">
  <img src="hardware/kicad/UltraSonicMappingPCB/pcb-top.png" alt="Top-side preview of the Arduino Nano carrier board" width="560">
</p>

## Results

I compared the recorded ultrasonic map with a reference grid traced from an overhead photograph of the test arena.

<p align="center">
  <a href="results/figures/ground-truth-comparison.png"><img src="results/figures/ground-truth-comparison.png" alt="Cell-by-cell comparison of the ultrasonic map and photo-derived reference" width="640"></a>
</p>

The scanner detected 26 of the 40 cells identified as occupied in the reference grid. Most missed detections were attributable to occlusion and the sensor’s 15° beam spread.

These results describe one trial with estimated photo-to-grid alignment. The photo shows the obstacles’ footprints on the floor. The scanner measures echoes at sensor height.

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
