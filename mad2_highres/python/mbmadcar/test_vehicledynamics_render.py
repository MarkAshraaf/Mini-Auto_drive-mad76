#!/usr/bin/env python3

import sys
import unittest
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import vehicledynamics as vehicledynamics_module


class FakeGeom:
    def __init__(self):
        self.pos = np.zeros(3, dtype=np.float32)
        self.mat = np.zeros((3, 3), dtype=np.float32)
        self.emission = 0.0


class FakeScene:
    def __init__(self):
        self.ngeom = 0
        self.geoms = [FakeGeom() for _ in range(10)]


class FakeViewer:
    def __init__(self):
        self.user_scn = FakeScene()


class TestVehicleDynamicsRender(unittest.TestCase):
    def setUp(self):
        self.init_calls = []
        self.connector_calls = []
        self.original_init_geom = vehicledynamics_module.mujoco.mjv_initGeom
        self.original_connector = vehicledynamics_module.mujoco.mjv_connector

        def fake_init_geom(geom, geom_type, _size, pos, mat, _rgba):
            self.init_calls.append(geom_type)
            geom.pos[:] = pos
            geom.mat[:] = np.asarray(mat).reshape(3, 3)

        def fake_connector(geom, _geom_type, _width, start, _end):
            self.connector_calls.append(start.copy())
            geom.pos[:] = start

        vehicledynamics_module.mujoco.mjv_initGeom = fake_init_geom
        vehicledynamics_module.mujoco.mjv_connector = fake_connector

    def tearDown(self):
        vehicledynamics_module.mujoco.mjv_initGeom = self.original_init_geom
        vehicledynamics_module.mujoco.mjv_connector = self.original_connector

    def test_render_reuses_scene_geoms_and_updates_position(self):
        viewer = FakeViewer()
        vehicle = vehicledynamics_module.VehicleDynamics([1.0, 0.0, 0.0, 0.0], delaysteps=0)

        vehicle.render(viewer)
        self.assertEqual(viewer.user_scn.ngeom, 2)
        self.assertEqual(len(self.init_calls), 2)

        vehicle.x[1] = 1.0
        vehicle.render(viewer)
        self.assertEqual(viewer.user_scn.ngeom, 2)
        self.assertEqual(len(self.init_calls), 2)
        self.assertEqual(len(self.connector_calls), 2)

        viewer.user_scn.ngeom = 0
        vehicle.x[1] = 2.0
        vehicle.render(viewer)
        self.assertEqual(viewer.user_scn.ngeom, 2)
        self.assertEqual(len(self.init_calls), 2)
        self.assertEqual(len(self.connector_calls), 3)
        self.assertAlmostEqual(
            float(viewer.user_scn.geoms[vehicle._geom_id].pos[0]),
            2.0 + float(vehicledynamics_module.p.lr),
            delta=1e-6,
        )


if __name__ == "__main__":
    unittest.main()