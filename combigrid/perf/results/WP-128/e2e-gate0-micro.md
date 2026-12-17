A/B `micro`: A=`WP-128-before` B=`WP-128-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 7.26ms | 7.29ms | 0.928 | [0.753, 1.144] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 376.09us | 376.46us | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.67ms | 3.65ms | 1.007 | [0.990, 1.024] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.65ms | 3.66ms | 0.996 | [0.991, 1.002] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.28ms | 68.23ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 195.38us | 198.46us | 0.985 | [0.977, 0.993] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.53ms | 16.48ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.79ms | 9.71ms | 1.009 | [0.995, 1.023] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 150.12us | 150.95us | 0.993 | [0.984, 1.002] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.44ms | 1.45ms | 0.998 | [0.986, 1.009] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.83ms | 2.81ms | 1.004 | [0.992, 1.017] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 169.20ms | 169.20ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.68ms | 9.63ms | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 9.70ms | 9.67ms | 1.003 | [0.998, 1.007] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.97ms | 3.99ms | 0.999 | [0.984, 1.014] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.43ms | 10.47ms | 0.997 | [0.982, 1.013] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.35ms | 12.38ms | 0.995 | [0.987, 1.004] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.33ms | 30.35ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 53.76ms | 53.57ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/node_storage/cold/cc/d2L20 | call | 68.28ms | 68.35ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.80ms | 2.81ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| micro/mivec/closing_ctor/d10/S10/n300 | call | 1.07ms | 1.08ms | 0.994 | [0.989, 0.998] | SLOWER |
| micro/mivec/closing_ctor/d20/S6/n100 | call | 32.37us | 32.22us | 1.007 | [0.997, 1.017] | ~ (noise) |
| micro/mivec/closing_ctor/d5/S16/n1000 | call | 1.46ms | 1.46ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/mivec/closing_ctor/d10/S12/n1000 | call | 5.48ms | 5.47ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| micro/mivec/closing_ctor/d15/S10/n300 | call | 1.42ms | 1.42ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/mivec/closing_ctor/d20/S7/n300 | call | 214.97us | 216.52us | 0.993 | [0.960, 1.027] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.94ms | 7.89ms | 1.002 | [0.973, 1.032] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.96ms | 15.08ms | 0.993 | [0.973, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 761.69us | 754.27us | 1.008 | [0.985, 1.033] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.35ms | 2.36ms | 0.997 | [0.987, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 37.90ms | 39.15ms | 0.949 | [0.919, 0.980] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 66.52ms | 70.76ms | 0.940 | [0.933, 0.946] | SLOWER |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.90ms | 4.89ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.13ms | 30.48ms | 0.997 | [0.968, 1.028] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.92ms | 78.70ms | 1.003 | [0.991, 1.015] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.92ms | 121.57ms | 1.004 | [0.997, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.96ms | 7.96ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.00ms | 79.22ms | 0.998 | [0.985, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p32 | call | 605.9ns | 606.1ns | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p32 | call | 2.41us | 2.41us | 1.023 | [0.957, 1.093] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p128 | call | 2.42us | 2.42us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p128 | call | 4.24us | 4.23us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p512 | call | 9.59us | 9.59us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p512 | call | 11.41us | 11.41us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p2048 | call | 38.27us | 38.26us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p2048 | call | 40.10us | 40.08us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p8192 | call | 152.98us | 152.88us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p8192 | call | 154.78us | 154.71us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p32 | call | 2.42us | 2.43us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p32 | call | 4.28us | 4.28us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p128 | call | 9.65us | 9.65us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p128 | call | 11.52us | 11.52us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p512 | call | 38.33us | 38.30us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p512 | call | 40.18us | 40.20us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p2048 | call | 152.77us | 152.81us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p2048 | call | 154.94us | 154.95us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p8192 | call | 611.63us | 611.50us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p8192 | call | 614.17us | 613.39us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p32 | call | 9.67us | 9.65us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p32 | call | 11.67us | 11.68us | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p128 | call | 38.55us | 38.57us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p128 | call | 40.64us | 40.57us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p512 | call | 153.25us | 153.23us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p512 | call | 155.28us | 155.23us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p2048 | call | 611.93us | 611.99us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p2048 | call | 614.37us | 614.21us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p8192 | call | 2.44ms | 2.45ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p8192 | call | 2.45ms | 2.45ms | 1.000 | [0.996, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 956.20ms, B = 961.53ms, saved = -5336696.5ns (0.994x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 36, 36, 36, 36, 36 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 180s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
