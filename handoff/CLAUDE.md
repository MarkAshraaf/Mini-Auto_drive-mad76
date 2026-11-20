# Context for Claude Code – Mark's bachelor thesis (perception)

## Who and what
- I am Mark (user maaziz), bachelor thesis student of Prof. Frank Tränkle, Hochschule Heilbronn.
- Thesis: high-resolution computer vision for MAD (1:76 autonomous RC car racing).
- My scope is ONLY perception: camera, lens, calibration, ArUco detection
  (package mbmadvisionaruco, camera settings in mbmad/launch/madpicam.launch).
  Path planning/following may be added later, not confirmed yet.
- I am new to this code base and to Raspberry Pi: explain clearly, step by step.

## Hardware
- Raspberry Pi 5 (madp02), Raspberry Pi Global Shutter Camera, Sony IMX296,
  max 1456x1088, 3.45 um pixels, global shutter.
- Current lens: Raspberry Pi 6 mm wide-angle, CS-mount, strong barrel distortion.
- New lens: Fujinon DF6HA-1B, 6 mm, f/1.2, C-mount, low distortion
  (needs the 5 mm C-CS adapter ring). Same focal length, so no more pixels per
  marker; the gain is less distortion and more sharpness.
- Car markers: 21 mm, custom ArUco dictionary 8 markers 3x3 bits, 1 border bit.
  Frame markers IDs 4,5,6,7. Camera about 1.06 m above the track.

## Thesis task
1. Swap the lens to the Fujinon. 2. Raise resolution from 800x600 to 1456x1088.
3. Mount the camera higher. 4. Test whether the small markers are still detected
and find where detection fails.

## State of this Pi (20 Oct 2026)
- Repo ~/src/mad2, branch highres. This is MY branch (created for me by
  Prof. Traenkle); use it, not origin/main (confirmed by U. Ingelfinger,
  2026-10-22). origin/main has newer direct-capture code; do not use it now.
- Uncommitted change in mad_ws/src/mbmad/launch/madpicam.launch: AnalogueGain
  3.0 -> 6.0, made by the professor. Do NOT discard it; stash it if needed and ask me.
- Many COLCON_IGNORE files in mad_ws/src are local and intentional. Leave them.
- Baseline (old lens): 800x600, 40 fps (FrameDurationLimits 25000), exposure 2 ms,
  gain 6.0, format XBGR8888, undistorted image size default 860x645.
- Calibration files in ~/.ros/camera_info for 800x600, 1024x768, 1456x1088
  (old lens). Backup at ~/camera_info_backup_old_lens_2026-10-20.
- ROS_DOMAIN_ID 221.
- origin/main is newer: direct libcamera capture in the vision node
  (CameraStream.hpp, parameter UseCameraRos), camera_ros commented out in
  madpicam.launch, a hard-coded ~800x600 calibration. Not used for now.
- Launch file for all tests: mbmad/launch/madpicam.launch (camera_ros +
  visionnode), started via madpislfull.launch. Cars are driven by the MAD
  system: `ros2 run mbmadcar send_maneuver.py --vmax 0.3` (rc node -> RC transmitter).
- Sourcing per terminal: export RMW_IMPLEMENTATION=rmw_fastrtps_cpp;
  export ROS_DOMAIN_ID=221; source ~labor/src/ros_ws/install/setup.bash;
  source ~/src/mad2/mad_ws/install/setup.bash. Run tests in the VNC desktop
  (Remmina), not plain SSH (live window).
- madpicam.launch now Undistort=false (was true) and width/height 1456/1088
  (was 800/600), changed 2026-10-22 for runs B and C; RoiTracking=true added
  for run D (remove the line or set false for the original full-image search);
  format NV21 (was XBGR8888) for run E (2026-10-22). Undo: set format
  back to XBGR8888 (vision code handles both, no rebuild needed).
- VisionNode.cpp uses the luma (Y) plane of NV21 / mono8 images directly as
  grayscale (copied, no bgr8 conversion) and
  publishes /mad/vision/image with the matching encoding (2026-10-22).
  New param ArucoMarginPerCell (default OpenCV 0.13), launch sets 0.3.
  RoiSizeFactor 3.0 set in launch (2026-10-26, was default 4): calculated
  minimum for 0.68 m/s is +-94 px, factor 3 x 32 px = +-96 px
  (~/src/mad-thesis/notes/roi_size_calculation.md). Backup: madpicam_E2_nv21_roi_f3.launch.
