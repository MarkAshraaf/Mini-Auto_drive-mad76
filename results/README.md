# Results

Measured values only. Calculated estimates go in a separate, clearly marked section.
Record gain, exposure, pixel format and lens for every run.

| Configuration | Lens | Gain | Format | fps (`ros2 topic hz /mad/vision/caroutputs`) | CPU (htop) | Latency camera→vision (mbsafe) | Markers detected |
|---|---|---|---|---|---|---|---|
| 800x600 colour (baseline) | old | 6.0 | XBGR8888 | 39.8 | see below | 5.9 + 13.8 ms avg, see below | car 0: 5/5 spots; frame 4–7 |
| 1456x1088 colour | | | | | | | |
| 1456x1088 grayscale | | | | | | | |
| direct capture / composition | | | | | | | |
| corner-only undistortion | | | | | | | |

## Baseline, old lens, 800x600 (measured 2026-10-21, ~15:35)

Setup: `ros2 launch mbmad madpicam.launch` (camera_ros, branch highres),
exposure 2 ms, gain 6.0, XBGR8888, 40 fps (FrameDurationLimits 25000),
Undistort on, DisplayImage on (live window open over VNC).

| What | Measured | Limit |
|---|---|---|
| `/mad/vision/caroutputs` rate | 39.8 fps (window 200) | 40 fps |
| CameraPublish → VisionStart (mbsafe 2→3) | avg 5.9 ms, min 3.8, max 34.1 ms, 0 errors | 50 ms |
| VisionStart → VisionPublish (mbsafe 3→4) | avg 13.8 ms, min 12.3, max 23.6 ms, 0 errors | 25 ms |
| Frame interval jitter (CameraAcquisition) | avg 25.4 ms, min 15.0, max 70.3 ms; 131 of ~33000 out of range | 12.5–37.5 ms |
| CPU per core, 10 s average | core0 36 %, core1 68 %, core2 53 %, core3 24 % | – |
| Process CPU (top) | visionnode ≈ 125 %, camera_node ≈ 37 % | – |

Detection: car 0 (prob 1.0) seen at centre and next to all four frame
markers (4, 5, 6, 7), checked in the live window. In one saved vision frame
frame marker 4 (bottom left, at the image edge) was not labelled: possible
flicker at the edge, not yet measured as a rate.

Notes:
- Measurement tools (`ros2 topic hz`, top) and the live window add CPU load
  and may cause part of the jitter.
- `ros2 topic hz /mad/camera/image_raw` showed ~19.5 Hz; this is the Python
  subscriber dropping large images, not the camera rate.
- camera_ros warns that the calibration file name says `i2c_80000` while the
  camera is `i2c_88000`; the file is still loaded.

Images: `images/oldlens_800x600_raw.png` (raw, strong barrel distortion),
`images/oldlens_800x600_vision.png` (undistorted 860x645 with detections).
The track fills only the lower ~2/3 of the image.

## New lens (Fujinon DF6HA-1B) brightness test (measured 2026-10-21, ~16:20)

Captured with `rpicam-still --shutter 2000 --gain 6` (not via ROS, so image
processing differs slightly from camera_ros; comparison is approximate).
Grayscale values 0–255.

| Image | Mean | 99th percentile | Pixels ≥ 250 |
|---|---|---|---|
| old lens, 800x600 (baseline, via ROS) | 7.8 | 43 | 0 % |
| Fujinon f/11, 800x600 | 3.2 | 42 | 0 % |
| Fujinon f/4, 800x600 | 25.9 | 186 | 0 % |
| Fujinon f/4, 1456x1088 | 26.2 | 186 | 0 % |

f/11 → f/4: measured 8.1× brighter (calculated (11/4)² ≈ 7.6×).
Chosen aperture: f/4, focus and aperture rings locked. Distortion visibly much
smaller than old lens; all 4 frame markers well inside the image.
Images: `images/newlens_f11_800x600.png`, `images/newlens_f11_boost.png`
(8× brightened for viewing), `images/newlens_f4_800x600.png`,
`images/newlens_f4_1456x1088.png`. Photos of the mounted lens: `../photos/`.

## Calculated estimates (not measured)

- Vision time scales roughly with pixels: 1456x1088 has ~3.3x the pixels of
  800x600, so 13.8 ms × 3.3 ≈ 45 ms, above the 25 ms limit. Must be measured.

## Moving cars, new lens (measured 2026-10-22)

