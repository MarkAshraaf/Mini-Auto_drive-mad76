# Mini-Auto-Drive MAD76 – High-Resolution Computer Vision

Bachelor thesis, Hochschule Heilbronn (supervisor: Prof. Frank Tränkle, lab: Uwe Ingelfinger).
High-resolution perception (and later path following) for MAD76, 1:76 autonomous RC car racing.
The MAD source code lives in the lab repository `modbas/mad2` (my branch `highres`); this
repository holds only my thesis work: notes, calculations, configuration and code backups,
measurement results and reports.

Values are marked **(measured)** or **(calc)** throughout. State: 20 Nov 2026.

## Task and phases
Original task: (1) swap the lens to the Fujinon DF6HA-1B, (2) raise the resolution from
800x600 to 1456x1088 at 40 fps, (3) mount the camera higher, (4) find where the 21 mm
markers stop being detected. Later added: path following on a bigger, projected track and a
new 1:64 car.

| Phase | Content | Status |
|---|---|---|
| 1 | Ceiling camera (two RPis) with the old cars | started 20 Nov: camera Pi `madp02cam` set up, ceiling mount planned |
| 2 | Bigger track with clothoids (track E, projector) | about 80 % (estimate); YAML pairing fix, supervisor OK, TrackNode test open |
| 3 | Old cars on the new track | open |
| 4 | New car HPI nano-TTR 1:64 (one car, electronics + wiring) | research done, measurements open |
| 5 | New car on the new track | open |

## Hardware
- Raspberry Pi 5 `madp02` (desk: remotes, locate, controllers) and, new since 20 Nov,
  Raspberry Pi 5 `madp02cam` (ceiling: camera + vision), clone of madp02's SD card.
- Raspberry Pi Global Shutter Camera, Sony IMX296, 1456x1088, 3.45 µm pixels, port CAM/DISP 0.
- Lens: Fujinon DF6HA-1B, 6 mm, C-mount (5 mm C-CS ring), f/4, low distortion
  (replaced the Raspberry Pi 6 mm wide-angle lens on 21 Oct).
- Camera settings: 1456x1088 NV21, 40 fps (FrameDurationLimits 25000, fixed), exposure 2 ms, gain 6.0.
- Car markers 21 mm (kept, supervisor), custom ArUco dictionary 8 markers 3x3 bits; frame markers IDs 4–7.
- Camera height today about 1.06–1.11 m; ceiling about 2.55–2.60 m above the track (estimate).
- 4 Turbo Racing 1:76 cars, remotes driven by the Pi over SPI potentiometers (MAD76 IO board).

## Main results (measured, 60 s runs with moving cars)
| Run | Setting | msg/s | Detection | Vision time avg | Notes |
|---|---|---|---|---|---|
| A | 800x600, undistort on | 38.0 | 97.9 % | 17.4 ms | reference |
| B | 800x600, undistort off | 40.0 | 97.5 % | 14.0 ms | step 1: moving cars still detected |
| C | 1456x1088, full-image search | 14.2 | 100 % | 41.1 ms | too slow for 25 ms |
| D | + ROI tracking | 22.8 | 99.7 % | 13.9 ms | camera node became the bottleneck |
| E | + NV21 grayscale, margin 0.3 | 37.7 | 100 % | 13.0 ms | camera→vision 5.7 ms, camera_node 28 % CPU |
| E3 4 cars, ROI v2 + DDS fix | 4 cars driving | 39.6 | 100 % | 6.1 ms | adaptive tile search, best run |
| E3 final (11 Nov) | 4 cars driving | 36.3 | 100/100/100/99.7 % | 6.8 ms | 0 wrong IDs, 16 pauses >100 ms (cause open) |

Details: `results/README.md`, raw data in `results/runs/`, report `reports/2026-10-22_test_report.pdf`.

## What I built / changed (code lives in mad2, copies here)
- **ROI tracking** (`RoiTracker.hpp`, v2): each car is searched only in a box around its
  predicted position (time-based prediction from camera timestamps; the box grows with
  0.68 m/s × elapsed time after lost frames, max 300 px); one image tile per frame finds new
  or lost cars, only every 10th frame while all 4 cars are tracked; confirm after 2
  detections, delete after 0.5 s, wrong-ID filter. Copies: `config/code_backups/`.
