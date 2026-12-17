A/B `micro`: A=`WP-128-before` B=`WP-128-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/complete_closure/d20/L6 | call | 7.23ms | 7.27ms | 0.997 | [0.978, 1.016] | ~ (noise) |
| micro/gen/complete_closure/d6/L12 | call | 376.04us | 376.48us | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/gen/sparse_grid/cc/b1/d20/L5 | call | 3.66ms | 3.67ms | 0.987 | [0.949, 1.027] | ~ (noise) |
| micro/gen/sg/cc/b1/d20/L5 | call | 3.66ms | 3.66ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20 | call | 68.36ms | 68.25ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/gen/sg/equi/b0/d5/L10 | call | 195.92us | 198.60us | 0.985 | [0.974, 0.997] | SLOWER |
| micro/gen/dsg/equi/b1/d20/L6 | call | 16.42ms | 16.49ms | 0.964 | [0.875, 1.062] | ~ (noise) |
| micro/gen/dsg/equi/b1/d15/L7 | call | 9.73ms | 9.84ms | 0.994 | [0.978, 1.010] | ~ (noise) |
| micro/gen/dsg/equi/b0/d3/L16 | call | 150.35us | 150.69us | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/gen/sg/equi/b1/d10/L7 | call | 1.45ms | 1.45ms | 0.991 | [0.966, 1.017] | ~ (noise) |
| micro/gen/sg/equi/b0/d2/L20 | call | 2.83ms | 2.82ms | 1.002 | [0.986, 1.017] | ~ (noise) |
| micro/gen/sg/cc/b0/d2/L20/shifted | call | 169.86ms | 169.93ms | 1.000 | [0.993, 1.007] | ~ (noise) |
| micro/gen/mivec_sg/cc/b1/d10/S12/n1000 | call | 9.69ms | 9.76ms | 0.993 | [0.987, 1.000] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d10/S12/n1000 | call | 9.66ms | 9.69ms | 0.996 | [0.988, 1.005] | ~ (noise) |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 3.96ms | 3.98ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d15/L7 | call | 10.44ms | 10.44ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| micro/gen/dsg_assign_generated/equi/b1/d20/L6 | call | 12.36ms | 12.33ms | 1.005 | [0.994, 1.017] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d15/L7 | call | 30.37ms | 30.55ms | 0.996 | [0.982, 1.010] | ~ (noise) |
| micro/gen/dsg_assign_shuffled/equi/b1/d20/L6 | call | 53.76ms | 54.58ms | 0.987 | [0.983, 0.991] | SLOWER |
| micro/node_storage/cold/cc/d2L20 | call | 68.40ms | 68.40ms | 1.024 | [0.954, 1.098] | ~ (noise) |
| micro/node_storage/cold/equi/d2L20 | call | 2.78ms | 2.79ms | 1.002 | [0.977, 1.028] | ~ (noise) |
| micro/mivec/closing_ctor/d10/S10/n300 | call | 1.06ms | 1.07ms | 0.995 | [0.990, 1.001] | ~ (noise) |
| micro/mivec/closing_ctor/d20/S6/n100 | call | 32.21us | 32.07us | 0.999 | [0.984, 1.014] | ~ (noise) |
| micro/mivec/closing_ctor/d5/S16/n1000 | call | 1.46ms | 1.46ms | 0.995 | [0.989, 1.000] | ~ (noise) |
| micro/mivec/closing_ctor/d10/S12/n1000 | call | 5.43ms | 5.44ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/mivec/closing_ctor/d15/S10/n300 | call | 1.42ms | 1.42ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/mivec/closing_ctor/d20/S7/n300 | call | 215.57us | 216.68us | 0.995 | [0.988, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.00ms | 8.03ms | 0.992 | [0.960, 1.025] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.72ms | 15.22ms | 0.978 | [0.953, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 761.17us | 759.45us | 1.009 | [0.995, 1.023] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d10/n4892 | call | 2.36ms | 2.35ms | 1.000 | [0.987, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 36.50ms | 36.68ms | 0.998 | [0.983, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 66.27ms | 66.58ms | 0.996 | [0.990, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.90ms | 4.90ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d50/n17794 | call | 30.23ms | 30.14ms | 1.002 | [0.984, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 79.13ms | 78.99ms | 1.003 | [0.993, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.43ms | 121.50ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.95ms | 7.94ms | 1.003 | [0.996, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/ct_coeffs_batch/cc/b1/d100/n22033 | call | 79.29ms | 79.47ms | 0.995 | [0.989, 1.000] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p32 | call | 606.6ns | 606.6ns | 0.981 | [0.930, 1.035] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p32 | call | 2.41us | 2.42us | 0.995 | [0.991, 0.999] | SLOWER |
| micro/dim_adapt_ref/batch_loop/serial/k2/p128 | call | 2.42us | 2.42us | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p128 | call | 4.24us | 4.23us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p512 | call | 9.59us | 9.59us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p512 | call | 11.40us | 11.43us | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p2048 | call | 38.29us | 38.27us | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p2048 | call | 40.15us | 40.09us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k2/p8192 | call | 152.88us | 153.04us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k2/p8192 | call | 154.89us | 155.05us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p32 | call | 2.42us | 2.42us | 1.002 | [0.999, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p32 | call | 4.28us | 4.29us | 0.995 | [0.984, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p128 | call | 9.66us | 9.65us | 1.000 | [0.995, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p128 | call | 11.52us | 11.51us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p512 | call | 38.30us | 38.34us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p512 | call | 40.17us | 40.18us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p2048 | call | 153.20us | 153.05us | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p2048 | call | 154.83us | 155.32us | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k8/p8192 | call | 611.99us | 611.71us | 1.000 | [0.996, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k8/p8192 | call | 613.79us | 613.61us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p32 | call | 9.66us | 9.67us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p32 | call | 11.67us | 11.68us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p128 | call | 38.54us | 38.53us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p128 | call | 40.61us | 40.62us | 1.000 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p512 | call | 153.23us | 153.31us | 0.998 | [0.993, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p512 | call | 155.42us | 155.45us | 1.000 | [0.995, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p2048 | call | 612.44us | 611.77us | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p2048 | call | 613.46us | 614.48us | 0.998 | [0.993, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/serial/k32/p8192 | call | 2.45ms | 2.45ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/batch_loop/parallel/k32/p8192 | call | 2.45ms | 2.45ms | 1.000 | [0.997, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 955.10ms, B = 957.39ms, saved = -2290031.2ns (0.998x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.3%, 0.2%
Round durations (s): 36, 36, 36, 36, 36 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 179s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
