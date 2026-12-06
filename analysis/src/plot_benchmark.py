"""Generate descriptive benchmark figures and a reproducibility report."""

from __future__ import annotations

import argparse
import csv
import hashlib
import math
from collections import defaultdict
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np


ROOT = Path(__file__).resolve().parents[2]
DEFAULT_CSV = ROOT / "results" / "raw" / "benchmark_results.csv"
DEFAULT_OUTPUT = ROOT / "analysis" / "figures"
SIZES = [10, 20, 50, 100, 200, 500, 1000]
ORDERS = ["ascending", "random", "descending"]
ALGORITHMS = ["insertion", "merge"]
COLORS = {"insertion": "#2463A6", "merge": "#D97706"}
EXPECTED_COLUMNS = [
    "Algorithm", "Input Size", "Input Order", "Repetition Index", "Seed",
    "Average Time (ns)",
]


def load_measurements(path: Path):
    """Read the raw CSV and reject incomplete or unpairable data."""
    rows = []
    with path.open("r", newline="", encoding="utf-8-sig") as source:
        reader = csv.DictReader(source)
        if reader.fieldnames != EXPECTED_COLUMNS:
            raise ValueError(
                "CSV columns must exactly match: " + ", ".join(EXPECTED_COLUMNS)
            )
        for line_number, row in enumerate(reader, start=2):
            try:
                item = {
                    "algorithm": row["Algorithm"].strip(),
                    "size": int(row["Input Size"]),
                    "order": row["Input Order"].strip(),
                    "repetition": int(row["Repetition Index"]),
                    "seed": int(row["Seed"]),
                    "time": float(row["Average Time (ns)" ]),
                }
            except (TypeError, ValueError) as error:
                raise ValueError(f"Invalid value on CSV line {line_number}: {error}") from error
            if not math.isfinite(item["time"]) or item["time"] <= 0:
                raise ValueError(f"Timing on CSV line {line_number} must be finite and positive.")
            rows.append(item)

    if len(rows) != 4200:
        raise ValueError(f"Expected 4,200 data rows; found {len(rows):,}.")

    unique = set()
    groups = defaultdict(list)
    pairs = defaultdict(dict)
    for row in rows:
        if row["algorithm"] not in ALGORITHMS:
            raise ValueError(f"Unexpected algorithm label: {row['algorithm']!r}.")
        if row["size"] not in SIZES:
            raise ValueError(f"Unexpected input size: {row['size']}.")
        if row["order"] not in ORDERS:
            raise ValueError(f"Unexpected input order: {row['order']!r}.")
        if row["repetition"] not in range(1, 101):
            raise ValueError(f"Unexpected repetition index: {row['repetition']}.")

        key = (row["algorithm"], row["size"], row["order"], row["repetition"])
        if key in unique:
            raise ValueError(f"Duplicate measurement key: {key}.")
        unique.add(key)
        groups[key[:3]].append(row["time"])
        pair_key = (row["size"], row["order"], row["repetition"])
        pairs[pair_key][row["algorithm"]] = (row["seed"], row["time"])

    expected_groups = len(ALGORITHMS) * len(SIZES) * len(ORDERS)
    if len(groups) != expected_groups or any(len(values) != 100 for values in groups.values()):
        raise ValueError("Each algorithm/size/order group must contain 100 measurements.")
    if len(pairs) != 2100 or any(set(pair) != set(ALGORITHMS) for pair in pairs.values()):
        raise ValueError("Expected 2,100 complete Insertion/Merge pairs.")
    for key, pair in pairs.items():
        if pair["insertion"][0] != pair["merge"][0]:
            raise ValueError(f"Seed mismatch for paired measurements {key}.")

    return rows, groups, pairs


def save_figure(fig, output: Path, stem: str) -> None:
    fig.savefig(output / f"{stem}.png", dpi=300, bbox_inches="tight")
    fig.savefig(output / f"{stem}.pdf", bbox_inches="tight")
    plt.close(fig)


def make_median_figure(groups, output: Path) -> None:
    fig, axes = plt.subplots(1, 3, figsize=(15, 4.8), sharey=True)
    for ax, order in zip(axes, ORDERS):
        for algorithm in ALGORITHMS:
            medians = [np.median(groups[(algorithm, size, order)]) for size in SIZES]
            ax.plot(SIZES, medians, marker="o", linewidth=2,
                    color=COLORS[algorithm], label=algorithm.title())
        ax.set_title(order.title())
        ax.set_xlabel("Input size (elements)")
        ax.set_xscale("log")
        ax.set_yscale("log")
        ax.set_xticks(SIZES, [str(size) for size in SIZES])
        ax.grid(True, which="major", alpha=0.25)
    axes[0].set_ylabel("Median time per sort (ns; logarithmic scale)")
    axes[-1].legend(frameon=False)
    fig.suptitle("Median sorting time by input size and arrangement")
    fig.tight_layout()
    save_figure(fig, output, "figure_1_median_runtime")


