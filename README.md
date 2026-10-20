# Mini-Auto-Drive MAD76 – High-Resolution Computer Vision

Bachelor thesis, Hochschule Heilbronn (supervisor: Prof. Frank Tränkle).
High-resolution perception for MAD76 (1:76 autonomous RC car racing).
The MAD source code lives in the lab repository `modbas/mad2`; this repository
holds only my thesis work: notes, configuration snapshots, calibration data and results.

## Task
1. Swap the lens to the Fujinon DF6HA-1B.
2. Raise the camera resolution from 800x600 to 1456x1088.
3. Mount the camera higher.
4. Test whether the 21 mm car markers are still detected and find where detection fails.

## Hardware
- Raspberry Pi 5 (madp02)
- Raspberry Pi Global Shutter Camera, Sony IMX296, max 1456x1088, 3.45 µm pixels
- Old lens: Raspberry Pi 6 mm wide-angle, CS-mount, strong barrel distortion
- New lens: Fujinon DF6HA-1B, 6 mm, f/1.2, C-mount, low distortion (with 5 mm C-CS adapter)
- Car markers: 21 mm, custom ArUco dictionary (8 markers, 3x3 bits, 1 border bit);
  frame markers IDs 4, 5, 6, 7; camera about 1.06 m above the track

## Layout
| Folder | Content |
|---|---|
| `calibration/old_lens/` | Copies of `~/.ros/camera_info` for the old lens (800x600, 1024x768, 1456x1088) |
| `config/` | Snapshots of camera/vision launch files used for measurements |
| `notes/` | Findings about the code base and setup |
| `results/` | Measurement results (fps, CPU load, latency, detection) |
| `CLAUDE.md` | Project context for Claude Code |
