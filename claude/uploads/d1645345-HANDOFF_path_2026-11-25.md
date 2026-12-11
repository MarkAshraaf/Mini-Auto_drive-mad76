# MAD76 thesis: handoff 25 Nov 2026, PATH part (phase 2: track E -> track F)

Author: Mark (with Claude Code on madp02). Paste or `@`-reference this file in a new chat,
together with the files in this folder.
**Rules for any assistant:** Mark wants to do the steps himself. Explain step by step, check his
work, build files only when asked. Ask before editing files or running git commands that change
state. Separate calculated values (calc) from measured ones (measured). Nothing in this file was
driven on the real track yet: all numbers are calc (from the YAML files / MATLAB code).

---

## 1. Context in short
- MAD76 (Prof. F. Traenkle, HHN, lab U. Ingelfinger): 1:76 RC cars, ArUco markers, ceiling camera,
  ROS 2 Jazzy on Raspberry Pi 5 `madp02`, repo `~/src/mad2` (branch `highres`), thesis repo
  `~/src/mad-thesis`.
- Mark's phases: 1) ceiling camera (two RPis) with the old cars, 2) **bigger track with clothoids
  (track E, projector) <- this file**, 3) old cars on the new track, 4) new car HPI nano-TTR 1:64,
  5) new car on the new track. Phase 2 was about 80 % on 20 Nov (estimate).
