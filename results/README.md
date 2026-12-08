# Physical Test and Map Comparison

## Recorded trial

I ran the stationary scanner from the edge of an arena with scattered obstacles. The video shows the scanner, obstacle placement, and live occupancy display.

<p align="center">
  <a href="photos/test-arena-cropped.jpg"><img src="photos/test-arena-cropped.jpg" alt="Overhead view of the taped obstacle arena with the scanner at the near edge" width="640"></a>
</p>

- [Scanner demonstration (MP4, 54 seconds)](demo/mapping-demo.mp4)
- [OpenCV map and photo overlay](figures/map-photo-overlay.png)
- [Visibility map](figures/visibility.webp)
- [Confidence map](figures/confidence.webp)

In the overlay, red marks ultrasonic returns and cyan outlines trace the obstacle stacks. The alignment uses the tape, far wall, and scanner position to estimate scale and perspective.

The maps record the prototype trial. The run settings for the saved plots were not recorded. The arena photo and demonstration came from the December 6, 2026 test uploads; the photo was cropped to the taped arena, and the video was converted to 720p H.264 for sharing.

## Photo-derived reference map

I registered the cropped arena photo to the 30 × 30 grid using the tape, far wall, and scanner position, assuming a square arena. I traced the visible obstacle footprints and the floor-wall boundary. A cell needed at least 95% photo coverage to receive a label. A footprint covering at least 20% of a covered cell marked it occupied, as did a cell crossing the far wall.

The reference contains 58 occupied, 813 free, and 29 unknown cells. The [reference CSV](ground-truth.csv) follows firmware row order, starting with `y = 0` at the scanner. Values are `0` for unknown, `10` for free, and `110` for occupied.

## Cell-by-cell comparison

<p align="center">
  <a href="figures/ground-truth-comparison.png"><img src="figures/ground-truth-comparison.png" alt="Photo-derived reference occupancy, ultrasonic occupancy, and cell-by-cell comparison" width="640"></a>
</p>

| Cell comparison | Count |
| --- | ---: |
| Occupied in both maps | 26 |
| Occupied only in the ultrasonic map | 54 |
| Occupied only in the photo reference | 14 |
| Free in both maps | 622 |
| Excluded: unknown photo label or unobserved ultrasonic cell | 184 |
| **Compared cells** | **716** |

| Metric | Result |
| --- | ---: |
| Overall cell agreement | 90.5% |
| Occupied-cell precision | 32.5% |
| Occupied-cell recall | 65.0% |
| Occupied-cell intersection over union | 27.7% |

The ultrasonic map overlapped four of the five obstacle stacks and marked all four cells of the center stack as free. Overall agreement is high partly because free cells make up most of the compared area; precision, recall, and intersection over union give a more useful view of obstacle detection.

## Interpretation and limits

These scores describe one trial and use estimated photo-to-grid alignment. The photo labels visible obstacle footprints, while the ultrasonic grid records returns at sensor height. The comparison is therefore an initial reference-based evaluation, not a repeatability measurement or a claim of general mapping accuracy.
