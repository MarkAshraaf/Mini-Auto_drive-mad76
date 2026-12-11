# Ceiling camera, car 0: marker size test, 1 Dec 2026

All values measured, 60 s per run, vmax 0.3, two-RPi setup, camera 2.545 m (calc) above the mat,
1456x1088, 40 fps, exposure 2 ms, gain 6.0, ROI tracking. Raw data: `results/runs/<run>_*`.
Scripts: `notes/scripts/record_full.py`, `analyse_full.py`, `cpulog.sh`.

| | R1 | R2 | R4 (whole 60 s) | R4 (12-52 s, driving) | R3 |
|---|---|---|---|---|---|
| Run name | R1_car0_1201_1648 | R2_24mm_car0_1201_1736 | R4_24mm_gas_car0_1201_1743 | same | R3_21mm_car0_1201_1818 |
| Marker | not noted (ask Mark) | 24 mm, new print | 24 mm, new print | 24 mm, new print | 21 mm, fresh print (Mark) |
| Gas setting (TH-D/R) | old | old | new | new | new, TH-TRIM changed after R4 |
| Detection | 63.8 % (moving 0-32 s about 79 %) | 94.4 % | 92.5 % | 93.8 % | 76.5 % |
| Longest gap [frames] | 30 | 5 | 62 (car lifted by hand, likely) | 5 | 9 |
| locate prob = 1 | 23 % | 83 % | 82 % | 81 % | 32 % |
| locate prob = 0 | 26 % | 0 % | 2 % | 0 % | 6 % |
| Distance to ideal line, median / p95 [cm] | 0.8 / 1.7 | 1.2 / 1.7 | 1.1 / 17.5 | 0.9 / 2.1 | 1.1 / 4.4 |
| Speed, median [m/s] | not comparable (stopped) | 0.04 | 0.25 | 0.28 | 0.13 |
| Gas mean / max | 0.08 / 0.20 | 0.19 / 0.20 | 0.11 / 0.20 | 0.09 / 0.15 | 0.11 / 0.20 |
| Path [m] | 1.2 | 2.9 | 12.75 | 11.0 | 8.2 |
| Camera [fps] | 40.0 | 40.0 | 40.0 | | 40.0 |
| Vision -> madp02 [msg/s] | 39.0 | 39.2 | 39.0 | | 38.8 |
| Camera -> vision publish avg / p95 / max [ms] | 11.8 / 14.9 / 43.4 | 11.7 / 17.4 / 42.8 | 11.6 / 14.7 / 41.9 | | 12.3 / 24.2 / 42.9 |
| Frames never processed | 61 of 2401 | 44 of 2401 | 59 of 2401 | | 71 of 2401 |
| visionnode / VNC / camera_node CPU [%] | 54 / 58 / 20 | 53 / 54 / 19 | 54 / 57 / 19 | | 53 / 54 / 20 |

Fair comparison of the size: R4 (12-52 s) against R3. R1 and R2 differ from R4 in the gas setting.

## Notes
- R4: car 0 stood against the edge at (-0.06, 0.06) at 0-8 s and again from 54 s. At 53.6 s a few frames
  were lost before the bottom-left curve, prob fell to 0.4, the target point froze, steering stayed left,
  then prob 0 = safety halt.
- Weakest area: bottom left, 70-89 % found (R4).
- One run per setting so far (R3 and R4): differences of a few percent are not proven. Repeat each size twice.
- The network delay is not measurable (clock offset is larger than the delay).
- R3: 347 gaps in 60 s (243 single frames, 39 of 3 or more frames); R4 12-52 s: 78 gaps in 40 s (67 single,
  5 of 3 or more). 13 % of R3 the car stood (below 0.02 m/s).
- Differences R4 -> R3 besides the size: TH-TRIM and battery state (both markers are fresh prints).
- Script: notes/scripts/compare_runs.py
