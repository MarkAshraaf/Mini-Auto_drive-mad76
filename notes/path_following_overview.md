# Path following in MAD76: how it works and what changes for a 3 x 2 m projected track
(2026-11-11, from reading the code on branch highres; nothing changed)

## Chain
camera -> visionnode (car pose s1, s2, psi in track metres; frame markers 4-7 define
the coordinate system) -> locate (speed, lap, distance to the path) -> TrackNode
(track geometry, service /mad/get_waypoints) -> send_maneuver.py (asks TrackNode for
a path, sends DriveManeuver = path spline + vmax to /mad/carN/maneuver) -> car
controller (carctrlnode: path-following control, steering + pedals) -> rc node ->
remote -> car.

## Track definitions that exist
1. mbmadvisionaruco/scripts/TrackNode.py + data/trackparams.yaml (used today, MAD76):
   left curb sl, right curb sr (100 points each), ideal line sopt (78 points), in metres.
   Measured: lane width ~143 mm, ideal line 1.55 m, extent s1 0.04-0.69, s2 0.14-0.38.
   If no yaml: BoardVision.py detects the curbs of the printed Turbo Racing mat in the
   camera image (contours) and computes them.
   get_waypoints(alpha): alpha 0..1 = line between right and left curb, alpha < 0 =
   ideal line; returns a periodic cubic spline.
2. mbmadtrack (C++, NOT used by madpislfull): builds tracks from geometric segments
   (straights, clothoid corners, parking spots) for a surface a1total x a2total from
   CarParameters24.hpp = 2.7 x 1.8 m ("MAD24", bigger cars), lane width 0.45 m.
   Offers the same services (/mad/get_waypoints, get_graph, get_nearest) and an RViz
   MarkerArray "track". Variants: multilane, oval/center 76 (commented out in CMake).

## Hard-coded track sizes (must change for 3 x 2 m)
- mbmad/include/mbmad/CarParameters.hpp: a1total 0.935, a2total 0.490 (used by many
  C++ nodes -> rebuild).
- mbmadcar/scripts/send_maneuver.py: TRACK_SIZE = [0.8, 0.45] (circle maneuvers).
- visionnode params FrameMarkersS1/S2 (launch): positions of frame markers 4-7.
- trackparams.yaml (or a new generator) for the new geometry.

## Missing for a projected 3 x 2 m track
- Track design (geometry in metres): new design, scaled MAD76 track, or mbmadtrack generator.
- Image generator for the projector: draw the track (curbs, lanes, start line) from the
  same geometry into a projector-resolution image.
- Projector-to-track alignment: map track metres -> projector pixels (homography with 4
  reference points, e.g. at the frame markers).
- Frame markers placed at the corners of the 3 x 2 m area (physical, not projected).
- Size constants above; then test path following with locate/controller on the new track.
- Lab floor area (Mark, 2026-11-11): 2.70 x 1.80 m, exactly the MAD24 size in CarParameters24.hpp (a1total 2.7, a2total 1.8).
