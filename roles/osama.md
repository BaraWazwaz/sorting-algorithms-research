# Role Assignment --- Osama (أسامة)

**Role:** Data validation, statistical analysis, visualization, and
final paper assembly\
**Primary ownership:** Python analysis, processed results, figures, and
results-dependent paper sections\
**Paper sections:** Results, Discussion, Conclusion and Limitations,
Abstract; final assembly

## Mission

Convert the benchmark's raw measurements into validated statistical
summaries, clear visualizations, and defensible research findings.
Assemble the final IEEE-style paper after receiving the other authors'
sections.

## Research context and fixed decisions

The experiment compares iterative Insertion Sort and iterative bottom-up
Merge Sort.

-   Input type: `int32_t`.
-   Unique values from 1 to 100,000.
-   Sizes: 10, 20, 50, 100, 200, 500, 1000.
-   Arrangements: random, ascending, descending.
-   100 repetitions.
-   1,000 sorting operations per timed batch.
-   Two execution-order passes; their per-sort measurements are
    averaged.
-   Expected 8,400 timed batches and 8.4 million individual sorting
    operations.
-   Expected raw CSV: 4,200 data rows plus a header.
-   CSV schema:
    `Algorithm,Input Size,Input Order,Repetition Index,Seed,Average Time (ns)`.

The environment is C++17, GNU GCC, CMake, Release `-O2`, native Windows
10, with `std::chrono::steady_clock`. Do not infer results from
theoretical complexity; use the validated measurements.

## Responsibilities

### 1. Validate the raw data

Obtain the original CSV from Bara and preserve it unchanged.

Validate:

-   Exactly six columns, in the agreed order.
-   Only `insertion` and `merge` algorithm labels.
-   All seven expected input sizes.
-   Only `random`, `ascending`, and `descending` input-order labels.
-   Repetition indices 1--100.
-   Expected coverage of every algorithm/size/arrangement combination.
-   100 records for each algorithm/size/arrangement combination.
-   No missing or non-finite timing values.
-   No unexpected duplicate keys.
-   Matching seed and repetition identifiers for paired algorithm
    comparisons.

Expected data rows: 2 algorithms × 7 sizes × 3 arrangements × 100
repetitions = 4,200.

Report any inconsistency to Bara before proceeding. Never silently
repair or discard raw records.

### 2. Statistical analysis

Use Python, preferably pandas and NumPy, to calculate for each
algorithm, size, and input arrangement:

-   Mean.
-   Median (Q2).
-   First quartile (Q1).
-   Third quartile (Q3).
-   Standard deviation.
-   Interquartile range: `IQR = Q3 - Q1`.

Choose and document one quartile convention and use it consistently.

Perform paired comparisons using corresponding dataset seeds and
repetition indices. Define the percentage-difference formula and its
direction explicitly. For example, if comparing Insertion Sort against
Merge Sort, state which algorithm is the denominator and what a positive
or negative value means.

Do not describe a difference as statistically significant unless an
appropriate inferential test has been performed and its assumptions and
result are reported. Descriptive statistics alone do not establish
significance.

### 3. Visualizations

Use Matplotlib to create clear figures, including:

-   Execution time versus input size.
-   Direct comparisons between the two algorithms.
-   Box plots showing distributions across repetitions.
-   Separate comparisons for random, ascending, and descending input.

Use readable titles, axes, units, legends, and consistent scales where
comparisons require them. Avoid misleading truncated axes or unsupported
smoothing.

Save figures under `analysis/figures/`.

### 4. Processed outputs

-   Save derived statistical tables under `results/processed/`.
-   Keep scripts under `analysis/scripts/`.
-   Keep the raw CSV unchanged.
-   Make analysis scripts rerunnable from the repository root or
    document the required working directory and dependencies.
-   Ensure all figures and tables can be regenerated from the raw CSV.

### 5. Research writing

Draft:

-   **Section IV --- Results:** factual presentation of measured values,
    tables, and figures.
-   **Section V --- Discussion:** interpretation of observed patterns,
    relation to theoretical complexity, possible explanations for
    small-input behavior, and measurement limitations.
-   **Section VI --- Conclusion and Limitations:** answer the research
    question based on the evidence, state limitations, and suggest
    carefully scoped future work.
-   **Abstract:** write only after the results and conclusion are
    stable. It must be 100--150 words and include the objective, method,
    numerical result, and conclusion.

Do not invent, round selectively, or omit results that contradict an
expected outcome. Distinguish observations from explanations.

### 6. Final paper assembly

Collect:

-   Introduction, Related Work, and references from Alaa.
-   Methodology and experiment metadata from Ibrahem.
-   Results, Discussion, Conclusion, and Abstract from your analysis.

Assemble and format the paper using the supplied IEEE template. Check
section numbering, figure/table references, IEEE citations, captions,
units, and consistency. Ask Bara to verify implementation-related
statements; all authors should review the final version.

## Repository ownership

``` text
analysis/
├── scripts/
│   ├── statistics.py
│   └── visualization.py
└── figures/

results/
└── processed/
```

You own Python analysis, processed outputs, figures, and final paper
assembly. Bara owns all C++ code and raw benchmark generation.

## Deliverables

1.  Raw-data validation report.
2.  Statistical analysis script.
3.  Processed summary tables.
4.  Visualization script and generated figures.
5.  Results section.
6.  Discussion section.
7.  Conclusion and Limitations section.
8.  Abstract (100--150 words, after results are finalized).
9.  Complete IEEE-formatted paper assembled from all authors' sections.

## Handoffs

-   **From Bara:** original CSV, run metadata, seed/repetition
    interpretation, and clarifications about any anomalies.
-   **From Ibrahem:** finalized Methodology section and reproducibility
    details.
-   **From Alaa:** Introduction, Related Work, and verified IEEE
    references.
-   **To all authors:** validated figures, summary tables, draft
    results, and final paper for review.

## Boundaries

Do not modify the raw CSV or C++ benchmark. Report data-quality problems
to Bara. Do not make claims unsupported by the measurements. Follow the
supplied IEEE paper template and retain the original experimental scope.