Setup for all runs: `ros2 launch mbmad madpislfull.launch` (full system:
camera_ros, visionnode, locate, track, car control, displays, live window over
VNC), 40 fps (FrameDurationLimits 25000), exposure 2 ms, gain 6.0, XBGR8888,
full-image ArUco search. Cars driven with `send_maneuver.py --vmax 0.3`.
Recorded 60 s with `notes/scripts/record_run.py`, starting when a car moves.
Files per run in `runs/<run>_summary.txt`, `_detections.csv`,
`_diagnostics.txt`, `_track.png`. Diagnostics are cumulative since the vision
node started (incl. start-up). CPU over 10 s while driving.

| Run | Setting | msg/s | Car 0 detected | Longest gap | Duplicates / jumps | Ghost IDs | Vision 3→4 avg / max / errors | Cam→vision 2→3 avg / max / errors | Jitter errors | CPU visionnode | Cores 0/1/2/3 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| A | 800x600, Undistort on (old-lens calibration) | 38.0 | 97.9 % | 1 frame | 6 / 9 | 4 | 17.4 / 41.8 ms / 6 | 8.9 / 81.2 ms / 8 | 659 (2.4 %) | 137 % | 54/69/82/37 % |
| B | 800x600, Undistort off | 40.0 | 97.5 % | 2 frames | 10 / 4 | 10 | 14.0 / 38.8 ms / 1 | 5.4 / 92.5 ms / 5 | 118 | 112 % | 45/68/57/29 % |
| C | 1456x1088, Undistort off | **14.2** | 100 % of processed frames | 0 frames | 0 / 1 | 4 | **41.1** / 61.6 ms / 2249 | 71.6 / 193 ms / 2034 | 5053 | 127 % (+ camera 87 %) | **100**/76/75/67 % |
| D | 1456x1088, Undistort off, **ROI tracking** | 22.8 | 99.7 % | 1 frame | 0 / 0 | 0 | **13.9** / 39.1 ms / 1 | 62.5 / 463 ms / 3930 | 6388 | 96 % (+ camera 92 %) | **100**/58/57/47 % |
| **E** | 1456x1088, Undistort off, ROI tracking, **NV21 grayscale**, margin 0.3 | **37.7** | **100 %** | 0 frames | 0 / 1 real | 0 | **13.0** / 21.7 ms / **0** | **5.7** / 116 ms / 14 | 958 | 109 % (+ camera **28 %**) | 68/73/66/72 % |
| E_v05_f3 | as E, **vmax 0.5**, **RoiSizeFactor 3** (+-96 px) | 37.7 | 100 % | 1 frame | 0 / 1 real (pause) | 1 (car 1 parked) | 11.3 / 47.9 ms / 154 | 9.1 / 268 ms / 14 | 884 | 92 % (+ camera 28 %) | 54/58/58/54 % |
| E_4cars_v03 | as E_v05_f3, **4 cars visible**, car 0 driving at vmax 0.3 | 32.3 | 99.8-100 % (all 4) | 4 frames (car 1) | 0 / - | 0 | **15.3** / 43.4 ms / 5 | 5.4 / 346 ms / 1055 | 3077 | 117 % (+ camera 39 %) | 63/69/62/63 % |
| **E_4cars_drive_v03** | as E_v05_f3, **all 4 cars driving**, vmax 0.3 | 30.6 | 99.9-100 % (all 4) | 1 frame | 0 / 1-3 per car (pauses) | 0 | **18.6** / 44.7 ms / 115 | 12.5 / 100 ms / 19 | 3086 | 124 % (+ camera 34 %) | 63/73/73/56 % |
| **E_4cars_drive_v03_cal** | as E_4cars_drive_v03, cars 1+2 RC-calibrated | 30.9 | 99.9-100 % (all 4) | 1 frame | 0 / - | 0 | **16.4** / 37.0 ms / **12** | 7.4 / 345 ms / 8 | 3238 | 116 % (+ camera 34 %) | 64/70/68/56 % |
| **E_4cars_drive_v05_cal** | as _v03_cal, **vmax 0.5** | 32.0 | 100 % (cars 0,1,3), 98.0 % (car 2) | 950 ms (car 2) | 0 / - | 0 | **15.8** / 29.3 ms / 12 | 6.1 / 103 ms / 131 | 1918 | 113 % | 64/70/70/60 % |
| **E3_4cars_roiv2_v03_ddsfix** | **ROI v2** (time-based ROI + adaptive tile), 4 cars driving, vmax 0.3, DDS fix | 39.6 | 100 % (all 4) | 1 frame | 0 / - | 0 | **6.1** / 34.0 ms / 4 | 7.6 / 61 ms / 1 | 737 | **63 %** (+ camera 26 %) | 55/51/46/51 % |
| E3_addcar3_v03 | ROI v2 + DDS fix, 4 cars, car 3 joins driving after 24 s (90 s run) | 39.2 | 99.9-100 % (all 4) | 1 frame | 0 / - | 0 | 6.0 / 63 ms / 33 | 6.8 / 341 ms / 16 | 1449 | - | - |

