import argparse

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
import torch
import torch.nn as nn
from mamba_ssm import Mamba

WINDOW = 4  # input sequence length
OUT_WINDOW = 4  # number of future steps predicted at once
N_TARGETS = 3  # columns 5-7
EPOCHS = 1000
BATCH = 256
device = "cuda"  # mamba_ssm requires CUDA


class MambaPredictor(nn.Module):
    """Maps a window of features to the next OUT_WINDOW steps of the target columns."""

    def __init__(self, d_in=5, d_model=128, d_out=N_TARGETS):
        super().__init__()
        self.embed = nn.Linear(d_in, d_model)
        self.mamba = Mamba(d_model=d_model) # Mamba SSM layer
        self.norm = nn.LayerNorm(d_model)
        self.head = nn.Linear(d_model, OUT_WINDOW * d_out)

    def forward(self, x):
        h = self.mamba(self.embed(x))
        # Predict all output rows from the last sequence position: (B, OUT_WINDOW, N_TARGETS)
        return self.head(self.norm(h)[:, -1]).view(-1, OUT_WINDOW, N_TARGETS)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--horizon", type=int, default=None, help="rollout prediction horizon; enables rollout plot")
    args = parser.parse_args()

    # No header; columns 3-7 (1-based) are indices 2-6
    df = pd.read_csv("idsim/sim_00.csv", header=None)
    data = df.iloc[:, 2:7].to_numpy(dtype=np.float32) # columns 3-7 (1-based) are indices 2-6

    # Z-score each column; stats are needed later to undo it for plotting
    mean, std = data.mean(0), data.std(0) + 1e-8
    data = (data - mean) / std

    # Window of WINDOW steps (all 5 features) -> next OUT_WINDOW steps' columns 5-7
    n = len(data) - WINDOW - OUT_WINDOW + 1
    X = np.stack([data[i : i + WINDOW] for i in range(n)]) # shape (n, WINDOW, 5)
    y = np.stack([data[i + WINDOW : i + WINDOW + OUT_WINDOW, -N_TARGETS:] for i in range(n)]) # shape (n, OUT_WINDOW, 3)

    # Chronological split, no shuffling across the boundary
    split = int(0.8 * n)
    X_tr, y_tr = torch.from_numpy(X[:split]), torch.from_numpy(y[:split]) 
    X_te, y_te = torch.from_numpy(X[split:]).to(device), torch.from_numpy(y[split:]).to(device)

    model = MambaPredictor().to(device)
    opt = torch.optim.AdamW(model.parameters(), lr=1e-3)
    loss_fn = nn.MSELoss()

    for epoch in range(EPOCHS):
        model.train()
        perm = torch.randperm(len(X_tr)) # random permutation of training indices
        for i in range(0, len(perm), BATCH):
            idx = perm[i : i + BATCH]
            xb, yb = X_tr[idx].to(device), y_tr[idx].to(device)
            opt.zero_grad()
            loss = loss_fn(model(xb), yb)
            loss.backward()
            opt.step()
        model.eval()
        # Test loss is one-step-ahead (teacher forced), unlike the rollout below
        with torch.no_grad():
            test_loss = loss_fn(model(X_te), y_te).item()
        print(f"epoch {epoch + 1}: train_loss={loss.item():.9f} test_loss={test_loss:.9f}")

    if args.horizon:
        # Each block predicts OUT_WINDOW steps, so H is rounded down to a multiple of it
        # and clamped so at least one full segment fits in the test range
        max_h = len(data) - WINDOW
        n_blocks = max(min(args.horizon, max_h) // OUT_WINDOW, 1)
        H = n_blocks * OUT_WINDOW
        if H < args.horizon:
            print(f"horizon reduced from {args.horizon} to {H} to fit the test range")
        # Segments of H steps over the test range; each starts from a true window, then feeds back predictions
        # (columns 3-4 are taken from the data as known inputs).
        starts = np.arange(0, len(data) - WINDOW - H + 1, H) # 
        win = torch.from_numpy(np.stack([data[s : s + WINDOW] for s in starts])).to(device)
        preds = []
        model.eval()
        with torch.no_grad():
            for b in range(n_blocks):
                p = model(win)
                preds.append(p)
                # Known inputs (columns 3-4) for the predicted steps, taken from the data
                t = WINDOW + b * OUT_WINDOW
                known = torch.from_numpy(np.stack([data[s + t : s + t + OUT_WINDOW, : data.shape[1] - N_TARGETS] for s in starts])).to(device)
                # Slide the window: append known inputs + predicted targets, keep the last WINDOW rows
                win = torch.cat([win, torch.cat([known, p], dim=2)], dim=1)[:, -WINDOW:]
        # (n_seg, H, 3) -> time-ordered, back in original units
        roll = torch.cat(preds, dim=1).cpu().numpy().reshape(-1, N_TARGETS) * std[-N_TARGETS:] + mean[-N_TARGETS:]
        # Ground truth aligned with the first predicted step
        t0 = starts[0] + WINDOW
        truth = data[t0 : t0 + len(roll), -N_TARGETS:] * std[-N_TARGETS:] + mean[-N_TARGETS:]

        fig, axes = plt.subplots(N_TARGETS, 1, sharex=True, figsize=(10, 8))
        for k, ax in enumerate(axes):
            ax.plot(truth[:, k], label="data")
            ax.plot(roll[:, k], label=f"rollout (H={H})")
            ax.set_ylabel(f"column {5 + k}")
            ax.legend()
        axes[-1].set_xlabel("test step")
        plt.tight_layout()
        plt.show()


if __name__ == "__main__":
    main()