- Track E (Mark's design): 4 hairpins (alternating directions), width 18 cm, floor 2.10 x 1.55 m,
  clockwise, made in MATLAB with `drivingScenario` + `road(...)` (clothoids), written to
  `trackparams_E.yaml` (392 points per curve). Frame markers (not applied yet, visionnode block of
  madpicam.launch): `FrameMarkersId [4,7,5,6]`, `S1 [0.04,2.06,2.06,0.04]`, `S2 [0.04,0.04,1.51,1.51]`.

## 2. How the clothoid track reaches the controller (code read)
```
MATLAB: clothoid road -> curbs as dense points (roadBoundaries) -> points every ~2 cm -> YAML
Pi:     TrackNode.py (mbmadvisionaruco/scripts/TrackNode.py:117-141, service /mad/get_waypoints)
        -> CubicSpline(arc length, points, periodic) -> resample at equal steps (same point count)
        -> new CubicSpline -> spline coefficients (breaks, spline_coefs1/2) to the controller
mbmadcar: CarCtrlNode.cpp:227 builds Spline from the message, path controller follows it
```
- The clothoids themselves never reach the Pi, only points. The spline through points every ~2 cm
  follows the clothoid very closely (estimate).
- Which line the car follows: `send_maneuver.py --alpha` (default -1 = `sopt`).
  alpha 0..1: `s = sr*(1-alpha) + sl*alpha`, POINT BY POINT -> sl and sr need the same number of
  points, and sl(i) must face sr(i), otherwise lane lines leave the middle of the road.
- `CubicSpline` needs strictly increasing arc length -> **repeated points crash the service**.
- YAML key order does not matter for TrackNode (ROS parameters are read by name).

## 3. Measured from the YAML files (calc from files)
Old MAD76 track (`mbmadvisionaruco/data/trackparams.yaml`, the professor's):
| Curve | Points | Step | Length |
|---|---|---|---|
| sopt | 78 | 2.0 cm (20.0-20.2 mm) | 1.55 m |
| sl | 100 | ~2.4 cm (22.7-25.7 mm) | 2.42 m |
| sr | 100 | ~1.5 cm (14.0-16.3 mm) | 1.44 m |
- sl and sr: same count, each evenly spaced along its own length; sopt own count. No repeats.
- Rung sl(i)-sr(i): 13.7-29.1 cm (lane ~14 cm); slide along the track max 22 cm, mean 8.4 cm.

Track E (`trackparams_E.yaml`, nearest-point pairing in step 5 of track_E_full.m):
| Curve | Points | Step min / mean / max | Repeats (step 0) | Steps > 3 cm | Length |
|---|---|---|---|---|---|
| sl | 392 | 1.88 / 2.0 / 2.0 cm | 0 | 0 | 7.82 m |
| sr | 392 | 0 / 1.71 / 9.2 cm | **56** | 25 | 6.68 m |
| sopt | 392 | 1.0 / 1.85 / 5.6 cm | 0 | 25 | 7.25 m |
- Cause: each outer point takes the CLOSEST inner point; inner curb is shorter -> same point
  picked several times in hairpins (repeats), then jumps (gaps). sopt = (sl+sr)/2 inherits it.
- Effect: default run (alpha -1, sopt) works but the spline in hairpins follows up to 5.6 cm gaps;
  `--alpha 0` (pure sr) makes TrackNode fail (repeats).
- Also open in track_E_full.m: `drivingScenarioDesigner(scenario)` (line 161) is active although
  the old handoff said commented; start line in the image ~x 0.57 m vs 0.54 m in the handoff.

## 4. The three pairing methods compared (calc, track E data)
| | Professor's file | Mark's idea (each curb evenly spaced, same count) | Claude's idea = agreed (straight across from sopt) |
|---|---|---|---|
| sopt | own count, 2 cm | 2 cm even | 2 cm even |
| sl / sr steps | constant per curb | constant per curb | change with the curve (~0.8-3.2 cm), no repeats |
| Rung sl(i)-sr(i) | 13.7-29.1 cm | **17.9-56.6 cm** (mean 26.8; 151 of 392 > 25 cm) | **18.0 cm everywhere** |
| Slide along track | max 22 cm, mean 8.4 | **max 51 cm, mean 13.8; 293 of 392 > 5 cm** | 0 |
| Lane alpha 0.5 | ~ok (small oval) | comes 0.4 cm close to a curb in hairpins | exactly on sopt |
- Why Mark's idea fails on track E but not on the professor's track: track E turns both ways, so the
  inner curb switches sides and the index pairing drifts up to ~half a metre.
- Mark's idea is fine only if we always drive with alpha -1 (sopt); then note this limit in the thesis.
- **Decision (Mark, 25 Nov): use the straight-across method -> track F.**

## 5. The agreed method (track F)
1. Centre line: outer curb from `roadBoundaries` resampled every 5 mm, direction T (gradient),
   moved half a width (9 cm) to the car's right `[T(:,2), -T(:,1)]` (clockwise: right = inside).
   The road stays 18 cm wide: this only FINDS the middle.
2. sopt: centre line cut into equal ~2 cm pieces (`n = round(L/0.02)`, `linspace`), pchip interp,
   last point = first (periodic spline needs it).
3. Direction T at each sopt point (joint: `sopt(2)-sopt(end-1)`), Nr = unit vector to the right.
4. `sl = sopt - 0.09*Nr`, `sr = sopt + 0.09*Nr`. Same count for all three, every rung 18 cm.
- Step rule (calc): outside curb step = 2 cm x (R+9)/R, inside = 2 cm x (R-9)/R, R = centre radius.
  On straights all 2 cm. Sides swap between left and right turns.
- Limit: every centre radius must be > 9 cm (half width), else the inside curb folds.
  Track E smallest centre radius ~16.5 cm (calc) -> OK (inside radius 7.5 cm, inside step ~0.9 cm).
  For future tracks keep R >= ~12 cm.
- Expected point count ~363 (7.25 m / 2 cm, calc). Start stays at ~(0.56, 1.30) m on sopt.

## 6. File track_F_full.m (in this folder and `~/src/mad-thesis/notes/trackgen/`)
Exactly track_E_full.m except:
- Lines 1-3, 8-9: name Track F, `YAMLNAME = 'trackparams_F.yaml'`.
- Steps 4 + 5: the new method (section 5 above).
- Step 6: ONE line `writeYaml(YAMLNAME, TRACKNAME, sl, sr, sopt);` with the note "put % at the
  start of this line if you do NOT want a new yaml file". The yaml goes into the SAME folder as the
  .m file (`mfilename('fullpath')`, falls back to `pwd` when run section by section).
  **YAML order: sl1, sl2, sr1, sr2, sopt1, sopt2.**
- Step 7: one extra line prints the step sizes of sopt / sl / sr.
- End of file: local function `writeYaml` (needs MATLAB R2016b or newer).
- `drivingScenarioDesigner(scenario)` stays active, as in track E (Mark uses it on his laptop).
- NOT run yet (no MATLAB on the Pi). Mark runs it on his laptop.
Expected after Run: width min 18.0 / max 18.0 cm; sopt steps 2.00-2.00 cm; First = last point 1;
area negative (clockwise); rungs straight across in the hairpins; red curb on the car's left.
(An older version with E/F side-by-side checks + WRITE_YAML flag existed; Mark asked for the simpler
"exactly like E" version instead.)

## 7. Open points (path part)
1. Run track_F_full.m on the laptop, check the printed numbers, then create `trackparams_F.yaml`.
2. Supervisor OK for the track (E/F shape) + the pairing method.
3. Copy trackparams_F.yaml to the Pi and test TrackNode (`/mad/get_waypoints`, also with
   `--alpha 0`, 0.5, 1) - no crash, lane lines in the middle (RViz markers).
4. Projector facts (model, resolution, mounting), print frame markers at 100 % and compare with a car marker.
5. Apply frame marker params for the new floor (with the ceiling camera, phase 1).
6. Start-line position (0.54 vs ~0.57 m, only lap counting).
7. Hard-coded sizes still for the small mat: `CarParameters.hpp` a1total 0.935 / a2total 0.490,
   `send_maneuver.py` TRACK_SIZE [0.8, 0.45] (from path_following_overview.md) - check for track F.
8. Cars 1-3 use the SAC controller trained on the small track (question for the professor).

## 8. Files in this folder (`~/src/mad-thesis/handoff/path_2026-11-25/`)
| File | What |
|---|---|
| `HANDOFF_path_2026-11-25.md` | this file |
| `track_E_full.m`, `trackparams_E.yaml` | Mark's track E (unchanged copies) |
| `track_F_full.m` | the new version (agreed method, yaml order sl, sr, sopt) |
| `pairing_comparison.png` | figure: professor / Mark's idea / Claude's idea, rungs + lane alpha 0.5 |
| `viz_pairing.py` | script that made the figure (`python3 viz_pairing.py <old yaml> <track E yaml>`) |
| `track_e_curb_pairing_page.html` | interactive page (steps 1-4, compare, lane lines, step sizes, limit); online: https://claude.ai/artifact/AGrgwcF79mB4EKtZHFEFTQ (private) |
Related older notes: `notes/path_following_overview.md`, `notes/trackgen/`, `handoff/HANDOFF_2026-11-20.md`.
