A/B `micro`: A=`WP-139b1-before` B=`WP-139b1-after`, 16 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/cheb1/b0/d3/L8 | call | 419.05us | 433.08us | 0.981 | [0.949, 1.014] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 383.30us | 398.08us | 0.970 | [0.952, 0.987] | SLOWER |
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 1.03ms | 1.63ms | 0.653 | [0.618, 0.690] | SLOWER |

Sum of medians (call, common cases): A = 1.83ms, B = 2.46ms, saved = -636492.2ns (0.742x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.5%, 0.0%, 0.0%, 0.0%, 0.1%, 0.1%, 0.0%
Round durations (s): 1, 1, 1, 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 11s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
