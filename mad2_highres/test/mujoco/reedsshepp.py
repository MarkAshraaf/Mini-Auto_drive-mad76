#!/usr/bin/env python3
from __future__ import annotations

import argparse
import math
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Optional, Tuple

import mujoco
import yaml

def clamp(x: float, lo: float, hi: float) -> float:
    return lo if x < lo else hi if x > hi else x


def yaw_to_quat_wxyz(yaw: float) -> Tuple[float, float, float, float]:
    """Quaternion for rotation about +Z by yaw (MuJoCo uses w,x,y,z)."""
    half = 0.5 * yaw
    return (math.cos(half), 0.0, 0.0, math.sin(half))


def load_track_params(yaml_path: str | Path) -> dict:
    """
    Load track parameters from a YAML file.
    
    Expected structure:
        /mad/track:
          ros__parameters:
            sl1: [x_coords...]  # Left curb x-coordinates
            sl2: [y_coords...]  # Left curb y-coordinates
            sr1: [x_coords...]  # Right curb x-coordinates
            sr2: [y_coords...]  # Right curb y-coordinates
            sopt1: [x_coords...] # Centerline/optimal x-coordinates
            sopt2: [y_coords...] # Centerline/optimal y-coordinates
    """
    with open(yaml_path, 'r') as f:
        data = yaml.safe_load(f)
    
    params = data['/mad/track']['ros__parameters']
    left_curb = list(zip(params['sl1'], params['sl2']))
    right_curb = list(zip(params['sr1'], params['sr2']))
    
    # Compute centerline from left and right curbs by averaging point pairs
    centerline = [
        ((left[0] + right[0]) / 2, (left[1] + right[1]) / 2)
        for left, right in zip(left_curb, right_curb)
    ]
    
    return {
        'opt': list(zip(params['sopt1'], params['sopt2'])),
        'center': centerline,
        'left': left_curb,
        'right': right_curb,
    }


def create_xml_with_track(base_xml: str, track_data: dict, z: float = 0.002, point_radius: float = 0.003) -> str:
    """
    Create MuJoCo XML with track points added as visual geoms.
    
    Args:
        base_xml: Base XML model string
        track_data: Dictionary with 'optline', 'computed_centerline', 'left_curb', 'right_curb' point lists
        z: Height of track visualization
        point_radius: Radius of spheres at each track point
    
    Returns:
        Modified XML string with track geoms added
    """
    # Find the closing </worldbody> tag to insert track geoms
    worldbody_close = base_xml.rfind("</worldbody>")
    if worldbody_close < 0:
        return base_xml
    
    track_geoms = ""
    
    def point_geom(point, name: str, color: str) -> str:
        """Create a sphere geom at a point."""
        return f'    <geom name="{name}" type="sphere" pos="{point[0]} {point[1]} {z}" size="{point_radius}" rgba="{color}" />\n'
    
    # Add computed centerline points (white)
    centerline = track_data.get('center', [])
    for i, point in enumerate(centerline):
        geom = point_geom(point, f"centerline_{i}", "1 1 1 0.7")
        track_geoms += geom
    
    # Add left curb points (blue)
    leftline = track_data['left']
    for i, point in enumerate(leftline):
        geom = point_geom(point, f"leftline_{i}", "0 1 0 0.7")
        track_geoms += geom
    
    # Add right curb points (red)
    rightline = track_data['right']
    for i, point in enumerate(rightline):
        geom = point_geom(point, f"rightline_{i}", "1 0 0 0.7")
        track_geoms += geom
    
    # Insert geoms before closing worldbody tag
    modified_xml = base_xml[:worldbody_close] + track_geoms + base_xml[worldbody_close:]
    return modified_xml


@dataclass(frozen=True)
class ReedsSheppParams:
    l: float = 0.0325  # wheelbase [m]
    ku: float = 3.4 # longitudinal gain [m/s]
    T: float = 100e-3 # longitudinal time constant [s]
    deltamax: float = math.radians(22.0) # max steering angle [rad]
    deltanmax: float = 0.92 # max steering signal [1]
    unmax: float = 0.2 # max motor signal [1]
    height: float = 0.005 # visual height in mujoco [mm]
    x0: float[4] = (0.5, 0.25, 0.0, 0.0) # initial state: v, s1, s2, psi

