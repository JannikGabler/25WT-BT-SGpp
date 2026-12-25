A/B `micro`: A=`WP-144-before` B=`WP-144-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.71ms | 7.96ms | 0.982 | [0.961, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.59ms | 14.91ms | 0.988 | [0.961, 1.016] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.14ms | 7.16ms | 0.999 | [0.981, 1.018] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 35.97ms | 35.75ms | 1.005 | [0.991, 1.020] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 71.09ms | 70.98ms | 0.997 | [0.988, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.75ms | 32.64ms | 1.004 | [0.999, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 77.15ms | 76.96ms | 1.006 | [0.984, 1.029] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 118.59ms | 118.39ms | 1.000 | [0.993, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.34ms | 64.71ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/gain/interp/cc/b1/d10/n200000 | call | 14.71ms | 14.75ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/gain/quad/cc/b1/d10/n200000 | call | 10.17ms | 10.27ms | 0.994 | [0.986, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/gain/interp/cc/b1/d100/n1000000 | call | 524.14ms | 523.68ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/gain/quad/cc/b1/d100/n1000000 | call | 510.34ms | 510.23ms | 1.000 | [0.996, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 1.489s, B = 1.488s, saved = 297.83us (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 72s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
