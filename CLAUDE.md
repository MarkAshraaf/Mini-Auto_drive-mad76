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
- Repo ~/src/mad2, currently on branch highres, which has no own commits
  (it is an old point of main). I will work on main from now on.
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
  madpicam.launch, a hard-coded ~800x600 calibration that I will replace with
  proper calibration for the new lens and resolution.

## Plan and ideas
- Measure every change before/after: ros2 topic hz /mad/vision/caroutputs
  (40 fps?), htop (CPU load), mbsafe deadline diagnostics (camera to vision
  publish within 25 ms).
- Results table: 800x600 colour / 1456x1088 colour / 1456x1088 grayscale /
  direct capture or composition / corner-only undistortion; with fps, CPU, latency.
- Default: keep full-image undistortion (cv::remap); corner-only undistortion only
  if timing at full resolution fails.
- Grayscale camera format could cut image data 4x (ArUco only needs grayscale).

## Rules
- Always ask before changing files, switching branches or running git commands
  that change state (checkout, stash, pull, reset, commit, push).
- Work on my own branch created from main, never directly on main.
- Never delete or overwrite calibration files.
- Separate calculated estimates from measured results.
