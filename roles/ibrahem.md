# Role Assignment --- Ibrahem (إبراهيم)

**Role:** Experimental methodology and reproducibility documentation\
**Primary ownership:** Methodology notes, environment record, and
reproducibility checklist\
**Paper section:** Methodology

## Mission

Describe exactly how the experiment is designed and conducted so that
another researcher can understand and reproduce it. Your role is
methodological and documentary; Bara owns the C++ implementation.

## Research context and fixed decisions

The project compares iterative Insertion Sort and iterative bottom-up
Merge Sort.

### Data

-   Element type: `int32_t`.
-   Unique integers in `[1, 100000]`.
-   Uniform sampling without replacement.
-   Sizes: 10, 20, 50, 100, 200, 500, 1000.
-   Arrangements: random, ascending, descending.
-   Deterministic `std::mt19937` seeds.
-   For each size/repetition, create one base dataset and derive all
    three arrangements from it.
-   Both algorithms receive equivalent copies of the same original
    samples.

### Benchmark

-   100 repetitions.
-   1,000 sorting operations per timed batch.
-   `std::chrono::steady_clock`.
-   Two passes: Insertion then Merge; then Merge then Insertion.
-   Average the two per-sort measurements for each algorithm and record
    one row.
-   Data generation, preparation/copying, buffer allocation, correctness
    checks, and file writing are outside timing.
-   Sorted outputs are dumped after timing.
-   Correctness tests are separate from the benchmark.

### Environment

-   C++20.
-   GNU GCC.
-   CMake.
-   Release build with `-O2`.
-   Native Windows 10; no Docker.
-   CPU: Intel(R) Core(TM) i5-7300U CPU @ 2.60GHz (reported at 2.71
    GHz).
-   Timer: `std::chrono::steady_clock`.
-   Python analysis, primarily Matplotlib.

Exact GCC/CMake versions and available RAM must be obtained from Bara
and recorded when confirmed.

## Responsibilities

### 1. Methodology section

Draft Section III of the IEEE paper. Explain:

1.  The research design and comparison being conducted.
2.  The two algorithms and their relevant implementation
    characteristics.
3.  Data type, value range, uniqueness, distribution, and seed strategy.
4.  All seven input sizes and three input arrangements.
5.  How the three arrangements are derived from the same base dataset.
6.  The 100 repetitions and 1,000 sorts per batch.
7.  The two execution-order passes and why the order is reversed.
8.  The timing mechanism and exact timing boundaries.
9.  How per-sort time is calculated and how the two passes are averaged.
10. Hardware, operating system, compiler, C++ standard, optimization
    level, and build system.
11. The raw CSV fields and how results are stored.

Make the section sufficiently precise that another person could
reproduce the protocol.

### 2. Experiment record

Maintain a concise experiment metadata record containing:

-   CPU model and reported frequency.
-   Operating system.
-   GCC version.
-   CMake version.
-   C++ standard.
-   Build configuration and optimization flag.
-   Timer.
-   Available RAM, if confirmed.
-   Seed-generation policy.
-   Run date and any relevant execution notes.

Do not guess missing hardware or software details. Mark them as pending
until Bara confirms them.

### 3. Reproducibility checklist

Prepare a checklist that verifies:

-   The correct compiler and build flags were used.
-   Correctness tests passed before timing.
-   Seeds were deterministic and recorded.
-   Input arrangements came from the same base samples.
-   Both algorithms received equivalent fresh copies.
-   The auxiliary buffer was allocated outside timing.
-   Both execution-order passes were performed.
-   No setup, copying, validation, or file I/O occurred inside the timed
    interval.
-   Raw CSV schema and expected row count are correct.
-   The raw data was preserved unchanged.

### 4. Cross-check the paper

Coordinate with Bara to compare the written methodology against the
actual implementation. Coordinate with Osama to describe the statistical
methods accurately. If the code and documented procedure differ, report
the discrepancy and resolve it with the team before finalizing the
paper.

## Repository ownership

You own the methodology notes, environment record, and reproducibility
checklist. These can be stored under a documentation directory if the
team creates one, or maintained as working notes until incorporated into
the paper.

You do not own C++ source files, benchmark code, or Python analysis
scripts.

## Deliverables

1.  Section III: Methodology.
2.  Experiment metadata record.
3.  Reproducibility checklist.
4.  Confirmation that the methodology matches the actual benchmark
    implementation.
5.  Clarification of experimental details for Osama's Results and
    Discussion sections.

## Handoffs

-   **From Bara:** implementation details, timing boundaries, seed
    schedule, exact compiler/CMake versions, and run metadata.
-   **To Osama:** finalized methodology and exact definitions of
    measurements and repetitions.
-   **To Alaa:** any terminology or background details needed to keep
    the paper consistent.

## Boundaries

Do not implement or independently modify the C++ benchmark. Do not
change experiment parameters or the CSV schema. Do not claim results or
statistical significance; those are based on Osama's validated analysis.
Follow the supplied IEEE paper template.
