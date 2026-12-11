---
name: github-backup-pending
description: Thesis repo is on GitHub; the full mad2 backup to GitHub is postponed by the user (as of 2026-10-20)
metadata:
  node_type: memory
  type: project
  originSessionId: 46082f3a-8ae9-4c26-bbe8-c8660babae59
  modified: 2026-11-20T20:34:07.995Z
---

- Thesis repo `~/src/mad-thesis` is pushed to git@github.com:MarkAshraaf/Mini-Auto_drive-mad76.git (private). Pi SSH key `~/.ssh/id_ed25519` works for MarkAshraaf. Last full backup push 2026-11-20 (commit 366bb92, all notes/results/reports/handoff); the user asks for these pushes himself.
- The ROI code changes in mad2 (RoiTracker.hpp, VisionNode.cpp, launch flag) are NOT in any GitHub repo, only as copies in mad-thesis/config/code_backups and launch_backups.
- User wants a full backup of `~/src/mad2` on GitHub for emergencies, but postponed it on 2026-10-20. Open choice: new empty repo `mad2-backup` (recommended) vs. branches `mad2/*` in the thesis repo.
- Plan: push all 8 branches in chunks (pack 2.24 GB > GitHub 2 GB push limit; largest blob 59 MB), plus a snapshot of uncommitted work (AnalogueGain 6.0, COLCON_IGNORE files) as branch `backup/2026-10-20`, built via a temporary GIT_INDEX_FILE so the mad2 working tree and branches are untouched. Never push the lab token from mad2's origin URL.

**Why:** User asked for "the full project as a backup for any emergency things".
**How to apply:** When the user comes back to this, ask which option, check the target repo exists and is empty, then run the plan.
