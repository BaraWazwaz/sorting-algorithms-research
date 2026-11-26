# Which Sorting Algorithm Is Faster on Small Inputs?

A reproducible C++20 benchmark comparing **iterative Insertion Sort**
and **iterative bottom-up Merge Sort** across small input sizes and
three input arrangements.

## Research question

Which of the two algorithms is faster for small inputs, and how do input
size and input order affect their measured execution time?

The experiment compares the algorithms on the same machine, using
equivalent input datasets and a controlled timing procedure. The
research paper will interpret the measured results in relation to
theoretical complexity. No performance conclusion should be written
before the experiment has been completed and validated.

## Scope and fixed decisions

### Algorithms

-   Iterative Insertion Sort.
-   Iterative bottom-up Merge Sort.
-   Both implementations must be stable.
-   Do not use `std::sort` or another library sorting implementation.
-   Merge Sort uses an auxiliary buffer allocated before timing and
    reused during sorting.
-   During merging, select the left element on equality (`<=`) to
    preserve stability.

### Input data

  Property             Decision
  -------------------- ---------------------------------------------
  Element type         `int32_t`
  Values               Unique integers in `[1, 100000]`
  Duplicates           Not allowed
  Distribution         Uniform random sampling without replacement
  Input sizes          `10, 20, 50, 100, 200, 500, 1000`
  Input arrangements   `random`, `ascending`, `descending`
  Generator            `std::mt19937`
  Seeds                Deterministic and recorded
  Strings              Out of scope

For each size and repetition, generate one base dataset. Derive the
ascending and descending arrangements from those same base values. Both
algorithms must receive equivalent copies of the same original samples.

### Benchmark procedure

-   100 repetitions for every algorithm, size, and arrangement.
-   1,000 individual sorting operations per timed batch.
-   Timer: `std::chrono::steady_clock`.
-   Prepare input arrays before timing; each sort receives a fresh copy
    because sorting mutates its input.
-   Exclude data generation, input copying/preparation, auxiliary-buffer
    allocation, correctness checks, and file I/O from the timed region.
-   Run two passes for each paired experiment:
    1.  Insertion Sort, then Merge Sort.
    2.  Merge Sort, then Insertion Sort.
-   Average the two pass measurements for each algorithm and record one
    CSV row for that algorithm, size, arrangement, and repetition.
-   Write sorted outputs to dump files after timing.
-   Run correctness tests separately from performance measurements.

**Expected workload:** 2 algorithms × 7 sizes × 3 arrangements × 100
repetitions × 2 passes = 8,400 timed batches. At 1,000 sorts per batch,
this is 8.4 million individual sorting operations. Since the two pass
measurements are averaged, the raw CSV is expected to contain 4,200 data
rows, plus its header.

### Raw CSV schema

The CSV must contain exactly these six columns:

``` csv
Algorithm,Input Size,Input Order,Repetition Index,Seed,Average Time (ns)
```

-   `Algorithm`: `insertion` or `merge`.
-   `Input Size`: number of integers in each array.
-   `Input Order`: `random`, `ascending`, or `descending`.
-   `Repetition Index`: 1--100.
-   `Seed`: deterministic seed used for the base dataset.
-   `Average Time (ns)`: average time per individual sort. Divide each
    batch duration by 1,000, then average the two pass measurements.

Do not add dataset ID, sorts per batch, total time, or execution order
columns. Document other metadata separately. Keep the raw CSV unchanged
after collection.

### Benchmark environment


| Property         | Agreed configuration                                           |
|:-----------------|:---------------------------------------------------------------|
| Language         | C++20                                                          |
| Compiler         | GNU GCC (g++ 16.1.0, MSYS2 UCRT64)                             |
| Build system     | CMake 4.3.4 (MinGW Makefiles, GNU Make 4.4.1)                  |
| Optimization     | Release, `-O2`                                                 |
| Execution        | Native Windows; no Docker                                      |
| Operating system | Windows 10                                                     |
| CPU              | Intel(R) Core(TM) i5-7300U CPU @2.60GHz (reported at 2.71 GHz) |
| Available RAM    | 15.88 GiB (17,055,113,216 bytes)                               |
| Timer            | `std::chrono::steady_clock`                                    |
| Analysis         | Python; primarily pandas and Matplotlib                        |

Record the exact GCC and CMake versions and available RAM when the
environment is finalized. Use the same compiler, optimization settings,
and machine for both algorithms.

### Statistical analysis

Calculate mean, median (Q2), Q1, Q3, standard deviation, and IQR
(`Q3 - Q1`). Perform paired comparisons using matching datasets and
repetitions, and calculate percentage differences with the formula and
comparison direction stated explicitly. Produce line plots, box plots,
and algorithm comparison charts, including separate views for each input
arrangement.

