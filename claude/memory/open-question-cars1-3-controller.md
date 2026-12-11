---
name: open-question-cars1-3-controller
description: Open question for the professor - retrain SAC network (cars 1-3) or switch all cars to mbmadcar for the scaled 2.70x1.80 m track; Mark is responsible for the whole project
metadata:
  node_type: memory
  type: project
  originSessionId: 76102d5d-d70b-4d56-a3c9-2dd82110b6d7
  modified: 2026-11-11T19:37:49.459Z
---

Open question (raised 2026-11-11, not yet asked/answered): for the new scaled track (2.70 x 1.80 m, 1:64 cars), retrain the cars 1-3 SAC neural-network controller (mbmadctrl, Motion.c, 1:76 curbs hard-coded, random sampling still on) or run mbmadcar for all 4 cars?

Mark said he must run the FULL project, not only perception/path following, so RL retraining may become his task too. Do not dismiss it as "out of scope". The Simulink/MATLAB model and training setup are not in the repo; the likely source is doc/mp-ritter-sac-iterative-planner.

**Why:** Mark said: "but i should run the full project, keep that as a question in your mind".
**How to apply:** Bring the question up again when the professor answers or when control work starts. If retraining is chosen, first locate the Simulink model and training environment. Related: [[github-backup-pending]]
