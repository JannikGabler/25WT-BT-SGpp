A/B `micro`: A=`WP-141-before` B=`WP-141-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.91ms | 5.89ms | 1.002 | [0.998, 1.007] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 2.98ms | 2.91ms | 1.026 | [0.996, 1.057] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 14.02ms | 13.66ms | 1.025 | [1.013, 1.037] | faster |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.92ms | 5.91ms | 1.025 | [0.966, 1.087] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.99ms | 13.67ms | 1.020 | [1.005, 1.034] | faster |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.58ms | 105.41ms | 1.010 | [1.005, 1.015] | faster |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.08ms | 43.74ms | 1.007 | [1.003, 1.010] | faster |
| micro/quad/operator/cc/b0/d2/L16 | call | 112.68ms | 110.83ms | 1.016 | [1.013, 1.020] | faster |
| micro/quad/operator/equi/b0/d2/L16 | call | 100.44ms | 99.22ms | 1.013 | [1.009, 1.017] | faster |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.14ms | 43.74ms | 1.011 | [1.004, 1.018] | faster |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.69ms | 105.05ms | 1.026 | [0.994, 1.059] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.31ms | 3.26ms | 1.011 | [0.987, 1.035] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.70ms | 4.62ms | 1.019 | [1.009, 1.029] | faster |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.61ms | 128.12ms | 0.986 | [0.971, 1.001] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 62.34ms | 61.83ms | 1.010 | [0.999, 1.022] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.31ms | 12.23ms | 1.007 | [1.003, 1.011] | faster |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.84ms | 12.84ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 823.18us | 816.73us | 1.007 | [1.002, 1.012] | faster |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.04ms | 18.13ms | 1.002 | [0.986, 1.017] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.42us | 4.34us | 1.018 | [1.007, 1.029] | faster |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.21us | 25.98us | 1.009 | [1.005, 1.013] | faster |
| micro/interp/sg/cc/b0/d3/L3 | call | 112.31us | 111.38us | 1.008 | [1.004, 1.012] | faster |
| micro/interp/sg/equi/b0/d1/L0 | call | 1.65us | 1.56us | 1.059 | [1.046, 1.071] | faster |
| micro/interp/sg/equi/b0/d2/L1 | call | 3.40us | 3.27us | 1.035 | [1.025, 1.045] | faster |
| micro/interp/sg/equi/b0/d3/L2 | call | 37.30us | 36.82us | 1.013 | [1.007, 1.019] | faster |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 1.67us | 1.56us | 1.072 | [1.057, 1.088] | faster |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 3.41us | 3.31us | 1.033 | [1.013, 1.054] | faster |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 37.23us | 36.78us | 1.011 | [1.005, 1.017] | faster |
| micro/interp/sg/cc/b0/d1/L0 | call | 1.66us | 1.57us | 1.060 | [1.043, 1.077] | faster |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.38us | 3.30us | 1.024 | [1.007, 1.042] | faster |
| micro/interp/sg/cc/b0/d3/L2 | call | 37.14us | 36.74us | 1.015 | [1.000, 1.030] | faster |
| micro/interp/sg/equi/b0/d2/L3 | call | 12.49us | 12.33us | 1.016 | [1.009, 1.023] | faster |
| micro/interp/sg/equi/b0/d2/L7 | call | 272.85us | 271.39us | 1.006 | [1.002, 1.010] | faster |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 2.07ms | 2.06ms | 1.006 | [1.002, 1.010] | faster |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 3.58us | 2.94us | 1.215 | [1.204, 1.226] | faster |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 5.54us | 5.10us | 1.087 | [1.078, 1.096] | faster |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 40.14us | 39.67us | 1.014 | [1.007, 1.020] | faster |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 1.006 | [0.990, 1.022] | ~ (noise) |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 4.64us | 4.39us | 1.056 | [1.046, 1.066] | faster |

Sum of medians (call, common cases): A = 802.13ms, B = 795.60ms, saved = 6.53ms (1.008x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.1%, 0.1%
Round durations (s): 20, 20, 20, 20, 20 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 101s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
