A/B `micro`: A=`v-def` B=`v-used`, 1 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.77ms | 106.93ms | 0.999 | [0.996, 1.002] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.08ms | 43.98ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 128.82ms | 180.77ms | 0.771 | [0.694, 0.856] | SLOWER |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 90.50ms | 94.20ms | 0.975 | [0.929, 1.024] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 90.61ms | 92.73ms | 1.014 | [0.974, 1.055] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 31.06ms | 30.77ms | 1.020 | [1.000, 1.040] | faster |

Sum of medians (call, common cases): A = 491.84ms, B = 549.37ms, saved = -57530159.3ns (0.895x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 1.5%, 0.4%, 0.3%, 0.2%, 0.3%, 0.3%, 0.3%, 0.3%, 0.2%
Round durations (s): 5, 5, 5, 5, 5, 5, 5, 5, 5, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 53s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