- BACKUPS + how to go back (colour view etc.): ~/src/mad-thesis/config/RESTORE.md,
  launch_backups/ (A start of day, B, D, E, git original), code_backups/.
- ROI tracking code (2026-10-22, not committed): new mbmadvisionaruco/src/
  RoiTracker.hpp, VisionNode.cpp (params RoiTracking [default false],
  RoiSizeFactor 4, RoiTileGrid 2, RoiMaxMissed 10, RoiConfirmFrames 2),
  CMakeLists.txt (header added). Built with
  `colcon build --symlink-install --packages-select mbmadvisionaruco` (50 s).
  Note: composable VisionComponent is commented out in CMakeLists.txt, so
  madpicamcomponents.launch does not work as is.
- WiFi blocked with `sudo rfkill block wifi` (2026-10-22, survives reboot)
  after two freezes. Later found: the freezes are most likely NOT WiFi but a
  car controller (mbmadctrl carctrlnode /mad/car2, SCHED_FIFO prio 90, core 3)
  spinning at ~94 % CPU -> "sched: RT throttling activated" -> kernel workers
  starve -> all ROS processes hang in path_openat. Mark: freezes only happened
  while cars were connected (LED stops blinking). Tell U. Ingelfinger.
  WiFi block probably not needed. Undo: `sudo rfkill unblock wifi`.
- NEW FILE ~/.ros/camera_info/imx296_..._i2c_88000_imx296_1a_1456x1088.yaml
  (2026-10-22) with NOMINAL values, NOT calibrated: fx=fy=1739.13 (6 mm /
  3.45 um), cx=727.5, cy=543.5, D=0. Needed because visionnode always builds
  undistort maps from camera_info and crashed (exit -6) with the empty
  camera_info at 1456x1088. Replace after real calibration of the new lens.
- RC: 4 Turbo Racing remotes in the box, connected by ribbon cable to the MAD76
  IO board (SV1-SV4), powered by the rc node via GPIO at launch. Each remote
  has its own ON/OFF switch: all must be ON, else that car keeps blinking
  (2026-10-26: three were OFF -> only car 0 connected).
- Cars: 4 cars available (2026-10-26). Speeds: test runs up to vmax 0.5 m/s;
  theoretical max 0.68 m/s (use 0.68 for calculations, 0.5 for driving).
- Lab ceiling height: about 260 cm (+-5 cm) above the track (Mark, estimate).

## Plan and ideas
- Measure every change before/after: ros2 topic hz /mad/vision/caroutputs
  (40 fps?), htop (CPU load), mbsafe deadline diagnostics (camera to vision
  publish within 25 ms).
- Results table: 800x600 colour / 1456x1088 colour / 1456x1088 grayscale /
  direct capture or composition / corner-only undistortion; with fps, CPU, latency.
- Grayscale camera format could cut image data 4x (ArUco only needs grayscale).
- GitHub backup of mad2: on hold (2026-10-21).

## Agreed plan (2026-10-21)
| Part | Decision | Status |
|---|---|---|
| Lens | Fujinon DF6HA-1B, f/4, exposure 2 ms, gain 6.0 | done |
| Car detection | ROI tracking: search small boxes around each car's predicted position; fallback search for lost/new cars (tiles or spare core 3) | agreed |
| Undistortion | first test with undistortion OFF; later calibrate new lens (ChArUco) and undistort only marker corners (cv::undistortPoints) | calibration postponed (supervisor, 2026-10-22) |
| One or two nodes | use my branch highres (camera_ros + visionnode) | decided (supervisor, 2026-10-22) |
| Shorter exposure (1 ms) | test later | postponed |

Why (offline benchmark, measured, Python OpenCV 4.6, 2 threads, f/4 images):
at 1456x1088 full-image ArUco detection 31-33 ms (> 25 ms limit), full-image
remap 16 ms colour / 6.5 ms gray, corner-only undistort 0.01 ms,
detection in one ROI (8x marker, ~246 px) 0.9 ms, 4 ROIs 4.9 ms.
Calculated: ROI + corner-only ~7 ms per frame at 1456x1088.

