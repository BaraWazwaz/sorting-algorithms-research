# Role Assignment --- Bara (براء)

**Role:** C++ implementation lead and technical integrator\
**Primary ownership:** All C++ code and C++ build/test integration\
**Paper-writing responsibility:** None. Provide technical facts and
verify implementation-related claims when requested.

## Mission

Implement the complete, reproducible C++ benchmark. Because the other
team members have limited C++ experience, Bara is the sole maintainer of
C++ source files, headers, tests, benchmark code, and C++ build
configuration.

## Fixed project decisions

The experiment compares iterative Insertion Sort with iterative
bottom-up Merge Sort.

-   C++20; GNU GCC; CMake; Release build with `-O2`.
-   Native Windows 10 execution; no Docker.
-   CPU: Intel(R) Core(TM) i5-7300U CPU @ 2.60GHz (reported at 2.71
    GHz).
-   Data type: `int32_t`.
-   Unique values from 1 to 100,000, sampled uniformly without
    replacement.
-   Sizes: 10, 20, 50, 100, 200, 500, 1000.
-   Arrangements: random, ascending, descending.
-   Generator: `std::mt19937` with deterministic recorded seeds.
-   100 repetitions; 1,000 sorts per timed batch.
-   Timer: `std::chrono::steady_clock`.
-   Two execution-order passes: Insertion then Merge; Merge then
    Insertion.
-   Average the two per-sort measurements for each algorithm and write
    one CSV row.
-   Expected: 8,400 timed batches, 8.4 million individual sorts, and
    4,200 CSV data rows.

## Responsibilities

### 1. Sorting algorithms

-   Implement iterative Insertion Sort.
-   Implement iterative bottom-up Merge Sort.
-   Ensure both algorithms are stable.
-   Do not use `std::sort`.
-   Use `int32_t` consistently.
-   Merge Sort begins with run width 1, merges adjacent runs, and
    doubles the width after each pass.
-   Allocate the Merge Sort auxiliary buffer before timing and reuse it.
-   Select from the left run on equality (`<=`) to preserve stability.
-   Document the public interfaces in the corresponding headers.

### 2. Dataset generation

-   Implement deterministic generation with `std::mt19937`.
-   Generate unique values in `[1, 100000]` without replacement.
-   Support all seven input sizes.
-   Derive random, ascending, and descending variants from the same base
    values for each size and repetition.
-   Record the seed used for each base dataset.
-   Keep all dataset generation and arrangement preparation outside
    timing.

### 3. Benchmark runner and timing

-   Implement timing with `std::chrono::steady_clock`.
-   Prepare 1,000 fresh input copies before each timed batch.
-   Ensure both algorithms receive equivalent original values.
-   Never pass the already-sorted output of one algorithm to the other.
-   Implement both required execution-order passes.
-   Exclude generation, copying, buffer allocation, validation, dump
    writing, and CSV I/O from timing.
-   Calculate batch duration / 1,000 for average nanoseconds per sort.
-   Average the two pass measurements per algorithm.
-   Ensure results are observably consumed without putting output
    handling inside the timed interval. Review the generated program for
    possible compiler elimination; use a post-timing result-dependent
    checksum if needed.

### 4. Output

Write the raw CSV with exactly these columns:

``` csv
Algorithm,Input Size,Input Order,Repetition Index,Seed,Average Time (ns)
```

Do not add columns. Write sorted outputs after timing to separate dump
files. A filename should identify algorithm, size, arrangement,
repetition, seed, and pass, for example:

``` text
insertion_n100_random_r001_seed12345_pass1.txt
```

Preserve raw measurements and do not silently overwrite an existing
full-run result.

### 5. Correctness and build

-   Add tests for empty, one-element, multiple-element, ascending,
    descending, and random inputs.
-   Verify sorted order and preservation of all input elements.
-   Keep tests separate from benchmark timing.
-   Integrate tests with CTest where practical.
-   Configure CMake for C++20 and GNU GCC Release `-O2`.
-   Maintain `build.bat`, `test.bat`, and `run.bat`.
-   Run correctness tests and a small pilot before the full experiment.
-   Record exact GCC and CMake versions and available RAM.

## Repository ownership

Bara owns:

``` text
src/algorithms/
include/algorithms/
src/data/
include/data/
src/benchmark/
include/benchmark/
src/main.cpp
tests/
CMakeLists.txt
scripts/build.bat
scripts/test.bat
scripts/run.bat
dump/
results/raw/
```

Other authors should not independently edit C++ files or C++ build
configuration. They should send requests or report issues to Bara.

## Deliverables

1.  Two stable iterative sorting implementations.
2.  Public headers and documented interfaces.
3.  Deterministic dataset generator.
4.  Benchmark runner and timer.
5.  CSV writer and post-timing dump output.
6.  Central experiment configuration.
7.  Correctness tests.
8.  CMake configuration and Windows scripts.
9.  Successful pilot run.
10. Full raw CSV with 4,200 data rows.
11. Environment metadata and technical notes for the paper.

## Handoffs

-   **To Alaa:** repository structure, build/run instructions, algorithm
    descriptions, and verified complexity/implementation facts.
-   **To Ibrahem:** exact implementation procedure, seed strategy,
    timing boundaries, and environment versions for the Methodology
    section.
-   **To Osama:** immutable raw CSV, schema description, run metadata,
    and clarification of any anomalies.

## Boundaries

Bara is not responsible for drafting, formatting, or assembling the
formal IEEE paper. Provide accurate technical explanations when
requested and review claims about the implementation, but the other
authors own the paper sections and formalities.

Do not change agreed experimental parameters, timing boundaries, or CSV
schema without team agreement.
