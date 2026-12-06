# Generate benchmark figures

The plotting workflow reads the full raw benchmark CSV, validates its schema and paired measurements, then creates three descriptive figures and a report. It does not change the input CSV or remove observations.

## Run

Requirements: Python 3, NumPy, Matplotlib, and Bash (Git Bash works on Windows).

From the repository root:

```bash
python -m pip install numpy matplotlib
bash scripts/figures.sh
```

By default, the script reads `results/raw/benchmark_results.csv`. To use another raw CSV, pass its path:

```bash
bash scripts/figures.sh results/raw/benchmark_results.csv
```

The wrapper resolves paths from the repository location, so it can also be launched from another working directory. It stops before plotting if dependencies or the CSV are missing. The Python script can also be called directly:

```bash
python analysis/src/plot_benchmark.py [path/to/benchmark.csv]
```

## Outputs

The script creates `analysis/figures/` as needed and writes each figure as both a high-resolution PNG and vector PDF:

1. `figure_1_median_runtime`: median runtime by size and arrangement.
2. `figure_2_timing_distributions`: all 100 repetitions per group as box plots.
3. `figure_3_paired_time_ratio`: median paired `Insertion / Merge` ratios.
4. `figures_report.md`: source hash, methods, captions, ratio table, and interpretation notes.

The first two figures use nanoseconds per sort. A ratio above 1 means Insertion took longer in the matched pair; below 1 means Merge took longer. All timing and ratio axes are logarithmic. These are descriptive summaries, not significance tests.

## Data checks

Before producing figures, the script requires the exact six-column CSV schema, 4,200 rows, all seven sizes and three arrangements, 100 observations for each algorithm/size/arrangement group, positive finite timings, unique measurement keys, and 2,100 matched algorithm pairs with the same seed and repetition. It fails with an error if a check fails. Investigate the raw data rather than editing or excluding records to make the plots run.

Raw measurements remain the evidence source. The generated figures and report are derived files and can be recreated by rerunning the workflow.
