import jax
import jax.numpy as jnp

from reedsshepp import ReedsSheppCar


def main():
    env = ReedsSheppCar()
    rng = jax.random.PRNGKey(0)

    steps = 500
    dt = jnp.asarray(env.sys.opt.timestep, dtype=jnp.float32)

    # sine params
    v0 = jnp.array(1.0, jnp.float32)
    v_amp = jnp.array(0.5, jnp.float32)
    v_freq_hz = jnp.array(0.2, jnp.float32)

    phi_amp = jnp.array(0.5, jnp.float32)
    phi_freq_hz = jnp.array(0.1, jnp.float32)

    def policy(i):
        t = i.astype(jnp.float32) * dt
        v = v0 + v_amp * jnp.sin(2.0 * jnp.pi * v_freq_hz * t)
        phi = phi_amp * jnp.sin(2.0 * jnp.pi * phi_freq_hz * t)
        return jnp.stack([v, phi]).astype(jnp.float32)

    @jax.jit
    def rollout(rng):
        state = env.reset(rng)
        idx = jnp.arange(steps, dtype=jnp.int32)

        def body(state, i):
            action = policy(i)
            state = env.step(state, action)
            xy = state.pipeline_state.q[:2]
            return state, xy

        state, xys = jax.lax.scan(body, state, idx)
        return state, xys

    state, xys = rollout(rng)
    state.reward.block_until_ready()  # wait once

    final_xy = xys[-1]
    print("final x,y:", float(final_xy[0]), float(final_xy[1]))
    print("final reward:", float(state.reward))


if __name__ == "__main__":
    main()