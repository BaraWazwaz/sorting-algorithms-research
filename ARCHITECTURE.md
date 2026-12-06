# Repository Architecture

This document defines the repository's organization, module
responsibilities, interfaces, and data flow for the sorting research
project.

## 1. Architectural goals

The repository is organized to:

-   Separate sorting algorithms from data generation and benchmarking.
-   Keep timing code independent from file I/O and analysis.
-   Make correctness testing separate from performance measurement.
-   Preserve raw experimental data as immutable evidence.
-   Allow Python analysis to operate independently of the C++
    executable.
-   Keep the implementation reproducible and straightforward to review.

## 2. Directory structure

``` text
sorting-research/
├── src/
│   ├── algorithms/
│   │   ├── insertion_sort.cpp
│   │   └── merge_sort.cpp
│   ├── benchmark/
│   │   ├── benchmark_runner.cpp
│   │   ├── timer.cpp
│   │   └── result_writer.cpp
│   ├── data/
│   │   └── dataset_generator.cpp
│   └── main.cpp
├── include/
│   ├── algorithms/
│   │   ├── insertion_sort.hpp
│   │   └── merge_sort.hpp
│   ├── benchmark/
│   │   ├── benchmark_runner.hpp
│   │   ├── timer.hpp
│   │   ├── result_writer.hpp
│   │   └── experiment_config.hpp
│   └── data/
│       └── dataset_generator.hpp
├── tests/
│   ├── algorithms/
│   │   ├── insertion_sort_test.cpp
│   │   └── merge_sort_test.cpp
│   └── CMakeLists.txt
├── dump/
├── results/
│   ├── raw/
│   └── processed/
├── analysis/
│   ├── src/
│   │   └── plot_benchmark.py
│   └── figures/
├── scripts/
│   ├── build.bat
│   ├── test.bat
│   ├── run.bat
│   └── figures.sh
├── roles/
│   ├── bara.md
│   ├── alaa.md
│   ├── ibrahem.md
│   └── osama.md
├── CMakeLists.txt
├── REFERENCES.md
├── README.md
├── ARCHITECTURE.md
├── LICENSE
└── .gitignore
```

`build/` is generated locally by CMake and is not committed. The
`dump/`, `results/`, and `analysis/figures/` directories may contain
generated outputs; `.gitkeep` files can preserve empty directories.

## 3. Module responsibilities

### `src/algorithms/` and `include/algorithms/`

Contains the two sorting implementations and their public declarations:

-   `insertion_sort.hpp/.cpp`
-   `merge_sort.hpp/.cpp`

Responsibilities:

-   Sort `int32_t` sequences in place.
-   Implement iterative algorithms only.
-   Preserve stability.
-   Contain no benchmark timing, dataset generation, CSV writing, or
    Python-analysis concerns.
-   Avoid `std::sort`.

Insertion Sort uses the standard iterative insertion process. Bottom-up
Merge Sort starts with run width 1, merges adjacent runs, and doubles
the width after each pass. Its auxiliary buffer is allocated by the
benchmark setup before timing and reused; the merge operation itself
must not allocate a new buffer for each merge. When keys compare equal,
the merge selects the left run's element first (`<=`) to preserve
stability.

The algorithm interface should make buffer ownership explicit. For
example, Merge Sort may accept a caller-provided reusable buffer or a
reusable workspace object. The chosen signature must be documented in
the header and agreed between the algorithm and benchmark code. Do not
hide repeated allocations inside the timed sort call.

### `src/data/` and `include/data/`

Contains deterministic input generation.

Responsibilities:

-   Generate unique `int32_t` values in `[1, 100000]`.
-   Use `std::mt19937` with an explicit recorded seed.
-   Sample without replacement.
-   Create random, ascending, and descending arrangements from the same
    base values for each size/repetition.
-   Return data to the benchmark runner; no persistent dataset files are
    required for the main workflow.

The generator must not call either sorting algorithm as a shortcut for
preparing the ordered variants if doing so would contaminate algorithm
timing or create ambiguous dependencies. Preparing ordered variants
occurs before timing; the exact preparation method should be documented.

