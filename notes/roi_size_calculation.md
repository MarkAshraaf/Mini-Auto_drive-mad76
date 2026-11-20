# ROI size vs. maximum speed (2026-10-26)

Basis (measured): 21 mm car marker = 32 px at 1456x1088, camera ~1.09 m
-> 0.656 mm/px at marker height. Frame time 25 ms (40 fps).

## Motion per frame (calculated)
| Speed | mm/frame | px/frame |
|---|---|---|
| 0.3 m/s | 7.5 | 11.4 |
| 0.5 m/s | 12.5 | 19.1 |
| 0.68 m/s (theoretical max) | 17.0 | 25.9 |
Check (measured, run E at 0.3 m/s): median 7.1 mm/frame.

## Required ROI half size
half = marker half (16 px) + ArUco border (~12 px, half of the largest
threshold window 23 px) + prediction error.
Prediction = last position + last velocity (constant velocity).

Prediction error, measured at 0.3 m/s (runs B and E, car 0, all frames):
median 0.4-0.5 mm, 99 % 8.0-8.3 mm (~12.5 px), max 19 mm (29 px, run B;
run E max 47 mm = one false point). Large errors come from skipped frames
(car moved 2 frames, prediction expected 1) -> scale with speed.
Scaled to 0.68 m/s (x2.27, calculated): 99 % ~29 px, max ~66 px.

| Case at 0.68 m/s | Required half size | Current ROI |
|---|---|---|
| normal frame (99 %) | 16 + 12 + 29 = 57 px | +-128 px: 2.2x margin |
| worst measured (frame skipped) | 16 + 12 + 66 = 94 px | 1.4x margin |
| new car, velocity unknown, 3 missed frames | 16 + 12 + 4*26 = 132 px | ~limit; code adds velocity x missed frames |
| car lost anyway | tile search finds it within <= 4 frames (100 ms) | |

Conclusion: current ROI (RoiSizeFactor 4 = +-128 px, ~256x256 px) is large
enough for 0.68 m/s; minimum ~+-94 px (factor ~3). Keep 4.

## Cost
Whole image 1.58 Mpx; 1 tile (2x2 grid + overlap) ~0.45 Mpx (28 %);
1 ROI 0.066 Mpx (4 %); 4 ROIs 0.26 Mpx (17 %). Offline: tile ~8 ms,
1 ROI ~0.9 ms. The tile dominates -> a smaller ROI saves little (~1 ms
with 4 cars); a 3x3 tile grid would be the bigger lever.

## Overlapping ROIs
Not a failure: each ROI is searched separately, duplicates of the same ID
are resolved by taking the detection closest to the prediction, and tracks
are matched by marker ID, so cars cannot swap identities. Cost: overlap area
searched twice. Edge case: a NEW (untracked) car within 1.5 x marker size
(~48 px, ~31 mm) of a tracked car is rejected by the wrong-ID filter until
they separate. Test in the 4-car run (cars close together).
