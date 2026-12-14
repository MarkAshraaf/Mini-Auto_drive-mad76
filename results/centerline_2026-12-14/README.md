# Car 0 and the centre line on the top straight (track G), 2026-12-14
Question (Mark): why is the car sometimes not on the centre line on the top straight?
Analysis of the recorded runs G3-I4 (no new run). Measured values in the two .txt files.

- Measured: median offset 0-9 mm at vmax 0.2-0.3, 9-33 mm to the left at vmax 0.5; steering command on the straight
  always about -0.04 (right), also when the car is steady. Lane 180 mm wide.
- Explanation (from the code, not tested): small steering drift to the left; PathController.hpp has no integral part
  and its gain falls with speed, so an offset remains.
- Measured: in H2a, H2a2, H2b the reference moves to the overtaking line (alpha 0.8, 54 mm further left) at the end
  of the straight (Acc.hpp).
- Directly after the corner the offset is larger, mostly in runs with missed frames.
- Not checked: position of the projected picture on the floor.
