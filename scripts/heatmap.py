
import csv
import os
import sys

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation

WINDOW_US = 50


def load(path):
    with open(path) as fh:
        return [r for r in csv.DictReader(fh)
                if r["src"].startswith("leaf") and r["dst"].startswith("spine")]


def number(name):
    return int(name.lstrip("leafspine"))


runs = {"ECMP": load("ecmp.csv"), "Adaptive": load("adaptive.csv")}
rows = [r for run in runs.values() for r in run]
links = sorted({(r["src"], r["dst"]) for r in rows},
               key=lambda x: (number(x[0]), number(x[1])))
times = max(int(r["time_us"]) for r in rows) // WINDOW_US + 1

grids = {}
for label, run in runs.items():
    grid = np.zeros((len(links), times))  # links never used stay at 0
    for r in run:
        row = links.index((r["src"], r["dst"]))
        grid[row, int(r["time_us"]) // WINDOW_US] = float(r["utilization"])
    grids[label] = grid

fig, axes = plt.subplots(2, 1, figsize=(10, 8), sharex=True, layout="constrained")
images = []
for ax, (label, grid) in zip(axes, grids.items()):
    images.append(ax.imshow(grid, aspect="auto", cmap="inferno", vmin=0, vmax=1,
                            extent=(0, times * WINDOW_US, len(links), 0),
                            interpolation="nearest"))
    ax.set_title(label)
    ax.set_yticks(np.arange(len(links)) + 0.5, [f"{s}>{d}" for s, d in links], fontsize=7)
axes[-1].set_xlabel("time (us)")
fig.colorbar(images[0], ax=axes, label="utilization")


def frame(t):
    for image, grid in zip(images, grids.values()):
        shown = np.full(grid.shape, np.nan)  # future stays blank
        shown[:, :t + 1] = grid[:, :t + 1]
        image.set_data(shown)
    return images


if "--animate" in sys.argv:
    animation = FuncAnimation(fig, frame, frames=times, interval=60, repeat=False)
    plt.show()
else:
    os.makedirs("docs", exist_ok=True)
    fig.savefig("docs/heatmap.png", dpi=150)
    print("saved docs/heatmap.png")