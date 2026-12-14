# Mini-Auto-Drive MAD76 – High-Resolution Computer Vision

Bachelor thesis, Hochschule Heilbronn (supervisor: Prof. Frank Tränkle, lab: Uwe Ingelfinger).
High-resolution perception (ceiling camera, small 21 mm markers) and path following for MAD76,
1:76 autonomous RC car racing.

This repository is my complete working backup: thesis notes, measurements, reports, all code
versions, and since 11 Dec 2026 also a **copy of the system code I work with** (`mad2_highres/`)
and the support files the system needs (`system/`).

Values are marked **(measured)** or **(calc)** throughout. State: **11 Dec 2026**.

## Start the system (state 11 Dec 2026)

Two Raspberry Pi 5: **madp02cam** (ceiling, 10.30.77.214) runs camera + vision,
**madp02** (desk) runs remotes, track, locate, controllers. Use the VNC desktop (Remmina).
Before: projector on (track G), all RC remotes and cars ON, cars that should not drive beside the lane.

**Setup lines – in EVERY new terminal, on both Pis:**
```bash
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
export ROS_DOMAIN_ID=221
export FASTRTPS_DEFAULT_PROFILES_FILE=~/src/mad-thesis/config/fastdds_threads.xml
source ~labor/src/ros_ws/install/setup.bash
source ~/src/mad2/mad_ws/install/setup.bash
```

**Terminal 1 – madp02cam: camera + vision** (track G and small-marker settings are the defaults)
```bash
ros2 launch mbmad madpicam.launch
```
Check the output: `RoiPaperRead on (max bits 1, max run 3)`.

**Terminal 2 – madp02: control** (track G is the default; `camera:=false` always)
```bash
ros2 launch mbmad madpislfull.launch camera:=false
```

**Terminal 3 – madp02: only if locate exits at the start** (`locate ... process has died` in terminal 2)
```bash
taskset -c 0 ros2 run mbmadlocate locatenode --ros-args -r __node:=locate -r __ns:=/mad/locate -r /diagnostics:=diagnostics
```

**Terminal 4 – madp02: car 0 drives** (speed in m/s; send again to change it)
```bash
ros2 run mbmadcar send_maneuver.py --carid 0 --vmax 0.3
```

**Optional – record a 40 s test run (madp02):**
```bash
cd ~/src/mad-thesis/results/runs
python3 ~/src/mad-thesis/results/small_marker_2026-12-07/offline/record_full.py <run_name> 40 .
python3 ~/src/mad-thesis/results/small_marker_2026-12-07/offline/pedal_analysis.py <run_name>
```

**Stop:** Ctrl+C in all terminals (madp02 first, then madp02cam).

**Change a setting for one start** (examples):
```bash
ros2 launch mbmad madpicam.launch roi_paper_read:=false      # without the paper-square method
ros2 launch mbmad madpicam.launch display_image:=false       # no live window
ros2 launch mbmad madpislfull.launch camera:=false trackparams:=$(ros2 pkg prefix mbmadvisionaruco)/share/mbmadvisionaruco/data/trackparams.yaml   # small MAD76 mat
```

| Default in `madpicam.launch` | Value | Meaning |
|---|---|---|
| `s1_min s1_max s2_min s2_max` | 0.10 2.00 0.11 1.44 | frame marker positions of track G [m] |
| `roi_scale` | 2.0 | car ROIs zoomed x2 (1.0 = off) |
| `roi_small_thresh` | true | small threshold windows for the thin marker border |
| `roi_car_dict` | true | car ROIs read only car markers 0–3, 1-bit correction |
| `roi_paper_read` | true | missed car: read the marker through the white paper square |
| `display_image` | true | live window |

More (known problems, rebuild on a new Pi, camera files): [`START_SYSTEM.md`](START_SYSTEM.md).

## Task and phases
Original task: (1) swap the lens to the Fujinon DF6HA-1B, (2) raise the resolution from
800x600 to 1456x1088 at 40 fps, (3) mount the camera higher, (4) find where the 21 mm
markers stop being detected. Later added: path following on a bigger, projected track and a
new 1:64 car.