Notes run A: the full system is slower than the camera+vision-only baseline
of 2026-10-21 (13.8 ms vision, 39.8 fps), so A (not the baseline) is the
reference for B. Ghost IDs: "car 2" 3x (one at the position of frame marker 5),
"car 1" 1x on the car's path. Duplicates: car 0 found twice in one frame,
~1 cm apart. Xtigervnc (VNC live window) costs ~14 % CPU in all runs.

Notes run B: switching undistortion off (same full system) saved 3.4 ms
vision time per frame (17.4 -> 14.0 ms avg), 25 % CPU of the vision node
(137 -> 112 %), and the rate reached 40.0 msg/s. Detection of the moving car
stays the same (97.5 % vs 97.9 %, longest gap 2 frames = 50 ms). Ghost/wrong
IDs: 10 single frames (car 3 6x, car 1 3x, car 2 1x), mostly on car 0's path,
i.e. car 0's marker read with a wrong ID; this also happened in A (4x), so it
is not caused by switching undistortion off. WiFi was blocked (rfkill) for
run B after the WiFi driver hung twice; run A was without the block.
Answer to supervisor step 1: yes, moving cars are still detected at 800x600
without undistortion (measured, vmax 0.3).

Notes run C: at 1456x1088 the full-image pipeline is too slow for 40 fps.
Vision processing takes 41.1 ms on average (limit 25 ms, 2249 deadline
errors), so the vision node publishes only 14.2 msg/s; the other frames are
skipped and the remaining ones wait in the queue (camera->vision 71.6 ms avg).
camera_node needs 87 % CPU (3.3x more pixels) and core 0 (camera, locate,
car 0 control) is at 100 %. The car is still found in every processed frame,
but with 14 positions/s and ~70-110 ms delay the car control degrades
(observed by Mark: the car moves in pulses, not smoothly); the
driven path is irregular and wider and the car covered only 7.2 m in 60 s
(A/B: 17-18 m). Calibration: nominal camera_info (not calibrated), only
needed so that the vision node starts.
Answer to supervisor step 2: the car marker is still detected at 1456x1088,
but the system cannot keep 40 fps with full-image search (measured), so
moving cars are tracked only at ~14 Hz. This motivates ROI tracking (run D).

Notes run D (ROI tracking, new code in RoiTracker.hpp): vision processing
drops from 41.1 ms (C) to 13.9 ms with only 1 deadline error, i.e. ROI tracking
solves the vision-node problem. Car 0 detected in 99.7 % of frames, no ghost
or wrong IDs, no duplicates, no jumps (the confirmation and on-track filters
work). The driven path is much cleaner than in C, distance 10.1 m (C: 7.2 m,
A/B: 17-18 m); observed by Mark: smoother than C but not as smooth as A/B.
The rate is still only 22.8 msg/s because the images reach the
vision node only at ~24 Hz and late (camera->vision 62.5 ms avg): camera_node
needs 92 % CPU on core 0, which also runs locate, car 0 control and rc
(core 0 at 100 %). Next bottleneck: image transport/size (6.3 MB per frame
in XBGR8888) -> composition (zero copy) or a smaller pixel format.

Notes run E (camera format NV21, the vision node uses the Y plane as
grayscale image, 2.4 MB instead of 6.3 MB per frame): camera_node drops from
92 % to 28 % CPU and camera->vision delay from 62.5 ms to 5.7 ms (like run B
at 800x600). Vision processing 13.0 ms, 0 deadline errors. 37.7 msg/s, car 0
detected in 100 % of frames, distance 16.7 m (A/B: 17-18 m), clean path.
First NV21 attempt with default ArUco settings: standing car found only in
72 % of frames (bit reading of the 6-px marker cells); fixed with
perspectiveRemoveIgnoredMarginPerCell = 0.3 (new parameter ArucoMarginPerCell),
measured 60/60 on live frames. R8 (pure grayscale) is not possible: libcamera
replaces it with raw Bayer SBGGR16. The car battery was recharged before E
(C and D may have been affected by a low battery). Xtigervnc (live window
over VNC) needs ~47 % CPU at 1456x1088.
Answer: at 1456x1088 with ROI tracking + grayscale (NV21) the system runs
close to 40 fps with moving cars, i.e. as well as 800x600 (measured, vmax 0.3).

