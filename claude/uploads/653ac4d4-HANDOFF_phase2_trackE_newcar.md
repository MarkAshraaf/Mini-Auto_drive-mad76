# MAD76 thesis: handoff for Claude Code (phase 2 track E, frame markers, new car)

State: 20 Nov 2026. Author: Mark (with Claude in the project thread). Paste or `@`-reference this file in Claude Code.
**Rule for any assistant:** Mark wants to do the thesis steps himself. Explain, guide and check; build files or code only when he asks for that specific output. Ask before editing files or running git commands.
**Legend:** (calc) = calculated, not measured · (code) = read from public modbas/mad76 source; mad2 may differ, check on the lab PC · (Mark) = Mark's decision or measurement · (datasheet) = manufacturer.

---

## 1. Thesis context (short)

- MAD76 = Mini-Auto-Drive (Prof. Frank Tränkle, HHN). 1:76 RC cars, ArUco markers on the roofs, ceiling camera (RPi 5 + IMX296 1456×1088, 3.45 µm pixels), ROS 2 Jazzy. Code: mad2 on the lab PC (`~/src/mad2`), upstream modbas/mad76.
- Mark's phases: 1) ceiling camera with the old cars (detection check) · **2) bigger track (clothoids)** ← this handoff · 3) old cars on the new track · 4) new car (one car, electronics + wiring) · 5) new car on the new track.
- Path approach (Mark's decision 17 Nov): a **fixed path** built from clothoids. The existing pipeline is kept: `trackparams.yaml` → TrackNode (`/mad/get_waypoints`) → `send_maneuver.py` → car 0 `PathController.hpp`. No online planner. The lectures (mb08/mb09) are reference only.

## 2. Track design history (phase 2)

| Track | Shape | Width | Floor | Key numbers | Status |
|---|---|---|---|---|---|
| oval / bean | generator `make_track.py` | 30 cm | 2.70×1.80 | lap 6.24 / 5.38 m | reference only (built unasked) |
| A | 4 hairpins | 30 cm | 2.70×1.80 | centre R 20 cm, very tight | dropped |
| B | 3 hairpins | 30 cm | 2.70×1.80 | R 35 cm | dropped |
| C | 4 hairpins | 22 cm | 2.70×1.80 | lap 9.14 m, R 22.5 cm | Mark liked it, but it is **bigger than the camera view** |
| D | 3 hairpins | 22 cm | 2.10×1.55 | R 28 cm, lap 5.83 m | alternative |
| **E** | **4 hairpins (same shape as C)** | **18 cm** | **2.10×1.55** | see §3 | **CHOSEN (Mark, 19 Nov)** |

Why a smaller floor: a camera at 2.55 m sees about **2.23 × 1.66 m** (calc, camera centred). A 2.70×1.80 m floor would need the camera at about 3.09 m (marker about 11.3 px, at the OpenCV limit).

## 3. Track E (chosen)

- Floor 2.10 × 1.55 m, origin bottom-left, x along the long side, driven **clockwise**.
- Width 18 cm, hairpin centre-line R = 17 cm, inner curb R ≈ 8 cm, clothoids 3 cm at the hairpin entry and exit.
- Lap (centre line) 7.26 m (Python) / 7.25 m (MATLAB). Margins: 9.4 cm (x) and 16.4 cm (y) from the outer curb to the floor edge (calc).
- Geometry in code: `segsA(Rc=0.25, Rh=0.17, Lch=0.03, Rb=0.17, Lm=0.30, leg1=0.50, Lcb=0.03)`, width 0.18.
- Mark's MATLAB check of `track_E_full.m` (all pass): 392 points per curve, signed area −1.302 (clockwise), lengths sl 7.82 / sr 6.68 / sopt 7.25 m, width 18.0 cm min/max, loop closed, x 0.094…2.006, y 0.164…1.386.

### trackparams format (code)
`/mad/track: ros__parameters: sl1 sl2 sopt1 sopt2 sr1 sr2` in metres, first point = last point, spacing about 2 cm (`xExtension = 7×0.02`).
- sl = the car's **left** curb, sr = the **right** curb (driving direction). In the left hairpins sl is the inner side.
- TrackNode lanes: (1−α)·sr + α·sl **point by point**, so sl[i] and sr[i] must be paired (opposite each other).
- sopt = (sl+sr)/2 for now (centre line); a racing line can come later.
- Keep the curbs in the YAML: TrackNode re-detects curbs from the image only if the file has none.

### MATLAB workflow (Mark's laptop, Automated Driving Toolbox)
- Use the ×100 scale (1 unit = 1 cm); otherwise the road is sampled too coarsely. Give `'Heading'` values, otherwise the straights come out wavy.
- `roadBoundaries` returns N×3 (x, y, z), so use `rb{1}(:,1:2)/100`.
- `track_E_full.m` builds the road, writes `trackparams_E.yaml`, checks it and plots it. The `drivingScenarioDesigner(scenario)` line is commented out; uncomment it to see the track in the app (app axes: X up, Y left).
- The MATLAB warning "Unexpected end-of-file … loadPrefs" is harmless (corrupt prefs file). If it persists, rename `matlabprefs.mat` in `prefdir`.

## 4. Projector + frame markers

- Mark plans to **project track E on the floor** with a projector (model, resolution and mount still unknown).
- Images: grey style `trackE_projector_*` and Turbo-Racing-mat colour style `trackE_color_*` (1920×1080, 4K 3840×2160, SVG, full-size PDF 2100×1550 mm). `_GUIDES` versions show the red floor frame, centre line and marker labels, **for set-up only**.
  - 1920×1080: floor fills the height, 1 px = 1.44 mm, floor = 1463×1080 px, black bars 228 px left and right.
- Projected marker spots are 60 mm white squares with a crosshair at each marker centre.

### Frame markers (code: VisionNode.cpp l.88–101, Frame.hpp)
- ROS params `FrameMarkersId / FrameMarkersS1 / FrameMarkersS2`, default `[4,7,5,6]` at (0,0), (0.80,0), (0.80,0.45), (0,0.45).
- The marker **centre** is used, averaged over 100 detections, then `cv::getPerspectiveTransform`. **All 4 markers must be visible.** carMaxId = min(frame IDs) − 1, so cars are 0–3.
- **Marker size does not matter for the coordinates** (only the centre is used; `markerLength = 0.021f` l.144 is unused). Bigger markers are detected more reliably.
- **Dictionary: `cv::aruco::generateCustomDictionary(8, 3)` (VisionNode.cpp l.52), border 1 bit.** It is NOT a predefined dictionary. Python equivalent: `cv2.aruco.extendDictionary(8, 3)`. OpenCV 4.10 and 5.1 give identical patterns (checked).
- New positions for E (4 cm inside each floor corner), placed **inside** the visionnode `<node>` block of `madpicam.launch`:
```xml
<param name="FrameMarkersId" value="[4, 7, 5, 6]"/>
<param name="FrameMarkersS1" value="[0.04, 2.06, 2.06, 0.04]"/>
<param name="FrameMarkersS2" value="[0.04, 0.04, 1.51, 1.51]"/>
```
  (In upstream madpicam.launch the commented example is outside the node block. Parameters only work inside it.)
- Printable sheet: `projector/frame_markers_4-7_40mm.pdf`, A4, 40 mm black marker + 10 mm white margin = 60 mm cut frame, 100 mm scale ruler. **Print at 100 %.** OpenCV detected IDs 4–7 correctly on the rendered page. To do: compare it with a real car marker (border style).
- 40 mm marker ≈ 26 px at 2.55 m; 21 mm ≈ 13.7 px (calc).

### Lab set-up steps (from TrackE_lab_plan.md)
1. Project the GUIDES image. Adjust zoom/keystone until the red frame measures 2.10 × 1.55 m and the diagonals are equal (2.61 m).
2. Stick the printed markers on the crosshairs. 3. Switch to the clean image. 4. Start vision and check that all 4 frame markers and the frame are found.
5. Accuracy: put a car on the projected centre line at 3–4 places and compare `/mad/locate/caroutputsext` with the design (target ≲ 1 cm).

### Perception risks to test (thesis)
1. Projector flicker (DLP) with 2 ms exposure: record 60 s and check brightness and detection rate per frame.
2. Projected light on the car markers lowers contrast: compare the detection rate with the projector on and off.
3. Keystone / lens distortion: step 5 above.
4. HeightCompensation (today `[0.000, 0.006, -0.006, 0.006]`): shift ≈ roof height × distance from the camera centre / camera height. Re-measure for the new height and floor.

## 5. Settings to change when track E is used (both scenarios)

1. `trackparams.yaml` → trackparams_E.yaml (**back up the old file first**).
2. `CarParameters.hpp`: `a1total = 2.10`, `a2total = 1.55` → rebuild.
3. `TRACK_SIZE` in `send_maneuver.py` / `send_maneuver_wait.py` (mad2; the _wait version is only on the Pi).
4. Frame marker params (§4). 5. ROI tracker params (marker px size changes with height). 6. HeightCompensation.
7. Start with vmax 0.3–0.4 m/s and overtaking off.
- **The controller code does not change**: feedforward atan(l·κ) and gains l/Tw² already use the parameters.
- Cars 1–3 use a neural (SAC) controller trained on the small track (hard-coded). On the new track, use car 0's controller (ask the supervisors).
- The start line in the image is at design x ≈ 0.54 m on the top straight. The first YAML point may differ; this only matters for lap counting.

## 6. New car (phase 4): HPI nano-TTR #160990, 1989 BMW M3 E30 Ravaglia, 1:64

| Parameter | Value | Source |
|---|---|---|
| Wheelbase l | **0.042 m** | datasheet (Mark chose it, 19 Nov). Own measurement 41.5 mm |
| size (L × W) | 73 × 32 mm → `{{ 73e-3F, 32e-3F }}` | datasheet, to confirm with a ruler |
| height | 24 mm | datasheet (needed for HeightCompensation, plus the marker) |
| center (centre rel. rear axle) | 0.021 m = l/2 (old car also used l/2) | calc, check |
| weight | 22 g running | datasheet |
| drive | 2WD rear-wheel drive, proportional "Real Steer" | datasheet |
| battery | 1S LiPo 58 mAh (3.6/3.85 V), USB-C, about 45 min | datasheet |
| radio | HPI MTX-400 2.4 GHz, 4 ch, trims/EPA/dual-rate, 4×AA | datasheet |
| deltaMax L/R | **to measure**: full-lock circle, rear-axle radius R, δ = atan(l/R) | – |
| adaptcw / adaptccw | rough now (drift with trim centred); exact later with the Pi | – |
| k, T, uTt, uMax, friction (uFrictionKd0/1) | **need the Pi** (step commands + camera) | – |
| top speed | rough: time over 1 m | – |

Old car for comparison (CarParameters.hpp): l 32.5 mm, size 49×22 mm, center 16.25 mm, deltaMax 22°, uMax 0.2, k 3.4, T 0.12, uTt 0.1, friction 0.04/0.15.
**Catch:** CarParameters.hpp is ONE compile-time set for all cars. Mixing old and new cars needs per-car parameters (a code change). Phase 4 is one car only, so this is OK for now.

### Open calculation exercises (given to Mark 19 Nov; answers not yet checked)
1. Steering needed on track E: δ = atan(l/R) for R = 0.17 m (centre) and about 0.125 m (inner lane α = 0.25). Compare with the measured deltaMax (about 30 % reserve).
2. Lane fit: 18 cm track → 9 cm lanes, 32 mm wide car. How much is free on each side?
3. Hairpin speed: v = √(a_lat·R), a_lat = 2 m/s² (planning value) for R 0.17 / 0.125.
4. HeightCompensation: shift ≈ h·d/H with h ≈ 24 mm (+ marker), d ≈ 1.0 / 0.7 m, H = 2.55 m.
5. Roof marker: 21 mm on a 32 mm roof, margin? Could a 25 mm marker fit, and how many px?

## 7. Open questions / to do

**Lab facts (Mark):** projector model, resolution, mount, throw distance · real ceiling and camera height · today's frame marker size · real floor area.
**Supervisors:** OK for track E with 18 cm width? · car 0's controller for all cars · lanes / parking.
**Mark's tasks:** print the markers and compare them with a car marker · measure the new car (size, roof height, deltaMax L/R, drift, rough top speed) · open the MTX-400 remote and photograph the board (how the Pi will drive throttle/steering = the biggest unknown in phase 4) · keep a measurement table (value | datasheet | measured | method | date).
**Earlier open items (phase 1):** explain RoiTracker.hpp, commit the thesis repo (ask first), shrink test, pause-cause test.

## 8. Files (all in the project folder `notes/big-track/`; Mark has copies via the thread)

- `README.md`, `track_config.yaml`, `make_track.py`, `out/`, `out_camfit/`: first generator (reference only).
- `meander/`: CSV points A–E, `track_C.m`, `track_D.m`, `track_E.m`, **`track_C_full.m`, `track_E_full.m`** (write + check the YAML), PNGs, `Track_C.pdf`, `Track_E.pdf`.
- `projector/`: `TrackE_lab_plan.md`, projector images (grey + colour, 1080p/4K/SVG/full-size PDF, with/without GUIDES), **`frame_markers_4-7_40mm.pdf`**.
