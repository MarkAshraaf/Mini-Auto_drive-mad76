# Features developed (for presentation and thesis)
Every feature: problem -> idea -> implementation -> measured effect. Keep updated.

## 1. Undistortion switched off
- Problem: full-image undistortion (cv::remap) costs time; the old-lens calibration no longer fits the new lens.
- Idea: Fujinon lens has low distortion; track coordinates come from the frame-marker homography anyway.
- Implementation: launch parameter Undistort=false. Supervisor: calibration not needed (2026-10-27).
- Effect (measured, A -> B): vision 17.4 -> 14.0 ms, CPU 137 -> 112 %, 38 -> 40 msg/s, detection unchanged.

## 2. ROI tracking (RoiTracker.hpp, new)
- Problem: at 1456x1088 the full-image ArUco search takes ~41 ms > 25 ms -> 14 positions/s, car drives in pulses (run C).
- Idea: search only a box around each car's predicted position; one quarter of the image per frame for new/lost cars.
- Implementation: RoiTracker.hpp, parameters RoiTracking, RoiSizeFactor, RoiTileGrid, RoiConfirmFrames.
- Effect (measured, C -> D): vision 41.1 -> 13.9 ms, deadline errors 2249 -> 1.

## 3. Wrong-ID filter (part of RoiTracker)
- Problem: single-frame wrong/ghost IDs (4-10 per minute in runs A-C).
- Implementation: new IDs confirmed after 2 detections; new ID on top of a tracked car rejected; duplicates -> closest to prediction; matching by marker ID.
- Effect (measured): 0 wrong IDs in all ROI runs, incl. 4 moving cars 31 mm apart.

## 4. ROI size from maximum speed (calculation + test)
- Calculation: 0.68 m/s -> 26 px/frame; ROI covers only the prediction error: minimum +-94 px; chosen +-96 px (RoiSizeFactor 3). File roi_size_calculation.md.
- Test (measured): 0.5 m/s 1 car and 4 cars: 100 % detection, prediction error max 36 px.

## 5. Grayscale camera image (NV21 luma plane)
- Problem: colour frame 6.3 MB copied 40x/s -> camera node 92 % CPU, delay 62 ms, 23 msg/s (run D).
- Idea: ArUco needs grayscale only; NV21 contains the full-resolution grayscale (Y) plane, 2.4 MB/frame.
- Implementation: camera format NV21; VisionNode uses the Y plane; colour still supported. R8 not possible (libcamera gives raw Bayer).
- Effect (measured, D -> E): camera node 92 -> 28 % CPU, delay 62.5 -> 5.7 ms, 22.8 -> 37.7 msg/s.

## 6. ArUco bit-reading margin (ArucoMarginPerCell)
- Problem: in grayscale the 6-px marker cells were misread: standing car found in 72 % of frames.
- Implementation: perspectiveRemoveIgnoredMarginPerCell 0.13 -> 0.3 as node parameter.
- Effect (measured): 60/60 frames, frame markers unchanged.

## 7. Time-based ROI for lost frames (2026-10-27)
- Problem (supervisor): up to 10 frames can be lost; pauses of 90-370 ms measured. The ROI counted processed frames, so after a pause the box was too small and in the wrong place -> car found only after the tile search (up to 100 ms more).
- Idea: prediction and box size from the camera timestamps: box grows with the distance a car can drive at max speed (0.68 m/s) in the elapsed time; back to normal when found. Cap +-300 px; track deleted after 0.5 s.
- Implementation: RoiTracker.hpp v2, parameters RoiVMax, RoiMaxHalfSize, RoiMaxLostTime. Calculation: lost_frames_roi_calculation.md.
- Test switch TestDropEvery / TestDropCount exists (off); not used (Mark). Effect: check after real pauses in normal runs.

## 8. Adaptive tile search (2026-10-27)
- Problem: the tile search (~8 ms) is the most expensive part of a frame, but only needed for new/lost cars.
- Idea: when all expected cars are tracked, search a tile only every N-th frame; otherwise every frame.
- Implementation: parameters RoiExpectedCars (4), RoiTileEveryN (10).
- Effect (measured, 4 cars driving, run E3_4cars_roiv2_v03_ddsfix vs E_4cars_drive_v03_cal): vision 16.4 -> 6.1 ms avg, CPU 116 -> 63 %, 39.6 msg/s, 100 % detection.

## 9. Clearer live display
- Tile grid, active tile with label, ROIs visible in grayscale (white) and colour (green).
- Note: the window shows every 4th frame, so with 4 tiles it always showed the same tile.

## 10. DDS thread priority fix (2026-11-11)
- Problem: the Pi froze repeatedly at start-up (2 of 3 starts on 11 Nov): Fast DDS thread "dds.asyn" in a car controller spins at real-time priority 90 (inherited because main() sets SCHED_FIFO 90 before the ROS node is created) -> RT throttling, rc node/camera/vision starved (remotes not powered, cars flashing, vision crash).
- Fix: Fast DDS XML profile (config/fastdds_threads.xml) sets the DDS background threads (sender, timer, reception) to normal priority; activated by FASTRTPS_DEFAULT_PROFILES_FILE; no code change.
- Effect (measured): dds.asyn/dds.ev threads at normal priority in all controllers, control loops stay real-time; first start with the fix ran without freeze, all 4 cars drove.

## Findings (not features, but important for the thesis)
- System freezes: Fast DDS thread "dds.asyn" in the car controllers spins at real-time priority 90 (inherited) -> "RT throttling", ROS hangs. Seen in mbmadctrl and mbmadcar controllers. Fix idea: Fast DDS XML thread settings (not applied).
- Cars 1-3 had to be paired (lesson B) and RC-calibrated; remote positions found by switching GPIO power pins one by one.
- Speed variation of cars 1-3 ~2x car 0: different controller (mbmadctrl vs mbmadcar), not vision.
- Ceiling: keep 21 mm markers (supervisor); test on the ceiling, if it fails another camera. New RPi ordered.
