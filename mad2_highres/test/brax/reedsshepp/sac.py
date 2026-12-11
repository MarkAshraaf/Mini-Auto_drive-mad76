import os

# Force CPU by running: `FORCE_CPU=1 python3 sac.py`
# (Must be set before importing jax/brax.)
if os.environ.get("FORCE_CPU", "0") == "1":
    os.environ.setdefault("JAX_PLATFORM_NAME", "cpu")
    os.environ.setdefault("CUDA_VISIBLE_DEVICES", "")
    os.environ.setdefault("XLA_PYTHON_CLIENT_PREALLOCATE", "false")

import functools
from datetime import datetime

import jax
from brax.training.agents.sac import train as sac
from brax.training.agents.sac import networks as sac_networks

from video import make_rollout_video
from tensorboardX import SummaryWriter

from reedsshepp import ReedsSheppCar

# ---- SAC network architecture (actor + critic) ----
# Brax SAC uses a single factory to build both policy (actor) and Q (critic) networks.
# `hidden_layer_sizes` applies to both; you can toggle layer norm separately.
HIDDEN_LAYER_SIZES = (256, 256)
ACTIVATION = jax.nn.swish
POLICY_LAYER_NORM = False
Q_LAYER_NORM = False

network_factory = functools.partial(
    sac_networks.make_sac_networks,
    hidden_layer_sizes=HIDDEN_LAYER_SIZES,
    activation=ACTIVATION,
    policy_network_layer_norm=POLICY_LAYER_NORM,
    q_network_layer_norm=Q_LAYER_NORM,
)

# 1. Define the SAC training configuration
train_fn = functools.partial(
    sac.train,
    num_timesteps=10_000_000,        # SAC usually needs fewer steps than PPO
    num_evals=20,
    reward_scaling=10.0,          # SAC is sensitive to reward scaling
    episode_length=2000,
    normalize_observations=True,
    action_repeat=1,
    num_envs=128,                 # SAC uses more memory, so we scale down num_envs
    batch_size=256,               # Size of transitions sampled from replay buffer
    min_replay_size=1000,
    max_replay_size=100000,
    learning_rate=1e-4,
    discounting=0.99,
    tau=0.1,                    # Target network smoothing coefficient
    network_factory=network_factory,
    seed=42
)

# 2. Progress monitor
logdir = os.environ.get("TENSORBOARD_LOGDIR")
if not logdir:
    logdir = f"runs/reedsshepp_sac/{datetime.now().strftime('%Y%m%d-%H%M%S')}"

writer = SummaryWriter(logdir=logdir)


def _as_float(x):
    try:
        return float(x)
    except Exception:
        return None


def progress(num_steps, metrics):
    # Keep a simple console line
    reward = metrics.get("eval/episode_reward")
    final_x = metrics.get("eval/episode_dx")
    final_y = metrics.get("eval/episode_dy")
    if final_x is None:
        print(f"Steps: {num_steps}, Reward: {reward}")
    else:
        print(f"Steps: {num_steps}, Reward: {reward}, final_x: {final_x}, final_y: {final_y}")
    # Log all scalar-like metrics
    step = int(num_steps)
    for k, v in metrics.items():
        fv = _as_float(v)
        if fv is not None:
            writer.add_scalar(k, fv, global_step=step)

    writer.flush()

# 3. Execution
env = ReedsSheppCar(v_min=-1.0, v_max=1.0, phi_max=0.5)
make_inference_fn, params, metrics = train_fn(environment=env, progress_fn=progress)
writer.close()

# 4. Inference rollout video
eval_env = ReedsSheppCar(v_min=-1.0, v_max=1.0, phi_max=0.5)
out_path = make_rollout_video(
    eval_env,
    make_inference_fn,
    params,
    episode_length=200,
    deterministic=True,
    out_path="inference.mp4",
    camera="top",
    width=1920,
    height=1080,
)
print(f"Wrote inference video to: {out_path}")