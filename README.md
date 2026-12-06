# Sorting Algorithms Research

A reproducible C++20 benchmark comparing iterative Insertion Sort with iterative bottom-up Merge Sort on small inputs.

## Research question

How do input size and input order affect the measured execution time of these algorithms? The project measures their performance; conclusions should come from validated data, not complexity alone.

## Experiment

- Values: unique `int32_t` integers sampled from 1 to 100,000 using deterministic `std::mt19937` seeds.
- Sizes: 10, 20, 50, 100, 200, 500, and 1,000; orders: random, ascending, and descending.
- Each size and repetition starts from one base sample. Both algorithms receive equivalent fresh copies.
- 100 repetitions; 1,000 sorts per timed batch; two passes with algorithm order reversed.
- Timer: `std::chrono::steady_clock`. Preparation, copying, allocation, validation, and file output are outside the timed interval.
- Each CSV value is the average nanoseconds per sort across the two passes.
- Raw CSV has six columns: `Algorithm,Input Size,Input Order,Repetition Index,Seed,Average Time (ns)`.

Both implementations are iterative and stable. The experiment uses unique values, so it does not measure stability with duplicate keys. The protocol produces 4,200 CSV data rows (plus a header) across 8,400 timed batches.

## Benchmark environment

The full benchmark run used this Windows desktop. These specifications provide context for the measurements; the device and product IDs are not needed for reproduction.

| Item | Specification |
|:--|:--|
| Operating system | Windows 10, 64-bit |
| Processor | Intel Core i5-7300U, 2.60 GHz (reported at 2.71 GHz) |
| Memory | 16.0 GB (15.9 GB usable) |
| System type | x64-based processor |
| Benchmark Date | 26 November 2026 |
| Compiler | GNU GCC 16.1.0 (MSYS2 UCRT64) |
| Build system | CMake 4.3.4; GNU Make 4.4.1; MinGW Makefiles |
| Language | C++20 |
| Build Mode | Release, `-O2` |
| Timer | `std::chrono::steady_clock` |

The device ID and Windows product ID are intentionally excluded because they are unique identifiers and do not help reproduce the experiment.

## Current progress

The C++ algorithms, dataset generator, benchmark runner, output writer, CMake build, and correctness tests are present. Windows batch scripts support build, test, pilot, and full runs. `results/raw/benchmark_results.csv` currently contains 4,200 data rows; `results/raw/pilot_results.csv` is also present. A figure-generation workflow is available; validate raw measurements separately before using plots in paper claims.

## Build and run (Windows)

From the repository root, with CMake and GNU GCC available:

```bat
scripts\build.bat
scripts\test.bat
scripts\run.bat pilot
scripts\run.bat full
```

The scripts configure a Release build with `-O2`. The benchmark refuses to overwrite existing output unless `--force` is supplied, for example `scripts\run.bat full --force`. Review the output path before forcing a run.

### Generate figures

With Python 3, NumPy, Matplotlib, and Bash (including Git Bash on Windows), install the plotting dependencies and generate figures from the repository root:

```bash
python -m pip install numpy matplotlib
bash scripts/figures.sh
```

This reads `results/raw/benchmark_results.csv` and writes three PNG figures to `analysis/figures/`. To plot another CSV, pass its path to the script. The plotting step does not validate the data; validate raw measurements separately before using figures in the paper. See [`analysis/README.md`](analysis/README.md) for output descriptions and interpretation.

## Repository map

- `src/`, `include/`: algorithms, data generation, and benchmark implementation.
- `tests/`: correctness tests.
- `scripts/`: Windows build/test/run helpers and the Bash figure wrapper.
- `results/raw/`: original benchmark CSV files; preserve them unchanged.
- `results/processed/`: intended location for derived tables.
- `analysis/`: figure-generation source, documentation, and outputs.
- `analysis/src/plot_benchmark.py`: reads the raw benchmark CSV and generates figures.
- `analysis/figures/`: generated PNG figures.
- `dump/`: generated sorted outputs, excluded from version control.
- `roles/`: team responsibilities and handoffs.
- [`ARCHITECTURE.md`](ARCHITECTURE.md): module boundaries and data flow.
- [`REFERENCES.md`](REFERENCES.md): research references.

## Reproducibility checklist

- [X] Build with the recorded compiler and Release `-O2` settings.
- [X] Run correctness tests before benchmarking.
- [X] Record the environment, run date, and deterministic seeds.
- [X] Confirm equivalent source samples, fresh input copies, and both run orders.
- [X] Confirm setup, copying, allocation, checks, and file I/O are outside timing.
- [ ] Validate the six-column schema, expected row coverage, and 4,200 data rows.
- [ ] Keep raw measurements unchanged; derive all tables and figures from them.
- [ ] Do not report statistical significance without an appropriate inferential test.

## Team roles

- [Bara](roles/bara.md): C++ benchmark implementation and technical verification.
- [Alaa](roles/alaa.md): literature review and research documentation.
- [Ibrahem](roles/ibrahem.md): methodology and reproducibility record.
- [Osama](roles/osama.md): data validation, analysis, figures, and final paper assembly.

Contributors coordinate changes that affect shared interfaces, experiment settings, or raw data. Each contributor leads the work in their assigned area; the project remains a shared team effort.
