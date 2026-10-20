# Code base state – 20 Oct 2026

## Branch `highres` vs `main` (repo `modbas/mad2`)
- `highres` (c72c507b, 6 Oct 2026) has **no commits of its own**: it is an ancestor of
  `origin/main` (cfef5b2c, 19 Oct 2026). `git diff origin/main...highres` is empty for
  `mad_ws/src/mbmadvisionaruco` and `mad_ws/src/mbmad/launch`.
- Only local change: `mad_ws/src/mbmad/launch/madpicam.launch`, `AnalogueGain` 3.0 -> 6.0
  (uncommitted, by the professor). Snapshot: `config/madpicam_baseline_old_lens.launch`.
- Resolution on `highres` is still 800x600; 1456x1088 and 1024x768 are commented out
  in `madpicam.launch`. VisionNode undistorted image size default: 860x645.

## What `origin/main` added (commits cd0d79ce, 5e7d7f54, 82a6037a, 7fe81d8e)
- Direct libcamera capture in the vision node: `src/CameraStream.hpp`, parameter
  `UseCameraRos` (default `true`). With `false`, `camera_ros` is not used.
- Hard-coded camera matrix and distortion coefficients (~800x600) in `VisionNode.cpp`
  for the direct-capture path.
- Mutex around the shared image (`cvImgMutex`), `processImage()` split out of `imageCallback()`.
- `CMakeLists.txt` / `package.xml`: link against libcamera.
- `madpicam.launch`: `camera_ros` node commented out, `UseCameraRos=false`.
- `madpislctrl.launch`: car0 -> car1 (not perception related).

## Camera settings with direct capture (`CameraStream.hpp` on main)
Values are fixed defaults in `CameraStream.hpp`. Setters exist (`setSize`, `setFrameRate`,
`setExposureTime`, `setAnalogueGain`) but `VisionNode.cpp` does not call them, so the
launch file has no effect.

| Setting | CameraStream.hpp default (main) | Baseline (camera_ros, madpicam.launch) |
|---|---|---|
| Resolution | 800x600 | 800x600 |
| Frame rate | 40 fps | 40 fps (FrameDurationLimits 25000 µs) |
| Exposure | 2000 µs, auto-exposure off | 2000 µs |
| Analogue gain | **3.0** | **6.0** |
| Pixel format | RGB888 | XBGR8888 |

Consequence: record gain and pixel format for every measurement; a direct-capture test on
main is not at the baseline gain without a code change. Idea: expose resolution, fps,
exposure and gain as ROS parameters that call the existing setters before `openCamera()`.
