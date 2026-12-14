A/B `micro`: A=`WP-108-before` B=`WP-108-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.00ms | 7.97ms | 0.996 | [0.957, 1.037] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 16.10ms | 16.02ms | 1.011 | [0.996, 1.026] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.29ms | 7.33ms | 0.995 | [0.968, 1.022] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 754.25us | 756.84us | 1.000 | [0.990, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d10/n4892 | call | 698.38us | 695.31us | 1.004 | [0.991, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d10/n4892 | call | 158.36us | 157.37us | 1.005 | [0.995, 1.015] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d10/n4892 | call | 18.16us | 18.50us | 0.985 | [0.975, 0.996] | SLOWER |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.35ms | 2.37ms | 0.996 | [0.980, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d10/n4892 | call | 2.12ms | 2.07ms | 1.022 | [1.015, 1.029] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.36ms | 2.35ms | 1.007 | [0.993, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 37.00ms | 37.51ms | 0.985 | [0.976, 0.994] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 81.66ms | 81.92ms | 0.997 | [0.993, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.62ms | 33.34ms | 0.978 | [0.968, 0.989] | SLOWER |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.81ms | 4.91ms | 0.980 | [0.975, 0.985] | SLOWER |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d50/n17794 | call | 6.88ms | 6.74ms | 1.020 | [1.016, 1.024] | faster |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d50/n17794 | call | 1.92ms | 1.86ms | 1.025 | [1.017, 1.034] | faster |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d50/n17794 | call | 186.81us | 186.82us | 0.997 | [0.983, 1.011] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.42ms | 19.81ms | 0.980 | [0.972, 0.988] | SLOWER |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d50/n17794 | call | 26.26ms | 25.70ms | 1.022 | [1.015, 1.030] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.11ms | 30.27ms | 0.993 | [0.978, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.64ms | 79.63ms | 0.984 | [0.970, 0.998] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 156.55ms | 158.42ms | 0.988 | [0.982, 0.994] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.49ms | 66.09ms | 0.976 | [0.972, 0.980] | SLOWER |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.71ms | 7.96ms | 0.968 | [0.962, 0.974] | SLOWER |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d100/n22033 | call | 15.83ms | 15.74ms | 1.006 | [0.997, 1.015] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d100/n22033 | call | 5.37ms | 5.34ms | 1.004 | [0.989, 1.019] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d100/n22033 | call | 669.92us | 671.98us | 0.991 | [0.967, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 38.58ms | 39.57ms | 0.974 | [0.966, 0.982] | SLOWER |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d100/n22033 | call | 70.21ms | 68.50ms | 1.023 | [1.015, 1.032] | faster |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.36ms | 79.07ms | 1.005 | [0.997, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p32 | call | 604.6ns | 605.8ns | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p32 | call | 2.44us | 2.43us | 1.001 | [0.991, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p128 | call | 2.42us | 2.42us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p128 | call | 4.25us | 4.25us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p512 | call | 9.59us | 9.58us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p512 | call | 11.43us | 11.41us | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p2048 | call | 38.24us | 38.25us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p2048 | call | 40.10us | 40.12us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p8192 | call | 152.94us | 152.72us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p8192 | call | 154.88us | 154.83us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p32 | call | 2.42us | 2.43us | 0.998 | [0.995, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p32 | call | 4.30us | 4.29us | 1.003 | [0.998, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p128 | call | 9.65us | 9.64us | 0.995 | [0.980, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p128 | call | 11.52us | 11.51us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p512 | call | 38.32us | 38.28us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p512 | call | 40.17us | 40.21us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p2048 | call | 152.99us | 152.98us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p2048 | call | 154.64us | 154.94us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p8192 | call | 611.19us | 611.89us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p8192 | call | 613.63us | 613.09us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p32 | call | 9.66us | 9.67us | 0.899 | [0.671, 1.204] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p32 | call | 11.69us | 11.68us | 0.996 | [0.984, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p128 | call | 38.55us | 38.58us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p128 | call | 40.60us | 40.52us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p512 | call | 153.14us | 153.27us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p512 | call | 155.28us | 155.28us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p2048 | call | 612.10us | 611.55us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p2048 | call | 614.13us | 614.20us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p8192 | call | 2.44ms | 2.44ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p8192 | call | 2.45ms | 2.45ms | 1.000 | [0.997, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 806.72ms, B = 811.57ms, saved = -4844522.3ns (0.994x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.1%, 0.1%
Round durations (s): 31, 31, 31, 31, 31 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 155s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
