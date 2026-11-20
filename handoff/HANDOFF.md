# Handoff for a new chat – Mark Ashraf, bachelor thesis MAD76 perception
State: 26 October 2026. Read this file first; details are in the other files of this folder.

## Who and what
- Mark Ashraf (student), Hochschule Heilbronn. Supervisor Prof. Dr. Frank Tränkle; contact person in the lab Uwe Ingelfinger.
- Thesis: high-resolution computer vision for MAD76 (1:76 autonomous RC car racing). Scope: perception only (camera, lens, calibration, ArUco detection).
- Mark is new to ROS and Raspberry Pi: explain clearly, step by step. Always separate MEASURED results from CALCULATED estimates.
- NEXT GOAL: the kickoff presentation with Prof. Tränkle in the next days: what was done, the problems, and their solutions.

## System
- Raspberry Pi 5 (madp02), Raspberry Pi Global Shutter Camera (Sony IMX296, 1456x1088, 3.45 µm, global shutter).
- Lens changed from the RPi 6 mm wide-angle (strong barrel distortion) to Fujinon DF6HA-1B 6 mm (low distortion), f/4, exposure 2 ms, gain 6.0.
- Camera ~1.1 m above the track, not centred. Track: frame markers IDs 4-7 at 0.80 m x 0.45 m. Car markers 21 mm, custom ArUco dictionary (3x3 bits), car IDs 0-3.
- ROS 2 Jazzy. Pipeline: camera_ros (camera node) -> visionnode (ArUco, package mbmadvisionaruco) -> locate -> car control -> rc node -> 4 Turbo Racing remotes (via SPI/GPIO) -> cars.
- System rate fixed at 40 fps (25 ms per frame); must not be changed (the control sample time is derived from it).
- Start: `ros2 launch mbmad madpislfull.launch`; cars driven by `ros2 run mbmadcar send_maneuver.py --vmax 0.3`.

## Thesis tasks
1. Swap the lens. 2. Raise resolution 800x600 -> 1456x1088. 3. Mount the camera higher (ceiling). 4. Test whether the small markers are still detected and find where detection fails.

## Supervisor steps (email U. Ingelfinger, 22 Oct)
Main criterion: detection of MOVING cars. (1) Undistortion off, (2) 1456x1088, (3) theory: camera on the ceiling (bigger markers? enough resolution? two RPis?). Also: prepare the kickoff, find distributors for HPI nano TTR cars.

## What was done and measured (all values measured unless marked)
Each run: 60 s, car driving, record_run.py records every vision message; plus mbsafe timing diagnostics and CPU.

| Run | Setting | Vision msg/s (target 40) | Car detected | Vision processing avg (limit 25 ms) | Deadline errors | Camera->vision delay | Distance 60 s | Wrong IDs |
|---|---|---|---|---|---|---|---|---|
| A | 800x600 colour, undistortion on | 38.0 | 97.9 % | 17.4 ms | 6 | 8.9 ms | 17.0 m | 4 |
| B | 800x600 colour, undistortion off | 40.0 | 97.5 % | 14.0 ms | 1 | 5.4 ms | 18.0 m | 10 |
| C | 1456x1088 colour, full-image search | 14.2 | 100 %* | 41.1 ms | 2249 | 71.6 ms | 7.2 m (car pulsed) | 4 |
| D | 1456x1088 colour + ROI tracking | 22.8 | 99.7 % | 13.9 ms | 1 | 62.5 ms | 10.1 m | 0 |
| E | 1456x1088 grayscale NV21 + ROI | 37.7 | 100 % | 13.0 ms | 0 | 5.7 ms | 16.7 m | 0 |
| E_v05_f3 | as E, vmax 0.5, smaller ROI (+-96 px) | 37.7 | 100 % | 11.3 ms | 154 | 9.1 ms | 20.3 m | 0 |
| E_4cars_v03 | as E_v05_f3, 4 cars visible, car 0 driving | 32.3 | 99.8-100 % (all 4) | 15.3 ms | 5 | 5.4 ms (max 346) | 9.3 m | 0 |
(* of the few processed frames.) Speed 0.3 m/s unless noted.

