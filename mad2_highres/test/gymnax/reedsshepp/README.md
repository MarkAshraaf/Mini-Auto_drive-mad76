# Reeds–Shepp (Gymnax-style) with RK4

This folder provides a small, self-contained **Reeds–Shepp car** state space model written in **JAX**, plus a minimal **Gymnax-style** environment wrapper.

## What you get

- Continuous-time dynamics: $\dot{x}=v\cos\theta$, $\dot{y}=v\sin\theta$, $\dot{\theta}=v\kappa$
- RK4 integrator (`rk4_step`)
- Discrete action wrapper (6 actions): forward/back × left/straight/right

## Quick smoke test

From the repo root:

```bash
python -c "import jax; from reedsshepp.env import ReedsSheppEnv, ReedsSheppEnvParams; env=ReedsSheppEnv(); p=ReedsSheppEnvParams(); k=jax.random.PRNGKey(0); o,s=env.reset(k,p); k=jax.random.PRNGKey(1); o2,s2,r,d,i=env.step(k,s,2,p); print(o2,r,d,i['pos_err'])"
```

If you want to use vectorized stepping, you can `jax.vmap` the `reset` and `step` methods exactly like in the CartPole script.