| Phase | Content | Status |
|---|---|---|
| 1 | Ceiling camera (two RPis) with the old cars | done: camera Pi `madp02cam` on the ceiling, 21 mm markers found 99 % (paper-square method) |
| 2 | Bigger projected track | done: track G (projector), default since 11 Dec |
| 3 | Old cars on the new track | car 0 drives on track G (0.2–0.5 m/s); cars 1–3 controller does not work on track G (open) |
| 4 | New car HPI nano-TTR 1:64 | research done, measurements open |
| 5 | New car on the new track | open |

## Hardware
- Raspberry Pi 5 `madp02` (desk) and Raspberry Pi 5 `madp02cam` (ceiling, 10.30.77.214).
- Raspberry Pi Global Shutter Camera, Sony IMX296, 1456x1088, 3.45 µm pixels, port CAM/DISP 0.
- Lens: Fujinon DF6HA-1B, 6 mm, C-mount (5 mm C-CS ring), f/4, low distortion.
- Camera: 1456x1088 NV21 gray, 40 fps (FrameDurationLimits 25000, fixed), exposure 3500 µs, gain 6.0.
- Camera about 2.545 m above the track. Car markers 21 mm (about 26 px, one bit about 2.6 px).
- Custom ArUco dictionary 8 markers 3x3 bits: cars 0–3, frame markers 4–7.
- 4 Turbo Racing 1:76 cars, remotes driven over the MAD76 IO board.

## Main results
### Desk camera (Oct–Nov, 60 s runs with moving cars, measured)
| Run | Setting | msg/s | Detection | Vision time avg | Notes |
|---|---|---|---|---|---|
| A | 800x600, undistort on | 38.0 | 97.9 % | 17.4 ms | reference |
| B | 800x600, undistort off | 40.0 | 97.5 % | 14.0 ms | moving cars still detected |
| C | 1456x1088, full-image search | 14.2 | 100 % | 41.1 ms | too slow for 25 ms |
| D | + ROI tracking | 22.8 | 99.7 % | 13.9 ms | camera node became the bottleneck |
| E | + NV21 grayscale, margin 0.3 | 37.7 | 100 % | 13.0 ms | camera→vision 5.7 ms |
| E3 | 4 cars driving, ROI v2 + DDS fix | 39.6 | 100 % | 6.1 ms | best desk run |

### Ceiling camera, 21 mm markers, track G (Dec, 40 s runs, car 0, measured)
| Run | Setting | Found | Locate prob = 1 | Notes |
|---|---|---|---|---|
| G2 | old settings | 37.8 % | – | car stuck |
| G4 / H0 | ROI zoom x2 + small threshold + car dictionary | 93.8–94.7 % | 81–83 % | reference; jolts at every missed frame |
| H1–H4 | U. Ingelfinger's OpenCV suggestions, speeds 0.2/0.5 | 93.1–95.6 % | 79–86 % | no real improvement |
| **I1** | **+ paper-square reading, 0.3 m/s** | **99.0 %** | **97 %** | 0 wrong IDs, pedal std 0.021 → 0.012 |
| **I2** | **+ paper-square reading, 0.5 m/s** | **99.1 %** | **97 %** | longest gap 7 → 3 frames |
| **I4** | **+ paper-square reading, 4 cars** | **99.0 %** | **97 %** | car 0 passed 3.2 cm from car 1, 0 wrong IDs |

Report: `reports/2026-12-11_small_marker_tests.pdf` (Part 1 reference, Part 2 H1–H4, Part 3
our method, Part 4 code changes). Full details: `results/small_marker_2026-12-07/README.md`.

## What I built / changed (code in `mad2_highres/`, every version in `config/code_backups/`)
- **ROI tracking** (`mbmadvisionaruco/src/RoiTracker.hpp`): each car is searched only in a box
  around its predicted position (time-based prediction, the box grows after lost frames); one
  image tile per frame finds new or lost cars; wrong-ID filter.
