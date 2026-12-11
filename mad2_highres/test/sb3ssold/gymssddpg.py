import gymnasium as gym
import numpy as np
import gymss
import subprocess
import threading
import time
import webbrowser
import os
import shutil
import sys

from stable_baselines3 import DDPG
from stable_baselines3.common.noise import OrnsteinUhlenbeckActionNoise
from stable_baselines3.common.monitor import Monitor
from torch.utils.tensorboard import SummaryWriter
from gymnasium.wrappers import TimeLimit

def start_tensorboard(log_dir="log/ddpg", port=6006, open_browser=True):
    """
    Start TensorBoard server programmatically
    
    Args:
        log_dir (str): Directory containing TensorBoard logs
        port (int): Port to run TensorBoard on
        open_browser (bool): Whether to automatically open browser
        
    Returns:
        subprocess.Popen: TensorBoard process object
    """
    # Normalize and ensure log directory exists
    log_dir = os.path.abspath(log_dir)
    os.makedirs(log_dir, exist_ok=True)
    
    # Resolve TensorBoard executable dynamically
    tb_bin = shutil.which("tensorboard")
    if tb_bin:
        cmd = [
            tb_bin,
            "--logdir", log_dir,
            "--port", str(port),
            "--bind_all"
        ]
    else:
        # Fallback to python -m tensorboard if CLI not found
        cmd = [
            sys.executable,
            "-m", "tensorboard",
            "--logdir", log_dir,
            "--port", str(port),
            "--bind_all"
        ]
    
    try:
        # Start TensorBoard in background
        print(f"Starting TensorBoard on port {port}...")
        print(f"Log directory: {log_dir}")
        
        tensorboard_process = subprocess.Popen(
            cmd,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )
        
        # Wait a moment for TensorBoard to start
        time.sleep(2)
        
        # Check if process is still running
        if tensorboard_process.poll() is None:
            print(f"✅ TensorBoard started successfully!")
            print(f"🌐 Access TensorBoard at: http://localhost:{port}")
            
            # Optionally open browser
            if open_browser:
                def open_browser_delayed():
                    time.sleep(1)  # Give TensorBoard a moment to fully start
                    try:
                        webbrowser.open(f"http://localhost:{port}")
                        print("🚀 Opened TensorBoard in your default browser")
                    except Exception as e:
                        print(f"Could not open browser automatically: {e}")
                
                # Open browser in a separate thread
                browser_thread = threading.Thread(target=open_browser_delayed)
                browser_thread.daemon = True
                browser_thread.start()
        else:
            print("❌ Failed to start TensorBoard")
            stdout, stderr = tensorboard_process.communicate()
            print(f"stdout: {stdout}")
            print(f"stderr: {stderr}")
            return None
            
        return tensorboard_process
        
    except Exception as e:
        print(f"Error starting TensorBoard: {e}")
        return None


        
def make_run_name(prefix: str = "DDPG_run") -> str:
    """Create a timestamped run name for TensorBoard/SB3."""
    return f"{prefix}_{time.strftime('%Y%m%d-%H%M%S')}"

def cleanup_old_runs(log_root: str, pattern_prefix: str = "DDPG", keep_last: int = 10) -> None:
    """Remove old run subfolders, keeping the newest `keep_last`.

    Only directories starting with `pattern_prefix` are considered.
    Directories starting with '_' (e.g., '_sanity') are ignored.
    """
    try:
        root = os.path.abspath(log_root)
        if not os.path.isdir(root):
            return
        entries = [
            (d, os.path.getmtime(os.path.join(root, d)))
            for d in os.listdir(root)
            if os.path.isdir(os.path.join(root, d))
            and d.startswith(pattern_prefix)
            and not d.startswith("_")
        ]
        entries.sort(key=lambda x: x[1], reverse=True)
        for d, _ in entries[keep_last:]:
            path = os.path.join(root, d)
            try:
                shutil.rmtree(path)
                print(f"🧹 Removed old run folder: {path}")
            except Exception as e:
                print(f"Could not remove {path}: {e}")
    except Exception as e:
        print(f"Cleanup failed: {e}")
        

