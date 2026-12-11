---
name: two-github-repos
description: "Two separate GitHub targets - mad2 branch highres (code only) vs Mark's own thesis repo Mini-Auto_drive-mad76 (all data); never mix them"
metadata:
  node_type: memory
  type: project
  originSessionId: 76102d5d-d70b-4d56-a3c9-2dd82110b6d7
  modified: 2026-12-11T19:54:37.464Z
---

Mark has TWO different push targets (he said "don't get confused", 2026-12-11):

1. **mad2 repo, branch `highres`** (lab repo, origin URL contains a lab token -> never print/reuse it; ask Uwe first).
   Only CODE: madpicam/madpitrack/madpislfull/madpicamrc.launch, VisionNode.cpp, RoiTracker.hpp, CMakeLists.txt,
   setexposuretime.sh, data/trackparams_G.yaml, optionally matlab/vertical2/mbc/track_G_mbc.m.
   Never: CLAUDE.md (excluded via .git/info/exclude), notes, results, __pycache__, COLCON_IGNORE. Push from madp02 only.
   State 2026-12-11: 0 commits ahead/behind origin/highres, last fetch 2026-10-19; nothing committed yet.

2. **Mark's own private repo** `MarkAshraaf/Mini-Auto_drive-mad76` = `~/src/mad-thesis` (branch main, SSH key works).
   EVERYTHING for writing the thesis at home: notes, results, runs, reports, backups, handoff, photos, CLAUDE.md copy.
   Mark wants as much as possible there ("see everything from home"). Limit: GitHub 100 MB per file ->
   raw frames.u8 (0.7-1.2 GB each, on madp02 and madp02cam) cannot go as is.

**How to apply:** when Mark says "push", ask which of the two; see [[github-backup-pending]].
