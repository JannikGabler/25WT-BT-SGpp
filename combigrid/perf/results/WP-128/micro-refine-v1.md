A/B `micro`: A=`WP-128-before` B=`WP-128-v1-nodegate`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 7.96ms | 8.03ms | 0.988 | [0.966, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 15.00ms | 14.83ms | 1.001 | [0.979, 1.024] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 753.64us | 758.73us | 0.999 | [0.978, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 37.15ms | 36.70ms | 1.005 | [0.986, 1.024] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 66.64ms | 66.62ms | 1.001 | [0.995, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.89ms | 4.90ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.72ms | 78.86ms | 1.000 | [0.992, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 121.61ms | 121.75ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.96ms | 7.96ms | 0.996 | [0.981, 1.012] | ~ (noise) |

Sum of medians (call, common cases): A = 340.68ms, B = 340.41ms, saved = 272.63us (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 5, 5, 5, 5, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 27s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