## Problems and solutions (story for the presentation)
1. Undistortion off: no loss in detection, 3.4 ms and 25 % CPU saved (A -> B).
2. 1456x1088 with the original pipeline is too slow: full-image ArUco search 41 ms > 25 ms -> only 14 positions/s, 70-110 ms old -> the car drives in pulses (C).
3. Solution 1, ROI tracking (new file RoiTracker.hpp): search only a box around each car's predicted position + one quarter of the image per frame (round robin) for new/lost cars; new IDs accepted after 2 detections and not on top of another car (removes wrong IDs). Vision time 41 -> 14 ms (D).
4. New bottleneck: image transport. A colour frame is 6.3 MB (4 bytes/px), copied 40 times/s from camera_ros to the vision node -> camera node 92 % CPU, core 0 at 100 %, delay 62 ms (D).
5. Solution 2, grayscale image: camera format NV21; the vision node uses its luma (Y) plane = grayscale, 2.4 MB/frame. Camera node 92 -> 28 % CPU, delay 62 -> 5.7 ms, 37.7 msg/s (E). Needed one ArUco setting: ArucoMarginPerCell 0.3 (default 0.13), because the 6-px marker cells were misread in grayscale (72 % -> 100 % on a standing car). Pure gray format R8 is not possible (libcamera replaces it by raw Bayer).
6. Result: at 1456x1088 the system runs about as well as at 800x600.

## ROI size vs maximum speed (calculated from measured data; file roi_size_calculation.md)
- 21 mm marker = 32 px -> 0.656 mm/px. At 0.68 m/s (theoretical max) a car moves 17 mm = 26 px per frame.
- The ROI is centred on the predicted position, so it must only cover the prediction error: measured at 0.3 m/s 99 % < 12.6 px, max 29 px (skipped frames); scaled to 0.68 m/s: 99 % ~29 px, max ~66 px.
- Required half size = 16 px (half marker) + 12 px (ArUco border) + 66 px = 94 px. Chosen RoiSizeFactor 3 -> +-96 px. Confirmed by test E_v05_f3 at 0.5 m/s (100 % detection, longest gap 1 frame).
- Overlapping ROIs are no problem (matching by marker ID, duplicates resolved). The tile search costs more than all ROIs together.
- 4 cars: about +1 ms per extra car (11.3 -> 15.3 ms), measured.

## Ceiling mount (theory, calculated)
- Ceiling ~2.6 m, camera ~2.55 m, centred above the track; factor 2.34 vs today (~1.09 m).
- Same camera + 6 mm lens: field of view 2.13 x 1.60 m; 21 mm marker only ~14 px (cells ~2.7 px) -> not enough (today 32 px / 6.4 px cells works).
- Marker for 32 px at the ceiling: ~49 mm (2.34x side, 5.4x area) -> probably too big for 1:76 cars (roof size to be checked, also HPI nano TTR).
- Alternative (NOT chosen by Mark for now): 12 mm lens -> 1.07 x 0.80 m, marker ~29 px. Higher-resolution camera would need ~8 MP global shutter -> too much data for the Pi.
- Centred camera: marker-height (16.5 mm) parallax error max ~3 mm at the corners (today up to ~12 mm), a uniform scale that one factor can correct.
- Two RPis: if needed, split after the vision node (only car poses, ~4 kB/s, <1 ms); sending gray images would need ~510 Mbit/s. Clocks must be synchronised.
- Decision (Mark): camera and lens unchanged for now. Planned: "shrink simulation" (scale real frames down to find the minimum marker size in px).

## Open problems / findings
- System freezes: Fast DDS thread "dds.asyn.0.0" in an mbmadctrl car controller (car 1 or 2) spins at 100 % CPU with real-time priority 90 (inherited because main() sets SCHED_FIFO 90 before the ROS node is created). Kernel: "RT throttling activated"; new ROS programs then hang. Fix idea: DDS threads at normal priority (create node before setPrio, or Fast DDS XML). Reported to the professor (email drafted).
- Pauses of the vision message flow (90-350 ms) at higher speed / 4 cars -> car "sometimes slows down"; cause open.
- Cars 1-3 do not radio-connect (remotes ON, reboot done) -> pairing question; meeting with U. Ingelfinger requested. 4-car DRIVING test still open.
- Calibration of the new lens postponed; asked the supervisor whether it is needed at all (Mark thinks not).
- Questions sent to the supervisor (22 Oct): continue with grayscale in two nodes, or colour with one node (direct camera capture in the vision node)? Calibration needed?

## Files in this folder
- HANDOFF.md (this file), CLAUDE.md (full project memory and day-by-day log).
- results_README.md (all result tables and notes), 2026-10-22_test_report.pdf (report sent to the supervisor).
- roi_size_calculation.md, figures/ (charts and track plots of all runs), RoiTracker.hpp (ROI code), photos/ (lens).

## Suggested presentation outline
1. Task and setup (lens, camera, pipeline, 40 fps constraint). 2. Test method (record_run.py, moving cars, metrics). 3. Step 1 undistortion off. 4. Step 2 full resolution -> problem (pulsing car). 5. Solution ROI tracking (+ size calculation, wrong-ID filter). 6. Solution grayscale NV21 (+ margin parameter). 7. Results table + charts + track plots. 8. Higher speed and 4 cars. 9. Ceiling mount theory. 10. Open problems (freezes, pauses, pairing, calibration). 11. Next steps.
