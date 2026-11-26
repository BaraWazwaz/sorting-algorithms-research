# Role Assignment --- Alaa (علاء)

**Role:** Literature review and research documentation\
**Primary ownership:** Academic background, references, `README.md`, and
`ARCHITECTURE.md`\
**Paper sections:** Introduction, Related Work, References

## Mission

Establish the academic foundation of the research and make the
repository understandable to contributors and future readers. Ensure the
paper uses credible sources and accurately describes the project's
scope.

## Research context and fixed decisions

The project asks which algorithm is faster on small inputs: iterative
Insertion Sort or iterative bottom-up Merge Sort.

The experiment uses:

-   `int32_t` values, unique and sampled from 1 to 100,000 without
    replacement.
-   Input sizes: 10, 20, 50, 100, 200, 500, 1000.
-   Input arrangements: random, ascending, descending.
-   Deterministic `std::mt19937` seeds.
-   100 repetitions and 1,000 sorting operations per timed batch.
-   Two execution-order passes, with the order reversed on the second
    pass.
-   C++20, GNU GCC, CMake, Release `-O2`, native Windows 10 execution.
-   `std::chrono::steady_clock`.

The algorithms must be stable. The benchmark uses unique values, so it
does not experimentally assess stability using duplicate keys.

## Responsibilities

### 1. Literature review

Find and verify 4--6 genuine academic references relevant to:

-   Sorting algorithm analysis.
-   Insertion Sort.
-   Merge Sort.
-   Algorithm performance and benchmarking methodology.

Use credible books, peer-reviewed papers, or other academically
appropriate publications. Verify bibliographic details rather than
relying on unverified citation snippets. Format citations and references
in IEEE style and order references according to first appearance in the
paper.

### 2. Introduction

Draft Section I, covering:

-   The sorting problem and why algorithm choice matters.
-   Why small input sizes are worth investigating.
-   The motivation for comparing these two algorithms.
-   The research question and objective.
-   A concise outline of the study.

Do not state which algorithm is faster before the measured results
exist.

### 3. Related Work

Draft Section II using the selected sources. Explain relevant prior
analysis and performance considerations, and distinguish established
theoretical knowledge from the specific question investigated by this
project.

### 4. Theoretical complexity

Present and explain the theoretical complexity accurately:

  Algorithm              Best case    Average case   Worst case   Auxiliary space
  ---------------------- ------------ -------------- ------------ -----------------
  Insertion Sort         O(n)         O(n²)          O(n²)        O(1)
  Bottom-Up Merge Sort   O(n log n)   O(n log n)     O(n log n)   O(n)

Check that the explanation matches the actual iterative implementations.
Do not confuse auxiliary space with total memory used by the benchmark
harness.

### 5. Repository documentation

Maintain `README.md`:

-   Project purpose and research question.
-   Scope and fixed experiment decisions.
-   Algorithms under comparison.
-   Repository layout.
-   Build, test, and run instructions supplied and verified by Bara.
-   Where raw data, processed data, and figures are stored.
-   Reproducibility checklist.
-   Links to team role documents.

Maintain `ARCHITECTURE.md`:

-   Directory and module responsibilities.
-   Module boundaries and data flow.
-   Timing contract and output schema.
-   Build/test/analysis responsibilities.
-   Ownership and change-control rules.

Coordinate with Bara before documenting C++ interfaces or build
commands. Do not invent commands or claim that a feature exists before
it is implemented and verified.

## Repository ownership

``` text
README.md
ARCHITECTURE.md
```

You own these documentation files. Bara owns all C++ source, headers,
tests, and C++ build configuration.

## Deliverables

1.  Introduction draft.
2.  Related Work draft.
3.  Four to six verified academic references in IEEE style.
4.  Completed `README.md`.
5.  Completed `ARCHITECTURE.md`.
6.  Documentation checked against the actual implementation and
    experiment.

## Handoffs

-   **From Bara:** confirmed algorithm details, module interfaces,
    build/test/run instructions, and environment information.
-   **To Ibrahem:** relevant literature or terminology that informs the
    methodology description.
-   **To Osama:** reference list and any literature-based context needed
    to interpret the results.

## Boundaries

You are responsible for research background and repository
documentation, not C++ implementation or statistical analysis. Do not
modify the raw CSV or write numerical findings before Osama validates
the data. Follow the supplied IEEE paper template.
