A/B `micro`: A=`WP-44-before` B=`WP-44-part1`, 1 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.89ms | 13.92ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.45ms | 7.49ms | 1.022 | [0.981, 1.066] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 65.01ms | 65.40ms | 0.988 | [0.977, 1.000] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 127.16us | 126.81us | 1.007 | [0.993, 1.020] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 | call | 54.93ms | 54.59ms | 1.004 | [0.992, 1.015] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d15/L7/s128 | call | 90.92ms | 90.99ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | call | 268.71ms | 267.73ms | 1.008 | [0.982, 1.034] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256 | call | 241.58ms | 240.41ms | 1.003 | [0.996, 1.011] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 128.20ms | 125.72ms | 1.021 | [1.013, 1.029] | faster |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 125.54ms | 124.33ms | 1.032 | [0.990, 1.076] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 122.99ms | 121.48ms | 1.046 | [0.999, 1.095] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.89ms | 30.76ms | 1.002 | [0.991, 1.013] | ~ (noise) |

Sum of medians (call, common cases): A = 1.150s, B = 1.143s, saved = 7.32ms (1.006x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.4%, 0.4%, 0.6%, 0.4%, 0.4%, 0.4%, 0.5%, 0.4%, 0.4%
Round durations (s): 12, 12, 12, 12, 12, 12, 12, 12, 12, 12 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 118s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