### `src/benchmark/` and `include/benchmark/`

Contains experiment configuration, timing, orchestration, and output.

-   `experiment_config.hpp`: central definitions for sizes, repetitions,
    batch size, input arrangements, and other fixed parameters.
-   `timer.hpp/.cpp`: narrow timing abstraction using
    `std::chrono::steady_clock`.
-   `benchmark_runner.hpp/.cpp`: prepares batches, invokes algorithms in
    the required order, records elapsed durations, and coordinates
    repetitions.
-   `result_writer.hpp/.cpp`: writes the six-column raw CSV and
    post-timing dump outputs.

If CSV output and dump output become difficult to keep separate, split
them into dedicated writers (for example, `csv_writer` and
`dump_writer`) rather than mixing file output into the timer or
algorithm implementation.

### `src/main.cpp`

Application entry point and orchestration only. It should:

1.  Load or define the experiment configuration.
2.  Invoke correctness tests through the test system rather than timing
    code.
3.  Coordinate dataset generation and benchmark execution.
4.  Pass results to output writers.
5.  Report completion or errors.

It must not contain sorting implementations, detailed timing logic, or
Python analysis.

### `tests/`

Contains correctness tests, not performance tests.

At minimum, test empty input, one-element input, multiple elements,
ascending input, descending input, and random input. Verify that output
is sorted and that the original elements are preserved. Stability is
guaranteed by implementation logic, but the current benchmark data has
unique values, so this experiment does not measure stability behavior
using duplicate keys.

Tests should run through CTest where practical. Never execute
correctness validation inside the timed interval.

### `dump/`

Stores sorted outputs produced after timed batches. Dumps are useful for
inspecting that the sort results are observable and for
debugging/reproducibility checks; they are not the primary performance
dataset.

Use unambiguous filenames containing at least algorithm, size,
arrangement, repetition, seed, and pass, for example:

``` text
insertion_n100_random_r001_seed12345_pass1.txt
merge_n100_random_r001_seed12345_pass1.txt
```

Dump writing must occur after the timer stops. Avoid committing large
generated dump collections unless the team explicitly needs them for
review.

### `results/raw/`

Stores the original benchmark CSV. The raw CSV is the primary
experimental evidence and must not be edited by the analysis scripts.

Required columns, in this exact order:

``` csv
Algorithm,Input Size,Input Order,Repetition Index,Seed,Average Time (ns)
```

Expected data rows: 4,200, plus one header row.

### `results/processed/`

Stores derived tables, grouped summaries, and other analysis outputs.
These must be reproducible from the raw CSV and must not replace it.

### `analysis/src/` and `analysis/figures/`

Python analysis is independent of the C++ executable. The current figure
workflow is implemented in `analysis/src/plot_benchmark.py` and launched
through `scripts/figures.sh`.

-   `plot_benchmark.py`: checks the full raw CSV and matched pairs, then
    creates median runtime, timing distribution, and paired-ratio plots
    with a Markdown report.
-   `figures/`: generated PNG/PDF charts and the report.

The figure workflow retains all observations and reports descriptive
results only. It does not perform inferential tests.

### `scripts/`

Windows batch helpers and the Bash figure-generation wrapper:

-   `build.bat`: configure and build with CMake.
-   `test.bat`: run CTest.
-   `run.bat`: execute the benchmark.
-   `figures.sh`: run the figure generation workflow (Bash/Git Bash).

Scripts should fail visibly when a command fails and should not silently
overwrite raw results.

## 4. Data and execution flow

``` text
Experiment configuration
          |
          v
Deterministic dataset generator
          |
          v
Base dataset per size and repetition
          |
          +------> Random arrangement
          +------> Ascending arrangement
          +------> Descending arrangement
          |
          v
Prepare equivalent fresh input copies
          |
          v
Timed benchmark passes
  Pass 1: Insertion -> Merge
  Pass 2: Merge -> Insertion
          |
          v
Average per-sort time across the two passes
          |
          +------> Post-timing sorted-output dumps
          |
          v
Raw CSV (4,200 data rows)
          |
          v
Python validation and statistical analysis
          |
          +------> Processed summary tables
          |
          +------> Figures
          |
          v
IEEE research paper
```

