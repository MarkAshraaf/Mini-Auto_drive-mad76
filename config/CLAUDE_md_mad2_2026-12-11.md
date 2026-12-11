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
- DDS FREEZE FIX (2026-11-11, Mark approved a trial): ~/src/mad-thesis/config/
  fastdds_threads.xml (participant default profile: builtin_controllers_sender_thread,
  timed_events_thread, builtin_transports_reception_threads -> SCHED_OTHER prio 0).
  Active only with `export FASTRTPS_DEFAULT_PROFILES_FILE=~/src/mad-thesis/config/fastdds_threads.xml`
  before the launch; undo = do not set it. No code/launch change.
- "ONLY CAR 0 DRIVES" WORKAROUND (2026-11-11): the mbmadctrl controllers (cars
  1-3) sometimes miss the maneuver message (subscribed, locate prob 1, but no
  carinputs/ctrlreference = step never runs because driveCmdRelease is false).
  Re-send per car: `ros2 run mbmadcar send_maneuver.py --carid N --vmax 0.3`
  until every car drives. Root cause in control code (send_maneuver /
  mbmadctrl) -> report to the professor.
- FIX for "only car 0 drives" (2026-11-11, no control code changed):
  `python3 ~/src/mad-thesis/notes/scripts/send_maneuver_wait.py --vmax 0.3`
  (same args as send_maneuver.py; waits until each /mad/carN/maneuver has its
  carctrl subscriber matched, then sends; timeout 30 s).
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
- PAIRING (MAD76 Academy lesson B, doc/teachadjust/teachadjust.md, RC Calibration
  -> Before you start): Ctrl+C; RC reverse steering NOR, thrust/steering level
  knobs to 10 (ccw); only RC N ON, all other RCs and cars OFF; switch on car N
  FIRST, then `ros2 launch mbmad madpiman.launch` (I/O only, powers RCs); car
  headlights flash -> needle into the couple hole under the car; wait until
  flashing stops. Mapping (RcNode.hpp POWER_PINS + install guide): car 0 =
  SV1 (GPIO25), car 1 = SV2 (GPIO23), car 2 = SV3 (GPIO24), car 3 = SV4
  (GPIO18). Check after pairing: send_maneuver --carid N moves car with marker N.
  Each RC-car pair then needs RC calibration (lesson B).
- REMOTE POSITIONS in the box (measured 2026-10-27 by powering one GPIO pin at
  a time with `pinctrl set <pin> op dh/dl`): car 0 = bottom-left (blue, knobs),
  car 1 = bottom-middle (blue, knobs), car 2 = bottom-right (black, buttons),
  car 3 = top-right (black, buttons). Orange flat cable in the box = camera cable.
- Cars: 4 cars available (2026-10-26). Speeds: test runs up to vmax 0.5 m/s;
  theoretical max 0.68 m/s (use 0.68 for calculations, 0.5 for driving).
- New cars (ordered, Mark 2026-11-11): scale 1:64 (HPI nano TTR / BMW). Calculated
  from a real ~4.7 x 1.85 m car: ~73 x 29 mm (to be measured). Need own car
  parameters (CarParameters) for control; lane width ~16 cm if the MAD76 ratio
  (lane ~5.6 x car width) is kept.
- Projector for the floor track: already exists in the lab (Mark, 2026-11-11);
  model/resolution/mounting still to note.
- Lab floor area for the projected track: 2.70 x 1.80 m (Mark, 2026-11-11; task
  says 3 x 2 m). Same as MAD24 a1total/a2total in CarParameters24.hpp.
