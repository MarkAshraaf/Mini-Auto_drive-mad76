from pathlib import Path

import gymnasium as gym
import numpy as np
from gymnasium.wrappers import TimeLimit, RecordVideo

import ray
from ray.tune.registry import register_env
from ray.rllib.algorithms.dreamerv3.dreamerv3 import DreamerV3Config

VIDEO_DIR = Path(__file__).with_name("eval_videos")
TARGET_ENV_STEPS = 1_000_000


class Float32Observation(gym.ObservationWrapper):
    def __init__(self, env):
        super().__init__(env)
        self.observation_space = gym.spaces.Box(
            low=np.asarray(env.observation_space.low, dtype=np.float32),
            high=np.asarray(env.observation_space.high, dtype=np.float32),
            dtype=np.float32,
        )

    def observation(self, observation):
        return np.asarray(observation, dtype=np.float32)


def make_walker_env(env_config):
    env = gym.make("Walker2d-v5", render_mode=env_config.get("render_mode"))
    env = TimeLimit(env, max_episode_steps=1000)
    env = Float32Observation(env)
    video_dir = env_config.get("video_dir")
    if video_dir:
        env = RecordVideo(
            env,
            video_folder=video_dir,
            episode_trigger=lambda ep_id: True,
            name_prefix="walker2d-eval",
        )
    return env

register_env("walker2d_env", make_walker_env)
register_env("walker2d_eval_env", make_walker_env)

def main():
    ray.init(ignore_reinit_error=True)

    config = (
        DreamerV3Config()
        .environment(env="walker2d_env")
        .training(
            model_size="M",
            # Walker2d episodes can run for up to 1000 environment steps.
            # batch_length_T=64,
            # batch_size_B=16,
            training_ratio=1024,
        )
        .env_runners(
            # Single local runner prevents sample fragmentation across workers
            num_env_runners=2,
            num_envs_per_env_runner=4,
        )
        .learners(
            num_learners=1,
            num_gpus_per_learner=1,
        )
        .evaluation(
            evaluation_interval=100,
            evaluation_duration=2,
            evaluation_duration_unit="episodes",
            evaluation_sample_timeout_s=300,
            evaluation_config=DreamerV3Config.overrides(
                env="walker2d_eval_env",
                env_config={
                    "render_mode": "rgb_array",
                    "video_dir": str(VIDEO_DIR),
                },
                explore=False,  # Evaluate deterministically
            ),
        )
    )

    algo = config.build()

    print("\n--- Training DreamerV3 on Walker2d-v5 ---")
    for i in range(1, 100001):
        result = algo.train()

        train_metrics = result.get("env_runners", {})
        env_steps = train_metrics.get("num_env_steps_sampled_lifetime", 0)
        eval_metrics = result.get("evaluation", {}).get("env_runners", {})
        eval_reward = eval_metrics.get("episode_return_mean", None)
        eval_len = eval_metrics.get("episode_len_mean", None)

        if eval_reward is not None and not (isinstance(eval_reward, float) and (eval_reward != eval_reward)):
            eval_str = f"Reward: {eval_reward:.1f}, Steps: {eval_len:.1f}"
        else:
            eval_str = "Skipped / In-progress"

        print(
            f"Iteration {i:05d} | Env steps: {env_steps:>8.0f} | "
            f"Eval Status -> {eval_str}"
        )

        if env_steps >= TARGET_ENV_STEPS:
            break

    algo.stop()
    ray.shutdown()

if __name__ == "__main__":
    main()