#!/usr/bin/env python3
"""
benchmarks/chart.py — Rip-tar Benchmark Visualizer

Reads report_comprehensive.json and generates publication-quality charts
in benchmarks/charts/.  All data is aggregated; no proprietary kernel
logic is exposed.
"""

import json
import os
import sys
import math

import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import matplotlib.ticker as mticker


# ── paths ──────────────────────────────────────────────────────────────
REPO_DIR   = os.path.dirname(os.path.abspath(__file__))
PROJECT_DIR = os.path.dirname(REPO_DIR)
JSON_PATH  = os.path.join(REPO_DIR, "report_comprehensive.json")
CHART_DIR  = os.path.join(REPO_DIR, "charts")

os.makedirs(CHART_DIR, exist_ok=True)

# ── load data ──────────────────────────────────────────────────────────
try:
    with open(JSON_PATH) as f:
        data = json.load(f)
except FileNotFoundError:
    print(f"ERROR: {JSON_PATH} not found. Run the benchmark suite first.")
    sys.exit(1)

scenarios = data["scenarios"]

# Colour palette (colourblind-friendly)
COLOURS = [
    "#0072B2", "#E69F00", "#009E73", "#CC79A7",
    "#56B4E9", "#F0E442", "#D55E00", "#000000",
    "#8DA0CB", "#FC8D62", "#66C2A5", "#FFD92F",
    "#A6D854", "#E5C494", "#B3B3B3", "#FB8072",
]


# ── helpers ────────────────────────────────────────────────────────────
def save(fig, name):
    """Save figure as both PNG and PDF."""
    for ext in (".png", ".pdf"):
        path = os.path.join(CHART_DIR, name + ext)
        fig.savefig(path, dpi=200, bbox_inches="tight")
        print(f"  ✓ {path}")


def short_name(n):
    """Make scenario names chart-friendly."""
    return n.replace("_", " ").title()


# ═══════════════════════════════════════════════════════════════════════
#  1.  Completion Rate (bar chart)
# ═══════════════════════════════════════════════════════════════════════
fig, ax = plt.subplots(figsize=(12, 5))
names  = [short_name(s["name"]) for s in scenarios]
rates  = [s["completion_rate"] * 100 for s in scenarios]
colours = [COLOURS[i % len(COLOURS)] for i in range(len(scenarios))]

bars = ax.bar(range(len(scenarios)), rates, color=colours, edgecolor="white", width=0.7)
ax.set_xticks(range(len(scenarios)))
ax.set_xticklabels(names, rotation=45, ha="right", fontsize=8)
ax.set_ylabel("Completion Rate (%)")
ax.set_title("Startup Completion Rate by Scenario")
ax.set_ylim(0, 105)
ax.axhline(100, color="#333", ls="--", lw=0.8, alpha=0.5)

# Annotate bars
for bar, rate in zip(bars, rates):
    ax.text(bar.get_x() + bar.get_width() / 2, bar.get_height() + 1,
            f"{rate:.0f}%", ha="center", va="bottom", fontsize=7, fontweight="bold")

save(fig, "01_completion_rate")
plt.close(fig)


# ═══════════════════════════════════════════════════════════════════════
#  2.  Mean Execution Time (horizontal bar)
# ═══════════════════════════════════════════════════════════════════════
fig, ax = plt.subplots(figsize=(10, 6))
times_ms = [s["mean_time_ms"] for s in scenarios]
y_pos = range(len(scenarios))

ax.barh(y_pos, times_ms, color=colours[::-1], edgecolor="white", height=0.7)
ax.set_yticks(y_pos)
ax.set_yticklabels(names[::-1], fontsize=8)
ax.set_xlabel("Mean Wall-Clock Time (ms)")
ax.set_title("Startup Duration per Scenario")
ax.margins(y=0.02)

for i, t in enumerate(times_ms):
    ax.text(t + 5, i, f"{t:.0f} ms", va="center", fontsize=7)

save(fig, "02_mean_time_ms")
plt.close(fig)


# ═══════════════════════════════════════════════════════════════════════
#  3.  TCI & D-Score (grouped bar)
# ═══════════════════════════════════════════════════════════════════════
fig, ax = plt.subplots(figsize=(14, 5))
x = np.arange(len(scenarios))
w = 0.35

