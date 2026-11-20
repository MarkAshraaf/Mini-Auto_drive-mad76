# How to go back to an earlier setup (saved 2026-10-22)

The active launch file is
`~/src/mad2/mad_ws/src/mbmad/launch/madpicam.launch`.
To switch setups, copy one of the saved files over it. The system must be
stopped (Ctrl+C) first. No rebuild is needed for launch files.

| File in `launch_backups/` | Setup |
|---|---|
| `madpicam_A_colour_800_start_of_day.launch` | **colour (XBGR8888), 800x600, Undistort on**: exactly the state of this morning (gain 6.0) |
| `madpicam_B_colour_800_undist_off.launch` | colour, 800x600, Undistort off (run B) |
| `madpicam_D_colour_1456_roi.launch` | colour, 1456x1088, Undistort off, ROI tracking (run D) |
| `madpicam_E_nv21_roi_margin.launch` | grayscale NV21, 1456x1088, ROI tracking, ArucoMarginPerCell 0.3 (run E) |
| `madpicam_0_original_git.launch` | the file as in git (gain 3.0, before the professor's local change to 6.0) |

Example, back to the colour view of this morning:

    cp ~/src/mad-thesis/config/launch_backups/madpicam_A_colour_800_start_of_day.launch \
       ~/src/mad2/mad_ws/src/mbmad/launch/madpicam.launch

## Vision node code

The changed vision node behaves exactly like the original when the new
parameters are not set: RoiTracking defaults to false, ArucoMarginPerCell to
the OpenCV default 0.13, and colour images are converted to bgr8 as before.
So setups A and B run the original algorithm with the new binary.

To restore the original code completely (`code_backups/`):

    cd ~/src/mad2
    cp ~/src/mad-thesis/config/code_backups/VisionNode_original_git.cpp mad_ws/src/mbmadvisionaruco/src/VisionNode.cpp
    cp ~/src/mad-thesis/config/code_backups/CMakeLists_original_git.txt mad_ws/src/mbmadvisionaruco/CMakeLists.txt
    cd mad_ws && colcon build --symlink-install --packages-select mbmadvisionaruco

(`RoiTracker.hpp` may stay; it is unused then.) All code changes are also in
`code_backups/all_changes_vs_git_2026-10-22.patch`.

## Calibration

`~/.ros/camera_info/imx296__base_axi_pcie_120000_rp1_i2c_88000_imx296_1a_1456x1088.yaml`
was added (nominal values, not calibrated). It is only used at 1456x1088.
The old calibration files are unchanged.
