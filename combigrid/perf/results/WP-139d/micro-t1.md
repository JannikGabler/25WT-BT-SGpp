A/B `micro`: A=`WP-139d-before` B=`WP-139d-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.90ms | 5.76ms | 1.015 | [0.990, 1.042] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 2.91ms | 2.91ms | 1.000 | [0.994, 1.006] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.66ms | 13.58ms | 1.009 | [0.997, 1.021] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.90ms | 5.78ms | 1.020 | [1.015, 1.026] | faster |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.68ms | 13.59ms | 1.007 | [1.003, 1.011] | faster |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 105.22ms | 105.35ms | 1.002 | [0.973, 1.032] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 43.86ms | 43.36ms | 1.022 | [0.992, 1.054] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 900.49us | 899.18us | 1.001 | [0.988, 1.014] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 230.59us | 230.30us | 1.001 | [0.979, 1.022] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.40ms | 39.54ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 903.79us | 901.88us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 30.99us | 30.84us | 1.005 | [1.001, 1.008] | faster |
| micro/interp/basis_values_sg/cc/b0/d8/L2 | call | 10.44us | 10.05us | 1.039 | [1.025, 1.053] | faster |
| micro/interp/basis_values_sg/cc/b0/d5/L5 | call | 44.98us | 43.58us | 1.038 | [1.018, 1.057] | faster |
| micro/interp/basis_values_sg/cc/b0/d2/L12 | call | 134.18us | 133.74us | 1.003 | [0.997, 1.009] | ~ (noise) |
| micro/interp/basis_values_sg/cc/b0/d2/L4 | call | 891.4ns | 871.7ns | 1.021 | [1.012, 1.031] | faster |
| micro/interp/basis_values_sg/equi/b0/d3/L5 | call | 6.25us | 6.06us | 1.030 | [1.025, 1.034] | faster |
| micro/interp/basis_values_sg/cheb1/b0/d5/L4 | call | 21.19us | 20.44us | 1.039 | [1.034, 1.045] | faster |
| micro/interplin/tg/equi/b1/d10/L5 | call | 177.80us | 177.92us | 1.000 | [0.996, 1.003] | ~ (noise) |
| micro/interplin/tg/equi/b1/d2/L16 | call | 201.1ns | 201.0ns | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.82ms | 14.90ms | 0.998 | [0.981, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.06ms | 7.09ms | 0.996 | [0.971, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.38ms | 2.35ms | 1.011 | [1.007, 1.015] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 75.09ms | 70.64ms | 1.061 | [1.054, 1.067] | faster |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.46ms | 32.47ms | 0.999 | [0.991, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d50/n17794 | call | 19.50ms | 19.41ms | 1.004 | [1.000, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 117.67ms | 119.58ms | 0.982 | [0.978, 0.987] | SLOWER |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.40ms | 64.55ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 38.63ms | 38.12ms | 1.009 | [0.999, 1.019] | ~ (noise) |

Sum of medians (call, common cases): A = 605.01ms, B = 601.45ms, saved = 3.55ms (1.006x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.2%, 0.1%
Round durations (s): 15, 15, 15, 15, 15 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 74s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
