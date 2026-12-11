import jax
import jax.numpy as jnp
import math
import interpax
from brax.envs.base import PipelineEnv, State
from brax.io import mjcf

from reeds_shepp_kinematics import ReedsSheppKinematics


class ReedsSheppCar(PipelineEnv):
    @property
    def action_size(self) -> int:
        return 2

    def __init__(
        self,
        *,
        v_min: float = float("-inf"),
        v_max: float = float("inf"),
        phi_max: float = float("inf"),
        **kwargs,
    ):
        # Load the MJCF model defined above
        sys = mjcf.load("car.xml") 
        super().__init__(sys=sys, backend='mjx', **kwargs)

        self._wheelbase = jnp.array(0.2, dtype=jnp.float32)
        self._kin = ReedsSheppKinematics()
        self._v_min = jnp.asarray(v_min, dtype=jnp.float32)
        self._v_max = jnp.asarray(v_max, dtype=jnp.float32)
        self._phi_max = jnp.asarray(phi_max, dtype=jnp.float32)


    def reset(self, rng: jnp.ndarray) -> State:
        qd = getattr(self.sys, "init_qd", None)
        if qd is None:
            qd_size = getattr(self.sys, "qd_size", None) or getattr(self.sys, "nv", None)
            qd_size = qd_size() if callable(qd_size) else qd_size
            if qd_size is None:
                raise AttributeError("System missing init_qd and qd_size/nv; can't infer velocity size")
            qd = jnp.zeros((qd_size,), dtype=jnp.float32)
        pipeline_state = self.pipeline_init(self.sys.init_q, qd)
        obs = self._get_obs(pipeline_state)

        reward = jnp.array(0.0, dtype=jnp.float32)
        done = jnp.array(0.0, dtype=jnp.float32)
        metrics = {
            "reward": reward,"progress": jnp.array(0.0, dtype=jnp.float32),
            "x": pipeline_state.q[0],
            "y": pipeline_state.q[1],
            "dx": jnp.array(0.0, dtype=jnp.float32),
            "dy": jnp.array(0.0, dtype=jnp.float32),
        }
        return State(pipeline_state, obs, reward, done, metrics)

    def step(self, state: State, action: jnp.ndarray) -> State:
        action = jnp.asarray(action, dtype=jnp.float32)
        v_cmd = jnp.clip(action[0], self._v_min, self._v_max)
        phi = jnp.clip(action[1], -self._phi_max, self._phi_max)

        q = state.pipeline_state.q
        # qpos for free joint: [x,y,z,qw,qx,qy,qz]
        theta = self._kin.yaw_from_quat_xyzw(q[3], q[4], q[5], q[6])
        dt = jnp.asarray(self.sys.opt.timestep, dtype=jnp.float32)

        new_x, new_y, new_theta, vx, vy, wz = self._kin.kinematic_bicycle_step(
            x=q[0],
            y=q[1],
            theta=theta,
            v_cmd=v_cmd,
            phi=phi,
            dt=dt,
            wheelbase=self._wheelbase,
        )

        new_quat = self._kin.quat_from_yaw(new_theta)

        qd = state.pipeline_state.qd
        # qvel for free joint: [vx,vy,vz, wx,wy,wz]
        new_qd = qd.at[0].set(vx)
        new_qd = new_qd.at[1].set(vy)
        new_qd = new_qd.at[2].set(0.0)
        new_qd = new_qd.at[3].set(0.0)
        new_qd = new_qd.at[4].set(0.0)
        new_qd = new_qd.at[5].set(wz)

        new_q = q
        new_q = new_q.at[0].set(new_x)
        new_q = new_q.at[1].set(new_y)
        new_q = new_q.at[2].set(q[2])
        new_q = new_q.at[3].set(new_quat[0])
        new_q = new_q.at[4].set(new_quat[1])
        new_q = new_q.at[5].set(new_quat[2])
        new_q = new_q.at[6].set(new_quat[3])

        pipeline_state = state.pipeline_state.replace(qd=new_qd, q=new_q)
        
        obs = self._get_obs(pipeline_state)

        x = pipeline_state.q[0]
        y = pipeline_state.q[1]

        # EpisodeWrapper aggregates metrics by summing across steps.
        # Summed dx over an episode equals final_x - start_x (and start_x is 0 in this env).
        dx = jnp.asarray(new_x - q[0], dtype=jnp.float32)
        dy = jnp.asarray(new_y - q[1], dtype=jnp.float32)


        target = jnp.array([5.0, -5.0], dtype=jnp.float32)
        diff = target - jnp.array([new_x, new_y], dtype=jnp.float32)
        targettheta = jnp.arctan2(diff[1], diff[0])
        theta = jnp.arctan2(vy, vx)
        thetadiff = targettheta - theta
        thetadiff = (thetadiff + jnp.pi) % (2 * jnp.pi) - jnp.pi  # wrap to [-pi, pi]
        reward = jnp.pi - jnp.abs(thetadiff)
        dist2 = diff.dot(diff)
        reached = dist2 < jnp.float32(0.1)
        reward = reward + jnp.where(reached, jnp.float32(10.0), jnp.float32(0.0))
        done = jnp.where(reached, jnp.float32(1.0), jnp.float32(0.0))

        metrics = {
            "reward": reward,
            "progress": -reward,
            "x": x,
            "y": y,
            "dx": dx,
            "dy": dy,
        }
        return state.replace(
            pipeline_state=pipeline_state, obs=obs, reward=reward, done=done, metrics=metrics
        )

    def _get_obs(self, pipeline_state) -> jnp.ndarray:
        return jnp.concatenate([pipeline_state.q, pipeline_state.qd])