tci_vals = [s["mean_avg_tci"] for s in scenarios]
ds_vals  = [s["mean_avg_dscore"] for s in scenarios]

bars1 = ax.bar(x - w / 2, tci_vals, w, label="Mean TCI", color="#0072B2", edgecolor="white")
bars2 = ax.bar(x + w / 2, ds_vals, w, label="Mean D-Score", color="#E69F00", edgecolor="white")

ax.set_xticks(x)
ax.set_xticklabels(names, rotation=45, ha="right", fontsize=7)
ax.set_ylabel("Score (Q31 normalized to [0,1])")
ax.set_title("Truthimatics Confidence Index & Determinism Score")
ax.legend(fontsize=9)
ax.set_ylim(0, 1.05)

save(fig, "03_tci_dscore")
plt.close(fig)


# ═══════════════════════════════════════════════════════════════════════
#  4.  Real-time Overhead (scatter + bar)
# ═══════════════════════════════════════════════════════════════════════
fig, ax1 = plt.subplots(figsize=(12, 5))

rt_us = [s["mean_real_time_us"] for s in scenarios]
ax1.bar(range(len(scenarios)), rt_us, color=colours, edgecolor="white", width=0.6, alpha=0.85)
ax1.set_xticks(range(len(scenarios)))
ax1.set_xticklabels(names, rotation=45, ha="right", fontsize=7)
ax1.set_ylabel("Real Time (µs)")
ax1.set_title("Computation Overhead per Simulation Run")

# Overlay scatter for individual run values (if available)
for si, s in enumerate(scenarios):
    for ri in s.get("runs", []):
        rt = ri.get("real_time_us")
        if rt is not None:
            ax1.scatter(si + (np.random.rand() - 0.5) * 0.3, rt,
                        alpha=0.25, s=12, color=COLOURS[si % len(COLOURS)], zorder=5)

save(fig, "04_real_time_overhead")
plt.close(fig)


# ═══════════════════════════════════════════════════════════════════════
#  5.  Ticks Distribution (box-plot-style using per-run data)
# ═══════════════════════════════════════════════════════════════════════
fig, ax = plt.subplots(figsize=(14, 6))

tick_data = []
for s in scenarios:
    ticks = [r["total_ticks"] for r in s.get("runs", [])]
    tick_data.append(ticks if ticks else [0])

bp = ax.boxplot(tick_data, patch_artist=True, widths=0.6,
                medianprops={"color": "white", "linewidth": 1.5})

for patch, c in zip(bp["boxes"], colours):
    patch.set_facecolor(c)
    patch.set_alpha(0.75)

ax.set_xticklabels(names, rotation=45, ha="right", fontsize=7)
ax.set_ylabel("Total Ticks")
ax.set_title("Ticks Distribution per Scenario (across runs)")
ax.yaxis.set_major_formatter(mticker.ScalarFormatter())

save(fig, "05_ticks_distribution")
plt.close(fig)


# ═══════════════════════════════════════════════════════════════════════
#  6.  Std-Dev as error bars (reliability)
# ═══════════════════════════════════════════════════════════════════════
fig, ax = plt.subplots(figsize=(12, 5))

means = [s["mean_ticks"] for s in scenarios]
stds  = [s.get("stddev_ticks", 0) for s in scenarios]

ax.errorbar(range(len(scenarios)), means, yerr=stds,
            fmt="o", capsize=4, capthick=1.5, color="#0072B2",
            ecolor="#888888", markersize=8, linewidth=1.5, alpha=0.8)
ax.set_xticks(range(len(scenarios)))
ax.set_xticklabels(names, rotation=45, ha="right", fontsize=8)
ax.set_ylabel("Mean Ticks ± Std Dev")
ax.set_title("Execution Stability (variation across runs)")
ax.axhline(np.mean(means), color="red", ls="--", lw=0.8, alpha=0.4, label=f"Overall mean: {np.mean(means):.0f}")
ax.legend(fontsize=8)

save(fig, "06_stability_error_bars")
plt.close(fig)


