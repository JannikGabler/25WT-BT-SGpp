# WP-121 test-suite runtime (`test_combigrid_boost`, whole suite, `--log_level=test_suite`)

Wall time of one full run (machine idle, 16 threads available):

| build | before (HEAD) | after | ratio | cases before / after |
|---|---|---|---|---|
| debug (`perf.py build debug`) | 264.7 s | 168.4 s¹ · final 176.5 s² | 0.64 · 0.67 | 616 / 606 · 608 |
| normal (`perf.py build normal`) | 83.3 s | 48.0 s¹ · final 47.6 s | 0.58 · 0.57 | 616 / 607 · 608 |

¹ pre-review state (before the owner's review points 2-4). ² final tree (`cases_*_final.txt`); +7.4 s of it is one
time-seeded draw of `Sub_Trie_Of_Delta_Tensor_Grids_High_Dimensions` (9.4 s; alone 2.1-2.3 s in three runs, 2.0 s
before), so ≈ 169 s typical. Final cases: + `Non_Zero_Part_First_Each_Part_Sum_Lex`, `MIVec_SG_Gen_Instr_From_Closure`
(the `combitech_coefficients` cases moved to `regular_ct_coeff_strategy`).

Top cases before (debug s / normal s) and what happened:

| case | debug before | normal before | change | debug after | normal after |
|---|---|---|---|---|---|
| SparseGrid_Interpolations_Are_Bitwise_Equal_At_All_Thread_Counts | 51.2 | 20.6 | merged into ..._In_Tensor_Grid_Order (oracle at every thread count) | 0.0 | 0.0 |
| DeltasSparseGrid_Operators_Are_Bitwise_Equal_At_All_Thread_Counts | 41.8 | 15.7 | absorbs DSG quadrature in-order oracle; repeats 5 -> 2 | 28.7 | 10.6 |
| SparseGrid_Interpolations_Are_The_Combination_In_Tensor_Grid_Order | 23.9 | 9.6 | all thread counts + repeats vs the serial oracle | 29.1 | 11.9 |
| Results_Are_Bitwise_Equal_At_All_Thread_Counts_And_In_Repeated_Calls | 22.8 | 8.7 | merged into Result_Is_..._At_All_Thread_Counts | 0.0 | 0.0 |
| Complete_Grids_Follow_The_Contract | 14.4 | 4.8 | operator results once per instruction, not per permutation | 5.3 | 1.6 |
| Result_Is_The_Combination_In_Tensor_Grid_Order | 7.7 | 3.0 | renamed ..._At_All_Thread_Counts (oracle at every thread count, cache on/off) | 10.6 | 4.1 |
| Global_Weights_Of_Delta_Grid_Points_Boundary_Offset_0 | 7.4 | 0.9 | d {5, 6} -> d 5 | 1.1 | 0.1 |
| complete_grids_are_exact_on_the_spaces_of_their_rules | 5.1 | 0.6 | unchanged | 5.1 | 0.7 |

Common: shared configs / helpers in `tests/operators/thread_count_test_tools.hpp`; `N_REPEATS` 5 -> 2 (largest thread
count); the d6 complete config at boundary offset 0 uses L3 (84 tensor grids, 253 152 points) instead of L4 (210,
1 055 106 points), offset 1 keeps L4. Coverage: every thread count (1, 2, 3, 16), repeated calls, cache on/off,
all node families / offsets / domains / grid kinds as before; equality with the serial oracle at every thread count
implies the former pairwise thread-count equality.

Sum of case times: debug 264.5 -> 168.3 s, normal 83.2 -> 47.9 s.