def build_env(max_episode_steps: int | None = 200):
    k = 3.4
    T = 0.120

    A = np.array([[-1.0 / T]])
    B = np.array([[k / T]])
    C = np.array([[1]])
    D = np.array([[0]])
    dt = 0.025
    base_env = gymss.ContinuousLinearStateSpaceEnv(
        A,
        B,
        C,
        D,
        dt,
        y_ref=np.array([0.0]),  # track zero output
        w_e=1.0,
        w_u=0.001,
        w_x=0.0,
        goal_tolerance=0.05,
        reward_clip=10.0,
    )
    if max_episode_steps is not None:
        base_env = TimeLimit(base_env, max_episode_steps=max_episode_steps)
    return Monitor(base_env)


def train_ddpg(env, timesteps: int = 10000, start_tb: bool = True, tb_port: int = 6006):
    tensorboard_process = None
    log_root = "log/ddpg"
    if start_tb:
        print("🚀 Starting TensorBoard...")
        tensorboard_process = start_tensorboard(log_dir=log_root, port=tb_port, open_browser=True)
        cleanup_old_runs(log_root, pattern_prefix="DDPG", keep_last=10)

    n_actions = env.action_space.shape[-1]
    action_noise = OrnsteinUhlenbeckActionNoise(
        mean=np.zeros(n_actions),
        sigma=0.1 * np.ones(n_actions),
        theta=0.15,
        dt=1e-2,
    )

    print("📊 Starting DDPG training...")
    run_name = make_run_name("DDPG_run")
    model = DDPG(
        "MlpPolicy",
        env,
        action_noise=action_noise,
        verbose=1,
        tensorboard_log=log_root,
    )

    model.learn(total_timesteps=timesteps, log_interval=10, tb_log_name=run_name)
    model.save("gymss")
    print("✅ Training completed!")
    if start_tb:
        print(f"🌐 TensorBoard is still running at: http://localhost:{tb_port}")
        print("📈 Check TensorBoard to view training metrics under log/ddpg!")

    return model, tensorboard_process


def run_inference(env, model_path: str = "gymss", render: bool = True):
    if not os.path.exists(model_path) and not os.path.exists(model_path + ".zip"):
        print(f"❌ Model checkpoint not found at '{model_path}'. Train first or provide --model-path.")
        return 1

    # SB3 saves with .zip extension by default; support both
    load_path = model_path if os.path.exists(model_path) else model_path + ".zip"
    print(f"📦 Loading model from: {load_path}")
    model = DDPG.load(load_path)
    model.set_env(env)

    obs, _ = env.reset()
    print("🎮 Starting inference mode...")
    try:
        while True:
            action, _states = model.predict(obs)
            obs, rewards, terminated, truncated, info = env.step(action)
            if render:
                env.render()
            if terminated or truncated:
                obs, _ = env.reset()
    except KeyboardInterrupt:
        print("\n⏹️  Inference stopped by user")
    return 0


if __name__ == "__main__":
    import argparse

    parser = argparse.ArgumentParser(description="DDPG training/inference for gymss env")
    parser.add_argument("--train", action="store_true", help="Run training instead of inference-only")
    parser.add_argument("--timesteps", type=int, default=10000, help="Training timesteps")
    parser.add_argument("--model-path", type=str, default="gymss", help="Path to save/load the model")
    parser.add_argument("--no-render", action="store_true", help="Disable rendering during inference")
    parser.add_argument("--max-steps", type=int, default=200, help="Episode max steps (TimeLimit); set 0 to disable")
    parser.add_argument("--no-tensorboard", action="store_true", help="Disable starting TensorBoard during training")
    parser.add_argument("--tb-port", type=int, default=6006, help="TensorBoard port")
    args = parser.parse_args()

    max_steps = None if args.max_steps == 0 else args.max_steps
    env = build_env(max_episode_steps=max_steps)

    if args.train:
        model, tb_proc = train_ddpg(env, timesteps=args.timesteps, start_tb=(not args.no_tensorboard), tb_port=args.tb_port)
        # After training, demonstrate inference briefly using the trained env
        print("▶️  Switching to inference with trained model...")
        # Save/load path consistency
        model.save(args.model_path)
        run_inference(env, model_path=args.model_path, render=(not args.no_render))
        if tb_proc and tb_proc.poll() is None:
            print("🛑 Stopping TensorBoard...")
            tb_proc.terminate()
            tb_proc.wait()
            print("✅ TensorBoard stopped")
    else:
        # Inference-only mode
        exit_code = run_inference(env, model_path=args.model_path, render=(not args.no_render))
        sys.exit(exit_code)