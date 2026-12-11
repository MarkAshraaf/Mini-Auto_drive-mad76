---
name: track-position-check
description: Mark's method to check that vision coordinates fit the projected/physical track before any car drives (start line middle / left edge / right edge)
metadata:
  type: feedback
---

Position check (Mark, 2026-12-01, "save this methodology for later"): before driving on a new track, projector or marker setup, with the vision running and NO speed:
1. Mark puts the car on the starting line in the middle of the lane and writes; Claude reads the position (read-only).
2. Car on the left edge of the starting line, same.
3. Car on the right edge, same.
Claude reads after EACH message (about 8 s of /mad/vision/caroutputs, best-effort QoS, warm up 3 s): found %, s1/s2, spread, heading, and compares with the track YAML (sl, sopt, sr at the start). Left-right difference must equal the track width, middle must lie halfway.

**Why:** finds swapped markers, wrong s1_min/s1_max/s2_min/s2_max numbers, shift, stretch and scale before a car drives off; the tape-measured numbers were ambiguous.
**How to apply:** use it for every new track/projector position/marker change; then also 1-2 far spots (e.g. right hairpin). Track F1 (notes/projector_F/trackparams_F1.yaml), start line drawn at s1 0.56-0.60: left edge s2 1.386, middle 1.296, right edge 1.206; picture in use 2026-12-01: markers at s1 0.10/2.00, s2 0.11/1.44, floor about 4 % bigger than the numbers (measured 198 x 138 cm). Car roles: [[mark-runs-tests-himself]].
