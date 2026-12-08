# Embedded Ultrasonic Occupancy Mapping

I built a scanner that turns ultrasonic range readings into a 2D occupancy map on an Arduino Uno R3. An SG90 servo sweeps the HC-SR04 sensor, and a Python viewer displays the map as it updates.

**30 × 30 cells · 900 bytes of grid storage · 5 cm cell size in the main sketch**

[Demo video](results/demo/mapping-demo.mp4) · [Hardware and wiring](hardware/README.md) · [Run the live viewer](visualization/README.md)

## Mapping results

<p align="center">
  <a href="results/figures/visibility.webp"><img src="results/figures/visibility.webp" alt="Recorded occupancy grid showing free space, unobserved space, and obstacle returns" width="640"></a>
</p>

<p align="center">
  <a href="results/figures/confidence.webp"><img src="results/figures/confidence.webp" alt="Recorded confidence grid showing measurement agreement across cells" width="640"></a>
</p>

The visibility map shows unobserved cells in green, observed free space in yellow, and occupied cells in red. The confidence view assigns zero to unobserved cells and scores observed cells from 1 to 10 based on measurement agreement.

The recordings show the prototype in a physical obstacle arena. [Physical test, photo-derived reference, and cell-by-cell comparison](results/README.md), including the [reference grid CSV](results/ground-truth.csv).

## Hardware

<p align="center">
  <a href="hardware/photos/scanner-assembly.jpg"><img src="hardware/photos/scanner-assembly.jpg" alt="Assembled scanner with the mounted sensor, breadboard, and Arduino" width="640"></a>
</p>

<p align="center">
  <a href="hardware/kicad/circuit-schematic.png"><img src="hardware/kicad/circuit-schematic.png" alt="KiCad schematic of the Arduino Uno, ultrasonic sensor, servo, and decoupling capacitors" width="640"></a>
</p>

The ultrasonic module sits on a 3D-printed servo mount. The Uno handles echo timing, updates the grid, and sends each frame over Universal Serial Bus (USB) serial. [Schematic source, pin assignments, build photos, and stereolithography (STL) files](hardware/README.md)

## How the map updates

1. The [Arduino sketch](firmware/ultraSonic/ultraSonic.ino) sweeps from 30° to 150° in 1° steps and measures the echo time after each movement.
2. For each bearing, it updates cells in a 15° sector. Cells before an echo are marked free, and cells within half a cell width of the echo range are marked occupied. Cells behind the echo keep their previous state. If the sensor gets no usable echo, the firmware marks the sector free up to the configured range.
3. Each cell uses one byte encoded as `100 × occupied + 10 × observed + count`. Agreement raises the counter to a maximum of nine. A conflicting reading lowers it, and a conflict at zero flips the occupancy state.
4. The Uno sends the full grid at 115200 baud as comma-separated rows between `MAP_START` and `MAP_END`. The [Python viewer](visualization/live_feed.py) decodes that grid into the two plots above.

The 900-byte figure covers the grid array. The firmware also uses static random-access memory (SRAM) for variables, serial buffers, and the stack.

### Firmware configurations

| Sketch | Cell size | Nominal grid dimensions | Range limit |
| --- | ---: | ---: | ---: |
| [Main](firmware/ultraSonic/ultraSonic.ino) | 5 cm | 1.5 × 1.5 m | 150 cm |
| [Short-range variant](firmware/variants/ultraSonic_60cm/ultraSonic_60cm.ino) | 2 cm | 0.6 × 0.6 m | 60 cm |

## Limits of the prototype

The scan angle and occlusion limit which cells the sensor can see. A surface that absorbs or deflects sound can leave a gap in the map or be marked free. The photo-derived comparison uses estimated alignment for one trial. Measured arena dimensions and repeated scans would support a physical accuracy and repeatability measurement. I built the stationary scanner as a step toward obstacle avoidance on a mobile rover.
