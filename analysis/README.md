# Generate benchmark figures

This workflow reads the raw benchmark CSV and creates three PNG figures. It does not validate the data, modify the CSV, create PDF files, or generate a report. Review and validate the raw measurements separately before using plots in the paper.

## Run

Requirements: Python 3, NumPy, Matplotlib, and Bash (Git Bash works on Windows).

From the repository root:

```bash
python -m pip install numpy matplotlib
bash scripts/figures.sh
```

By default, the script reads `results/raw/benchmark_results.csv`. To use another CSV, pass its path:

```bash
bash scripts/figures.sh results/raw/benchmark_results.csv
```

The wrapper resolves relative paths from the repository root, so it can be launched from another working directory. The Python script can also be run directly:

```bash
python analysis/src/plot_benchmark.py [path/to/benchmark.csv]
```

## Figures

The script creates `analysis/figures/` as needed and writes. In the first two figures, the ascending, random, and descending panels are stacked vertically so each has room for its labels and y-axis values.

1. `figure_1_median_runtime.png`: median runtime by input size and arrangement.
2. `figure_2_timing_distributions.png`: distributions of recorded runtimes by size and arrangement.
3. `figure_3_paired_time_ratio.png`: median paired Insertion-to-Merge runtime ratios.

All subplots show their own y-axis tick labels. Runtime figures use a logarithmic time axis because values span different scales; the box plot displays the raw timing distributions on that logarithmic axis. Its boxes and whiskers are calculated from the original, untransformed timing values.

The ratio is `Insertion time ÷ Merge time`: values below 1 favor Insertion, values above 1 favor Merge, and 1 means equal recorded times. The log-scaled ratio axis has explicit numeric ticks and an equality reference line. Legends are shared and placed below the plot panels.

The figures are descriptive. They do not test statistical significance or justify removing observations.
