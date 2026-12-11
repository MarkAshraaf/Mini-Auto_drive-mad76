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
