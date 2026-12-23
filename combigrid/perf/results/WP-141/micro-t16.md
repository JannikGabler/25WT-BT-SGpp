A/B `micro`: A=`WP-141-before` B=`WP-141-after`, 16 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/interp/sg/cc/b0/d3/L3 | call | 16.20us | 15.94us | 1.007 | [0.990, 1.025] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 6.97us | 5.95us | 1.167 | [1.142, 1.193] | faster |
| micro/interp/sg/equi/b0/d2/L1 | call | 6.44us | 5.38us | 1.182 | [1.130, 1.237] | faster |
| micro/interp/sg/equi/b0/d3/L2 | call | 10.74us | 10.41us | 1.026 | [1.012, 1.040] | faster |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 7.10us | 6.08us | 1.162 | [1.146, 1.178] | faster |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 6.39us | 5.40us | 1.190 | [1.160, 1.222] | faster |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 10.64us | 10.53us | 1.013 | [0.987, 1.039] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L0 | call | 7.05us | 6.00us | 1.157 | [1.072, 1.249] | faster |
| micro/interp/sg/cc/b0/d2/L1 | call | 6.39us | 5.33us | 1.207 | [1.192, 1.222] | faster |
| micro/interp/sg/cc/b0/d3/L2 | call | 10.66us | 10.31us | 1.033 | [1.010, 1.057] | faster |
| micro/interp/sg/equi/b0/d2/L3 | call | 6.98us | 6.77us | 1.020 | [0.983, 1.057] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 11.09us | 10.56us | 1.050 | [1.037, 1.063] | faster |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 32.75us | 32.60us | 1.046 | [0.969, 1.128] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 74.56us | 75.61us | 0.977 | [0.931, 1.026] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 952.22us | 938.36us | 1.013 | [0.995, 1.031] | ~ (noise) |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 9.91us | 9.36us | 1.075 | [1.032, 1.119] | faster |

Sum of medians (call, common cases): A = 1.18ms, B = 1.15ms, saved = 21.51us (1.019x)
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 7, 7, 7, 7, 7 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 33s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