Notes run E_v05_f3 (2026-10-26, higher speed + calculated ROI size): car 0
at vmax 0.5 (measured median 0.38 m/s, average 0.34 m/s, 20.3 m in 60 s)
detected in 100 % of frames, longest gap 1 frame, with the smaller ROI
(+-96 px, calculated minimum for 0.68 m/s +-94 px). Vision processing 11.3 ms
avg (E: 13.0). 154 deadline errors (E: 0) and three pauses of the whole
message flow (one ~250 ms, two ~90 ms), not caused by the ROI: the car was
found in the next message (Mark: runs well but sometimes slows down,
probably at these pauses or in the curves). Cause of the pauses open (seen also in
CpJitterMon max 0.38 s).

Notes run E_4cars_v03 (2026-10-26): 4 cars in view (cars 1-3 not radio-paired,
standing or moved by hand), car 0 driving at vmax 0.3. All 4 cars detected in
99.8-100 % of frames (longest gap 100 ms, car 1), 0 wrong IDs. Vision
processing 15.3 ms avg with 4 ROIs + tile (1 car: 11.3-13.0 ms), i.e. about
+0.8-1.3 ms per additional car (measured), well below 25 ms. The rate (32.3
msg/s) is limited by pauses in the message flow (camera->vision max 346 ms,
1055 errors), not by the vision processing.

Notes run E_4cars_drive_v03 (2026-10-27, after pairing cars 1-3): all 4 cars
driving at vmax 0.3. All detected in 99.9-100 % of frames, 0 wrong IDs, 0
duplicates, also when two cars came within 31 mm of each other (overlapping
ROIs). Prediction error max 72 px < ROI half size 96 px (ROI size confirmed
with 4 moving cars). Vision processing 18.6 ms avg (1 car 11-13 ms), still
below 25 ms on average, but 115 frames (~6 %) exceeded 25 ms (max 44.7 ms).
30.6 msg/s.

Notes run E_4cars_drive_v03_cal (2026-10-27, cars 1 and 2 RC-calibrated, car 3
not): all 4 detected 99.9-100 %, 0 wrong IDs. Vision 16.4 ms avg, only 12
deadline errors (before: 115). The cars drove further (13.8/21.0/16.9/18.9 m
vs 11.5/17.9/12.0/18.1 m); car 2 no longer almost stops (5 % speed 0.04 ->
0.14 m/s). The speed variation of cars 1-3 stays ~2x that of car 0 (std
0.08-0.10 vs 0.04 m/s) -> controller difference (cars 1-3: mbmadctrl), not
vision. A first attempt was invalid: car 0's controller DDS thread spun
(RT priority) and froze the system (11 msg/s, no car inputs delivered).

Notes run E_4cars_drive_v05_cal (2026-10-27, 4 cars at vmax 0.5): cars 0, 1,
3 detected 100 %, prediction error max 31-36 px < ROI 96 px (ROI size
confirmed with 4 fast cars). Vision 15.8 ms avg, max 29.3 ms, 12 deadline
errors. Car 2: 98.0 %, one 950 ms gap at the track edge (s2 = 0) and
reappeared 28 cm away -> most likely left the track / was put back (to be
confirmed by Mark), not a vision problem. 0 wrong IDs.

Notes run E3_4cars_roiv2_v03_ddsfix (2026-11-11): ROI v2 with all 4 cars
driving. Vision processing 6.1 ms avg (ROI v1, same scenario: 16.4 ms) ->
-63 %, vision node CPU 63 % (before 116 %), 39.6 msg/s, all 4 cars detected
100 %, 0 wrong IDs. The cars drove 17.4 / 23.6 / 20.5 / 22.8 m in 60 s (the
longest distances so far). Run with the Fast DDS thread-priority fix (see
CLAUDE.md); without it, 2 of 3 starts that day froze.

Notes run E3_addcar3_v03 (2026-11-11): cars 0-2 driving; car 3 stood on the
track and started driving at t = 24 s (send_maneuver --carid 3). All 4 cars
tracked 99.9-100 % over 90 s, distances 22.7 / 32.9 / 26.9 / 24.0 m. The
moment a NEW car is placed on the track was not captured (car 3 was already
on the track when the recording started) -> repeat if needed.
