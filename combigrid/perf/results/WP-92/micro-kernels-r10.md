A/B `micro`: A=`WP-92-before` B=`WP-92-after`, 1 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 125.06ms | 154.02ms | 0.906 | [0.767, 1.071] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 87.11ms | 90.19ms | 0.971 | [0.904, 1.042] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 87.33ms | 86.85ms | 1.009 | [0.990, 1.028] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.64ms | 30.84ms | 0.998 | [0.988, 1.007] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 910.54us | 910.48us | 0.999 | [0.992, 1.007] | ~ (noise) |

Sum of medians (call, common cases): A = 331.05ms, B = 362.80ms, saved = -31756540.9ns (0.912x)
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.2%, 0.2%, 0.2%, 0.2%, 0.9%, 0.3%, 0.3%, 0.2%, 0.2%
Round durations (s): 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 40s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
