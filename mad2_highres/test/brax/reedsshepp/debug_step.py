import jax
import jax.numpy as jnp
jax.config.update("jax_disable_jit", True)

from reedsshepp import ReedsSheppCar
from reeds_shepp_kinematics import ReedsSheppKinematics

kin = ReedsSheppKinematics()

env = ReedsSheppCar()
print("act_size:", int(env.sys.act_size() if callable(env.sys.act_size) else env.sys.act_size))

s = env.reset(jax.random.PRNGKey(0))
a = jnp.array([1.0, 0.2], dtype=jnp.float32)

for t in range(100):
    q = s.pipeline_state.q
    theta = kin.yaw_from_quat_xyzw(q[3], q[4], q[5], q[6])
    print(f"t={t} x,y,theta:", float(q[0]), float(q[1]), float(theta))
    s = env.step(s, a)