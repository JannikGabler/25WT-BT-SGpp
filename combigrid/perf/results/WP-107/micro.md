A/B `micro`: A=`WP-107-before` B=`WP-107-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.98ms | 8.00ms | 0.992 | [0.958, 1.027] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 16.11ms | 15.91ms | 1.004 | [0.995, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.09ms | 7.22ms | 0.992 | [0.965, 1.020] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 761.72us | 755.54us | 1.003 | [0.988, 1.019] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d10/n4892 | call | 694.61us | 694.94us | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d10/n4892 | call | 157.98us | 157.87us | 1.002 | [0.984, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d10/n4892 | call | 18.47us | 18.24us | 1.005 | [0.982, 1.029] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.35ms | 2.36ms | 0.998 | [0.993, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d10/n4892 | call | 2.12ms | 2.12ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.38ms | 2.35ms | 1.008 | [1.001, 1.016] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 37.26ms | 38.50ms | 0.992 | [0.941, 1.045] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 81.91ms | 81.84ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.73ms | 32.89ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.81ms | 4.82ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d50/n17794 | call | 6.89ms | 6.87ms | 0.998 | [0.973, 1.024] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d50/n17794 | call | 1.89ms | 1.89ms | 1.000 | [0.993, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d50/n17794 | call | 187.60us | 188.47us | 0.998 | [0.989, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.33ms | 19.39ms | 0.999 | [0.991, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d50/n17794 | call | 26.21ms | 26.21ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.34ms | 30.15ms | 0.993 | [0.946, 1.041] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.49ms | 78.38ms | 1.006 | [0.997, 1.015] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 157.10ms | 157.19ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.77ms | 65.03ms | 0.998 | [0.989, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.70ms | 7.74ms | 0.994 | [0.985, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d100/n22033 | call | 15.90ms | 15.80ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d100/n22033 | call | 5.35ms | 5.35ms | 0.999 | [0.985, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d100/n22033 | call | 672.17us | 681.35us | 0.976 | [0.937, 1.018] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 38.83ms | 38.75ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d100/n22033 | call | 70.00ms | 70.05ms | 1.000 | [0.994, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.46ms | 79.80ms | 0.996 | [0.990, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p32 | call | 605.7ns | 606.0ns | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p32 | call | 2.43us | 2.44us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p128 | call | 2.42us | 2.42us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p128 | call | 4.25us | 4.26us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p512 | call | 9.60us | 9.60us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p512 | call | 11.42us | 11.43us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p2048 | call | 38.25us | 38.21us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p2048 | call | 40.09us | 40.12us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p8192 | call | 152.79us | 152.83us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p8192 | call | 154.88us | 154.65us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p32 | call | 2.42us | 2.42us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p32 | call | 4.30us | 4.30us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p128 | call | 9.65us | 9.65us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p128 | call | 11.51us | 11.52us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p512 | call | 38.28us | 38.28us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p512 | call | 40.15us | 40.21us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p2048 | call | 152.86us | 152.73us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p2048 | call | 154.84us | 154.78us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p8192 | call | 610.41us | 611.01us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p8192 | call | 613.41us | 613.37us | 1.029 | [0.954, 1.109] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p32 | call | 9.66us | 9.65us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p32 | call | 11.69us | 11.69us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p128 | call | 38.51us | 38.56us | 1.007 | [0.987, 1.028] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p128 | call | 40.57us | 40.61us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p512 | call | 152.90us | 153.02us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p512 | call | 155.33us | 155.35us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p2048 | call | 611.80us | 610.40us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p2048 | call | 613.72us | 613.24us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p8192 | call | 2.44ms | 2.45ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p8192 | call | 2.45ms | 2.44ms | 1.001 | [0.998, 1.005] | ~ (noise) |

Sum of medians (call, common cases): A = 808.08ms, B = 809.68ms, saved = -1602657.6ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.3%
Round durations (s): 31, 31, 31, 31, 31 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 155s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
