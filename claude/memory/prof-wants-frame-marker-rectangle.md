---
name: prof-wants-frame-marker-rectangle
description: Supervisors want boxes around the 4 frame markers in the vision live window; built 2026-12-07 as FrameMarkerBoxes
metadata:
  node_type: memory
  type: project
  originSessionId: 76102d5d-d70b-4d56-a3c9-2dd82110b6d7
  modified: 2026-12-07T16:29:21.965Z
---

Mark, 2026-12-02: "my prof wants to see a rectangle for the frame markers". Clarified 2026-12-07: U. Ingelfinger wants to see
boxes around the 4 frame markers (edge markers) — i.e. in the vision live window.

Built 2026-12-07 on madp02cam: VisionNode param FrameMarkerBoxes (default true, launch arg frame_marker_boxes), display only;
corners stored during computeFrame at vision start (restart vision after a camera move). Labels "F<id>".
Then FrameMarkerLive (default TRUE by Mark's choice, launch arg frame_marker_live): every 8th frame small search at
the stored positions -> box with X + "NOT SEEN" when covered. Mark tested it: works ("great").

**Why:** supervisor request for the ceiling-camera / projected track setup.
**How to apply:** if Mark says the boxes look wrong or wants a rectangle through the 4 markers / in the projector picture too,
extend from here. Related: [[track-position-check]].