class ReedsSheppCar:
    """
    Kinematic (state-space) car model used by Reeds–Shepp paths:
      vdot = (-v + ku * un) / T
      s1dot    = v cos(psi)
      s2dot    = v sin(psi)
      psidot  = v/l * tan(deltamax * deltan / deltanmax)
    where un can be negative (reverse), and delta is steering angle.
    """

    def __init__(self, params: ReedsSheppParams, x0: Optional[float[4]] = None):
        self.p = params
        self.x = self.p.x0 if x0 is None else x0

    def _f(self, x, u):
        xdot = [ (-x[0] + self.p.ku * u[0]) / self.p.T,
                    x[0] * math.cos(x[3]),
                    x[0] * math.sin(x[3]),
                    (x[0] / self.p.l) * math.tan(self.p.deltamax * u[1] / self.p.deltanmax) ]            
        return xdot
    
    def step(self, un: float, deltan: float, dt: float):
        un = clamp(un, -self.p.unmax, self.p.unmax)
        deltan = clamp(deltan, -self.p.deltanmax, self.p.deltanmax)
        u = [un, deltan];
        xdot = self._f(self.x, u)
        self.x = tuple(xi + dt * dxi for xi, dxi in zip(self.x, xdot))
        return self.x


def wrap_pi(a: float) -> float:
    a = (a + math.pi) % (2 * math.pi) - math.pi
    return a


CAR_XML = r"""
<mujoco model="reeds_shepp_car">
  <option timestep="0.01" gravity="0 0 -9.81" integrator="RK4"/>
  <visual>
    <global offwidth="1280" offheight="720"/>
  </visual>

  <asset>
    <texture name="grid" type="2d" builtin="checker" width="512" height="512"
             rgb1="0.18 0.18 0.18" rgb2="0.22 0.22 0.22"/>
    <material name="gridmat" texture="grid" texrepeat="10 10" reflectance="0.0"/>
  </asset>

  <worldbody>
    <light pos="0 0 3" dir="0 0 -1"/>

    <geom name="floor" type="plane" pos="0 0 0" size="20 20 0.1" material="gridmat"/>

    <!-- A purely visual car body driven kinematically by setting freejoint qpos -->
    <body name="car" pos="0 0 0">
      <freejoint name="car_free"/>

      <!-- Mini car: wheelbase = 0.0325m, origin = rear axle center -->

      <!-- Chassis (half-sizes), positioned forward of rear axle -->
      <geom name="car_chassis" type="box" pos="0.01625 0 0.005" size="0.0255 0.0102 0.00465" rgba="0.2 0.6 0.9 1"/>

      <!-- Nose marker near the front -->
      <geom name="car_nose" type="box" pos="0.0436 0 0.002" size="0.0037 0.0037 0.00185" rgba="0.9 0.3 0.2 1"/>

      <!-- Wheels (visual only): rear axle x=0, front axle x=0.0325 -->
      <geom name="wheel_rl" type="cylinder" pos="0.0000 0.0111 0.002" size="0.0037 0.00185" axisangle="1 0 0 1.570796" rgba="0.1 0.1 0.1 1"/>
      <geom name="wheel_rr" type="cylinder" pos="0.0000 -0.0111 0.002" size="0.0037 0.00185" axisangle="1 0 0 1.570796" rgba="0.1 0.1 0.1 1"/>
      <geom name="wheel_fl" type="cylinder" pos="0.0325 0.0111 0.002" size="0.0037 0.00185" axisangle="1 0 0 1.570796" rgba="0.1 0.1 0.1 1"/>
      <geom name="wheel_fr" type="cylinder" pos="0.0325 -0.0111 0.002" size="0.0037 0.00185" axisangle="1 0 0 1.570796" rgba="0.1 0.1 0.1 1"/>
    </body>
  </worldbody>
</mujoco>
"""


def set_freejoint_pose(model: mujoco.MjModel, data: mujoco.MjData, joint_name: str, x: float, y: float, z: float, yaw: float) -> None:
    jid = mujoco.mj_name2id(model, mujoco.mjtObj.mjOBJ_JOINT, joint_name)
    if jid < 0:
        raise RuntimeError(f"Joint not found: {joint_name}")

    qpos_adr = model.jnt_qposadr[jid]
    qw, qx, qy, qz = yaw_to_quat_wxyz(yaw)

    # freejoint qpos layout: [x y z qw qx qy qz]
    data.qpos[qpos_adr + 0] = x
    data.qpos[qpos_adr + 1] = y
    data.qpos[qpos_adr + 2] = z
    data.qpos[qpos_adr + 3] = qw
    data.qpos[qpos_adr + 4] = qx
    data.qpos[qpos_adr + 5] = qy
    data.qpos[qpos_adr + 6] = qz

    # Keep velocities zero since we’re doing kinematic pose-setting
    data.qvel[:] = 0.0
    mujoco.mj_forward(model, data)


