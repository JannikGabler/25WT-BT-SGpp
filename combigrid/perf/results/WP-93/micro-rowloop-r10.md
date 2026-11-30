A/B `micro`: A=`WP-93-before` B=`WP-93-after`, 1 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 128.51ms | 128.78ms | 0.846 | [0.736, 0.972] | SLOWER |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 89.30ms | 102.61ms | 0.956 | [0.847, 1.079] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 89.67ms | 108.10ms | 0.913 | [0.823, 1.012] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.96ms | 30.88ms | 1.006 | [0.995, 1.017] | ~ (noise) |

Sum of medians (call, common cases): A = 338.44ms, B = 370.37ms, saved = -31924700.0ns (0.914x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.3%, 0.3%, 0.4%, 0.3%, 0.3%, 0.3%, 0.4%, 0.2%
Round durations (s): 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 37s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
