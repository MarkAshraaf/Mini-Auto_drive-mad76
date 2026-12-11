# Small car marker (21 mm) on the ceiling camera – detection improvement (2026-12-07)

Mark Aziz, bachelor thesis MAD76 (Prof. Tränkle, U. Ingelfinger). All numbers are **measured** unless marked *calc*.

## 1. Problem

- Setup: two-Pi system, camera + vision on `madp02cam` (ceiling, about 2.55 m above the floor), control on `madp02`.
  Raspberry Pi GS camera IMX296, 1456x1088, 40 fps (FrameDurationLimits 25000, unchanged), NV21 grayscale (Y plane),
  exposure 3500 µs, gain 6.0, ROI tracking (RoiSizeFactor 3, ±96 px), ArucoMarginPerCell 0.3.
- Projected track G (2.10 x 1.55 m area, frame markers 4/7/5/6 at s1 0.10/2.00, s2 0.11/1.44 m).
- Car marker 21 mm (agreed with the supervisors: do not enlarge). At the ceiling: about 682 px/m,
  marker about 14 px, one bit cell about **2.7–2.9 px** (*calc*: 21 mm x 682 px/m = 14.3 px, divided by 5 cells =
  3 bits + 2 border cells).
- Symptom: the moving car was often lost (G1 this morning: 69.8 % found, longest gap 1.45 s), so locate reported
  prob 0, so the controller stopped the car ("car gets stuck").
- With the 24 mm marker the same system reached 93.7 % (track F, run R12, 2026-12-02).

## 2. Methodology

1. **Raw recording.** 558 raw Y frames (20 s) of car 0 driving track G with the 21 mm marker were recorded on madp02cam
   (`notes/scripts/record_raw_y.py`, `results/raw/G_21mm_1207/`) at the same time as the live run G1.
2. **Offline test, step 1** (`notes/scripts/offline_small_marker_test.py`): car 0 reference position from full-frame
   detection; then detection in a ±96 px crop around it (as the live ROI) with 5 detector variants.
   Result `offline/offline_results_step1.txt`:

   | Variant | Found | Wrong IDs | ms / ROI |
   |---|---|---|---|
   | A default (live) | 74.7 % | 27 | 0.82 |
   | B upscale x2 | 92.3 % | 15 | 2.16 |
   | C small threshold windows 3/15/4 | 80.8 % | 25 | 0.92 |
   | **D x2 + small windows** | **90.7 %** | **3** | 2.63 |
   | E upscale x3 | 92.5 % | 2 | 4.44 |

3. **Offline test, step 2 – why are the rest missed?** (`offline/miss_look.py`, `stage.py`, `sweep*.py`, `carDict.py`)
   - Brightness / contrast / sharpness of hit and miss frames are the same (patch mean 95.7 vs 89.9, contrast 183 vs 180).
   - Mosaic `offline/miss_mosaic.png`: the misses are mostly markers **rotated about 45°**.
   - Stage check: in **all 52** missed frames the marker square was found (it is in the rejected candidates),
     only the **bit reading** failed.
   - 11 more detector settings (pixel per cell, margin, error correction rate, threshold constant, cubic, x3):
     no variant above 91.2 % (results `offline/offline_results_step2_sweeps.txt`).
   - Root cause: the custom dictionary `generateCustomDictionary(8, 3)` has a minimum Hamming distance of **2**
     (car marker 0 vs frame marker 6), so OpenCV sets `maxCorrectionBits = 0`: one wrongly read bit out of 9 rejects
     the marker. The car markers 0–3 alone have a minimum distance of **3**, so 1 bit can be corrected safely
     between cars.
   - Car-only dictionary (ids 0–3, maxCorrectionBits 1, errorCorrectionRate 1.0) in the ROI: **95.9 %** found
     (offline, raw detector), 8 wrong IDs before the tracker.
4. **Implementation** (madp02cam, three launch arguments, all **off by default** = exactly the old behaviour).
5. **Equivalence check** (`code/check.cpp`): the old and the new `RoiTracker` were compiled standalone and run on the
   same 558 frames with the live parameters:

   | Setting | Car 0 published | Other IDs published |
   |---|---|---|
   | old code | 415 / 558 | 0 |
   | new code, default | 415 / 558, **output identical byte for byte** | 0 |
   | new, D | 505 / 558 (90.5 %) | 0 |
   | new, D + car dictionary | 532 / 558 (95.3 %) | 0 |

   Position difference D vs old (frames found by both): mean 0.15 px (about 0.2 mm), max 1 px.
