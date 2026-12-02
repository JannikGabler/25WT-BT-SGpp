A/B `micro`: A=`v-def` B=`v-p2align`, 1 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.72ms | 106.76ms | 1.000 | [0.997, 1.003] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.03ms | 44.10ms | 0.986 | [0.951, 1.022] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 128.82ms | 130.99ms | 0.916 | [0.851, 0.987] | SLOWER |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 90.64ms | 90.25ms | 1.026 | [0.991, 1.062] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 90.44ms | 90.20ms | 1.011 | [0.984, 1.039] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.93ms | 30.79ms | 1.007 | [0.996, 1.018] | ~ (noise) |

Sum of medians (call, common cases): A = 491.58ms, B = 493.09ms, saved = -1512981.8ns (0.997x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.1%, 0.2%, 0.1%, 0.2%, 0.2%, 0.5%, 0.2%, 0.2%
Round durations (s): 5, 5, 5, 5, 5, 5, 5, 5, 5, 5 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 51s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