# ═══════════════════════════════════════════════════════════════════════
#  7.  Radar / Spider chart for key metrics (top-6 scenarios)
# ═══════════════════════════════════════════════════════════════════════
def radar_chart(scenarios_subset, title, filename):
    labels = ["Completion\nRate", "TCI", "D-Score", "Speed\n(inv ticks)", "Stability\n(inv std)"]
    n_metrics = len(labels)
    angles = np.linspace(0, 2 * np.pi, n_metrics, endpoint=False).tolist()
    angles += angles[:1]  # close the loop

    fig, ax = plt.subplots(figsize=(8, 8), subplot_kw={"polar": True})

    max_ticks = max(s["mean_ticks"] for s in scenarios_subset) or 1
    max_std   = max(s.get("stddev_ticks", 0) for s in scenarios_subset) or 1

    for si, s in enumerate(scenarios_subset):
        vals = [
            s["completion_rate"],
            s["mean_avg_tci"],
            s["mean_avg_dscore"],
            min(1.0, max_ticks / (s["mean_ticks"] or 1)) if s["mean_ticks"] > 0 else 0,
            min(1.0, max_std / (s.get("stddev_ticks", 0) or 1)) if s.get("stddev_ticks", 0) > 0 else 1,
        ]
        vals += vals[:1]
        c = COLOURS[si % len(COLOURS)]
        ax.fill(angles, vals, alpha=0.1, color=c)
        ax.plot(angles, vals, "o-", color=c, linewidth=1.5, label=short_name(s["name"]))

    ax.set_xticks(angles[:-1])
    ax.set_xticklabels(labels, fontsize=9)
    ax.set_ylim(0, 1.05)
    ax.set_title(title, pad=20, fontsize=13)
    ax.legend(loc="upper right", bbox_to_anchor=(1.3, 1.1), fontsize=8)
    save(fig, filename)
    plt.close(fig)

# Pick top-6 most diverse scenarios for radar
radar_selection = [s for s in scenarios if s["name"] in (
    "nominal_low_noise", "high_noise_stress", "sensor_failure_sudden",
    "overpressure", "thermal_high", "combined_faults"
)]
if radar_selection:
    radar_chart(radar_selection, "Multi-Metric Radar — Key Scenarios", "07_radar_key_scenarios")


# ═══════════════════════════════════════════════════════════════════════
#  8.  Combined Heatmap (completion vs noise vs fault type)
# ═══════════════════════════════════════════════════════════════════════
fig, ax = plt.subplots(figsize=(14, 4))

metrics_display = ["completion_rate", "mean_avg_tci", "mean_avg_dscore", "mean_time_ms"]
metric_labels   = ["Completion %", "TCI", "D-Score", "Time (ms)"]

# Normalise each metric column to [0,1]
heat_data = np.zeros((len(scenarios), len(metrics_display)))
for mi, mk in enumerate(metrics_display):
    col = [s.get(mk, 0) or 0 for s in scenarios]
    mn, mx = min(col), max(col)
    rng = mx - mn if mx - mn > 0 else 1
    heat_data[:, mi] = [(v - mn) / rng for v in col]

im = ax.imshow(heat_data.T, aspect="auto", cmap="RdYlGn", interpolation="nearest")

ax.set_xticks(range(len(scenarios)))
ax.set_xticklabels(names, rotation=45, ha="right", fontsize=7)
ax.set_yticks(range(len(metrics_display)))
ax.set_yticklabels(metric_labels, fontsize=9)
ax.set_title("Normalised Metrics Heatmap (green = better)")
plt.colorbar(im, ax=ax, shrink=0.8, pad=0.02)

# Annotate cells
for i in range(heat_data.shape[0]):
    for j in range(heat_data.shape[1]):
        ax.text(i, j, f"{heat_data[i, j]:.2f}", ha="center", va="center",
                fontsize=6, color="black" if 0.3 < heat_data[i, j] < 0.7 else "white")

save(fig, "08_heatmap_normalised")
plt.close(fig)


# ═══════════════════════════════════════════════════════════════════════
#  Done
# ═══════════════════════════════════════════════════════════════════════
print(f"\n  All charts saved to {CHART_DIR}/\n")
