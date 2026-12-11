---
name: mark-runs-tests-himself
description: Mark starts the system (launches) himself; since 2026-12-01 Claude runs the tests (recordings, measurements, analysis) after his 'ready'
metadata:
  node_type: memory
  type: feedback
  originSessionId: 76102d5d-d70b-4d56-a3c9-2dd82110b6d7
  modified: 2026-11-25T17:27:44.540Z
---

Do not start ROS launches, camera/vision runs or test runs yourself (also not over SSH on madp02cam). Give Mark the exact lines to type; he runs them. Read-only checks (ping, ssh status, topic hz/echo while HIS run is active) only when he asks.

**Why:** 2026-11-25 Claude started madpicam.launch on madp02cam itself; Mark said "do not run it yourself, I will run it, please close it". Earlier (2026-11-25) he also interrupted SSH checks and asked "just give me the lines of code".
**How to apply:** For every run step, answer with copy-paste lines per terminal/Pi and what to look for; wait for his result. See [[two-pi-setup]] notes in ~/src/mad-thesis/notes/two_pi_setup.md.

**Update 2026-12-01:** Mark: "you will run the tests, i will just start the system". He starts madpicam.launch (madp02cam) and madpislfull.launch camera:=false (madp02). After his "ready" Claude runs the test: checks, recordings, the send_maneuver speed command and the analysis. Never start or stop the launches, and never send speed before his "ready".
