# Role: Bara (براء)

**Focus:** C++ benchmark implementation and technical verification.

## Mission

Keep the benchmark correct, reproducible, and consistent with the team's agreed protocol. Share implementation facts with the other contributors so their methodology and paper sections match the code.

## Project context

The study compares stable, iterative Insertion Sort and bottom-up Merge Sort. It uses unique `int32_t` values from 1 to 100,000, seven input sizes (10 through 1,000), and random, ascending, and descending arrangements. Each size/repetition has a deterministic `std::mt19937` seed and one base sample shared by both algorithms.

The protocol uses 100 repetitions, 1,000 sorts per timed batch, and two passes with algorithm order reversed. `std::chrono::steady_clock` measures sorting only. Preparation, fresh copies, auxiliary-buffer allocation, validation, and file writing stay outside timing. The CSV has six agreed columns and 4,200 expected data rows.

## Responsibilities

- Maintain the sorting implementations, dataset generation, benchmark runner, CMake configuration, and related build/test/run scripts.
- Keep Merge Sort's reusable auxiliary buffer outside the timed region; do not use `std::sort`.
- Ensure both algorithms receive equivalent fresh inputs and both execution orders are measured.
- Keep the raw CSV schema unchanged and protect existing results from accidental overwrite.
- Run correctness checks and a pilot before a full run; record confirmed compiler, build, and environment details.
- Explain interfaces and implementation details to teammates, and review implementation-related claims in the paper.

## Coordination

Other contributors can report bugs or propose code changes. Coordinate edits to shared C++ interfaces and build settings before they affect another task. Experimental settings and the CSV schema change only after team agreement. Paper drafting and analysis are covered by the other role guides.

## Outputs and handoffs

Provide working benchmark code, tests, raw measurements, run metadata, and verified technical details. Share the protocol, timing boundaries, seed policy, and any run anomalies with Alaa, Ibrahem, and Osama as needed.
