from __future__ import annotations

import jax
import jax.numpy as jnp

# Ensure we run in FP32 unless explicitly overridden elsewhere.
jax.config.update("jax_enable_x64", False)


class ReedsSheppKinematics:
    def yaw_from_quat_xyzw(self, qw: jnp.ndarray, qx: jnp.ndarray, qy: jnp.ndarray, qz: jnp.ndarray) -> jnp.ndarray:
        """Returns yaw (rotation about +Z) from a unit quaternion.

        Assumes MuJoCo/Brax free-joint ordering in qpos: [x,y,z,qw,qx,qy,qz].
        """
        qw = jnp.asarray(qw, dtype=jnp.float32)
        qx = jnp.asarray(qx, dtype=jnp.float32)
        qy = jnp.asarray(qy, dtype=jnp.float32)
        qz = jnp.asarray(qz, dtype=jnp.float32)

        two = jnp.float32(2.0)
        one = jnp.float32(1.0)

        # Standard yaw extraction for quaternion (w,x,y,z)
        return jnp.arctan2(two * (qw * qz + qx * qy), one - two * (qy * qy + qz * qz))

    def quat_from_yaw(self, theta: jnp.ndarray) -> jnp.ndarray:
        """Returns a quaternion [qw,qx,qy,qz] representing yaw about +Z."""
        theta = jnp.asarray(theta, dtype=jnp.float32)
        half = jnp.float32(0.5) * theta
        return jnp.stack([jnp.cos(half), jnp.zeros_like(theta), jnp.zeros_like(theta), jnp.sin(half)])

    def kinematic_bicycle_step(
        self,
        *,
        x: jnp.ndarray,
        y: jnp.ndarray,
        theta: jnp.ndarray,
        v_cmd: jnp.ndarray,
        phi: jnp.ndarray,
        dt: jnp.ndarray,
        wheelbase: jnp.ndarray,
    ) -> tuple[jnp.ndarray, jnp.ndarray, jnp.ndarray, jnp.ndarray, jnp.ndarray, jnp.ndarray]:
        """One integration step of a kinematic bicycle model.

        Returns: (new_x, new_y, new_theta, vx, vy, wz)
        """
        x = jnp.asarray(x, dtype=jnp.float32)
        y = jnp.asarray(y, dtype=jnp.float32)
        theta = jnp.asarray(theta, dtype=jnp.float32)
        v_cmd = jnp.asarray(v_cmd, dtype=jnp.float32)
        phi = jnp.asarray(phi, dtype=jnp.float32)
        dt = jnp.asarray(dt, dtype=jnp.float32)
        wheelbase = jnp.asarray(wheelbase, dtype=jnp.float32)

        wz = (v_cmd / wheelbase) * jnp.tan(phi)
        new_theta = theta + wz * dt

        vx = v_cmd * jnp.cos(new_theta)
        vy = v_cmd * jnp.sin(new_theta)

        new_x = x + vx * dt
        new_y = y + vy * dt

        return new_x, new_y, new_theta, vx, vy, wz


