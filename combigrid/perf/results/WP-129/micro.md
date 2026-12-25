A/B `micro`: A=`WP-129-before` B=`WP-129-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.00ms | 7.93ms | 1.007 | [0.976, 1.039] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.64ms | 14.99ms | 0.992 | [0.970, 1.014] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 6.99ms | 7.17ms | 0.995 | [0.961, 1.029] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 35.75ms | 35.91ms | 0.996 | [0.992, 1.000] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 70.45ms | 70.50ms | 0.996 | [0.990, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.77ms | 32.78ms | 1.000 | [0.989, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 76.92ms | 77.31ms | 0.999 | [0.992, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 118.20ms | 118.88ms | 0.995 | [0.990, 1.000] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.82ms | 64.94ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/gain/interp/cc/b1/d10/n200000 | call | 14.76ms | 14.86ms | 0.994 | [0.986, 1.002] | ~ (noise) |
| micro/dim_adapt_ref/gain/quad/cc/b1/d10/n200000 | call | 10.28ms | 10.26ms | 1.002 | [0.992, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/gain/interp/cc/b1/d100/n1000000 | call | 524.49ms | 524.40ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/dim_adapt_ref/gain/quad/cc/b1/d100/n1000000 | call | 510.12ms | 510.25ms | 0.999 | [0.996, 1.003] | ~ (noise) |

Sum of medians (call, common cases): A = 1.488s, B = 1.490s, saved = -1985914.7ns (0.999x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.4%, 0.3%, 0.2%
Round durations (s): 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 72s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