Use one documented quartile calculation method consistently. Do not
claim statistical significance unless an appropriate inferential test
has actually been performed.

## Repository layout

``` text
sorting-research/
├── src/
│   ├── algorithms/
│   ├── benchmark/
│   ├── data/
│   └── main.cpp
├── include/
│   ├── algorithms/
│   ├── benchmark/
│   └── data/
├── tests/
│   └── algorithms/
├── dump/
├── results/
│   ├── raw/
│   └── processed/
├── analysis/
│   ├── scripts/
│   └── figures/
├── scripts/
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

See [`ARCHITECTURE.md`](ARCHITECTURE.md) for module boundaries and data
flow. Individual assignments are documented in [`roles/`](roles/).

## Build and run

The project uses CMake and GNU GCC on Windows. The exact commands and
scripts should be finalized against the installed GCC/CMake versions.

Typical CMake workflow from the repository root:

``` bat
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

If using MinGW Makefiles or another generator, select the generator
supported by the installed CMake/GCC toolchain. The Release
configuration must apply `-O2` for GNU GCC.

After tests pass, run the benchmark executable using the project's run
script or the generated executable. Do not run the full experiment until
a pilot run has verified the pipeline, output schema, dump naming, and
timing boundaries.

Python analysis scripts should read the raw CSV from `results/raw/` and
write derived tables to `results/processed/` and figures to
`analysis/figures/`. They must not overwrite raw measurements.

## Reproducibility checklist

-   [ ] Record GCC and CMake versions.
-   [ ] Record available RAM and the agreed hardware/OS details.
-   [ ] Confirm the Release build uses `-O2`.
-   [ ] Run correctness tests before benchmarking.
-   [ ] Verify deterministic seed generation and record seeds.
-   [ ] Verify the two algorithms use equivalent source datasets.
-   [ ] Verify each sort receives a fresh input copy.
-   [ ] Verify setup, copying, allocation, validation, and file I/O are
    outside timing.
-   [ ] Verify both execution-order passes are run.
-   [ ] Run and inspect a pilot experiment.
-   [ ] Run the complete experiment.
-   [ ] Confirm 4,200 CSV data rows and the exact six-column schema.
-   [ ] Preserve the raw CSV unchanged.
-   [ ] Validate the data before statistical analysis.
-   [ ] Ensure every reported figure and numerical claim can be
    reproduced from the raw data.

## Team responsibilities

-   **Bara (براء):** all C++ development, tests, benchmark
    implementation, build integration, and technical verification.
-   **Alaa (علاء):** literature review, Introduction, Related Work,
    references, `README.md`, and `ARCHITECTURE.md`.
-   **Ibrahem (إبراهيم):** experimental methodology, environment record,
    reproducibility documentation, and Methodology section.
-   **Osama (أسامة):** data validation, statistical analysis, figures,
    Results, Discussion, Conclusion, Abstract, and final paper assembly.

Detailed assignments are in `roles/bara.md`, `roles/alaa.md`,
`roles/ibrahem.md`, and `roles/osama.md`.

## Research paper

Use the supplied IEEE-style paper template. The paper sections are
assigned as follows:

  Section                                           Responsible author
  ------------------------------------------------- ------------------------------------
  Abstract                                          Osama, after results are finalized
  I. Introduction                                   Alaa
  II\. Related Work                                 Alaa
  III\. Methodology                                 Ibrahem
  IV\. Results                                      Osama
  V. Discussion                                     Osama
  VI\. Conclusion and Limitations                   Osama
  References                                        Alaa
  Technical verification of implementation claims   Bara
  Final assembly and formatting                     Osama
  Final review                                      All authors

The abstract must be 100--150 words and include the objective, method,
numerical findings, and conclusion. Do not invent results. Bara's paper
contribution is limited to supplying accurate technical information and
verifying implementation-related claims; Bara is not assigned formal
paper drafting or formatting.

## Collaboration rules

1.  Do not change agreed experimental parameters without team discussion
    and an updated record.
2.  Bara is the sole maintainer of C++ source, tests, and C++ build
    configuration. Other authors should send requested code changes to
    Bara rather than independently editing C++ files.
3.  Do not change the CSV schema independently.
4.  Do not give the algorithms different datasets.
5.  Do not include setup, copying, allocation, validation, or file I/O
    in sorting time.
6.  Do not mix correctness tests with timed measurements.
7.  Do not alter or selectively remove measurements to improve the
    apparent result.
8.  Keep raw data immutable; put derived outputs in their designated
    folders.
9.  Communicate interface or methodology changes before they affect
    another contributor's work.
10. All authors review the final paper for accuracy and consistency.