## Supervisor feedback (U. Ingelfinger, email 2026-10-22)
- Main criterion: detection of MOVING cars. Use madpicam.launch.
- Gain and exposure may be changed (note old values: gain 6.0, exposure
  2000 us). FPS must NOT be changed: 40 fps (FrameDurationLimits 25000);
  the system sample time is derived from it.
- Order of work:
  1. Undistortion off (800x600): are moving cars still detected?
  2. Resolution 1456x1088 (still 40 fps): are moving cars still detected?
  3. Theoretical study, camera on the ceiling: bigger markers needed? Is the
     IMX296 resolution enough or another camera? Split into two RPis
     (resolution vs. network speed/latency)?
- Also (later, keep in mind): prepare kickoff meeting (+ date); find
  distributors for HPI nano TTR cars (the BMW with RC control, links from
  Ingelfinger), preferably German, order early (long lead time).
  Task description: ba_mark_aziz_.pdf (29.9.), not on the Pi yet.
- Calibration board: maybe a simple checkerboard in the lab wardrobe; no
  white A4 paper for printing right now. Calibration postponed.
- Weekly meeting: Monday. Bring results.

## Test plan, moving cars (2026-10-22)
Start: terminal 1 `ros2 launch mbmad madpislfull.launch` (includes
madpicam.launch), terminal 2 `ros2 run mbmadcar send_maneuver.py --vmax 0.3`.
Record 60 s per run with record_run.py (results in
~/src/mad-thesis/results/runs/<run>_*). Full-image search in A-C.
| Run | Setting | Purpose | Status |
|---|---|---|---|
| A | 800x600, Undistort on (old-lens calibration) | timing reference only | done |
| B | 800x600, Undistort off | supervisor step 1 | done |
| C | 1456x1088, Undistort off | supervisor step 2 | done |
| C+ | as B/C with higher --vmax | find where detection fails | open |
| D | 1456x1088, Undistort off, ROI tracking | effect of ROI vs C | done |
| E | D + camera format NV21 (grayscale Y plane, 2.4 MB instead of 6.3 MB per frame) + ArucoMarginPerCell 0.3 | fix camera-side bottleneck | done |
| F | E + corner-only undistortion (needs new calibration) | final pipeline | later |
Compare: msg/s (40?), detection %, longest gap, jumps, duplicate/wrong IDs,
vision processing time and deadline errors, CPU.

## Rules
- Always ask before changing files, switching branches or running git commands
  that change state (checkout, stash, pull, reset, commit, push).
- Work on my own branch created from main, never directly on main.
- Never delete or overwrite calibration files.
- Separate calculated estimates from measured results.
- Never change the FPS (FrameDurationLimits 25000 = 40 fps). Note old values
  before changing gain or exposure.
- WiFi status: NOT blocked (found unblocked 2026-10-26). Plan (Mark): keep it
  on; if freezes come back, block it again (`sudo rfkill block wifi`). If it
  is blocked again, remind Mark at the start and end of every session.
- At the end of each work step, add a dated entry to ## Progress log: what was
  done, measured results (marked as measured) and open points. Update
  "State of this Pi" when facts change. Ask before writing.

## Progress log
- 2026-10-21: GitHub backup of mad2 put on hold by Mark. Starting task 1, the
  lens swap (RPi 6 mm wide-angle -> Fujinon DF6HA-1B + 5 mm C-CS ring).
- 2026-10-21: Added maaziz to group `video` (camera access was denied before).
  Terminals opened before need `newgrp video` until next login/reboot.
- 2026-10-21: Baseline with OLD lens done (madpicam.launch, 800x600, gain 6.0).
  Measured: 39.8 fps, vision processing avg 13.8 ms (max 23.6), camera->vision
  avg 5.9 ms, 0 deadline errors, ~0.4 % jitter errors. Car 0 detected at 5/5
  spots. Details + images in ~/src/mad-thesis/results/ (not committed yet).
  Observations: strong barrel distortion; track fills only lower 2/3 of image
  (centre camera when mounting higher); frame marker 4 may flicker at edge.
  Next: stop launch, swap lens, focus/aperture, calibrate new lens, repeat test.
