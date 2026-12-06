# Role: Ibrahem (إبراهيم)

**Focus:** experimental methodology and reproducibility.
**Paper section:** Methodology.

## Mission

Explain the experiment precisely enough that another researcher can understand and repeat it. Check the description against the actual benchmark before it is finalized.

## Project context

The study compares stable iterative Insertion Sort and bottom-up Merge Sort using unique `int32_t` values from 1 to 100,000. For each of seven sizes and 100 repetitions, deterministic `std::mt19937` seeds define a base sample from which random, ascending, and descending arrangements are prepared. Both algorithms receive equivalent fresh copies.

Each timed batch contains 1,000 sorts. Two passes reverse algorithm order, and per-sort times are averaged across passes. Timing uses `std::chrono::steady_clock`; data preparation, copying, allocation, validation, and file I/O are excluded. The raw CSV has six fixed columns and is expected to contain 4,200 data rows.

## Responsibilities

- Draft the methodology section: algorithms, data, sizes/orders, seed policy, repetitions, batch size, run order, timing boundaries, averaging, and CSV output.
- Maintain a concise run record with OS, hardware, compiler/CMake versions, build flags, timer, seed policy, and run date. Confirm the versions used for each final run rather than assuming the configured versions were used.
- Check correctness and reproducibility records against the code and raw output; report mismatches to the team before the paper relies on them.
- Explain the protocol to Osama so paired comparisons and reported measurements use the correct definitions.

## Coordination and handoffs

Get implementation details and run metadata from Bara. Coordinate analysis terminology with Osama and share the finalized methodology and run record with the paper team. Treat protocol or schema changes as team decisions.