All dataset generation, arrangement preparation, copying,
auxiliary-buffer allocation, correctness checks, and output writing must
happen outside the measured sorting interval. Only the sorting
operations intended by the protocol belong inside the timed batch.

## 5. Timing and measurement contract

For each algorithm, input size, arrangement, and repetition:

1.  Prepare 1,000 independent fresh copies of the same original sample
    for the batch.
2.  Ensure the Merge Sort workspace has already been allocated.
3.  Start `std::chrono::steady_clock`.
4.  Run the algorithm over the prepared arrays.
5.  Stop the timer.
6.  Compute batch duration in nanoseconds and divide by 1,000 to obtain
    average nanoseconds per sort.
7.  Write the sorted outputs to dump files only after timing has
    stopped.
8.  Repeat using the opposite algorithm order.
9.  Average the two per-sort measurements for each algorithm.
10. Write one CSV row per algorithm for that
    repetition/size/arrangement.

The benchmark runner must ensure that the two algorithms receive
equivalent input values. Do not reuse an array that has already been
sorted by the first algorithm as the second algorithm's input.

### Compiler optimization and observable results

The implementation must ensure that sort results are observable without
putting file I/O or validation into the timed region. Post-timing dumps
provide an observable use of the outputs, but the compiler may optimize
across code boundaries depending on how the benchmark is compiled.
Review the generated program and use a result-dependent mechanism where
necessary (for example, consuming a checksum after the timed region)
without adding that consumption to the measured interval. Do not use
`volatile` as a blanket substitute for a sound benchmark design.

## 6. Experiment configuration

The following values are fixed unless the team formally agrees to revise
the protocol:

  Parameter                             Value
  ------------------------------- -----------
  Algorithms                                2
  Input sizes                               7
  Input arrangements                        3
  Repetitions                             100
  Sorts per batch                       1,000
  Execution-order passes                    2
  Timed batches                         8,400
  Individual sorting operations     8,400,000
  Raw CSV data rows                     4,200

The seven sizes are `10, 20, 50, 100, 200, 500, 1000`. The three
arrangements are `random`, `ascending`, and `descending`.

## 7. Build and platform

-   Native Windows 10, 64-bit.
-   Intel Core i5-7300U at 2.60 GHz (reported at 2.71 GHz); 16.0 GB RAM
    (15.9 GB usable); 238 GB WDC PC SN530 SSD
    (128 MB); x64-based system with 10-point touch support.
-   C++20; GNU GCC 16.1.0 (MSYS2 UCRT64); CMake 4.3.4; GNU Make 4.4.1;
    MinGW Makefiles generator.
-   Release build with `-O2`.
-   `std::chrono::steady_clock`.
-   Full benchmark run date: 26 November 2026.

## 8. Team contributions and change control

| Work area | Contributor lead |
|:-----------|:-----------------|
| C++ implementation, tests, benchmark, build integration | Bara |
| Literature, paper background, references, repository documentation | Alaa |
| Methodology and reproducibility record | Ibrahem |
| Data validation, analysis, figures, results, and paper assembly | Osama |

These leads coordinate work and share context with the team. Contributors
can raise issues or propose changes across areas; coordinate shared
interfaces and changes that affect another contributor's work. Changes
to agreed experimental settings or the raw CSV schema require team
agreement. Preserve raw measurements and report data concerns rather
than silently changing them.

## 9. Non-goals

The current experiment does not include:

-   String sorting.
-   Duplicate-key input datasets.
-   Additional sorting algorithms.
-   Docker-based execution.
-   FlameGraph or function-profiler analysis.
-   Stability benchmarking using tagged duplicate records.

The algorithms are required to be stable, but stability is not an
experimental variable in this study.
