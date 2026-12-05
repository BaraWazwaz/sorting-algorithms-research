# Role: Alaa (علاء)

**Focus:** literature review and research documentation.
**Paper sections:** Introduction, Related Work, and References.

## Mission

Give readers a clear, well-sourced account of the research question and its background. Keep repository documentation accurate and easy to follow.

## Project context

The project measures iterative Insertion Sort and iterative bottom-up Merge Sort on small inputs. It compares seven sizes (10, 20, 50, 100, 200, 500, 1,000) and three orders (random, ascending, descending), using deterministic shared source samples. The benchmark uses unique values, so stability is an implementation property rather than an experimentally tested outcome. No speed conclusion should be written before the raw data is validated.

## Responsibilities

- Find and verify 4–6 credible academic sources on sorting and algorithm benchmarking; format references in IEEE style.
- Draft the Introduction with the motivation, research question, objective, and paper outline.
- Draft Related Work, separating established complexity analysis from this experiment's measured findings.
- Describe complexity accurately: Insertion Sort is best-case `O(n)` and average/worst-case `O(n²)` with `O(1)` auxiliary space; bottom-up Merge Sort is `O(n log n)` with `O(n)` auxiliary space.
- Keep `README.md` and `ARCHITECTURE.md` aligned with the implementation and current repository contents. Confirm commands and interfaces with the implementation contributor before documenting them.

## Coordination and handoffs

Use confirmed implementation details from Bara and coordinate terminology with Ibrahem and Osama. Pass the introduction, related work, and verified references to the paper assembly contributor. Coordinate shared documentation edits with the team; these files support the whole project.
