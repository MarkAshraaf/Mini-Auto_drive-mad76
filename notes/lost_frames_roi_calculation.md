# Lost frames vs ROI size (2026-10-27)

Basis: 0.656 mm/px (21 mm marker = 32 px, measured), frame 25 ms, ROI base +-96 px
(RoiSizeFactor 3, covers one frame of prediction error), growth with RoiVMax 0.68 m/s
for every frame time beyond the first, cap +-300 px (RoiMaxHalfSize).

| Speed | Lost frames | Time | Car travels | Car travels [px] | ROI half size (new code) | Enough? |
|---|---|---|---|---|---|---|
| 0.3 m/s | 1 | 25 ms | 8 mm | 11 px | +-96 px | yes |
| 0.3 m/s | 5 | 125 ms | 38 mm | 57 px | +-200 px | yes |
| 0.3 m/s | 10 | 250 ms | 75 mm | 114 px | +-300 px | yes |
| 0.5 m/s | 1 | 25 ms | 12 mm | 19 px | +-96 px | yes |
| 0.5 m/s | 5 | 125 ms | 62 mm | 95 px | +-200 px | yes |
| 0.5 m/s | 10 | 250 ms | 125 mm | 190 px | +-300 px | yes |
| 0.68 m/s | 1 | 25 ms | 17 mm | 26 px | +-96 px | yes |
| 0.68 m/s | 5 | 125 ms | 85 mm | 130 px | +-200 px | yes |
| 0.68 m/s | 10 | 250 ms | 170 mm | 259 px | +-300 px | yes |

Notes:
- The box is centred on the time-based prediction (last position + velocity x
  elapsed time), so it only has to cover the prediction error; the growth with
  vMax is a safe upper bound (car may have braked, turned or accelerated).
- Cap +-300 px (box 600 x 600 px = 23 % of the image): reached after ~9 lost
  frames. Beyond that, or if the car is not inside the box, the tile search
  finds it again (whole image every 4 tile searches = 100 ms).
- A track is deleted after 0.5 s without detection (RoiMaxLostTime).
- Cost: a 600 x 600 px ROI costs about as much as one tile (~8 ms, calculated
  from the offline benchmark), only in the first frame after a pause.
- locate/controller: a missing car lowers its probability by 0.1 per gap
  (mbmadlocate Car.hpp degrade/ingrade); the controller drives only at
  prob 1.0, so the car slows during a pause. The ROI change makes the car
  available again in the first frame after the pause; the pause itself
  (no images) cannot be fixed in the ROI.
