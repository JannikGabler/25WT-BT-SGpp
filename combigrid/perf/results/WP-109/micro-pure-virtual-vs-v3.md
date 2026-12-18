A/B `micro`: A=`WP-109-v3` B=`WP-109-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dim_adapt_ref/refine/cc/b1/d10/n4892 | call | 8.00ms | 8.05ms | 0.992 | [0.967, 1.017] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d10/n4892 | call | 14.78ms | 15.14ms | 0.985 | [0.963, 1.008] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d10/n4892 | call | 7.22ms | 7.10ms | 1.011 | [0.987, 1.035] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d10/n4892 | call | 763.89us | 758.77us | 1.006 | [0.990, 1.022] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d10/n4892 | call | 8.00ms | 8.12ms | 0.984 | [0.972, 0.996] | SLOWER |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d10/n4892 | call | 15.63ms | 15.58ms | 1.009 | [0.997, 1.021] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d10/n4892 | call | 792.11us | 794.29us | 0.997 | [0.988, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d50/n17794 | call | 28.82ms | 28.87ms | 1.000 | [0.992, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d50/n17794 | call | 75.67ms | 75.98ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d50/n17794 | call | 32.85ms | 32.94ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d50/n17794 | call | 4.84ms | 4.83ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d50/n17794 | call | 36.56ms | 36.42ms | 1.000 | [0.988, 1.011] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d50/n17794 | call | 66.21ms | 66.40ms | 0.996 | [0.993, 1.000] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d50/n17794 | call | 4.85ms | 4.85ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/refine/cc/b1/d100/n22033 | call | 78.01ms | 77.24ms | 1.009 | [0.995, 1.023] | ~ (noise) |
| micro/dim_adapt_ref/refine_steps10/cc/b1/d100/n22033 | call | 119.74ms | 119.47ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/dim_adapt_ref/engine/cc/b1/d100/n22033 | call | 65.06ms | 64.66ms | 1.005 | [0.997, 1.013] | ~ (noise) |
| micro/dim_adapt_ref/refine_adds_nothing/cc/b1/d100/n22033 | call | 7.74ms | 7.71ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine/cc/b1/d100/n22033 | call | 77.43ms | 77.86ms | 0.987 | [0.966, 1.009] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_steps10/cc/b1/d100/n22033 | call | 121.09ms | 120.88ms | 1.001 | [0.996, 1.005] | ~ (noise) |
| micro/dim_adapt_ref/dsg_refine_adds_nothing/cc/b1/d100/n22033 | call | 7.79ms | 7.80ms | 1.000 | [0.995, 1.004] | ~ (noise) |

Sum of medians (call, common cases): A = 781.83ms, B = 781.44ms, saved = 384.16us (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.1%, 0.1%, 0.1%
Round durations (s): 12, 12, 12, 12, 12 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 62s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