6. **Live runs**, same conditions, one after the other (track G, car 0 only, 21 mm, vmax 0.3, exposure 3500 / gain 6,
   40 s each, recorded with `notes/scripts/record_full.py`, maps with `miss_analysis.py`).
   Only the vision launch arguments changed between the runs.

## 3. Changes (code in `code/`, diffs against the state before)

| Launch argument | Parameter | Default | What it does |
|---|---|---|---|
| `roi_scale` | RoiScale | 1.0 (off) | car ROIs are enlarged (cv::resize, linear) before detection; corners are mapped back with `x_src = (x_dst + 0.5) / s − 0.5` |
| `roi_small_thresh` | RoiSmallThresh | false | car ROIs use adaptive threshold windows 3/15/4 (own parameter copy) |
| `roi_car_dict` | RoiCarDict | false | car ROIs use a dictionary of the car markers 0..carMaxId with 1-bit error correction |
| `frame_marker_boxes` | FrameMarkerBoxes | true | display only: boxes "F4".."F7" around the frame markers in the live window (request U. Ingelfinger) |

- Only the **car ROIs** use the new options. The **tile search** (new/lost cars, whole image) and the **frame
  markers** (computeFrame at start) keep the original dictionary and parameters (0 bit errors) – so a new car can
  only be started by a strict detection.
- Files: `mbmadvisionaruco/src/RoiTracker.hpp`, `src/VisionNode.cpp`, `mbmad/launch/madpicam.launch` on madp02cam
  (branch highres, not committed). Rebuild: `colcon build --symlink-install --packages-select mbmadvisionaruco`.
- Backups in `~/src/mad-thesis/config/code_backups/` and `launch_backups/` on madp02cam:
  `*_before_roiscale_2026-12-07*` (original) and `*_before_cardict_2026-12-07*` (after step D), including the old
  `visionnode` binaries.

Command used for G4 (recommended setting):
```bash
ros2 launch mbmad madpicam.launch s1_min:=0.10 s1_max:=2.00 s2_min:=0.11 s2_max:=1.44 roi_scale:=2.0 roi_small_thresh:=true roi_car_dict:=true
```

## 4. Results – before and after (live, measured)

| | G1 old (morning) | **G2 old** | **G3 D** | **G4 D + car dict** |
|---|---|---|---|---|
| Launch arguments | – | – | scale 2, small thresh | + car dict |
| Car 0 found | 69.8 % | 37.8 % | 85.3 % | **94.7 %** |
| Longest gap | 58 fr (1.45 s) | 83 fr (2.08 s) | 5 fr (0.12 s) | **3 fr (0.07 s)** |
| Locate prob = 1 / = 0 | 36 % / 22 % | 11 % / 56 % | 55 % / 2 % | **83 % / 0 %** |
| Distance in 40 s | 4.70 m | 2.01 m | 6.94 m | **9.47 m** |
| Speed median / max | 0.15 / 0.57 m/s | 0.00 / 0.56 | 0.21 / 0.51 | 0.24 / 0.77 |
| Pedals mean (max 0.20) | 0.10 | 0.04 | 0.15 | 0.20 |
| Vision time cam→publish avg / p95 | 13.6 / 26.5 ms | 12.5 / 28.3 | 12.6 / 28.6 | 13.0 / 29.3 |
| Camera fps | 40.2 | 40.0 | 40.0 | 40.1 |
| Ghost / wrong IDs published | 3 (id 1) | 1 (id 1) | 0 | 0 |

Figures: `comparison_bars_G2_G3_G4.png`, `missmaps_G2_G3_G4.png`; run files in `results/runs/G1..G4_*`.

### Behaviour
- **Before (G2):** the car drove through the inner hairpins and got **stuck at (0.55, 0.78)** three times
  (gaps 2.1 / 2.1 / 1.5 s): marker lost → locate prob 0 → controller stops → the standing car at that angle
  is not read again. The old code also published single ghost "car 1" detections at frame marker 5 (2.00, 1.44).
- **D (G3):** full laps, no stopping; the remaining misses are on the top straight and in the hairpins (45° angles).
- **D + car dictionary (G4):** almost all misses gone, locate is sure 83 % of the time and never 0, the car drives
  with full pedal (0.20) and reaches up to 0.77 m/s; Mark: "absolutely better".