- **Grayscale pipeline**: NV21 camera format, vision uses the Y plane (2.4 MB instead of 6.3 MB per frame).
- **DDS freeze fix**: `config/fastdds_threads.xml` puts the Fast DDS threads at normal priority
  (the controllers' RT priority 90 was inherited and caused freezes).
- **"Only car 0 drives" fix**: `notes/scripts/send_maneuver_wait.py` waits until every
  controller has subscribed before sending the maneuver.
- **Camera flag for the two-RPi setup** (20 Nov): `ros2 launch mbmad madpislfull.launch camera:=false`
  starts everything except camera + vision. Copies: `config/launch_backups/*cameraflag*`.

## Two-RPi setup (phase 1)
```
madp02cam (ceiling)                         madp02 (desk)
camera_node + visionnode  ── poses ──►      rc node, track, locate, 4 controllers, mgmt
ros2 launch mbmad madpicam.launch           ros2 launch mbmad madpislfull.launch camera:=false
```
Setup lines for every terminal on both Pis:
```bash
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
export ROS_DOMAIN_ID=221
export FASTRTPS_DEFAULT_PROFILES_FILE=~/src/mad-thesis/config/fastdds_threads.xml
source ~labor/src/ros_ws/install/setup.bash
source ~/src/mad2/mad_ws/install/setup.bash
```
Then on madp02: `python3 ~/src/mad-thesis/notes/scripts/send_maneuver_wait.py --vmax 0.3`.
Full documentation with start order and checklist: `reports/2026-11-20_two_pi_setup.pdf`
and `notes/two_pi_setup.md`.

## Repository layout
| Path | Content |
|---|---|
| `CLAUDE.md` | Project context for Claude Code (copy) |
| `calibration/old_lens/` | camera_info files of the old lens (800x600, 1024x768, 1456x1088) |
| `config/fastdds_threads.xml` | Fast DDS thread priority fix |
| `config/RESTORE.md` | How to go back to earlier setups (colour, full-image search, ...) |
| `config/launch_backups/` | madpicam.launch for every run (A–E3) and the camera-flag files (before/after) |
| `config/code_backups/` | RoiTracker.hpp v1/v2, VisionNode.cpp versions, original git files, patch |
| `config/madpicam_baseline_old_lens.launch` | Baseline launch file (old lens) |
| `notes/2026-10-20_codebase_state.md` | State of the code base at the start |
| `notes/roi_size_calculation.md` | ROI size vs maximum speed (calc: ±94 px at 0.68 m/s) |
| `notes/lost_frames_roi_calculation.md` | How many frames can be lost, ROI growth (calc) |
| `notes/features_for_thesis.md` | Feature list for the presentation and the thesis |
| `notes/path_following_overview.md` | How track, maneuver and controllers work (code read) |
| `notes/two_pi_setup.md` | Two-RPi setup: IPs, nodes per Pi, start order, camera port |
| `notes/trackgen/` | Track generators (MAD24 standalone, scaled MAD76 mat) and CSV tracks |
| `notes/figures/` | Track plots and options |
| `notes/scripts/` | Benchmarks, `record_run.py`, `record_ctrl.py`, `send_maneuver_wait.py`, test scripts |
| `notes/aruco_ids_0-7.png` | The 8 markers of the custom dictionary |
| `results/` | `README.md` with all runs, `runs/` raw data, `images/` test images |
| `reports/` | PDF reports and their source scripts (see below) |
| `photos/` | Lab photos (lens, setup) |
| `handoff/` | Handoff files for new chats (26 Oct package, `HANDOFF_2026-11-20.md`) |

## Reports
| File | Content |
|---|---|
| `reports/2026-10-22_test_report.pdf` | Test plan and results A–E, problems and changes |
| `reports/2026-11-10_RPi4_vs_RPi5_report.pdf` | Is an RPi 4 enough? (estimate: no, 36–45 ms > 25 ms) |
| `reports/2026-11-20_two_pi_setup.pdf` | Two-RPi architecture, nodes per Pi, camera flag, start commands, Monday checklist |

## Open points
- Ceiling mount of madp02cam (camera to CAM/DISP 0), network test, detection of the 21 mm
  markers at about 14 px (calc), network delay and msg/s on madp02.
- Fixed IP from IT; new machine-id for the clone.
- Track E: fix the YAML pairing, supervisor OK, frame markers / ROI / HeightCompensation for the new height.
- Cars 1–3 use a SAC neural-network controller trained on the small track: retrain or use the
  C++ path controller (car 0) for all cars? (question for the professor)
- Cause of the 100–200 ms message pauses; shrink test (minimum marker size in px).
- New car: measure size, steering angle, speed; how the Pi drives the MTX-400 remote.