def make_distribution_figure(groups, output: Path) -> None:
    fig, axes = plt.subplots(1, 3, figsize=(16, 5.4), sharey=True)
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
        ax.set_xticks(locations, [str(size) for size in SIZES])
        ax.set_yscale("log")
        ax.grid(True, axis="y", which="major", alpha=0.25)
    axes[0].set_ylabel("Time per sort (ns; logarithmic scale)")
    fig.legend(
        handles=[plt.Line2D([0], [0], color=COLORS[a], linewidth=8, label=a.title())
                 for a in ALGORITHMS],
        loc="upper center", ncol=2, frameon=False,
    )
    fig.suptitle("Timing distributions across 100 repetitions")
    fig.tight_layout(rect=(0, 0, 1, 0.92))
    save_figure(fig, output, "figure_2_timing_distributions")


def make_ratio_figure(pairs, output: Path):
    ratios = defaultdict(list)
    for (size, order, _repetition), pair in pairs.items():
        ratios[(order, size)].append(pair["insertion"][1] / pair["merge"][1])

    medians = {
        (order, size): float(np.median(ratios[(order, size)]))
        for order in ORDERS for size in SIZES
    }
    fig, ax = plt.subplots(figsize=(9, 5.2))
    markers = {"ascending": "o", "random": "s", "descending": "^"}
    for order in ORDERS:
        ax.plot(SIZES, [medians[(order, size)] for size in SIZES],
                marker=markers[order], linewidth=2, label=order.title())
    ax.axhline(1, color="black", linestyle="--", linewidth=1, label="Equal times")
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xticks(SIZES, [str(size) for size in SIZES])
    ax.set_xlabel("Input size (elements)")
    ax.set_ylabel("Median paired ratio: Insertion / Merge (log scale)")
    ax.set_title("Paired time ratios by input size and arrangement")
    ax.grid(True, which="major", alpha=0.25)
    ax.legend(frameon=False)
    fig.tight_layout()
    save_figure(fig, output, "figure_3_paired_time_ratio")
    return medians


def write_report(source: Path, output: Path, rows, pairs, medians) -> None:
    digest = hashlib.sha256(source.read_bytes()).hexdigest()
    table_rows = []
    for size in SIZES:
        values = [f"{medians[(order, size)]:.4f}" for order in ORDERS]
        table_rows.append(f"| {size} | " + " | ".join(values) + " |")

    report = f"""# Benchmark Figures Report

## Source and method

- Source CSV: `{source.name}`
- SHA-256: `{digest}`
- Measurements: {len(rows):,}, in 42 groups of 100.
- Matched pairs: {len(pairs):,}, matched by size, arrangement, repetition, and seed.
- All source observations are retained. The figures are descriptive and do not test statistical significance.
- Runtime and ratio axes use logarithmic scales; runtime values are nanoseconds per sort as recorded in the CSV.

## Figure 1 — Median runtime

![Median runtime](figure_1_median_runtime.png)

Each point is the median of 100 recorded times for one algorithm, input size, and arrangement. Lower values indicate shorter recorded runtimes.

## Figure 2 — Timing distributions

![Timing distributions](figure_2_timing_distributions.png)

Each box summarizes all 100 observations. The box spans Q1 to Q3, the center line is the median, whiskers extend to 1.5 IQR, and points beyond the whiskers are displayed. No observation is removed because it lies outside a whisker.

## Figure 3 — Paired time ratios

![Paired ratios](figure_3_paired_time_ratio.png)

Each repetition is matched by size, arrangement, repetition index, and seed. The plotted value is the median of 100 `Insertion / Merge` ratios. A value above 1 means Insertion took longer in that pair; below 1 means Merge took longer; 1 indicates equal recorded times.

| Input size | Ascending | Random | Descending |
|---:|---:|---:|---:|
{chr(10).join(table_rows)}

Ratios summarize these measurements only. They do not establish statistical significance or an exact crossover between tested input sizes.

## Reproduce

From the repository root, run `bash scripts/figures.sh`. The script reads the raw CSV without modifying it and writes PNG, PDF, and this report under `analysis/figures/`.
"""
    (output / "figures_report.md").write_text(report, encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", nargs="?", type=Path, default=DEFAULT_CSV,
                        help=f"raw benchmark CSV (default: {DEFAULT_CSV})")
    parser.add_argument("--output-dir", type=Path, default=DEFAULT_OUTPUT,
                        help=f"figure output directory (default: {DEFAULT_OUTPUT})")
    args = parser.parse_args()
    source = args.csv.resolve()
    output = args.output_dir.resolve()
    if not source.is_file():
        parser.error(f"CSV file not found: {source}")

    try:
        rows, groups, pairs = load_measurements(source)
        output.mkdir(parents=True, exist_ok=True)
        make_median_figure(groups, output)
        make_distribution_figure(groups, output)
        medians = make_ratio_figure(pairs, output)
        write_report(source, output, rows, pairs, medians)
    except (OSError, ValueError) as error:
        parser.error(str(error))

    print(f"Validated {len(rows):,} measurements and {len(pairs):,} matched pairs.")
    print(f"Figures and report written to: {output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
