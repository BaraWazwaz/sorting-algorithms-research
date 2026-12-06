"""Generate descriptive PNG figures from benchmark measurements."""

from __future__ import annotations

import argparse
import csv
from collections import defaultdict
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np


ROOT = Path(__file__).resolve().parents[2]
DEFAULT_CSV = ROOT / "results" / "raw" / "benchmark_results.csv"
DEFAULT_OUTPUT = ROOT / "analysis" / "figures"
SIZES = [10, 20, 50, 100, 200, 500, 1000]
ORDERS = ["ascending", "random", "descending"]
ALGORITHMS = ["insertion", "merge"]
COLORS = {"insertion": "#2463A6", "merge": "#D97706"}
def read_measurements(path: Path):
    """Read the raw CSV and organize values for plotting."""
    rows = []
    with path.open("r", newline="", encoding="utf-8-sig") as source:
        reader = csv.DictReader(source)
        for row in reader:
            item = {
                "algorithm": row["Algorithm"].strip(),
                "size": int(row["Input Size"]),
                "order": row["Input Order"].strip(),
                "repetition": int(row["Repetition Index"]),
                "seed": int(row["Seed"]),
                "time": float(row["Average Time (ns)"]),
            }
            rows.append(item)

    groups = defaultdict(list)
    pairs = defaultdict(dict)
    for row in rows:
        groups[(row["algorithm"], row["size"], row["order"])].append(row["time"])
        pair_key = (row["size"], row["order"], row["repetition"], row["seed"])
        pairs[pair_key][row["algorithm"]] = row["time"]

    return rows, groups, pairs


def save_figure(fig, output: Path, stem: str) -> None:
    fig.savefig(output / f"{stem}.png", dpi=300, bbox_inches="tight")
    plt.close(fig)


def make_median_figure(groups, output: Path) -> None:
    fig, axes = plt.subplots(1, 3, figsize=(15, 5), sharey=True)
    for ax, order in zip(axes, ORDERS):
        for algorithm in ALGORITHMS:
            medians = [np.median(groups[(algorithm, size, order)]) for size in SIZES]
            ax.plot(SIZES, medians, marker="o", linewidth=2,
                    color=COLORS[algorithm], label=algorithm.title())
        ax.set_title(order.title())
        ax.set_xlabel("Input size (elements)")
        ax.set_ylabel("Median time per sort (ns; log scale)")
        ax.set_xscale("log")
        ax.set_yscale("log")
        ax.set_xticks(SIZES, [str(size) for size in SIZES])
        ax.grid(True, which="major", alpha=0.25)
        ax.tick_params(axis="y", labelleft=True)
    fig.suptitle("Median sorting time by input size and arrangement")
    handles, labels = axes[0].get_legend_handles_labels()
    fig.legend(handles, labels, loc="lower center", bbox_to_anchor=(0.5, 0.01),
               ncol=2, frameon=False)
    fig.tight_layout(rect=(0, 0.10, 1, 0.94))
    save_figure(fig, output, "figure_1_median_runtime")


def make_distribution_figure(groups, output: Path) -> None:
    fig, axes = plt.subplots(1, 3, figsize=(17, 5.6), sharey=True)
    locations = np.arange(len(SIZES))
    for ax, order in zip(axes, ORDERS):
        for algorithm, offset in [("insertion", -0.19), ("merge", 0.19)]:
            samples = [groups[(algorithm, size, order)] for size in SIZES]
            boxes = ax.boxplot(
                samples, positions=locations + offset, widths=0.32,
                patch_artist=True, showfliers=True,
                medianprops={"color": "black", "linewidth": 1.2},
                flierprops={"marker": ".", "markersize": 3, "alpha": 0.5},
            )
            for box in boxes["boxes"]:
                box.set_facecolor(COLORS[algorithm])
                box.set_alpha(0.75)
        ax.set_title(order.title())
        ax.set_xlabel("Input size (elements)")
        ax.set_ylabel("Time per sort (ns; log scale)")
        ax.set_xticks(locations, [str(size) for size in SIZES])
        ax.set_yscale("log")
        ax.tick_params(axis="y", labelleft=True)
        ax.grid(True, axis="y", which="major", alpha=0.25)
    fig.legend(
        handles=[plt.Line2D([0], [0], color=COLORS[a], linewidth=8, label=a.title())
                 for a in ALGORITHMS],
        loc="lower center", bbox_to_anchor=(0.5, 0.01), ncol=2, frameon=False,
    )
    fig.suptitle("Timing distributions across 100 repetitions")
    fig.tight_layout(rect=(0, 0.10, 1, 0.94))
    save_figure(fig, output, "figure_2_timing_distributions")


def make_ratio_figure(pairs, output: Path):
    ratios = defaultdict(list)
    for (size, order, _repetition, _seed), pair in pairs.items():
        ratios[(order, size)].append(pair["insertion"] / pair["merge"])

    medians = {
        (order, size): float(np.median(ratios[(order, size)]))
        for order in ORDERS for size in SIZES
    }
    fig, ax = plt.subplots(figsize=(9, 5.2))
    markers = {"ascending": "o", "random": "s", "descending": "^"}
    for order in ORDERS:
        ax.plot(SIZES, [medians[(order, size)] for size in SIZES],
                marker=markers[order], linewidth=2, label=order.title())
    ax.axhline(1, color="black", linestyle="--", linewidth=1.2,
               label="Equal runtime (ratio = 1)")
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xticks(SIZES, [str(size) for size in SIZES])
    ax.set_xlabel("Input size (elements)")
    ax.set_ylabel("Median runtime ratio (Insertion ÷ Merge)")
    ax.set_title("Paired time ratios by input size and arrangement")
    ratio_values = list(medians.values())
    lower = min(min(ratio_values), 1)
    upper = max(max(ratio_values), 1)
    y_min = max(lower / 1.35, 1e-300)
    y_max = upper * 1.35
    ax.set_ylim(y_min, y_max)
    first_exponent = int(np.floor(np.log10(y_min)))
    last_exponent = int(np.ceil(np.log10(y_max)))
    candidates = [m * (10 ** exponent)
                  for exponent in range(first_exponent, last_exponent + 1)
                  for m in (1, 2, 5)]
    ticks = [value for value in candidates if y_min <= value <= y_max]
    ax.set_yticks(ticks, [f"{value:g}" for value in ticks])
    ax.grid(True, which="major", alpha=0.25)
    handles, labels = ax.get_legend_handles_labels()
    fig.legend(handles, labels, loc="lower center", bbox_to_anchor=(0.5, 0.01),
               ncol=4, frameon=False)
    fig.text(0.5, 0.075,
             "Ratio < 1: Insertion faster     |     Ratio > 1: Merge faster",
             ha="center", va="center")
    fig.tight_layout(rect=(0, 0.14, 1, 0.94))
    save_figure(fig, output, "figure_3_paired_time_ratio")
    return medians


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", nargs="?", type=Path, default=DEFAULT_CSV,
                        help=f"raw benchmark CSV (default: {DEFAULT_CSV})")
    parser.add_argument("--output-dir", type=Path, default=DEFAULT_OUTPUT,
                        help=f"figure output directory (default: {DEFAULT_OUTPUT})")
    args = parser.parse_args()
    source = args.csv.resolve()
    output = args.output_dir.resolve()
    rows, groups, pairs = read_measurements(source)
    output.mkdir(parents=True, exist_ok=True)
    make_median_figure(groups, output)
    make_distribution_figure(groups, output)
    make_ratio_figure(pairs, output)
    print(f"Generated 3 PNG figures from {len(rows):,} measurements in {output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
