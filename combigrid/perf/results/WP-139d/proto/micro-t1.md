A/B `micro`: A=`WP-139d-before` B=`WP-139d-proto`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 105.16ms | 105.44ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 43.69ms | 43.41ms | 1.000 | [0.986, 1.015] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 43.90ms | 43.43ms | 1.013 | [1.006, 1.021] | faster |
| micro/quad/operator/equi/b1/d20/L4 | call | 105.20ms | 104.99ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 128.15ms | 127.82ms | 1.005 | [0.996, 1.015] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.22us | 3.13us | 1.024 | [1.004, 1.045] | faster |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.66ms | 14.90ms | 0.991 | [0.974, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.20ms | 7.19ms | 0.990 | [0.974, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/closure_insert/cc/b1/d10/n4892 | call | 2.38ms | 2.55ms | 0.934 | [0.930, 0.937] | SLOWER |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 117.81ms | 117.97ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.56ms | 44.84ms | 1.442 | [1.432, 1.451] | faster |
| micro/dim_adapt_ref/closure_insert/cc/b1/d100/n22033 | call | 38.95ms | 18.86ms | 2.064 | [2.055, 2.073] | faster |

Sum of medians (call, common cases): A = 671.66ms, B = 631.38ms, saved = 40.28ms (1.064x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.3%, 0.2%
Round durations (s): 12, 12, 12, 12, 12 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 58s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
