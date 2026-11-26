# Code & Algorithm References

This document records the authoritative sources for the algorithms and sampling methods implemented in the C++ codebase. (Formal paper references in IEEE format are maintained separately by Alaa.)

1. **Iterative Insertion Sort** (`include/algorithms/insertion_sort.hpp`, `src/algorithms/insertion_sort.cpp`)
   - Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. *Introduction to Algorithms* (4th ed.), MIT Press, 2022 — Chapter 2, Section 2.1 ("Insertion sort").
   - Stability invariant: shifts only elements strictly greater than `key` (`>`), preserving relative order of equal keys.

2. **Iterative Bottom-Up Merge Sort** (`include/algorithms/merge_sort.hpp`, `src/algorithms/merge_sort.cpp`)
   - Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. *Introduction to Algorithms* (4th ed.), MIT Press, 2022 — Chapter 2, Section 2.3 ("Designing algorithms" / Merge sort), iterative bottom-up formulation starting at run width 1 and doubling per pass.
   - Knuth, D. E. *The Art of Computer Programming, Vol. 3: Sorting and Searching* (2nd ed.), Addison-Wesley, 1998 — Section 5.2.4 ("Sorting by Merging", Algorithm N: Natural/Straight two-way merge).
   - Stability invariant: selects from the left run on equality (`<=`).

3. **Uniform Random Sampling Without Replacement (Floyd's Algorithm)** (`include/data/dataset_generator.hpp`, `src/data/dataset_generator.cpp`)
   - Bentley, J., & Floyd, R. "Programming pearls: a sample of brilliance." *Communications of the ACM*, 30(9), 754–757, 1987.
   - Followed by Fisher–Yates shuffle (`std::shuffle`) over a deterministically sorted selection using `std::mt19937` (Matsumoto & Nishimura, 1998) for uniform permutation order.

