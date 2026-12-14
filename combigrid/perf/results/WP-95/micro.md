A/B `micro`: A=`WP-95-before` B=`WP-95-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.98ms | 8.06ms | 0.994 | [0.971, 1.018] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.96ms | 15.77ms | 1.008 | [0.993, 1.024] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.24ms | 7.23ms | 1.029 | [0.954, 1.110] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 750.56us | 757.98us | 0.991 | [0.977, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d10/n4892 | call | 693.68us | 694.20us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d10/n4892 | call | 156.90us | 156.51us | 1.003 | [0.997, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d10/n4892 | call | 18.31us | 18.42us | 0.994 | [0.983, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.35ms | 2.35ms | 0.999 | [0.992, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d10/n4892 | call | 2.08ms | 2.08ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.35ms | 2.35ms | 1.005 | [0.985, 1.025] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 38.83ms | 39.03ms | 1.005 | [0.998, 1.011] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 81.85ms | 81.99ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.47ms | 32.74ms | 0.990 | [0.981, 0.999] | SLOWER |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.96ms | 4.91ms | 1.009 | [0.998, 1.020] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d50/n17794 | call | 6.74ms | 6.74ms | 1.016 | [0.975, 1.060] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d50/n17794 | call | 1.88ms | 1.87ms | 0.998 | [0.982, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d50/n17794 | call | 186.41us | 187.17us | 0.998 | [0.987, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.63ms | 19.52ms | 0.995 | [0.978, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d50/n17794 | call | 25.72ms | 25.78ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.11ms | 30.25ms | 0.997 | [0.981, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 79.41ms | 79.39ms | 0.999 | [0.992, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 158.08ms | 158.01ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 65.80ms | 65.60ms | 1.001 | [0.986, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.97ms | 7.99ms | 0.999 | [0.983, 1.015] | ~ (noise) |
| micro/dim_adapt_ref/assign_unsorted/cc/b1/d100/n22033 | call | 15.99ms | 15.86ms | 1.000 | [0.988, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/assign_sorted/cc/b1/d100/n22033 | call | 5.32ms | 5.32ms | 0.997 | [0.990, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/assign_input_copy/cc/b1/d100/n22033 | call | 680.13us | 675.67us | 1.011 | [0.984, 1.039] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 39.14ms | 39.28ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/closure_neighbours/cc/b1/d100/n22033 | call | 68.86ms | 68.68ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.16ms | 79.06ms | 1.001 | [0.991, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p32 | call | 606.2ns | 605.3ns | 1.002 | [0.997, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p32 | call | 2.42us | 2.45us | 0.990 | [0.980, 1.000] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p128 | call | 2.41us | 2.42us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p128 | call | 4.26us | 4.24us | 1.009 | [0.993, 1.025] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p512 | call | 9.58us | 9.59us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p512 | call | 11.40us | 11.44us | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p2048 | call | 38.27us | 38.25us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p2048 | call | 40.07us | 40.10us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p8192 | call | 152.58us | 152.59us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p8192 | call | 154.82us | 154.76us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p32 | call | 2.42us | 2.42us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p32 | call | 4.29us | 4.29us | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p128 | call | 9.65us | 9.63us | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p128 | call | 11.50us | 11.52us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p512 | call | 38.26us | 38.31us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p512 | call | 40.16us | 40.20us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p2048 | call | 152.95us | 152.74us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p2048 | call | 154.85us | 155.02us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p8192 | call | 611.88us | 611.51us | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p8192 | call | 613.96us | 613.46us | 1.004 | [0.999, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p32 | call | 9.68us | 9.65us | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p32 | call | 11.67us | 11.68us | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p128 | call | 38.58us | 38.50us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p128 | call | 40.61us | 40.57us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p512 | call | 153.13us | 152.97us | 1.002 | [0.996, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p512 | call | 155.30us | 155.43us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p2048 | call | 611.50us | 611.81us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p2048 | call | 614.82us | 614.33us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p8192 | call | 2.45ms | 2.44ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p8192 | call | 2.44ms | 2.45ms | 0.998 | [0.995, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 810.93ms, B = 810.93ms, saved = 6.64us (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 31, 31, 31, 31, 31 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 155s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
