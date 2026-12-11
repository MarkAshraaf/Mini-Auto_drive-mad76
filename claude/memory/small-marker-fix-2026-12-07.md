---
name: small-marker-fix-2026-12-07
description: 21 mm marker fix (roi_scale/roi_small_thresh/roi_car_dict launch args) — thesis key result; all data in results/small_marker_2026-12-07
metadata:
  node_type: memory
  type: project
  originSessionId: 76102d5d-d70b-4d56-a3c9-2dd82110b6d7
  modified: 2026-12-07T16:18:33.893Z
---

2026-12-07: Mark says this result will be used "a lot in the thesis — don't miss any data".
Everything is in ~/src/mad-thesis/results/small_marker_2026-12-07/ (README = method, root cause, before/after,
runs G1-G4, offline scripts, equivalence check, diffs, logs, MANIFEST.md5). Raw frames results/raw/G_21mm_1207
(1.4 GB, on madp02 + madp02cam only, not in git).

Mark's rule: keep launch-file defaults unchanged; switch the new options with arguments only:
`roi_scale:=2.0 roi_small_thresh:=true roi_car_dict:=true`.

**Why:** key thesis result (21 mm marker 37.8 % -> 94.7 % found live).
**How to apply:** any new run with these settings -> add it to that folder/README too; never delete those files
([[keep-old-files]]). Open: 4-car ghost-ID test with roi_car_dict.