- 2026-10-21: LENS SWAPPED to Fujinon DF6HA-1B (+ C-CS ring). Focused with
  `rpicam-hello -t 0` on the HDMI screen (user labor, already in group video).
  First aperture f/11 was too dark (measured mean 3.2 vs 7.8 old lens).
  Now f/4, rings locked: measured mean 25.9 at 2 ms / gain 6, no saturation.
  Distortion visibly much smaller. Photos in ~/src/mad-thesis/photos/, test
  images + table in ~/src/mad-thesis/results/. Vision still uses OLD lens
  calibration (now wrong). Next: discuss exposure time, then calibrate.
  Note: only one program can use the camera; close rpicam-hello first.
- 2026-10-21: Offline benchmarks of pipeline steps (scripts in
  ~/src/mad-thesis/notes/scripts/). Decided: ROI tracking for cars and
  corner-only undistortion (see "Agreed plan"). Email to the professor drafted
  (calibration board/tool, one vs two nodes, gain 3.0 vs 6.0, exposure), not sent.
- 2026-10-21: Ruler test (Undistort=false, HeightCompensation 0, 800x600, new
  lens, old calibration). Camera height measured 111 cm (to camera board),
  car marker height 16.5 mm, frame distances checked 800/450 mm.
  Measured: spot 8 position stable +-0.06 mm, 160/160 frames; spot 9: 1 wrong
  ID (car 0 read as car 1) and 1 ghost "car 2" in 160 frames; empty track
  0 detections in 200 frames. s2 offset +16-20 mm, likely Mark's manual
  measuring (parallax), so the test was abandoned in favour of calibration.
  Note: Mark's spot numbering is mirrored vs code coordinates (his spot 1 =
  code spot 9). Scripts + logs saved in ~/src/mad-thesis/notes/scripts/
  (run_test.sh, measure_pos.py, spots.log, bench*.py, grab.py).
  Next (2026-10-22): calibrate the new lens with ChArUco. First check whether
  the board exists in the lab, or print pi/calibrate/board.jpg at 100 % and
  check that the squares are 36 mm. Then corner-only undistortion.
  Email to the professor still not sent. Thesis results not committed yet.
- 2026-10-22: Email reply from U. Ingelfinger (see "Supervisor feedback").
  Calibration postponed; use branch highres and madpicam.launch; FPS fixed at
  40; next test: undistortion off with MOVING cars (send_maneuver.py), then
  1456x1088. Ceiling height about 260 cm (estimate). Open later: kickoff
  meeting, HPI nano TTR distributors, links + PDF from the supervisor.
