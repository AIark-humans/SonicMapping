# Physical test and recorded maps

I ran the stationary scanner from the edge of an arena with scattered obstacles. The video shows the scanner, obstacle placement, and live occupancy display.

<p align="center">
  <a href="photos/test-arena-cropped.jpg"><img src="photos/test-arena-cropped.jpg" alt="Overhead view of the obstacle arena with the scanner at the near edge" width="475"></a>
</p>

- [Scanner demonstration (MP4, 54 seconds)](demo/mapping-demo.mp4)
- [OpenCV map and photo overlay](figures/map-photo-overlay.png)
- [Visibility map](figures/visibility.webp)
- [Confidence map](figures/confidence.webp)

In the overlay, red marks ultrasonic returns and cyan outlines trace the obstacle stacks. The alignment uses the tape, wall, and scanner position to estimate scale and perspective.

The maps record the prototype trial. The run settings for the saved plots were unrecorded.

The arena photo and demo came from the December 6, 2026 test uploads. The photo is cropped to the taped arena, and the demo was converted to 720p H.264 for sharing. The map previews crop the original plots’ outer margins.

## Photo-derived ground truth

I registered the cropped arena photo to the 30 × 30 grid using the tape, far wall, and scanner position, assuming a square arena. I traced the obstacle footprints and the floor-wall boundary. A floor cell needs at least 95% photo coverage for a label. A footprint covering at least 20% of a covered cell marks it occupied, as does a crossing of the far wall.

The reference has 58 occupied, 813 free, and 29 unknown cells. The CSV follows firmware row order starting with `y = 0` at the scanner. Values are `0` for unknown, `10` for free, and `110` for occupied. [Download the ground-truth CSV](ground-truth.csv)

[![Photo-derived occupancy, ultrasonic occupancy, and cell-by-cell comparison](figures/ground-truth-comparison.png)](figures/ground-truth-comparison.png)

| Cell comparison | Count |
| --- | ---: |
| Occupied in both | 26 |
| Occupied only in the ultrasonic map | 54 |
| Occupied only in the photo | 14 |
| Free in both | 622 |
| Excluded for unknown photo label or unobserved ultrasonic cell | 184 |

Overall agreement was 90.5% across 716 compared cells. For occupied cells, precision was 32.5%, recall was 65.0%, and intersection over union was 27.7%. The ultrasonic map overlapped four of the five stacks and marked all four cells of the center stack as free.

These scores use estimated alignment for one trial. The photo labels describe obstacle footprints, and the ultrasonic grid records returns at sensor height.
