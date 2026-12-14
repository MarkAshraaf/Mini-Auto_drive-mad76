# How to start the system (state 14 Dec 2026)

Two Raspberry Pi 5 work together:

| Pi | Where | What runs there |
|---|---|---|
| **madp02cam** (10.30.77.214) | ceiling | camera + vision (finds the car markers) |
| **madp02** | desk | RC remotes, track, locate, car controllers, display |

The code on both Pis is in `~/src/mad2` (branch `highres`). A copy of it is in this repository in
`mad2_highres/` (see the end of this file for how to rebuild from it).

## 0. Before you start
- Projector on, track G visible on the floor, the 4 frame markers (IDs 4-7) visible.
- All RC remotes in the box switched ON, cars switched ON (car LEDs stop blinking when connected).
- Cars that should not drive: put them beside the lane, not on it (otherwise car 0 stops behind them).
- Work in the VNC desktop (Remmina), so the live camera window can open.

## 1. Setup lines (in EVERY new terminal, on both Pis)
```bash
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
export ROS_DOMAIN_ID=221
export FASTRTPS_DEFAULT_PROFILES_FILE=~/src/mad-thesis/config/fastdds_threads.xml
source ~labor/src/ros_ws/install/setup.bash
source ~/src/mad2/mad_ws/install/setup.bash
```
- `ROS_DOMAIN_ID=221`: both Pis must use the same number, otherwise they do not see each other.
- `fastdds_threads.xml`: DDS freeze fix (DDS threads at normal priority instead of real-time 90).

## 2. Terminal 1 - madp02cam: camera + vision
```bash
ros2 launch mbmad madpicam.launch
```
All settings for track G and the small 21 mm markers are now the defaults (since 11 Dec 2026):

| Argument | Default | Meaning |
|---|---|---|
| `s1_min s1_max s2_min s2_max` | 0.10 2.00 0.11 1.44 | positions of the frame markers of track G [m] |
| `roi_scale` | 2.0 | car ROIs zoomed x2 before ArUco (1.0 = off) |
| `roi_small_thresh` | true | small threshold windows for the thin marker border |
| `roi_car_dict` | true | car ROIs read only car markers 0-3, with 1-bit correction |
| `roi_paper_read` | true | if a car is missed, read its marker through the white paper square |
| `display_image` | true | live window (false = no window, saves CPU) |
| `frame_marker_boxes`, `frame_marker_live` | true | boxes and "seen / NOT SEEN" for the frame markers in the window |

Check in the terminal: `RoiPaperRead on (max bits 1, max run 3)`.
Each value can be changed for one start, e.g. `ros2 launch mbmad madpicam.launch roi_paper_read:=false`.
Full explanation: comments in `mad2_highres/mad_ws/src/mbmad/launch/madpicam.launch`.

## 3. Terminal 2 - madp02: control
```bash
ros2 launch mbmad madpislfull.launch camera:=false
```
- `camera:=false` is needed on madp02 (the camera runs on madp02cam). Type it every time.
- The track is track G by default (since 11 Dec 2026):
  `mbmadvisionaruco/data/trackparams_G.yaml`, chosen in `mbmad/launch/madpitrack.launch`.
  Small MAD76 mat instead: add `trackparams:=$(ros2 pkg prefix mbmadvisionaruco)/share/mbmadvisionaruco/data/trackparams.yaml`.

## 4. Terminal 3 - madp02: only if locate exits at the start
Look in terminal 2 for `locate ... process has died`. Then (setup lines first):
```bash
taskset -c 0 ros2 run mbmadlocate locatenode --ros-args -r __node:=locate -r __ns:=/mad/locate -r /diagnostics:=diagnostics
```

## 5. Terminal 4 - madp02: let car 0 drive
```bash
ros2 run mbmadcar send_maneuver.py --carid 0 --vmax 0.3
```
- `--vmax`: speed in m/s (tested 0.2, 0.3, 0.5). Send again with another value to change the speed.
- Without `--carid`, all 4 cars get the maneuver. Since 14 Dec 2026 all cars use the controller of car 0 (`mbmadcar`).
  Cars 0, 2, 3 drove well on track G (observed); car 1 has a pairing problem.
  Old controllers for cars 1-3: add `same_ctrl:=false` to the launch command in step 3.
- Since 14 Dec 2026 `send_maneuver.py` itself waits until the controller is ready (fixes "only car 0 drives");
  the separate `send_maneuver_wait.py` is no longer needed.

## 6. Record a test run (optional, madp02)
```bash
cd ~/src/mad-thesis/results/runs
python3 ~/src/mad-thesis/results/small_marker_2026-12-07/offline/record_full.py <run_name> 40 .
```
Prints found %, gaps, locate prob, pedals; saves `<run_name>_*.csv`. Pedal check:
`python3 ~/src/mad-thesis/results/small_marker_2026-12-07/offline/pedal_analysis.py <run_name>`.

## 7. Stop
Ctrl+C in all terminals (madp02 first, then madp02cam).

## Known problems
| Problem | What to do |
|---|---|
| locate exits at start | start it by hand (step 4) |
| car 0 does not drive | check locate is running and car 0 is found (live window); send the maneuver again |
| car 0 stops on the track | another car on the lane (ACC) - move it beside the lane |
| vision crashed (exit -6), happened twice with window on | copy the last lines of terminal 1 before restarting; for the next start: `ulimit -c unlimited` and `... 2>&1 \| tee vision_$(date +%m%d_%H%M).log` |
| pedals high at the same speed | car battery weak - charge |
| Pi freezes with cars connected | the DDS fix (setup line 3) must be set in every terminal |

## Rebuild from this repository (e.g. on a new Pi)
`mad2_highres/` is a copy of `~/src/mad2` (branch highres + changes of 11 Dec 2026), without `.git` and
build folders. ROS 2 Jazzy comes from the lab installation `~labor/src/ros_ws` (not in this repo).
```bash
cp -r mad2_highres ~/src/mad2            # or use the lab repo, branch highres
cd ~/src/mad2/mad_ws
source ~labor/src/ros_ws/install/setup.bash
colcon build --symlink-install           # COLCON_IGNORE files skip the packages that are not needed
mkdir -p ~/.ros/camera_info && cp <repo>/system/camera_info_madp02cam/* ~/.ros/camera_info/
```
Camera calibration files: `system/camera_info_madp02cam/` (camera Pi) and `system/camera_info_madp02/`.
The 1456x1088 file (i2c_88000) has NOMINAL values (not calibrated); vision needs it to start.