- Lab ceiling height: about 260 cm (+-5 cm) above the track (Mark, estimate).
- TWO-PI SETUP (2026-11-20): new RPi 5 `madp02cam` (ceiling: camera + vision),
  clone of madp02's SD card. IP 10.30.77.198 (DHCP), MAC eth0 98:fe:54:70:9c:cc
  (sent to U. Ingelfinger for a fixed IP). madp02 = 10.30.77.209. Passwordless
  SSH from maaziz@madp02 (ssh-copy-id). Same machine-id as madp02 (clone) -> fix
  later with Mark's OK. Original madp02 SD card on the desk: keep. Live window via
  VNC to madp02cam (Mark's decision). Full plan + start order:
  ~/src/mad-thesis/notes/two_pi_setup.md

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
- 2026-10-26: Email to Uwe Ingelfinger drafted: cars 1-3 do not connect,
  questions on pairing / port-to-car mapping, request to meet in the lab.
  Handoff package for a new chat (presentation work at home):
  ~/src/mad-thesis/handoff/ (HANDOFF.md, CLAUDE.md copy, results, report,
  figures, RoiTracker.hpp) and handoff_2026-10-26.zip (sent to Mark).
  Thesis repo still NOT committed/pushed. Mark switches the Pi off.
- 2026-10-27: Cars 1-3 were never paired to this setup (Mark). Pairing
  procedure found in MAD76 lesson B (see State of this Pi -> PAIRING).
- 2026-10-27: Remote positions identified (see State of this Pi). Next: pair
  cars 1-3 one by one (lesson B), then check with send_maneuver --carid N.
- 2026-10-27: Cars 1-3 paired successfully (needle in coupling hole, lesson B).
  Next: full system, check each car with --carid N, then 4 cars driving at 0.3.
- 2026-10-27: Run E_4cars_drive_v03 (all 4 cars driving, vmax 0.3, 60 s):
  all 4 detected 99.9-100 %, 0 wrong IDs, min car distance 31 mm without ID
  mix-up, prediction error max 72 px < ROI 96 px. Vision 18.6 ms avg, 115
  deadline errors (~6 %, max 44.7 ms), 30.6 msg/s, CPU visionnode 124 %.
  No controller spin this time.
  Mark: cars do not drive smoothly -> RC calibration of cars 1-3 next.
- RC CALIBRATION (lesson B, manual on the RC trims, nothing saved in files):
  `ros2 launch mbmad madpiman.launch`, then per car N
  `ros2 topic pub -r 10 /mad/carN/carinputs mbmadmsgs/msg/CarInputs "{carid: N, pedals: P, steering: S}"`.
  Motor: P=0 -> thrust trim until car stands still; P=+-0.01..0.06 -> car
  should start at about +-0.04 both directions (adjust thrust trim).
  Steering: P=0.06, S=0 -> steering trim until it drives straight; then check
  S in [-1, 1]. Blue RCs (car 0, 1) have trim knobs, black RCs (car 2, 3)
  have TRIM buttons.
- 2026-10-27: Car 1 RC-calibrated (motor start +0.06/-0.05, steering trim
  for straight driving). Run E_car1_cal_v03 (car 1 alone, 30 s): vision 100 %,
  but speed fluctuates (std 0.06 m/s, up to 0.45 m/s at vmax 0.3; car 0 alone:
  std 0.03, max 0.32). Mark: not smooth. FINDING: cars 1-3 are driven by the
  mbmadctrl controller (Simulink Motion.c, core 3), car 0 by mbmadcar (C++,
  core 0) - madpislctrl.launch. Probably the reason; control is outside the
  perception scope -> ask the professor before changing (the mbmadcar lines
  for cars 1-3 exist commented out in madpislctrl.launch).
- 2026-10-27: Car 2 RC-calibrated (black remote, buttons): motor drives well
  at +0.09 (moves a little at 0.06-0.08) / -0.07 (jerks at -0.06), slight
  asymmetry left; steering drifted right -> ST TRIM to the left until straight.
- 2026-10-27: Car 3 NOT calibrated (Mark's choice). 4-car run after calibration
  E_4cars_drive_v03_cal: all 99.9-100 %, 0 wrong IDs, vision 16.4 ms, 12
  deadline errors (before 115), cars further; speed variation of cars 1-3
  still ~2x car 0 (controller). First attempt invalid: car 0's (mbmadcar!)
  controller dds.asyn thread spun -> freeze (so the bug is in all controllers).
  Proposed fix (not done, Mark declined for now): Fast DDS XML profile
  (builtin_controllers_sender_thread etc. scheduling_policy SCHED_OTHER),
  supported by the installed Fast DDS (fastRTPS_profiles.xsd threadSettingsType),
  via FASTRTPS_DEFAULT_PROFILES_FILE, no code change.
- 2026-10-27: Run E_4cars_drive_v05_cal (4 cars, vmax 0.5): cars 0,1,3 100 %,
  car 2 98 % (950 ms gap at track edge, reappeared 28 cm away - probably off
  track / put back; Mark to confirm). Vision 15.8 ms avg, max 29.3, 12 deadline
  errors, 0 wrong IDs, ROI prediction error max 36 px < 96 px. Waiting for an
  email from the professor (Mark will paste it).
- 2026-10-27: Email from U. Ingelfinger (after talking with Prof. Traenkle):
  * Pairing was probably the problem; he can help today/tomorrow (already solved).
  * Marker size: do NOT increase; keep 21 mm, test when the camera is on the
    ceiling; if it fails, a different camera is needed.
  * He orders a NEW RPi for the ceiling (two-RPi setup).
  * Calibration is NOT needed.
  * Kickoff meeting: Monday in 2 weeks at 15:3x (probably Mon 2026-11-09, 15:30;
    confirm date and time).
  * ROI: up to 10 frames can be lost in some situations (besides speed).
    Task: calculate the ROI size and how many frames can be lost at top/normal
    speed, define how to react when a car is not found anymore, then test.
  Note: the measured message-flow pauses (90-350 ms) are such frame losses.
  Current RoiTracker counts processed frames, so lost frames (never received)
  are not in the prediction -> time-based prediction needed.
- 2026-10-27: ROI v2 implemented + built (backups: code_backups/*_v1_* = before,
  *_v2_* = after; launch madpicam_E3_roi_v2_2026-10-27.launch):
  * time-based prediction and ROI size from camera timestamps: half = base
    (RoiSizeFactor x marker) + RoiVMax(0.68 m/s) x px/m x (elapsed - 25 ms),
    cap RoiMaxHalfSize 300 px; track deleted after RoiMaxLostTime 0.5 s;
  * adaptive tile search: RoiExpectedCars 4 -> tile only every RoiTileEveryN
    (10) frames while all 4 cars are tracked, otherwise every frame (Mark: no
    track-area restriction "B");
  * clearer display (tile grid, active tile labelled, white ROIs in gray);
  * test params TestDropEvery [s] / TestDropCount (drop frames on purpose).
  Calculation: ~/src/mad-thesis/notes/lost_frames_roi_calculation.md.
  Feature list for presentation/thesis: ~/src/mad-thesis/notes/features_for_thesis.md
  (Mark wants all features in the presentation and thesis).
  Next: test v2 with a normal 4-car run. Mark: do NOT run the dropped-frames
  test (TestDropEvery stays 0 = off).
- 2026-10-27 end of day: ROI v2 built but NOT yet tested live. NEXT SESSION:
  (1) run 1 = normal 4-car run at vmax 0.3 with ROI v2 (compare with
  E_4cars_drive_v03_cal: vision 16.4 ms avg; expect lower with adaptive tile);
  (2) check behaviour after real pauses; (3) update features_for_thesis.md and
  the presentation material; (4) reply to U. Ingelfinger (pairing solved,
  confirm kickoff Mon 2026-11-09 15:30?); (5) commit/push thesis repo (ask).
  Launch file is in setup E3 (NV21 + ROI v2, RoiExpectedCars 4). WiFi on.
- 2026-11-11: NEW TASKS (from the supervisors, after the kickoff period):
  1. PRIO 1: path-following control of the Turbo Racing car on a 3 x 2 m
     track with high image resolution (scope now includes control).
  2. Is the RPi 4 sufficient for the high-res vision, so work can continue on
     an RPi 4 without waiting for the RPi 5? -> DONE by Mark: report
     ~/src/mad-thesis/reports/2026-11-10_RPi4_vs_RPi5_report.pdf (estimate from
     Geekbench factor 1.87-2.25: RPi 4 vision 21-34 ms, end-to-end 36-45 ms >
     25 ms -> not sufficient; recommends a 1-hour confirmation test on an RPi 4
     or an offline frame benchmark on both boards).
- 2026-11-11: Task 1 clarified by Mark: ignore the camera question for now; the
  3 x 2 m track will be PROJECTED on the floor by a projector. Code read (no
  changes): overview in ~/src/mad-thesis/notes/path_following_overview.md.
  Found: TrackNode.py + trackparams.yaml (MAD76 curbs/ideal line), mbmadtrack
  (C++ segment-based generator for 2.7 x 1.8 m MAD24, same get_waypoints
  service), hard-coded sizes CarParameters.hpp a1total 0.935/a2total 0.490 and
  send_maneuver.py TRACK_SIZE [0.8, 0.45]. Missing: track design, projector
  image generator, projector-track alignment, frame markers for 3 x 2 m.
- 2026-11-11: Shown the existing tracks: (1) MAD76 trackparams.yaml (plot
  notes/figures/track_mad76_today.png); (2) Prof. Traenkle's MAD24 track from
  mbmadtrack: 2.70 x 1.80 m oval-like circuit with clothoid corners, lane
  0.54 m (width 0.45 x 1.2), lap 6.12 m, 6 parking spots (plot
  notes/figures/track_mad24_mbmadtrack.png). mbmadtrack cannot be built without
  MAD24=ON, which also needs mbmadmsgs rebuilt with MAD24 (core package) ->
  NOT done; instead the geometry code was compiled standalone without ROS
  (notes/trackgen/gen.cpp, output track_mad24.csv). Workspace unchanged
  (one failed colcon build of mbmadtrack, nothing installed).
- 2026-11-11: Track options figure for the email to Prof. Traenkle:
  notes/figures/track_options_1to64.png. Option 1: MAD76 mat scaled x2.99 into
  2.70 x 1.80 m (5 cm margin): lane 43 cm, lap 5.5 m. Option 2: mbmadtrack MAD24
  with width 0.1333 -> lane 16 cm, lap 7.4 m, 6 parking spots
  (notes/trackgen/gen2.cpp, track_mad24_lane16cm.csv). Lane 16 cm proposal:
  MAD76 lane 14 cm / car 25 mm = 5.7 x car width; 1:64 car ~29 mm -> ~16 cm.
  Email (path questions only: track option, lane width 16 cm with reasoning,
  scope use vs develop controller) drafted; Mark sends it.
- 2026-11-11: Mark: 16 cm too narrow. Proposed track width for option 2: 30 cm
  (width param 0.25 -> 30 cm, lap 6.9 m; two 1:64 cars side by side with room;
  MAD24 original 54 cm for ~7.7 cm wide 1:24 cars = 7 car widths, MAD76 14 cm =
  5.7 car widths, 30 cm = ~10 car widths of 2.9 cm). Figure redrawn
  (notes/figures/track_options_1to64.png, data trackgen/track_mad24_lane30cm.csv).
- 2026-11-11: Option 1 redrawn with exactly 30 cm width: centre line of the
  mat (mean of sl/sr) scaled x3.18, edges +-15 cm (trackgen/track_mat_scaled_30cm.csv),
  lap 5.84 m. Tightest centre-line radius 12 cm (a kink of the measured mat data
  at s1 ~1.0, s2 ~0.85) -> visible corner on the outer edge; needs smoothing
  before real use. Option 2: 30 cm, lap 6.9 m.
- 2026-11-11: Option 1 redrawn clean (Mark: looked bad): edges of the mat
  smoothed with periodic splines, centre line from nearest-point midpoints,
  scaled x3.14, edges +-15 cm, lap 6.0 m; tightest centre-line radius ~17 cm is
  the real hairpin of the mat. Script notes/trackgen/option1_smooth.py, figure
  notes/figures/track_options_1to64.png (both options, 30 cm, filled road).
  Final email to Prof. Traenkle + U. Ingelfinger drafted (apology for many
  mails; track option, width 30 cm with reasoning, scope; request for exactly
  defined task points).
- 2026-11-11: Run E3_4cars_roiv2_v03 (ROI v2, 4 cars): vision processing 6.35
  ms avg (max 24.5), 0 deadline errors (ROI v1: 16.4 ms, 12 errors) -> adaptive
  tile search works. Driving invalid: only car 0 moved 1.3 m, cars 1-3 stayed;
  cars were standing close together at the start line. 1st start of the day
  froze (car 0 controller dds.asyn spin on core 0 -> rc node starved, remotes
  off, vision crashed). Mark declined the DDS XML fix again ("try again").
- 2026-11-11: 2 of 3 starts froze today (car 0 / car 1 controller dds.asyn).
  Mark approved trying the DDS XML fix; file created and tested (loads without
  errors). Next: start with the export line, verify DDS thread priorities in
  the controllers, then 4-car run with record_run.py + record_ctrl.py.
- 2026-11-11: WITH DDS fix: dds.asyn + dds.ev threads at normal priority in all
  4 controllers (dds.udp/shm still RT 90), control loops RT 90. Run
  E3_4cars_roiv2_v03_ddsfix: all 4 cars drove, vision 6.1 ms avg (max 34),
  4 deadline errors, 39.6 msg/s, 100 % detection, visionnode CPU 63 %;
  record_ctrl.py: all 4 got the maneuver, sent inputs, prob 1 always.
  Distances 17-24 m (best so far). Fix worked on the first start.
- 2026-11-11: "Only car 0 drives" analysed live: cars 1-2 controllers subscribed
  to /mad/carN/maneuver (reliable) and /mad/locate/carobs, locate prob 1, but 0
  carinputs and 0 ctrlreference -> mbmadctrl step condition (carLocated &&
  driveCmdRelease) false -> maneuver not received. Re-send: car 1 started;
  `--carid 2` re-send: car 2 started. Workaround confirmed (see State).
- 2026-11-11: ROOT CAUSE "only car 0 drives" (read in code): send_maneuver.py
  publishes the maneuver ONCE right after start (main: node.step()), with
  TRANSIENT_LOCAL durability (line 82). mbmadcar (car 0) subscribes
  reliable+transient_local (mbmadcar/src/CarCtrlNode.cpp:91) -> gets the kept
  message after discovery -> always works. mbmadctrl (cars 1-3) subscribes
  reliable+VOLATILE (mbmadctrl/src/CarCtrlNode.cpp:66) -> message lost if
  discovery not finished at publish time -> random. Fix options (control code,
  ask professor): (a) mbmadctrl qosReliable.reliable().transient_local();
  (b) send_maneuver waits for subscribers / publishes periodically.
- 2026-11-11 (after reboot): send_maneuver_wait.py works: all 4 controllers got
  the maneuver at the same moment. Run E3_4cars_wait_v03: cars 0,1,3 drove;
  car 2 got commands but did not move (car itself: battery/radio?), then
  vanished at (0.35, 0.16) at t=15.5 s, probably hit by car 0 (1.1 s gap 6 cm
  away). Vision 9.9 ms, 117 % CPU (tile every frame while a car is missing).
- 2026-11-20: Mark's own work (phase 2, outside this chat) reviewed: track E
  (4 hairpins, 18 cm, 2.10 x 1.55 m), track_E_full.m, trackparams_E.yaml,
  projector images, frame marker params (S1 [0.04,2.06,2.06,0.04], S2
  [0.04,0.04,1.51,1.51]). Open in the YAML: sr repeats points and sopt has 3-4 cm
  steps in the hairpins (nearest-point pairing in step 5); supervisor OK for track
  E; TrackNode test. Phase 2 about 80 % (estimate).
- 2026-11-20: Phase 1 started: new Pi madp02cam connected to the lab switch,
  IP/MAC read and sent to U. Ingelfinger, SSH key copied, clone checked
  (measured: identical code, build, files; NTP synced). Two-Pi plan explained and
  saved in ~/src/mad-thesis/notes/two_pi_setup.md. Next: launch file "full
  without camera" for madp02, talker/listener network test, Monday ceiling mount.
- 2026-11-20: Camera flag added (Mark approved): mbmad/launch/madpislfull.launch
  and madpicamrc.launch got `<arg name="camera" default="true"/>`; madpicam.launch
  is included only if camera is true. Two-Pi setup on madp02:
  `ros2 launch mbmad madpislfull.launch camera:=false`; madp02cam runs
  `ros2 launch mbmad madpicam.launch`. Checked without starting nodes: 16 nodes
  default, 13 with camera:=false. Backups in ~/src/mad-thesis/config/launch_backups/
  (*_before_cameraflag_2026-11-20.launch). Camera port: CAM/DISP 0 (i2c@88000) on
  both Pis. Not yet tested live (camera still on madp02).
- 2026-12-07: SMALL MARKER (21 mm, ceiling) improved, track G, car 0 (measured). Root cause found offline on 558
  raw frames: the marker square is always found, only the bit reading fails (mostly at ~45 deg); the custom
  dictionary (8,3) has Hamming distance 2 (car 0 vs frame marker 6) -> maxCorrectionBits 0. New vision launch
  args on madp02cam (all OFF by default = old behaviour, verified byte-identical on recorded frames):
  roi_scale (car ROIs upscaled), roi_small_thresh (threshold windows 3/15/4), roi_car_dict (car ROIs: dictionary
  of cars 0-3, distance 3, 1-bit correction), frame_marker_boxes (display only, default true, boxes F4-F7 for
  U. Ingelfinger). Live 40 s runs: G2 old 37.8 % found, stuck at one spot (gap 2.1 s); G3 x2+small thresh 85.3 %,
  gap 0.12 s; G4 + car dict 94.7 %, gap 0.07 s, locate prob=1 83 %, 9.5 m in 40 s, vmax reached 0.77 m/s,
  vision time unchanged (~13 ms), 0 ghost IDs. Use: `... roi_scale:=2.0 roi_small_thresh:=true roi_car_dict:=true`.
  Full report: ~/src/mad-thesis/results/small_marker_2026-12-07/README.md. Open: 4-car test (ghost risk of 1-bit
  correction), locate start race (locate exits at launch, start it manually), ROI vMax 0.68 vs measured 0.77.
- 2026-12-09 (measured): car 0 RC motor recalibrated (+0.04 fwd / -0.06 back). Vision crash once at 15:47 (exit -6,
  window on, after 14 min, error text not captured). Full speed G5: 90.0 % found (0.45 m/s); motion blur measured only
  +0.5 px, limit is the ~2.6 px bit cell; exposure 2500/gain 8.4 worse (83.8 %) -> keep 3500/6.0. New launch arg
  display_image (default true): window off -> 0 skipped frames, vision max 14 ms (G7). vmax 0.3 window off: 95.5 % (G8).
  Pedal jerks = controller brakes on every single missed frame (locate prob<1, Car.hpp degrade / CarCtrlNode
  EventLocationDegraded) -> question for Prof. Traenkle. Camera Sharpness 2/4 and Contrast 1.5: no real effect,
  kept 1.0. Report: ~/src/mad-thesis/results/small_marker_2026-12-07/README.md sections 8-10.
- 2026-12-11: U. Ingelfinger's OpenCV suggestions checked offline (minMarkerPerimeterRate, errorCorrectionRate 0.8,
  SUBPIX, minDistanceToBorder, zoom off): none improves detection; rate 0.8 = 0 correction bits (-5 %); zoom off same
  found % but 3x more wrong IDs offline. Mark: only real-hardware results count -> test plan H0-H5 (window stays on).
  H0 reference measured: 93.8 % found, gap 3 frames, prob=1 81 %, 0 wrong IDs. Open: H1 zoom off, H2 4-car ghost test,
  H3 jolt vs speed, H4 Uwe values live, sync madp02cam vision files to madp02 for git. Report section 11.
- 2026-12-11 (measured, window on): H1 zoom off 94.8 %, H4 Uwe values (minMarkerPerimeterRate 0.01, SUBPIX,
  minDistanceToBorder 0) 94.8 % vs H0 93.8 % -> no gain; H4 code restored (md5 3cd1fa8e). H2 4 cars (1-3 standing):
  car dict ON 95-96 %, OFF 89.4 %, 0 wrong IDs both. H3 jolt = low speed: vmax 0.2 pedals at start point 0.04 65 %
  of time, 15 drops to 0 (0.5: 1). Misses 3.3 % straight vs 12 % at 45 deg marker angle. Vision crash #2 (exit -6,
  18:21, window on), text not captured. Next: offline test "read with known ID", then bridging. Report sec. 11.4.
