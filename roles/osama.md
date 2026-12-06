# Role: Osama (أسامة)

**Focus:** data validation, statistical analysis, figures, and paper assembly.
**Paper sections:** Results, Discussion, Conclusion and Limitations, and Abstract.

## Mission

Turn the benchmark measurements into accurate, reproducible summaries and clear figures. Base every finding on validated data, then assemble the team's sections into the final paper.

## Project context

The benchmark compares iterative Insertion Sort and bottom-up Merge Sort across seven input sizes, three arrangements, and 100 repetitions. Each sort uses 1,000-operation batches in two reversed-order passes; the averaged per-sort time is written to the raw CSV. The six columns are `Algorithm,Input Size,Input Order,Repetition Index,Seed,Average Time (ns)`. The expected full file has 4,200 data rows. Preserve source CSV files unchanged.

## Responsibilities

- Validate columns, labels, sizes, arrangements, repetition coverage, finite timings, duplicate keys, and matching seed/repetition pairs before analysis. Report problems; do not silently edit or discard raw rows.
- Produce documented descriptive statistics (mean, median, quartiles, standard deviation, and IQR) and paired comparisons with a clearly stated formula and direction.
- Use a consistent quartile method. Claim statistical significance only when an appropriate inferential test has been performed and reported.
- Create readable comparisons by input order and size, including distribution plots. Maintain figure-generation code in `analysis/src/`, figures and the generated report in `analysis/figures/`, and derived tables in `results/processed/`.
- Draft results, discussion, conclusion/limitations, and the 100–150-word abstract after findings are stable.
- Assemble the IEEE-style paper and check citations, figure/table references, units, and consistency. Ask the implementation and methodology contributors to verify claims in their areas.

## Coordination and handoffs

Get the raw CSV and run metadata from Bara, methodology details from Ibrahem, and the introduction/references from Alaa. Share validated summaries and figures with all contributors for review. Analysis outputs should remain reproducible from the preserved raw data.
