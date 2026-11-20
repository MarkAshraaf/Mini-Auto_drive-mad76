# Two-RPi setup (phase 1, ceiling camera) – plan and facts

State: 2026-11-20. Facts marked (measured) were read on the Pis; the rest is the plan.

## The two Pis
| | madp02cam (NEW, ceiling) | madp02 (desk, today's Pi) |
|---|---|---|
| Job | camera + vision node | rc node (remotes), track/locate, 4 controllers, mgmt |
| IP (DHCP, 20 Nov) | 10.30.77.198 | 10.30.77.209 |
| MAC eth0 | 98:fe:54:70:9c:cc (sent to U. Ingelfinger for a fixed IP) | 2c:cf:67:0c:a3:5a |
| Network | Cisco Catalyst 1000 switch in the lab, free port | same switch |

- madp02cam is a CLONE of madp02's SD card (made by U. Ingelfinger). Checked over SSH
  (measured, 20 Nov): branch highres, ROI code / VisionNode.cpp / madpicam.launch
  identical to madp02 (same md5), build present, thesis files present, user in group
  video, calibration files present, NTP synced, 70 GB free.
- Same machine-id on both Pis (2425f7a8...) because of the clone. No problem seen
  (different IPs). Fix later together (new machine-id on madp02cam), with Mark's OK.
- SSH key of maaziz@madp02 copied to madp02cam (ssh-copy-id): passwordless login
  `ssh maaziz@madp02cam.local`. Undo: remove the line in ~/.ssh/authorized_keys on madp02cam.
- Original madp02 SD card (source of the clone) is on the desk: keep it, do not overwrite.
- Monday: mount madp02cam on the ceiling with U. Ingelfinger; then move the camera to it.
- Always `sudo shutdown now` and wait for the LED before unplugging a Pi.

## How ROS 2 works across two Pis
No central server: nodes find each other by DDS discovery (multicast) when both Pis are
in the same network, with the same ROS_DOMAIN_ID (221) and the same RMW
(rmw_fastrtps_cpp). No code change needed. Risk: the managed switch could block
multicast -> test with a talker/listener first (fallback: Fast DDS unicast peers or
discovery server).

Split after the vision node: only poses go over the network (~4 kB/s, calc), not images
(~510 Mbit/s gray, calc).

## Which nodes where
| Launch file | Nodes | Pi |
|---|---|---|
| madpicam.launch (exists, unchanged) | camera_node, visionnode, exposure workaround | madp02cam |
| madpicamrc.launch without madpicam | rcnode, joystick | madp02 |
| madpitrack.launch | TrackNode, locate, 4x cardisplay | madp02 |
| madpislctrl.launch | 4 car controllers | madp02 |
| MgmtServer.py | management | madp02 |

madpislfull.launch = madpicamrc (camera + vision + rc + joy) + madpitrack + madpislctrl + mgmt.
DONE 2026-11-20 (Mark approved the flag idea): flag `camera` in madpislfull.launch and
madpicamrc.launch (default true = as before). On madp02 in the two-Pi setup:
`ros2 launch mbmad madpislfull.launch camera:=false`. Checked without starting nodes:
default 16 nodes, camera:=false 13 (madpicam.launch skipped). Backups:
config/launch_backups/*_before_cameraflag_2026-11-20.launch. No rebuild needed (symlink install).

## Live camera window
The vision node shows its window (DisplayImage=true, cv::imshow) on the screen of the Pi
it runs on. DECISION (Mark, 20 Nov): use VNC (Remmina) to madp02cam (10.30.77.198 /
madp02cam.local) and start the launch in a terminal INSIDE that VNC desktop.
Over plain SSH there is no screen -> the vision node may crash at imshow.
For measurement runs consider DisplayImage=false (VNC took ~59 % CPU on 11 Nov, measured).

## Starting: today vs later
Today (1 Pi): Remmina -> madp02; T1 `ros2 launch mbmad madpislfull.launch`;
T2 `python3 ~/src/mad-thesis/notes/scripts/send_maneuver_wait.py --vmax 0.3`.

Later (2 Pis): every terminal on BOTH Pis gets the same 5 setup lines:
```
export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
export ROS_DOMAIN_ID=221
export FASTRTPS_DEFAULT_PROFILES_FILE=~/src/mad-thesis/config/fastdds_threads.xml
source ~labor/src/ros_ws/install/setup.bash
source ~/src/mad2/mad_ws/install/setup.bash
```
1. Cars and remotes on.
2. Terminal A (VNC on madp02cam): `ros2 launch mbmad madpicam.launch`; wait for the live
   window with frame markers and cars.
3. Terminal B (VNC on madp02): `ros2 launch mbmad madpislfull.launch camera:=false`.
4. Check on madp02: `ros2 topic hz /mad/vision/caroutputs` -> about 40 Hz (network works).
5. Terminal C (madp02): `python3 ~/src/mad-thesis/notes/scripts/send_maneuver_wait.py --vmax 0.3`.
Stop: Ctrl+C in C, then B, then A. If madp02cam stops, locate prob drops -> controllers
go Degraded / SafetyHalt (existing logic).

## To measure (thesis)
- Network delay camera time -> arrival on madp02 (one-Pi reference: camera->vision 5.7 ms, run E, measured).
- msg/s on madp02 (40?), and whether the 100-200 ms pauses disappear when VNC + vision
  run on another Pi than the controllers.
- Detection of the 21 mm markers at the ceiling height (~14 px, calc).

## Camera port (checked 2026-11-20)
On madp02 the camera cable is in **CAM/DISP 0** (Mark, label on the board); Linux reports
`/rp1/i2c@88000/imx296@1a` (measured, rpicam-hello --list-cameras). The port is part of
the camera_info file name: i2c_88000 = our nominal 1456x1088 file (new lens),
i2c_80000 = OLD-lens calibration. -> On madp02cam use **CAM/DISP 0** too, then check
over SSH that it shows i2c@88000. Both Pis off before (un)plugging the cable.