def setup_topview_camera(vwr, track_data: Optional[dict] = None, lookat_z: float = 0.0) -> None:
    """
    Configure MuJoCo viewer for top-down view.
    
    Args:
        vwr: MuJoCo viewer instance
        track_data: Optional track data to auto-center on track bounds
        lookat_z: Height of the lookat point
    """
    if track_data:
        # Calculate center of all track points
        all_points = (track_data.get('center', []) + 
                      track_data.get('left', []) + 
                      track_data.get('right', []))
        if all_points:
            center_x = sum(p[0] for p in all_points) / len(all_points)
            center_y = sum(p[1] for p in all_points) / len(all_points)
            
            # Calculate distance to fit all points in view
            max_dist = max(
                abs(p[0] - center_x)**2 + abs(p[1] - center_y)**2 
                for p in all_points
            ) ** 0.5
            distance = max_dist * 2.5  # Scale factor for comfortable viewing
        else:
            center_x, center_y = 0.0, 0.0
            distance = 1.0
    else:
        center_x, center_y = 0.0, 0.0
        distance = 1.0
    
    # Set top-down camera view
    vwr.cam.lookat[:] = [center_x, center_y, lookat_z]
    vwr.cam.distance = distance
    vwr.cam.elevation = -90.0  # -90 = looking straight down
    vwr.cam.azimuth = 90.0     # 90 degrees for convenient orientation


def control_profile(car, t: float) -> Tuple[float, float]:
    """
    Example Reeds–Shepp-like command profile: forward arc, reverse arc, forward.
    Returns (un, deltan).
    """

    leftcornering = True if (t % 3.0) < 1.5 else False
    if leftcornering:
        deltan = -1
    else:
        deltan = 1
    un = 0.1
    return un, deltan


def run(viewer: bool, seconds: float, yaml_file: Optional[str] = None) -> None:
    # Load track parameters if provided
    track_data = None
    if yaml_file:
        try:
            track_data = load_track_params(yaml_file)
            print(f"Loaded track with {len(track_data['center'])} centerline points")
        except Exception as e:
            print(f"Warning: Could not load track file: {e}")
    
    # Create model XML, optionally with track
    model_xml = CAR_XML
    if track_data:
        model_xml = create_xml_with_track(CAR_XML, track_data)
    
    model = mujoco.MjModel.from_xml_string(model_xml)
    data = mujoco.MjData(model)

    params = ReedsSheppParams()
    car = ReedsSheppCar(params=params)

    dt = float(model.opt.timestep)
    steps = int(seconds / dt)

    # Initialize pose
    set_freejoint_pose(model, data, "car_free", car.x[1], car.x[2], params.height, car.x[3])

    if viewer:
        try:
            from mujoco import viewer as mjviewer
        except Exception as e:  # pragma: no cover
            raise SystemExit(f"Failed to import mujoco.viewer: {e}")

        with mjviewer.launch_passive(model, data) as vwr:
            # Setup top-down view
            setup_topview_camera(vwr, track_data=track_data)
            
            start_wall = time.time()
            for i in range(steps):
                if not vwr.is_running():
                    break

                t = i * dt
                un, deltan = control_profile(car, t)
                car.step(un=un, deltan=deltan, dt=dt)
                set_freejoint_pose(model, data, "car_free", car.x[1], car.x[2], params.height, car.x[3])

                data.time = t  # helps the viewer timeline
                vwr.sync()

                # realtime pacing
                target = start_wall + t
                now = time.time()
                if target > now:
                    time.sleep(target - now)

            # keep window open after the motion finishes
            while vwr.is_running():
                vwr.sync()
                time.sleep(0.01)
    else:
        for i in range(steps):
            t = i * dt
            v_cmd, steer_cmd = control_profile(t)
            car.step(v=v_cmd, steer=steer_cmd, dt=dt)
            set_freejoint_pose(model, data, "car_free", car.x[1], car.x[2], params.height, car.x[3])

        print(f"final: x={car.x[1]:.3f} y={car.x[2]:.3f} yaw={math.degrees(car.x[3]):.1f}deg")


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--viewer", action="store_true", help="Open MuJoCo viewer.")
    ap.add_argument("--seconds", type=float, default=10.0)
    ap.add_argument("--track", type=str, default=None, 
                    help="Path to trackparams.yaml file to visualize track")
    args = ap.parse_args()
    run(viewer=bool(args.viewer), seconds=float(args.seconds), yaml_file=args.track)


if __name__ == "__main__":
    main()