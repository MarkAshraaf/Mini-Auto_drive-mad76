"""
Solve Pendulum-v1 with RLlib SAC (EnvRunner API) + evaluation video recording.
"""

import os
import ray
import gymnasium as gym
from gymnasium.wrappers import RecordVideo
from ray.tune.registry import register_env
from ray.rllib.algorithms.sac import SACConfig
from ray.rllib.callbacks.callbacks import RLlibCallback
from pendulum_numba_env import NumbaPendulumEnv


def make_env(env_config):
    backend = env_config.get("backend", "gym")

    if backend == "numba":
        return NumbaPendulumEnv(**env_config)

    render_mode = env_config.get("render_mode", None)
    env = gym.make("Pendulum-v1", render_mode=render_mode)

    video_dir = env_config.get("video_dir", None)
    if video_dir:
        os.makedirs(video_dir, exist_ok=True)
        env = RecordVideo(
            env,
            video_folder=video_dir,
            episode_trigger=lambda _: True,
            name_prefix=env_config.get("name_prefix", "pendulum"),
        )
    return env


def metric(result: dict, *keys, default=None):
    # New stack commonly nests rollout stats under "env_runners"
    env_runners = result.get("env_runners") or {}
    for k in keys:
        if k in env_runners and env_runners[k] is not None:
            return env_runners[k]
    for k in keys:
        if k in result and result[k] is not None:
            return result[k]
    return default


STOP_RETURN = -200.0      # pick your target (Pendulum returns are negative; closer to 0 is better)
STOP_PATIENCE = 3         # require this many consecutive checks >= STOP_RETURN
STOP_SOURCE = "evaluation"  # "evaluation" or "train"

def get_mean_return(result: dict):
    # Prefer evaluation stats when available (more stable).
    if STOP_SOURCE == "evaluation":
        ev = result.get("evaluation") or {}
        ev_env = ev.get("env_runners") or ev
        return ev_env.get("episode_return_mean") or ev_env.get("episode_reward_mean")
    # Otherwise use training sampling stats.
    tr_env = result.get("env_runners") or result
    return tr_env.get("episode_return_mean") or tr_env.get("episode_reward_mean")


class DeviceDebugCallback(RLlibCallback):
    def on_algorithm_init(self, *, algorithm, **kwargs):
        lg = getattr(algorithm, "learner_group", None)
        if lg is None:
            print("No learner_group found")
            return

        def info(learner):
            import torch
            return {
                "learner_device": str(getattr(learner, "device", None)),
                "torch_cuda_available": torch.cuda.is_available(),
                "torch_device_name": torch.cuda.get_device_name(0) if torch.cuda.is_available() else None,
                "cuda_visible_devices": __import__("os").environ.get("CUDA_VISIBLE_DEVICES"),
            }

        results = lg.foreach_learner(lambda l: info(l))
        for r in results.ignore_errors():
            print("Learner info:", r.get())


def main():
    register_env("pendulum_custom", make_env)

    ray.init(
        ignore_reinit_error=True,
        include_dashboard=False,
        _metrics_export_port=None,
    )

    config = (
        SACConfig()
        .api_stack(enable_rl_module_and_learner=True, enable_env_runner_and_connector_v2=True)
        .environment(
            env="pendulum_custom",
            env_config={"backend": "numba"},
        )
        .framework("torch")
        .env_runners(
            num_env_runners=20,
            num_cpus_per_env_runner=1,
            num_envs_per_env_runner=16,
        )
        .training(
            twin_q=True,
            tau=0.005,
            target_entropy="auto",
            initial_alpha=1.0,
            train_batch_size=256,
            num_steps_sampled_before_learning_starts=256,
            replay_buffer_config={
                "type": "EpisodeReplayBuffer",
                "capacity": 100000,
            },
            q_model_config={"fcnet_hiddens": [256, 256], "fcnet_activation": "relu"},
            policy_model_config={"fcnet_hiddens": [256, 256], "fcnet_activation": "relu"},
        )
        .learners(
            num_gpus_per_learner=1,
            num_cpus_per_learner=1, 
            #num_aggregator_actors_per_learner=2,
        )
        #.resources(num_gpus=1)
        .evaluation(
            evaluation_interval=10,
            evaluation_duration=1,
            evaluation_duration_unit="episodes",
            evaluation_num_env_runners=1,
            evaluation_config={
                "env": "pendulum_custom",
                "env_config": {
                    "backend": "gym",
                    "render_mode": "rgb_array",
                    "video_dir": "videos",
                    "name_prefix": "pendulum_eval",
                },
            },
        )
        .callbacks(callbacks_class=DeviceDebugCallback)
    )

    algo = config.build()

    iterations = 1000
    print("Training SAC on Pendulum-v1...")
    good = 0
    for it in range(1, iterations + 1):
        result = algo.train()

        mean_ret = get_mean_return(result)
        if mean_ret is not None:
            if float(mean_ret) >= STOP_RETURN:
                good += 1
            else:
                good = 0
            if good >= STOP_PATIENCE:
                print(f"Early stop: mean_return={float(mean_ret):.2f} >= {STOP_RETURN} for {STOP_PATIENCE} checks")
                break

        if it % 10 == 0:
            r_mean = metric(result, "episode_return_mean", "episode_reward_mean", default=None)
            l_mean = metric(result, "episode_len_mean", default=None)
            msg = [f"iter={it}"]
            if r_mean is not None:
                msg.append(f"return_mean={float(r_mean):.2f}")
            if l_mean is not None:
                msg.append(f"len_mean={float(l_mean):.1f}")
            print(" | ".join(msg))

            ckpt = algo.save()
            print(f"checkpoint: {ckpt}")
            print("eval video: videos/ (written on evaluation iterations)")

    final_ckpt = algo.save()
    print(f"final checkpoint: {final_ckpt}")

    algo.stop()
    ray.shutdown()


if __name__ == "__main__":
    main()
