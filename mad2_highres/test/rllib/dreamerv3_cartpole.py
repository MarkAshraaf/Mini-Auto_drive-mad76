import os
import gymnasium as gym
from gymnasium.wrappers import TimeLimit, RecordVideo

import ray
from ray.tune.registry import register_env
from ray.rllib.algorithms.dreamerv3.dreamerv3 import DreamerV3Config

VIDEO_DIR = "./eval_videos"

def make_eval_env(env_config):
    env = gym.make("CartPole-v1", render_mode="rgb_array")
    env = TimeLimit(env, max_episode_steps=500)
    return RecordVideo(
        env,
        video_folder=VIDEO_DIR,
        episode_trigger=lambda ep_id: True,
        name_prefix="cartpole-eval",
    )

register_env("cartpole_eval_env", make_eval_env)

def main():
    ray.init(ignore_reinit_error=True)

    config = (
        DreamerV3Config()
        .environment(env="CartPole-v1")
        .training(
            model_size="XS",
            # Shorter horizon sequence lengths help the RSSM learn from short CartPole episodes
            batch_length_T=64,
            batch_size_B=16,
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
            evaluation_interval=10,
            evaluation_duration=2,
            evaluation_duration_unit="episodes",
            evaluation_sample_timeout_s=300,
            evaluation_config=DreamerV3Config.overrides(
                env="cartpole_eval_env",
                explore=False,  # Evaluate deterministically
            ),
        )
    )

    algo = config.build()

    print("\n--- Training DreamerV3 (Optimized for CartPole) ---")
    for i in range(1, 10001):
        result = algo.train()
        
        eval_metrics = result.get("evaluation", {}).get("env_runners", {})
        eval_reward = eval_metrics.get("episode_return_mean", None)
        eval_len = eval_metrics.get("episode_len_mean", None)

        if eval_reward is not None and not (isinstance(eval_reward, float) and (eval_reward != eval_reward)):
            eval_str = f"Reward: {eval_reward:.1f}, Steps: {eval_len:.1f}"
        else:
            eval_str = "Skipped / In-progress"

        print(f"Iteration {i:02d} | Eval Status -> {eval_str}")

    algo.stop()
    ray.shutdown()

if __name__ == "__main__":
    main()