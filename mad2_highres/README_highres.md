# Branch `highres`: ceiling camera and projected track G

One camera on the ceiling finds the small cars (21 mm ArUco markers) on a track that a projector
shows on the floor. The cars follow this track by themselves.

Bachelor thesis of Mark Aziz, Heilbronn University (Prof. F. Tränkle, U. Ingelfinger).
State: 14 December 2026. The general description of MAD is in [README.md](README.md).

![Track G](mad_ws/src/mbmadvisionaruco/data/trackG_projector_4K_markers_0.10_0.11_right70mm_down75mm_clean.png)

## Contents
1. [Quick start](#1-quick-start)
2. [How the system works](#2-how-the-system-works)
3. [First installation](#3-first-installation)
4. [Start step by step](#4-start-step-by-step)
5. [Settings](#5-settings)
6. [How the small markers are found](#6-how-the-small-markers-are-found)
7. [Measured results](#7-measured-results)
8. [Changed files](#8-changed-files)
9. [Known problems](#9-known-problems)

## 1. Quick start
Run the [setup lines](#setup-lines-in-every-new-terminal) in every terminal first.

```bash
# madp02cam (camera + vision)
ros2 launch mbmad madpicam.launch

# madp02, terminal 1 (control)
ros2 launch mbmad madpislfull.launch camera:=false

# madp02, terminal 2 (car 0 drives with 0.3 m/s; without --carid all cars drive)
ros2 run mbmadcar send_maneuver.py --carid 0 --vmax 0.3
```
Stop: `Ctrl+C` in all terminals, first on madp02, then on madp02cam.

## 2. How the system works

| Raspberry Pi 5 | Place | Tasks |
|---|---|---|
| **madp02cam** | ceiling | camera and vision |
| **madp02** | desk | track, localisation, car controllers, remote controls, display |

```
 madp02cam                          madp02
 camera --> vision -- network --> locate --> car controller --> rc --> car
            (marker positions)                     ^
                                             track (track G)
```
Only the marker positions are needed on madp02. The camera images stay on madp02cam.

| Part | Value |
|---|---|
| Camera | Raspberry Pi Global Shutter Camera (Sony IMX296), 1456 x 1088, 40 fps |
| Lens | Fujinon DF6HA-1B, 6 mm, f/4 |
| Camera height | 2.545 m above the track |
| Image format | NV21; vision uses only the grey part of the image |
| Exposure / gain | 3500 µs / 6.0 |
| Car markers | 21 mm, IDs 0-3, about 26 px wide in the image |
| Frame markers | IDs 4-7 at the corners of the track |
| Track G | 2.10 m x 1.55 m floor area, lane 0.18 m wide |

**Do not change the frame rate** (`FrameDurationLimits` 25000 = 40 fps). The sample time of the
system depends on it.

## 3. First installation
Do this on both Pis. ROS 2 Jazzy must be installed (in the lab: `~labor/src/ros_ws`).

**1. Get the code and build it**
```bash
git clone -b highres git@github.com:modbas/mad2.git ~/src/mad2
cd ~/src/mad2/mad_ws
source ~labor/src/ros_ws/install/setup.bash
colcon build --symlink-install
```
On the lab Pis, packages that are not needed are skipped with local `COLCON_IGNORE` files.
These files are not in this branch, so a new clone tries to build all packages.

**2. Camera info file (only madp02cam)**

Without this file the vision node stops at the start (exit code -6). Save the text below as
`~/.ros/camera_info/imx296__base_axi_pcie_120000_rp1_i2c_88000_imx296_1a_1456x1088.yaml`.
If the file already exists, do not overwrite it.

<details><summary>Show the file</summary>

```yaml
image_width: 1456
image_height: 1088
camera_name: imx296__base_axi_pcie_120000_rp1_i2c_88000_imx296_1a_1456x1088
camera_matrix:
  rows: 3
  cols: 3
  data: [1739.13, 0, 727.5, 0, 1739.13, 543.5, 0, 0, 1]
distortion_model: plumb_bob
distortion_coefficients:
  rows: 1
  cols: 5
  data: [0, 0, 0, 0, 0]
rectification_matrix:
  rows: 3
  cols: 3
  data: [1, 0, 0, 0, 1, 0, 0, 0, 1]
projection_matrix:
  rows: 3
  cols: 4
  data: [1739.13, 0, 727.5, 0, 0, 1739.13, 543.5, 0, 0, 0, 1, 0]
```
</details>

The values are calculated from the lens and the pixel size. They are **not a calibration**. The image
is not undistorted (`Undistort` = false), because this lens has only little distortion.
The name is for camera port CAM/DISP 0 (`i2c_88000`).

**3. DDS file against freezing (both Pis)**

With the normal DDS settings the Pi sometimes froze when cars were connected: a DDS thread used a whole
CPU core with real-time priority 90. This file gives these threads normal priority. Save it as
`~/fastdds_threads.xml`. On the lab Pis it is `~/src/mad-thesis/config/fastdds_threads.xml`.

<details><summary>Show the file</summary>

```xml
<?xml version="1.0" encoding="UTF-8" ?>
<dds xmlns="http://www.eprosima.com/XMLSchemas/fastRTPS_Profiles">
  <profiles>
    <participant profile_name="mad_dds_threads_normal_prio" is_default_profile="true">
      <rtps>
        <builtin_controllers_sender_thread>
          <scheduling_policy>0</scheduling_policy>
          <priority>0</priority>
        </builtin_controllers_sender_thread>
        <timed_events_thread>
          <scheduling_policy>0</scheduling_policy>
          <priority>0</priority>
        </timed_events_thread>
        <builtin_transports_reception_threads>
          <scheduling_policy>0</scheduling_policy>
          <priority>0</priority>
        </builtin_transports_reception_threads>
      </rtps>
    </participant>
  </profiles>
</dds>
```
</details>

## 4. Start step by step

### Before the start
- **Projector:** show the [track G image](mad_ws/src/mbmadvisionaruco/data/trackG_projector_4K_markers_0.10_0.11_right70mm_down75mm_clean.png)
  (3840 x 2160) full screen, without zoom.
- **Frame markers:** put them on the four white squares with the cross:

  | ID | Place in the track picture | s1 [m] | s2 [m] |
  |---|---|---|---|
  | 4 | bottom left | 0.10 | 0.11 |
  | 7 | bottom right | 2.00 | 0.11 |
  | 5 | top right | 2.00 | 1.44 |
  | 6 | top left | 0.10 | 1.44 |

- **Remote controls and cars:** switch all of them on. The lights of a car stop blinking when it is connected.
- **Cars that do not drive:** put them beside the lane. A driving car can stop behind a car that is on the lane, or overtake it.
- **Desktop:** on madp02cam, work in the desktop (VNC), not only in SSH, because a live camera window opens.

### Setup lines in every new terminal
On both Pis:
```bash
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
export ROS_DOMAIN_ID=221
export FASTRTPS_DEFAULT_PROFILES_FILE=~/src/mad-thesis/config/fastdds_threads.xml   # or your own path
source ~labor/src/ros_ws/install/setup.bash
source ~/src/mad2/mad_ws/install/setup.bash
```
`ROS_DOMAIN_ID` must be the same on both Pis, otherwise they do not see each other.

### Step 1: camera and vision (madp02cam)
```bash
ros2 launch mbmad madpicam.launch
```
Check: the live window opens, the four frame markers show `seen`, and the terminal shows
`RoiPaperRead on (max bits 1, max run 3)`.

### Step 2: control (madp02)
```bash
ros2 launch mbmad madpislfull.launch camera:=false
```
`camera:=false` is needed because the camera runs on the other Pi.

Check: if the terminal shows `locate ... process has died`, start locate by hand in a new terminal:
```bash
taskset -c 0 ros2 run mbmadlocate locatenode --ros-args -r __node:=locate -r __ns:=/mad/locate -r /diagnostics:=diagnostics
```

### Step 3: drive (madp02)
```bash
ros2 run mbmadcar send_maneuver.py --carid 0 --vmax 0.3
```
- `--vmax` is the speed in m/s. Tested on track G: 0.2, 0.3 and 0.5. Send the command again to change it.
- `--carid` is the car number (0-3). Without it, all four cars get the command. Put them on the track with
  some distance between them. A car can overtake another car that is close ahead.
- The script waits up to 30 s until the car controller is connected and then shows
  `all controllers connected after ... s`.

## 5. Settings
The defaults are for track G. Change a value for one start with `name:=value`, without a new build:
```bash
ros2 launch mbmad madpicam.launch display_image:=false
```

**`madpicam.launch`**

| Argument | Default | Meaning |
|---|---|---|
| `s1_min`, `s1_max`, `s2_min`, `s2_max` | 0.10, 2.00, 0.11, 1.44 | centres of the frame markers [m] |
| `camera_height` | 2.545 | camera above the track [m] |
| `marker_height` | 0.0165 | car marker above the track [m] |
| `roi_scale` | 2.0 | zoom of the car search box; 1.0 = off |
| `roi_small_thresh` | true | small threshold windows for the thin marker border |
| `roi_car_dict` | true | search only car markers 0-3 and correct 1 wrong bit |
| `roi_paper_read` | true | read a missed marker with the help of the white paper square |
| `display_image` | true | live window; false saves CPU time |
| `frame_marker_boxes` | true | boxes around the frame markers in the window |
| `frame_marker_live` | true | `seen / NOT SEEN` at the frame markers |

Write lengths with a decimal point (`2.0`, not `2`).

**`madpislfull.launch`**

| Argument | Default | Meaning |
|---|---|---|
| `camera` | true | false = camera and vision run on another Pi |
| `same_ctrl` | true | true = all cars use the controller of car 0 (`mbmadcar`); false = cars 1-3 use `mbmadctrl` (neural network, made for the small mat) |
| `trackparams` | `trackparams_G.yaml` | file with the track; `trackparams.yaml` is the small MAD76 mat |

**Back to the small MAD76 mat:** set the track file and the frame markers. Set `camera_height` to
your real camera height too.
```bash
# madp02cam
ros2 launch mbmad madpicam.launch s1_min:=0.0 s1_max:=0.80 s2_min:=0.0 s2_max:=0.45 camera_height:=<height in m>
# madp02
ros2 launch mbmad madpislfull.launch camera:=false same_ctrl:=false trackparams:=$(ros2 pkg prefix mbmadvisionaruco)/share/mbmadvisionaruco/data/trackparams.yaml
```
`same_ctrl:=false` gives cars 1-3 their old controller back.

## 6. How the small markers are found
From the ceiling a car marker is only about 26 px wide, so one bit is only a few pixels. The normal
ArUco search often found the square but could not read the bits, mostly when the car was turned by about 45°.

1. **Search boxes (ROI tracking).** The program predicts where each car will be and searches only in a box
   around this point. This is much faster than searching the whole image. New or lost cars are found with
   a search in image tiles.
2. **Zoom and small threshold windows.** The box is enlarged 2x, and the threshold fits the thin border.
3. **Car dictionary.** In the boxes only the IDs 0-3 are allowed. Their codes differ in at least 3 bits, so
   one wrong bit can be corrected.
4. **Paper square.** If a car is still missed, the program looks for the white paper square around the
   marker, calculates the marker corners from it (factor 0.624) and reads the bits there. The result is used
   only if position, size, angle and bits fit the expected car, for at most 3 frames in a row.

The code is in [`RoiTracker.hpp`](mad_ws/src/mbmadvisionaruco/src/RoiTracker.hpp), and
[`VisionNode.cpp`](mad_ws/src/mbmadvisionaruco/src/VisionNode.cpp) uses it. In the C++ code all these methods
are off by default; `madpicam.launch` switches them on.

## 7. Measured results
Car 0 on track G, 21 mm marker, real hardware, one run of 40 s for each row. "Found" is the share of the
frames in which car 0 was found.

**Effect of the steps at 0.3 m/s**

| Setting | Found |
|---|---|
| search boxes only | 37.8 % (69.8 % in another run) |
| + zoom and small threshold windows | 85.3 % |
| + car dictionary | 93.8 % (94.7 % in another run) |
| + paper square | **99.0 %** |

- In the 37.8 % run the car got stuck several times at a place where its marker was hard to read. This makes the
  number lower than in the other run with the same setting.
- The zoom alone gave no clear gain in a later test (93.8 % with zoom, 94.8 % without, other settings on).

**Without and with the paper square**

| Test | Without | With | Longest gap without / with |
|---|---|---|---|
| 0.3 m/s | 93.8 % | **99.0 %** | 3 / 1 frames |
| 0.5 m/s | 93.1 % | **99.1 %** | 7 / 3 frames |
| 0.3 m/s, cars 1-3 standing on the track | 95.0 % | **99.0 %** | 3 / 2 frames |

There were no wrong IDs in the three runs with the paper square. Each row is a single run, so small
differences between runs are normal.

## 8. Changed files

| File | Change |
|---|---|
| `mad_ws/src/mbmadvisionaruco/src/RoiTracker.hpp` | new: search boxes and reading of small markers |
| `mad_ws/src/mbmadvisionaruco/src/VisionNode.cpp` | uses RoiTracker, grey image, live window |
| `mad_ws/src/mbmadvisionaruco/CMakeLists.txt` | RoiTracker.hpp added |
| `mad_ws/src/mbmadvisionaruco/scripts/setexposuretime.sh` | exposure 2000 → 3500 µs |
| `mad_ws/src/mbmadvisionaruco/data/trackparams_G.yaml` | new: track G |
| `mad_ws/src/mbmadvisionaruco/data/trackG_projector_4K_...png` | new: image for the projector |
| `mad_ws/src/mbmad/launch/madpicam.launch` | settings for the ceiling camera and track G |
| `mad_ws/src/mbmad/launch/madpitrack.launch` | track G is the default |
| `mad_ws/src/mbmad/launch/madpislfull.launch`, `madpicamrc.launch` | argument `camera` |
| `mad_ws/src/mbmad/launch/madpislctrl.launch` | argument `same_ctrl`: all cars use the controller of car 0 |
| `mad_ws/src/mbmadcar/scripts/send_maneuver.py` | waits for the car controllers before sending |
| `matlab/vertical2/mbc/track_G_mbc.m` | new: MATLAB script for the shape of track G |

**The defaults changed.** To use the small mat on this branch, set the arguments shown in
[Settings](#5-settings).

## 9. Known problems

| Problem | What to do |
|---|---|
| `locate` stops at the start | start it by hand (step 2) |
| Car 0 does not drive | check that `locate` runs and that the live window finds car 0, then send the maneuver again |
| The lights of a car keep blinking | no radio connection: check that its remote control is on, then pair the car again |
| Car 0 stops on the track | another car is on the lane; put it beside the lane |
| Car needs more pedal for the same speed | the battery is probably weak; charge it |
| Pi freezes when cars are connected | set the DDS file in every terminal (setup lines) |
| Vision node stops with exit code -6 at the start | the camera info file is missing (section 3) |
| Vision node stops with exit code -6 while driving | happened twice, cause not known; save the last terminal lines, then restart |
| A single missed frame makes the car brake | the controller reacts when the `locate` probability is below 1; the paper square makes this rare |

**Still open**
- Cars 0, 2 and 3 drove well on track G with the controller of car 0 (14 December 2026). This was observed, not
  recorded, so there are no measured values for cars 2 and 3. Car 1 is not tested, because its radio pairing failed.
- The controller uses the parameters of car 0 for all cars.
- The camera lens is not calibrated.