- **Cost:** no measurable change in vision time (12.5–13.0 ms avg), 40 fps kept, 0 deadline problem visible.

## 5. Limits and open points

- One car, 40 s per run, one track, one lighting. G1 and G2 differ (69.8 vs 37.8 %) partly because in G2 the car
  stood still at a bad spot, where every standing frame counts as a miss.
- **Ghost risk of the car dictionary:** with 1-bit correction a random square-like pattern inside a car ROI is
  read as some car about 10x more often (*calc*: 160 of 512 bit patterns vs 16 of 512). With 1 car no ghost was
  published (tracker's wrong-ID filter). **Must be tested with 4 cars close together.** Possible extra safety rule
  (not built): corrected readings may only confirm an already tracked car, never start a new one.
- In G4 the car reached 0.77 m/s (> 0.68 m/s used for the ROI size calculation) and drove wide at the top-left
  corner (s2 up to 1.36). The ROI still kept the car (longest gap 3 frames); the ROI calculation may need 0.8 m/s.
- About 6 % of the camera frames are skipped before the vision (late frames), same in all runs.
- Equivalence and offline tests use the recorded G1 frames; the live gain is consistent with them
  (offline 90.5 / 95.3 %, live 85.3 / 94.7 %).

## 6. Contents of this folder (everything needed for the thesis)

| Path | Content |
|---|---|
| `README.md` | this report |
| `comparison_bars_G2_G3_G4.png`, `missmaps_G2_G3_G4.png` | figures before/after |
| `runs/` | copies of all files of live runs G1–G4 (`*_vis.csv` vision, `*_loc.csv` locate, `*_inp.csv` car inputs, `*_ref.csv` controller reference, `*_full_summary.txt`, `*_missmap.png`, `*_console.txt`); originals in `results/runs/` |
| `offline/` | offline analysis scripts + outputs: step 1 (`offline_results_step1.txt`), step 2 sweeps/stage/car dictionary (`offline_results_step2_sweeps.txt`), mosaic of missed markers (`miss_mosaic.png`) |
| `equivalence_check/` | `check.cpp` (old vs new RoiTracker on recorded frames) and its outputs: `old.txt`, `new_s1.txt` (= default), `new_B.txt`, `new_D.txt`, `n2_default.txt`, `n2_D.txt`, `n2_Dcar.txt` (one line per frame: ids + marker centre in px) |
| `code/*.diff` | changes against the original (RoiTracker.hpp, VisionNode.cpp, madpicam.launch) |
| `code/full_files/` | complete changed files as used for G4 + `trackparams_G.yaml` |
| `logs/madp02cam`, `logs/madp02` | ROS logs of 2026-12-07 from both Pis (the vision log shows the active RoiScale / RoiSmallThresh / RoiCarDict per start) |
| `MANIFEST.md5` | md5 checksums of all files here |

Raw camera frames (1.4 GB, not in git): `results/raw/G_21mm_1207/` (`frames.u8` = 900 x 1088 x 1456 bytes memmap,
first 558 frames valid, rows with step 1472 -> read as in `notes/scripts/offline_small_marker_test.py`; `stamps.csv`,
`info.txt`). Identical copies on madp02 and madp02cam (md5 frames.u8 f49afbdd48e94db9e70543cc758c9d8d).
Scripts used for recording/analysis: `notes/scripts/record_raw_y.py`, `record_full.py`, `miss_analysis.py`,
`offline_small_marker_test.py`, `peek_car0.py`.

## 7. Frame marker boxes (request U. Ingelfinger), 2026-12-07

- `frame_marker_boxes` (default true): box + label F4..F7 around each frame marker in the live window, at the corner
  positions found during computeFrame at the vision start.
- First version showed only the start positions (covering a marker changed nothing, Mark). Therefore:
- `frame_marker_live` (default **true**, Mark's decision), param FrameMarkerLiveEveryN 8: every 8th frame a small
  search (box of 3x marker size, original dictionary + parameters) around each start position. Grayscale display:
  seen = box, not seen = box with a cross + "F<id> NOT SEEN" (colour display: green / red). Runs after the car
  outputs are published (no extra car latency); display only, the coordinate frame is not changed.
- Tested by Mark live: works (covered marker shown as NOT SEEN). RoiTracker unchanged (md5), so sections 4–5 stay valid.
- Diffs: `code/VisionNode_framelive.diff`, `code/madpicam_framelive.launch.diff`; full files in `code/full_files/`.
  Backups on madp02cam: `*before_framelive_2026-12-07*`.

## 8. Full speed, motion blur and exposure test (2026-12-09)

Car 0 RC motor calibration first (Mark, measured): stands still at pedals 0, starts at **+0.04 forward / -0.06 backward**,
steering good. Then car 0 at full speed (pedals at the 0.20 limit), track G, 21 mm, G4 vision options, 40 s per run.
Raw frames (20 s) recorded in parallel on madp02cam core 3 (`results/raw/G5_*`, `G6_*`).

| Run | Exposure / gain | Found | Longest gap | Locate prob=1 | Found at 0.4–0.5 m/s | Skipped before vision | Median speed |
|---|---|---|---|---|---|---|---|
| G5 | **3500 µs / 6.0** | **90.0 %** | 0.15 s | 71 % | 89.5 % | 122 / 1414 | 0.46 m/s |
| G6 | 2500 µs / 8.4 | 83.8 % | 0.25 s | 54 % | 81.9 % | 166 / 1421 | 0.44 m/s |

Detection vs speed (G5): 0.05–0.3 m/s 100 %, 0.3–0.4 92.3 %, 0.4–0.5 89.5 %, 0.5–0.6 69 % (26 frames only).

Motion blur measured in the raw frames (`offline/blur_measure.py`, results in `blur_2026-12-09/`): edge width = step /
steepest gradient over ±2.5 px at the midpoints of the 4 marker edges; motion blur = widest − narrowest edge.

| Raw set | Speed | Blur calc | Blur measured | Sharpest edge |
|---|---|---|---|---|
| G_21mm_1207 (3500 µs) | < 0.1 m/s | 0.09 px | 0.53 px | 1.33 px |
| G5 (3500 µs) | 0.45–0.6 m/s | 1.11 px | 0.53 px | 1.39 px |
| G6 (2500 µs) | 0.45–0.6 m/s | 0.76 px | 0.53 px | 1.41 px |

Findings: motion blur is small at these speeds (measured about +0.5 px, unchanged by the shorter exposure); the
limit is the cell size (≈ 2.6 px) together with the optical edge width (≈ 1.4 px). Higher gain (more noise) made
detection worse. **Decision (Mark): keep exposure 3500 µs / gain 6.0.** Values were set live only and restored.
Note: about 6–9 % of the camera frames are skipped before the vision (some frames > 25 ms); already with the old code.

## 9. Live window off, and calmer speed (2026-12-09)

New launch argument `display_image` (default true = as before; launch-file change only, backup
`launch_backups/madpicam_madp02cam_before_displayarg_2026-12-09.launch`). With `display_image:=false` the vision
does not draw the 1456x1088 window (every 4th frame) inside the detection loop.

| Run | Speed (vmax) | Window | Found | Longest gap | Locate prob=1 | Skipped before vision | Vision time avg / p95 / max | Pauses > 100 ms |
|---|---|---|---|---|---|---|---|---|
| G5 | full (0.5), median 0.46 m/s | on | 90.0 % | 0.15 s | 71 % | 122 / 1414 | 14.2 / 30.3 / 46.2 ms | 1 (1.5 s) |
| G7 | full (0.5), median 0.44 m/s | **off** | 89.5 % | 0.12 s | 68 % | **0 / 1600** | **10.9 / 12.0 / 14.1 ms** | 0 |
| G8 | 0.3, median 0.30 m/s (max 0.35) | **off** | **95.5 %** | **0.07 s** | **87 %** | **0 / 1600** | 10.8 / 12.1 / 20.4 ms | 0 |

Findings (measured): the live window caused all skipped frames and the long processing times; without it every
frame is processed within 25 ms (about 12 % more car positions per second). Detection per frame is unchanged by the
window; it depends mainly on speed (≈ 95 % at 0.3 m/s, ≈ 90 % at 0.45 m/s). In G8 the car drove calmly (pedals mean
0.08, max 0.12) after the RC recalibration of car 0, while in G4 the pedals sat at the 0.20 limit (up to 0.77 m/s).

Other events: the vision crashed once on 2026-12-09 15:47 (exit -6 after 14 min, window on, cause unknown, error text
not captured). One start: the controller ignored the first speed command (pedals 0.0); sending it again fixed it.
New printable markers without grid lines: `code/car_markers_21mm_ids0-3_nogrid.pdf` (bits from OpenCV, checked:
20/20 detected with correct IDs, black side 20.9 mm in a 300 dpi render). Next: repeat G8 with the fresh print.

## 10. Pedal jerks, and camera Sharpness / Contrast (2026-12-09, evening)

### 10.1 Why the car jerks (G4, G8, G9, G10; `offline/pedal_analysis.py`)
- 77–93 % of all pedal steps > 0.02 happen within 100 ms after a vision miss / locate prob < 1 (baseline: 14–18 %
  of all 100 ms windows contain a miss). Spread over the whole track (top straight, bottom, sides, hairpins).
- Average around a miss (G8, 59 misses): pedals 0.079 → **0.051** at the miss (−35 %) for ≈ 75 ms; locate prob
  0.95 → 0.72; locate speed 0.29 → 0.26 m/s afterwards.
- Code (read only): locate `mbmadlocate/src/Car.hpp:191` degrade(): prob −0.1 per missed frame and the speed
  filter (sgdiff) is reset; controller `mbmadcar/src/CarCtrlNode.cpp:278`: prob < 1 → EventLocationDegraded.
  So one missed frame = one short brake.
- Monday (G4) the pedals were saturated at 0.20 (std 0), so the dips were invisible; speed varied more
  (std 0.058 m/s vs 0.027 in G8). After the car 0 RC recalibration the controller works in its normal range.
- Window on increases the jerks (more skipped frames): pedal steps > 0.02 in 40 s: G8 (off) 92, G9 / G10 (on) 149 / 150.
- Fix options: fewer misses (vision, our scope); controller/locate tolerate a single missed frame (control code,
  Prof. Tränkle); "bridge" 1–2 missed frames with the tracker prediction in the vision (proposed, not built).

### 10.2 Camera Sharpness / Contrast (live `ros2 param set`, restored to 1.0 / 1.0 after each run)
All at vmax 0.3, window on, 40 s, track G, 21 mm, G4 vision options, exposure 3500 / gain 6.

| Run | Sharpness / Contrast | Found | Longest gap | Locate prob=1 | Wrong IDs | Skipped | Pedal steps > 0.02 |
|---|---|---|---|---|---|---|---|
| G11 ref | 1.0 / 1.0 | 95.8 % | 3 | 87 % | 0 | 118 | 145 |
| G11 S2 | 2.0 / 1.0 | 95.5 % | 3 | 86 % | 0 | 108 | 174 |
| G11 S4 | 4.0 / 1.0 | 95.5 % | 2 | 86 % | 0 | 76 | 158 |
| G11 C15 | 1.0 / 1.5 | 96.3 % | 2 | 88 % | 0 | 0 (!) | 100 |

Findings: Sharpness has no effect (the ISP sharpening works on structures larger than the ≈ 2.6 px bits).
Contrast 1.5: +0.5 %, within run-to-run variation; that run had 0 skipped frames (window probably not drawn /
VNC not viewed), so the lower pedal steps are not caused by the contrast. **Decision (Mark): not effective, keep
Sharpness 1.0 / Contrast 1.0.** No file changed by these tests.

### 10.3 State at the end of 2026-12-09
Camera: exposure 3500 µs, gain 6.0, Sharpness 1.0, Contrast 1.0 (launch defaults). Launch-file argument defaults
unchanged: roi_scale 1.0, roi_small_thresh false, roi_car_dict false, frame_marker_boxes true, frame_marker_live true,
display_image true. Car 0 RC motor: +0.04 forward / −0.06 backward. Recommended start command:
`ros2 launch mbmad madpicam.launch s1_min:=0.10 s1_max:=2.00 s2_min:=0.11 s2_max:=1.44 roi_scale:=2.0 roi_small_thresh:=true roi_car_dict:=true display_image:=false`

## 11. U. Ingelfinger's OpenCV suggestions + hardware test plan (2026-12-11)

### 11.1 Offline check (`offline/uwe_params_2026-12-11.py`, result `..._result.txt`; 558 car 0 ROI crops of 2026-12-07)
| Setting | Found | Square found | Wrong IDs | ms/ROI |
|---|---|---|---|---|
| live now: zoom x2, car dict, errorCorrectionRate 1.0 | 95.9 % | 100 % | 8 | 2.41 |
| errorCorrectionRate 0.8 | 90.7 % | 100 % | 1 | 2.35 |
| + minMarkerPerimeterRate 0.01 | 95.9 % | 100 % | 8 | 2.48 |
| + minDistanceToBorder 0 | 95.9 % | 100 % | 8 | 2.34 |
| + CORNER_REFINE_SUBPIX | 95.9 % | 100 % | 8 | 2.40 |
| zoom off, car dict, rate 1.0 | 95.3 % | 100 % | 25 | 0.87 |
| zoom off + minMarkerPerimeterRate 0.01 / 0.005 | 95.3 % | 100 % | 25 | 1.00 |
| zoom off + minDistanceToBorder 0 | 95.3 % | 100 % | 25 | 0.85 |

Notes: errorCorrectionRate 0.8 x maxCorrectionBits 1 = 0 bits corrected (= no correction; live equivalent G3 85.3 %
vs G4 94.7 %). minMarkerPerimeterRate is relative to the image given to detectMarkers: ROI ~192 px (x2 = 384),
tile 728 px -> limit ~5.5 px side vs marker ~13-14 px (calculated); only relevant for a full-frame search (not used
with ROI tracking). Wrong IDs offline = car 0 read as car 1-3 (1-bit correction of a 2-bit error); live 0 so far
because the tracker rejects another id on an existing track -> 4-car test decides rate 1.0 vs 0.8.
Uwe's observation "jolt at low speed, fine at high speed" fits section 10.1: a pedal dip of ~0.03 after a missed
frame falls below the motor start point (+0.04) only at low speed. Pedals never negative (no reverse braking).

### 11.2 Hardware test plan (Mark: offline numbers only count after a real run; window stays ON)
H0 reference | H1 zoom off (roi_scale:=1.0) | H2 4-car ghost test, roi_car_dict true/false | H3 jolt vs speed
(vmax 0.2/0.3/0.5) | H4 Uwe's OpenCV values live (set before starting the system) | H5 bridge 1-2 missed frames (optional).

### 11.3 H0 reference (measured, 2026-12-11, vmax 0.3, window on, zoom x2 + small thresh + car dict, 40 s)
| | H0 (12-11) | G11 ref (12-09, same settings) |
|---|---|---|
| Car 0 found | 93.8 % | 95.8 % |
| Longest gap | 3 frames | 3 frames |
| Locate prob = 1 | 81 % | 87 % |
| Wrong IDs | 0 | 0 |
| Skipped frames (window) | 50 | 118 |
| Pedal steps > 0.02 | 136 (79 % after locate prob<1) | 145 |
| Vision camera->publish avg / p95 / max | 11.8 / 23.6 / 42.5 ms | – |
Day-to-day difference ~2 % with identical settings -> always a fresh reference per day.
Stopped by Mark after H0; H1-H5 open.

### 11.4 H1-H4 (measured, 2026-12-11, track G, 21 mm, window ON, exposure 3500 / gain 6)
| Run | Setting | Car 0 found | Longest gap | Locate prob=1 | Wrong IDs | Pedals -> 0 | Pedal steps > 0.02 |
|---|---|---|---|---|---|---|---|
| H0 | reference (zoom x2, small thresh, car dict), vmax 0.3 | 93.8 % | 3 | 81 % | 0 | 4 | 136 |
| H1 | zoom off (roi_scale 1.0), vmax 0.3 | 94.8 % | 3 | 84 % | 0 | 7 | 153 |
| H2a | 4 cars (car 0 driving, 1-3 standing beside the lane), car dict ON, 28 s + 30 s | 96.1 / 95.0 % | 3 | 84-92 % | 0 | - | - |
| H2b | same, car dict OFF, 60 s | 89.4 % (car 3: 90.5 %) | 5 | 68 % | 0 | - | - |
| H3a | vmax 0.2 | 95.6 % | 4 | 86 % | 0 | 15 | 68 |
| H3b2 | vmax 0.5 (H3b invalid: vision crashed) | 93.1 % | 7 | 79 % | 0 | 1 | 254 |
| H4 | Uwe values in car ROIs: minMarkerPerimeterRate 0.01, SUBPIX, minDistanceToBorder 0, vmax 0.3 | 94.8 % | 3 | 84 % | 0 | 3 | 153 |

Findings:
- H1 / H4: no difference to H0 beyond run-to-run variation (±1-2 %). Mark felt H4 "worse"; numbers equal.
  H4 code (temporary) restored from backup (md5 3cd1fa8e..., rebuilt 18:36); test version kept in
  config/code_backups/RoiTracker_H4_test_version_2026-12-11.hpp.
- H2: 1-bit car dictionary +6 % for car 0 with 0 ghost IDs (limitation: cars 1-3 standing). Car 0's controller
  (mbmadcar Acc.hpp) treats standing cars as traffic: overtaking lane (reference shifted ~5 cm, 25-63 % of time) and
  stop behind car 3 placed on the lane. Car 0 and car 3 at ~4 cm both lost for ~1.1 s at the start (cause open).
- H3: jolt = low-speed effect. vmax 0.2: pedals at the motor start point 0.04 for 65 % of the time, 15 drops to 0,
  99 % of pedal steps after locate prob<1. vmax 0.5: 1 drop to 0, 42 % of steps after prob<1. Confirms Uwe's
  observation (jolt at low speed, fine at high speed).
- Where misses happen (`offline/miss_where_2026-12-11.py`, H0+H1+G8+G11ref, 6130 frames, 5.0 % missed):
  by marker angle to the image axes 0-9 deg 3.3 %, 9-18 4.2 %, 18-27 6.3 %, 27-36 8.8 %, 36-45 deg 12.0 %;
  worst areas = hairpins/corners (9-14 %), straights 0-3 %. Cause: 2.6 px bit cells cut diagonally by pixels.
- 2-bit correction (offline only, `offline/twobit_2026-12-11*`): +0.7 % found, wrong IDs 8 -> 22, 82 % of random
  9-bit patterns accepted as a car, frame markers 6/7 only 2 bits from a car -> not used.
- Vision crash #2: 18:21:35, exit -6 (abort), ~4 min after start, window on, while switching to vmax 0.5. No
  memory/power/kernel problem, error text only in the terminal (not captured). Tiny ROI images ruled out offline.
  Next time: `ulimit -c unlimited` + `... 2>&1 | tee vision_<date>.log` to capture text and core dump.
- Next proposed: "read with the known ID" (accept a rejected square at the predicted place/size/angle within
  2 bits of the tracked car's code, only that one code; safeguards: position gate ~1.5 cm, max 3 in a row, off
  when two tracked cars < 5 cm, ignore frame-marker positions) -> offline test first; bridging of 1-3 missed frames.

### 11.5 "Read with the known ID" and the real reason for the misses (offline, 2026-12-11)
Data: 558 car 0 ROI crops of 2026-12-07 (zoom x2, small thresh, car dict 1-bit = live; 95.9 % read, 23 misses).
Scripts + results: `offline/knownid_*`, `mindist_*`, `paper_square_*`, `knownid_paper_2026-12-11_results.txt`,
figure `offline/misses_look_2026-12-11.png`.
- Known-ID on the rejected squares (gate 10 px, size, angle, <= 2 bits to car 0 and closer than cars 1-3):
  only 3 of 23 misses recovered (96.4 %); 0 false accepts.
- Diagnosis: in 21 of 23 misses the square near the car is 1.6x the marker with an all-white border = the WHITE
  PAPER EDGE of the sticker on the dark roof. The marker's own black border (1 bit, ~2.6 px) is NOT found: at ~45 deg
  the white bits blur into it, the black ring is broken, no closed contour. CORRECTION: earlier "the square is always
  found" was the paper square, not the marker border. minMarkerDistanceRate 0.05 -> 0.001 does not change it
  (95.9-96.2 %).
- NEW METHOD "read through the paper square": paper square is always found; marker/paper perimeter ratio measured
  0.624 (n=184, p5 0.597, p95 0.640). Shrink the paper square by 0.624 around its centre -> marker corners -> read
  bits -> known-ID check (gate 10 px, size, angle +-30 deg, border black, closer to car 0 than to cars 1-3).
  | max bits | recovered | total read | recovered > 5 px from interpolated position | false accepts empty track | frame markers 4-7 |
  |---|---|---|---|---|---|
  | 1 | 18 of 23 | 99.1 % | 2 (6.1 / 5.8 px) | 0 of 558 | 0 of 4 x 112 |
  | 2 | 20 of 23 | 99.5 % | 2 | 0 of 558 | 0 |
  Sanity on hit frames: paper method also reads car 0 in 174/182 (1 bit) and 179/182 (2 bits).
- Open before building: test with cars close together (raw frames needed), live test as a launch argument.