- 2026-10-22: WiFi driver (brcmf, wlan0 unused, Pi on eth0) hung in the
  kernel: all ROS processes blocked for minutes (dmesg "blocked for more than
  120 seconds"). Fixed by reboot. nmcli radio wifi off gave an error, WiFi
  left on. Reboot clears /tmp (scratchpad); scripts now in mad-thesis/notes/.
- 2026-10-22: Run A done (800x600, Undistort on, madpislfull, vmax 0.3, 60 s).
  Measured: 38.0 msg/s, car 0 detected 97.9 %, longest gap 1 frame, 6
  duplicate frames, 4 ghost IDs, vision 17.4 ms avg (6 deadline errors),
  CPU visionnode 137 %. Table in ~/src/mad-thesis/results/README.md.
  Then madpicam.launch Undistort true -> false (Mark approved). Next: run B.
- 2026-10-22: WiFi driver hung a 2nd time (20 min after reboot, at launch).
  Rebooted and blocked WiFi with `sudo rfkill block wifi` (Mark).
- 2026-10-22: Run B done (800x600, Undistort OFF, vmax 0.3, 60 s). Measured:
  40.0 msg/s, car 0 detected 97.5 %, longest gap 2 frames, 10 duplicate
  frames, 10 ghost/wrong IDs (single frames, mostly on car 0's path), vision
  14.0 ms avg (1 deadline error), visionnode CPU 112 %. Vs A: -3.4 ms, -25 %
  CPU, detection unchanged. Step 1 answer: yes, moving cars still detected.
  Next: run C (1456x1088): change width/height in madpicam.launch (ask first).
- 2026-10-22: Run C first attempt: visionnode crashed (exit -6) because
  camera_info at 1456x1088 was empty (no i2c_88000 1456x1088 file). Created a
  NOMINAL file (see State of this Pi). Freezes analysed: car2 controller
  spinning at RT prio 90 (not WiFi), only while cars connected.
- 2026-10-22: Run C done (1456x1088, Undistort off, vmax 0.3, 60 s).
  Measured: only 14.2 msg/s, vision 41.1 ms avg (2249 deadline errors),
  camera->vision 71.6 ms avg, camera_node 87 % CPU, core 0 at 100 %. Car 0
  found in every processed frame, but car control degraded (moves in pulses,
  not smooth - observed by Mark; irregular wider
  path, 7.2 m vs 17-18 m in A/B). Step 2 answer: detection works, 40 fps not
  reached with full-image search -> ROI tracking (run D) needed.
- 2026-10-22: ROI tracking implemented (see State of this Pi): per tracked
  car search a box of +-4x marker size (+ velocity) around the predicted
  position; one of 2x2 tiles searched per frame for new/lost cars; new cars
  published after 2 detections; candidates on an existing track with another
  id are rejected (wrong-ID filter); duplicates -> closest to prediction.
  Live window shows ROIs (green) and tile (blue). Next: run D.
- 2026-10-22: Run D done (1456x1088, ROI tracking, vmax 0.3, 60 s). Measured:
  22.8 msg/s, vision processing 13.9 ms avg (C: 41.1), 1 deadline error, car 0
  99.7 %, 0 ghosts/duplicates/jumps, cleaner path, 10.1 m; drives smoother
  than C but not as smooth as A/B (Mark). New bottleneck:
  camera->vision 62.5 ms avg, camera_node 92 % CPU, core 0 at 100 %.
  Next: reduce image transport cost (composition / smaller pixel format).
- 2026-10-22: camera_ros formats checked (camera log): R8, NV21, SBGGR8,
  XBGR8888, BGR888, RGB888, XRGB8888 (YUV420 not supported by camera_ros).
  Chosen R8 (grayscale, 1 byte/px). madpicam.launch format XBGR8888 -> R8 and
  VisionNode keeps mono8 (Mark approved, to confirm with the supervisor).
  Rebuilt. Next: run E.
- 2026-10-22: R8 does NOT work: camera_ros/libcamera silently adjusts
  "1456x1088-R8" to "1456x1088-SBGGR16" (raw Bayer) -> dark green image, no
  detection. Switched to NV21 (vision uses the Y plane). Rebuilt.
  Car 1 controller (mbmadctrl, /mad/car1) spun at ~96 % again -> freeze; same
  bug as car 2 before, again right after the cars were connected.

- 2026-10-22: NV21 test: standing car 0 found only 72 % (full image, 60 live
  frames, measured); locate then reports prob<1 and the car does not drive.
  Cause: bit reading of the small marker (6 px cells). With
  perspectiveRemoveIgnoredMarginPerCell 0.25-0.35: 60/60 (1 single wrong id 3).
  Added param ArucoMarginPerCell=0.3. All setups backed up (RESTORE.md).
  GOAL (Mark): test whether the grayscale image is valid. If not, ask the
  professor for permission to do camera+vision in ONE node (direct capture).
- 2026-10-22: Run E done (1456x1088, ROI, NV21 grayscale, margin 0.3, vmax
  0.3, battery recharged). Measured: 37.7 msg/s, car 0 100 %, vision 13.0 ms
  avg, 0 deadline errors, camera->vision 5.7 ms, camera_node 28 % CPU (D: 92),
  16.7 m in 60 s (like A/B), clean path. Grayscale is VALID -> no need for the
  one-node fallback so far. Open: repeat D with full battery (fair D vs E),
  higher vmax (C+), wrong-ID check over longer runs, controller spin bug
  (report to professor), calibrate new lens later.
- 2026-10-22: Test report PDF made: ~/src/mad-thesis/reports/2026-10-22_test_report.pdf
  (3 pages: setup, test plan A-E, results table, charts, tracks, problems and
  changes, findings, 2 questions); built by make_figs.py + make_report.py in the
  same folder. Email to U. Ingelfinger (CC Prof. Traenkle) drafted with the
  same content; Mark sends it himself. Questions asked: (1) continue with
  grayscale NV21 in two nodes, or back to colour with ONE node (direct
  capture)? (2) is calibration of the new lens still needed (Mark thinks not:
  low-distortion lens, frame-marker homography; accuracy not yet measured)?
  Waiting for the answer. Meanwhile: theoretical study ceiling mount.
- 2026-10-22: Ceiling mount discussed (theory, calculated): camera centred above
  the track at ~2.55 m, factor 2.34 vs today. With the current 6 mm lens the
  21 mm marker shrinks from 32 px (measured today) to ~14 px (cells ~2.7 px):
  not enough. Marker for 32 px at the ceiling ~49 mm (2.34x side, 5.4x area),
  probably too big for 1:76 cars. Centred camera: marker-height error max ~3 mm
  at the corners, a uniform scale (~0.65 %) that one factor can correct.
  DECISION (Mark): camera and lens stay unchanged for now (no 12 mm lens, no
  new camera). Two-RPi split: if ever, split after the vision node (poses only,
  ~4 kB/s) and sync the clocks; images over the network ~510 Mbit/s (gray).
  NEXT (2026-10-23): Mark searches the car roof size (current cars + HPI nano
  TTR) and distributors; then run the shrink simulation (scale today's NV21
  frames to find the minimum marker size in px -> max height with 21 mm
  markers / min marker size at the ceiling). Still waiting for the supervisor's
  answer to the email. Launch file is in setup E (NV21 + ROI); WiFi blocked.
- 2026-10-26: Kickoff presentation with the professor in the next days. Agreed
  work order: (1) explain ROI implementation, (2) explain test script, (3) ROI
  size vs max speed (0.68 m/s), (4) higher-speed test (1 car, up to 0.5),
  (5) 4-car test (detection + processing time), (6) ceiling ArUco size
  figures + shrink simulation, (7) smaller colour formats (e.g. SBGGR8).
- 2026-10-26: Freeze cause found (measured): the spinning thread is Fast DDS
  "dds.asyn.0.0" in the mbmadctrl car1 controller, at RT prio 90 (inherited:
  main() sets SCHED_FIFO 90 before the node/DDS threads are created). NOT the
  mbsafe Task loop (that theory was wrong). Vision kept running (cores 1+2);
  kernel logged "RT throttling activated". Fix options: Fast DDS XML thread
  settings (normal prio for DDS threads) or create the node before setPrio.
- 2026-10-26: RoiSizeFactor 4 -> 3 (calculated minimum). Run E_v05_f3 (vmax
  0.5, car 0 only via --carid 0): 37.7 msg/s, car 0 100 %, vision 11.3 ms avg,
  154 deadline errors, 3 pauses of the message flow (~250/90/90 ms), not ROI
  losses. Next: 4-car test.
- 2026-10-26: 4-car test start: cars 1-3 kept blinking -> three remotes were
  switched OFF (fixed by Mark). Vision tracked all 4 standing cars 100 %
  (35 msg/s). WiFi found NOT blocked anymore (rfkill soft blocked: no).
  Spin seen again: car2 controller dds.asyn.0.0 thread ~100 % (RT prio 90).
- 2026-10-26: After switching the remotes ON, cars 1-3 still blink (pairing?
  maybe paired to another station; procedure unknown -> ask). During a spin
  (car2 dds.asyn) a newly started ROS program got 0 messages and needed >60 s
  to start. Then camera_node crashed at start-up (exit -6, ~2.4 s, no message
  in its log file; camera not busy, no undervoltage: get_throttled=0x0).
  Mark reboots the Pi; email to Prof. Traenkle drafted (freeze/DDS RT prio,
  pairing of cars 1-3, camera crash). Next after reboot: start launch, if
  camera crashes again read the [taskset-1] lines in terminal 1; then 4-car
  vision test (car 0 driving with --carid 0, cars 1-3 standing).
- 2026-10-26: Reboot fixed the camera crash (camera started normally). Cars 1-3
  still not radio-connected after reboot (pairing question for the professor).
  Run E_4cars_v03 (4 cars visible, car 0 driving --carid 0 --vmax 0.3):
  all 4 detected 99.8-100 %, vision 15.3 ms avg (1 car 11.3-13.0) -> ~1 ms per
  extra car, 5 deadline errors, 32.3 msg/s limited by message-flow pauses
  (camera->vision max 346 ms, 1055 errors). Next open: cause of the pauses,
  pairing of cars 1-3, then real 4-car driving test.
