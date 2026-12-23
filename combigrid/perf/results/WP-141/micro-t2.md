A/B `micro`: A=`WP-141-before` B=`WP-141-after`, 2 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/sg/cc/b0/d3/L3 | call | 60.13us | 58.94us | 1.022 | [1.012, 1.031] | faster |
| micro/interp/sg/equi/b0/d1/L0 | call | 4.42us | 3.70us | 1.198 | [1.172, 1.225] | faster |
| micro/interp/sg/equi/b0/d2/L1 | call | 4.34us | 4.11us | 1.056 | [1.041, 1.071] | faster |
| micro/interp/sg/equi/b0/d3/L2 | call | 21.54us | 20.75us | 1.038 | [1.035, 1.042] | faster |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 4.40us | 3.57us | 1.223 | [1.185, 1.262] | faster |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 4.30us | 4.11us | 1.046 | [1.035, 1.056] | faster |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 21.62us | 20.77us | 1.043 | [1.031, 1.056] | faster |
| micro/interp/sg/cc/b0/d1/L0 | call | 4.32us | 3.62us | 1.202 | [1.167, 1.239] | faster |
| micro/interp/sg/cc/b0/d2/L1 | call | 4.31us | 4.09us | 1.052 | [1.040, 1.063] | faster |
| micro/interp/sg/cc/b0/d3/L2 | call | 21.50us | 20.58us | 1.051 | [1.031, 1.072] | faster |
| micro/interp/sg/equi/b0/d2/L3 | call | 9.18us | 8.42us | 1.084 | [1.078, 1.091] | faster |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 6.75us | 5.99us | 1.128 | [1.109, 1.147] | faster |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 7.35us | 6.31us | 1.174 | [1.148, 1.199] | faster |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 33.98us | 26.50us | 1.287 | [1.276, 1.298] | faster |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 723.31us | 720.35us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 7.12us | 6.56us | 1.078 | [1.034, 1.125] | faster |

Sum of medians (call, common cases): A = 938.58us, B = 918.36us, saved = 20.21us (1.022x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 7, 7, 7, 7, 7 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 35s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
