A/B `micro`: A=`WP-44-before` B=`WP-44-after`, 1 thread(s), 10 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.90ms | 13.90ms | 1.001 | [0.994, 1.007] | ~ (noise) |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.46ms | 7.01ms | 1.060 | [1.051, 1.069] | faster |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 65.05ms | 62.79ms | 1.037 | [1.030, 1.044] | faster |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 126.96us | 121.95us | 1.042 | [1.026, 1.059] | faster |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 | call | 54.53ms | 53.94ms | 1.013 | [1.006, 1.021] | faster |
| micro/dsg/process_delta_tgs/equi/b1/d15/L7/s128 | call | 90.80ms | 88.55ms | 1.025 | [1.023, 1.028] | faster |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | call | 268.36ms | 256.08ms | 1.047 | [1.043, 1.051] | faster |
| micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256 | call | 241.75ms | 231.07ms | 1.046 | [1.044, 1.048] | faster |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 128.41ms | 104.56ms | 1.251 | [1.211, 1.293] | faster |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 124.32ms | 91.30ms | 1.398 | [1.323, 1.478] | faster |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 123.21ms | 91.15ms | 1.358 | [1.283, 1.438] | faster |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.93ms | 30.15ms | 1.030 | [1.016, 1.044] | faster |

Sum of medians (call, common cases): A = 1.149s, B = 1.031s, saved = 118.23ms (1.115x)
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.4%, 0.4%, 0.4%, 0.4%, 0.5%, 0.4%, 0.4%, 0.4%, 0.5%
Round durations (s): 11, 11, 11, 11, 11, 11, 11, 11, 11, 11 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 114s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