- **Grayscale pipeline**: NV21 camera format, vision uses the Y plane.
- **Small-marker settings** (Dec): ROI zoom x2, small threshold windows, car-only dictionary
  with 1-bit correction.
- **"Read through the paper square"** (11 Dec): when a car is missed, the white paper square of
  the sticker is shrunk to the marker (x0.624) and the bits are read there; accepted only as the
  expected car (position, size, angle, bits). Car 0 found 94 % → 99 %.
- **Frame-marker boxes** in the live window (for U. Ingelfinger), live "seen / NOT SEEN" check.
- **Defaults** (11 Dec): `madpicam.launch` starts with all track G / small-marker settings,
  `madpitrack.launch` uses track G. Every argument is explained in the launch files.
- **DDS freeze fix**: `config/fastdds_threads.xml`.
- **"Only car 0 drives" fix** (14 Dec): `send_maneuver.py` (package `mbmadcar`) waits for the car
  controllers before it sends. Original: `config/code_backups/send_maneuver_original_2026-12-14.py`.
- **Same controller for all cars** (14 Dec): `madpislctrl.launch` argument `same_ctrl` (default true): cars 1-3 use
  `mbmadcar` like car 0 instead of the neural network `mbmadctrl`.
- **Camera flag** for the two-Pi setup: `madpislfull.launch camera:=false`.

## Repository layout
| Path | Content |
|---|---|
| `START_SYSTEM.md` | How to start the system (more detail, known problems, rebuild on a new Pi) |
| `mad2_highres/` | Copy of `~/src/mad2` from madp02 (branch highres + my changes, 11 Dec 2026), without `.git` and build folders |
| `system/` | Support files outside mad2: camera calibration files (`~/.ros/camera_info`) of both Pis |
| `config/` | `fastdds_threads.xml`, `RESTORE.md`, all code and launch backups (before/after every change), CLAUDE.md snapshot |
| `notes/` | Calculations, track generators, projector tracks E/F/G, new car, markers, scripts |
| `results/` | `README.md` per test series, `runs/` (all recorded runs), `raw/` (info of the raw recordings), `small_marker_2026-12-07/` (main ceiling report + offline scripts) |
| `reports/` | PDF reports and the scripts that make them |
| `handoff/` | Handoff packages for new chats (26 Oct, 20 Nov, 25 Nov path, 7 Dec) |
| `claude/` | Files uploaded to Claude (PDFs, track files, handoffs, images) and Claude's memory notes |
| `calibration/old_lens/` | camera_info files of the old lens |
| `photos/` | Lab photos |
| `CLAUDE.md` | Project context for Claude Code (older copy; newest: `config/CLAUDE_md_mad2_2026-12-11.md`) |

Not in the repository: the raw camera recordings `results/raw/*/frames.u8` (0.7–1.2 GB each,
GitHub limit 100 MB per file). They stay on the Pis: madp02 `G_21mm_1207`; madp02cam all five.

## Reports
| File | Content |
|---|---|
| `reports/2026-10-22_test_report.pdf` | Test plan and results A–E |
| `reports/2026-11-10_RPi4_vs_RPi5_report.pdf` | Is an RPi 4 enough? (estimate: no) |
| `reports/2026-11-20_two_pi_setup.pdf` | Two-RPi architecture, start commands |
| `reports/2026-12-01_desk_vs_ceiling.pdf` | Desk vs ceiling camera |
| `reports/2026-12-01_detection_results.pdf` | Detection results on the ceiling |
| `reports/2026-12-11_small_marker_tests.pdf` | Reference, H1–H4, paper-square method, code changes |

## Open points
- Pedal saw-tooth to 0.04 without vision misses (controller), braking at prob < 1 (question for the professor).
- Repeat 0.5 m/s with a charged battery; test 0.2 m/s with the paper-square method.
- Cars 1–3 controller on track G (retrain SAC or use the C++ controller for all cars).
- Vision crash (exit -6, twice, window on) – capture the error text next time.
- Locate start race (exits at launch).
- New car: measurements and remote control.
