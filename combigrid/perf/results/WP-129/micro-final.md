A/B `micro`: A=`WP-129-before` B=`WP-129-final`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.03ms | 7.93ms | 1.009 | [0.987, 1.032] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.70ms | 14.88ms | 0.995 | [0.976, 1.015] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.25ms | 6.93ms | 1.030 | [1.008, 1.053] | faster |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 35.99ms | 35.96ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 70.42ms | 70.52ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.75ms | 32.60ms | 1.006 | [1.000, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 76.96ms | 77.10ms | 0.997 | [0.993, 1.001] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 118.46ms | 118.47ms | 1.000 | [0.994, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 64.97ms | 64.87ms | 0.997 | [0.982, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/gain/interp/cc/b1/d10/n200000 | call | 14.89ms | 14.79ms | 1.005 | [0.999, 1.012] | ~ (noise) |
| micro/dim_adapt_ref/gain/quad/cc/b1/d10/n200000 | call | 10.21ms | 10.24ms | 0.998 | [0.990, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/gain/interp/cc/b1/d100/n1000000 | call | 524.71ms | 524.29ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/gain/quad/cc/b1/d100/n1000000 | call | 510.33ms | 510.39ms | 1.000 | [0.996, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 1.490s, B = 1.489s, saved = 704.19us (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 72s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
