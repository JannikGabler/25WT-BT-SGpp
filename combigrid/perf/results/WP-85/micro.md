A/B `micro`: A=`WP-85-before` B=`WP-85-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.74ms | 106.92ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.00ms | 44.06ms | 1.000 | [0.994, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.26ms | 112.06ms | 0.993 | [0.989, 0.997] | SLOWER |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.83ms | 100.77ms | 0.991 | [0.987, 0.995] | SLOWER |
| micro/quad/operator/cc/b1/d10/L5 | call | 43.96ms | 44.11ms | 0.997 | [0.994, 1.001] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.71ms | 106.59ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/dsg/operator/equi/b0/d3/L12 | call | 25.54ms | 25.30ms | 0.996 | [0.956, 1.037] | ~ (noise) |
| micro/dsg/operator/equi/b0/d5/L8 | call | 50.61ms | 49.74ms | 1.017 | [1.012, 1.023] | faster |
| micro/dsg/operator/equi/b1/d15/L4 | call | 20.51ms | 20.63ms | 0.992 | [0.985, 0.999] | SLOWER |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.66ms | 95.41ms | 0.992 | [0.988, 0.996] | SLOWER |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.62ms | 1.63ms | 0.996 | [0.992, 1.000] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.61ms | 0.997 | [0.993, 1.000] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.64ms | 156.27ms | 0.995 | [0.992, 0.999] | SLOWER |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.40ms | 3.40ms | 0.997 | [0.990, 1.005] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.31ms | 3.31ms | 1.012 | [0.978, 1.047] | ~ (noise) |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.74ms | 4.80ms | 0.994 | [0.981, 1.007] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.74ms | 4.75ms | 1.002 | [0.991, 1.012] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 159.89ms | 161.87ms | 1.004 | [0.861, 1.171] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 98.74ms | 93.79ms | 1.044 | [0.894, 1.219] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 103.01ms | 90.98ms | 1.139 | [0.924, 1.403] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.83ms | 30.66ms | 1.009 | [0.992, 1.026] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.70ms | 127.90ms | 0.967 | [0.904, 1.035] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 61.95ms | 62.15ms | 0.994 | [0.985, 1.003] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.30ms | 12.30ms | 1.001 | [0.996, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.89ms | 12.90ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 1.11ms | 1.11ms | 1.013 | [0.976, 1.051] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.52ms | 18.57ms | 0.999 | [0.980, 1.017] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.36us | 4.43us | 0.982 | [0.974, 0.990] | SLOWER |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.52us | 26.64us | 0.994 | [0.988, 1.001] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 113.49us | 113.26us | 1.002 | [0.992, 1.012] | ~ (noise) |
| micro/interp/dsg/cc/b0/d8/L2 | call | 35.20ms | 35.15ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.92ms | 10.86ms | 0.994 | [0.961, 1.029] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.15ms | 3.14ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.29ms | 5.30ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 418.28us | 416.73us | 1.003 | [0.998, 1.008] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d5/L5/m4 | call | 245.83ms | 244.47ms | 1.003 | [0.996, 1.010] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d5/L5/m4 | call | 38.54ms | 38.49ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| micro/interp/sg_vec/cc/b0/d2/L12/m4 | call | 52.44ms | 52.54ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| micro/interp/dsg_vec/cc/b0/d2/L12/m4 | call | 19.65ms | 19.62ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interplin/sg/equi/b1/d10/L5 | call | 604.90ms | 606.06ms | 0.999 | [0.987, 1.011] | ~ (noise) |
| micro/interplin/sg/equi/b1/d8/L5 | call | 47.86ms | 47.80ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| micro/interplin/sg/equi/b1/d5/L8 | call | 3.77ms | 3.77ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| micro/interplin/sg/equi/b1/d2/L16 | call | 8.84us | 8.85us | 0.995 | [0.980, 1.011] | ~ (noise) |
| micro/interplin/sg/equi/b1/d1/L10 | call | 1.33us | 1.36us | 0.971 | [0.954, 0.989] | SLOWER |
| micro/interplin/sg/equi/b1/d2/L8 | call | 4.94us | 4.97us | 0.994 | [0.984, 1.004] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L6 | call | 35.44us | 35.50us | 0.995 | [0.979, 1.012] | ~ (noise) |
| micro/interplin/sg/equi/b1/d3/L10 | call | 92.62us | 92.87us | 0.996 | [0.986, 1.005] | ~ (noise) |
| micro/interplin/sg/equi/b1/d4/L6 | call | 250.52us | 250.26us | 1.000 | [0.992, 1.010] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d10/L5 | call | 88.33ms | 88.46ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d8/L5 | call | 9.02ms | 9.03ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d5/L8 | call | 709.78us | 705.53us | 1.005 | [0.997, 1.014] | ~ (noise) |
| micro/interplin/dsg/equi/b1/d2/L16 | call | 7.60us | 7.64us | 0.997 | [0.984, 1.010] | ~ (noise) |
| micro/interplin/sg_vec/equi/b1/d8/L5/m4 | call | 193.52ms | 192.83ms | 1.004 | [1.000, 1.007] | faster |
| micro/interplin/dsg_vec/equi/b1/d8/L5/m4 | call | 32.18ms | 31.87ms | 1.008 | [0.998, 1.019] | ~ (noise) |
| micro/interplin/sg_vec/equi/b1/d2/L16/m4 | call | 25.03us | 25.08us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interplin/dsg_vec/equi/b1/d2/L16/m4 | call | 15.44us | 15.56us | 0.991 | [0.981, 1.001] | ~ (noise) |
| micro/expensive/quad_vec/sg/cc/b1/d7/L4/m4/c1us | call | 61.06ms | 61.12ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/expensive/quad_vec/dsg/cc/b1/d7/L4/m4/c1us | call | 22.28ms | 22.24ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d2/L20 | call | 2.188s | 2.204s | 0.922 | [0.804, 1.057] | ~ (noise) |
| micro/crosscall/quad_sg/call/cc/b0/d5/L10 | call | 2.258s | 2.251s | 1.008 | [0.987, 1.029] | ~ (noise) |
| micro/crosscall/quad_sg/call/equi/b1/d20/L4 | call | 106.68ms | 106.51ms | 1.009 | [0.984, 1.035] | ~ (noise) |
| micro/crosscall/quad_dsg/call/cc/b0/d5/L10 | call | 307.45ms | 301.77ms | 1.017 | [1.013, 1.022] | faster |
| micro/crosscall/quad_dsg/call/equi/b1/d15/L5 | call | 185.75ms | 185.32ms | 1.020 | [0.966, 1.077] | ~ (noise) |
| micro/crosscall/quad_dsg/call/equi/b0/d3/L14 | call | 121.26ms | 120.07ms | 1.010 | [1.005, 1.015] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d7/L4 | call | 105.25ms | 104.83ms | 1.004 | [1.000, 1.008] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d2/L12 | call | 5.30ms | 5.30ms | 1.005 | [0.989, 1.022] | ~ (noise) |
| micro/crosscall/interp_dsg/call/equi/b0/d3/L5 | call | 418.64us | 417.16us | 1.005 | [1.001, 1.009] | faster |
| micro/crosscall/interp_dsg/call/cc/b0/d10/L2 | call | 545.33ms | 545.64ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d2/L16 | call | 7.34us | 7.31us | 1.029 | [0.958, 1.105] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d10/L5 | call | 84.31ms | 84.19ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/crosscall/interplin_dsg/call/equi/b1/d5/L8 | call | 693.78us | 691.33us | 1.005 | [0.995, 1.015] | ~ (noise) |

Sum of medians (call, common cases): A = 8.888s, B = 8.878s, saved = 10.07ms (1.001x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.1%, 0.1%
Round durations (s): 90, 90, 91, 90, 92 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 454s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
