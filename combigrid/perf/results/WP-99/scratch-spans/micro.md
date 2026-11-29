A/B `micro`: A=`WP-99-scratch-A` B=`WP-99-scratch-B`, 1 thread(s), 8 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/process_tg/equi/b0/d2/L16 | call | 5.85ms | 5.87ms | 0.996 | [0.991, 1.001] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d5/L10 | call | 2.99ms | 2.98ms | 1.001 | [0.995, 1.008] | ~ (noise) |
| micro/quad/process_tg/equi/b0/d10/L4 | call | 13.89ms | 14.02ms | 0.990 | [0.983, 0.998] | SLOWER |
| micro/quad/process_tg/cc/b0/d2/L16 | call | 5.86ms | 5.86ms | 1.011 | [0.980, 1.042] | ~ (noise) |
| micro/quad/process_tg/cc/b0/d10/L4 | call | 13.90ms | 14.04ms | 0.991 | [0.989, 0.994] | SLOWER |
| micro/quad/process_all_tgs/equi/b1/d20/L4 | call | 106.84ms | 106.93ms | 0.996 | [0.989, 1.004] | ~ (noise) |
| micro/quad/process_all_tgs/cc/b1/d10/L5 | call | 44.14ms | 43.77ms | 1.015 | [0.995, 1.036] | ~ (noise) |
| micro/quad/operator/cc/b0/d2/L16 | call | 111.23ms | 111.41ms | 0.999 | [0.996, 1.001] | ~ (noise) |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.86ms | 100.02ms | 1.002 | [0.991, 1.013] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.02ms | 43.79ms | 1.017 | [0.994, 1.040] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.60ms | 106.80ms | 0.998 | [0.991, 1.004] | ~ (noise) |
| micro/dsg/operator/equi/b0/d3/L12 | call | 25.48ms | 25.81ms | 0.986 | [0.983, 0.988] | SLOWER |
| micro/dsg/operator/equi/b0/d5/L8 | call | 50.47ms | 50.84ms | 0.992 | [0.990, 0.995] | SLOWER |
| micro/dsg/operator/equi/b1/d15/L4 | call | 20.63ms | 20.57ms | 1.005 | [0.998, 1.013] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 155.87ms | 155.87ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.41ms | 3.42ms | 1.020 | [0.965, 1.079] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.31ms | 3.32ms | 0.996 | [0.994, 0.999] | SLOWER |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.76ms | 4.72ms | 0.999 | [0.978, 1.020] | ~ (noise) |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.74ms | 4.70ms | 1.007 | [1.004, 1.010] | faster |
| micro/dsg/process_delta_tg/equi/b0/d5/L12 | call | 7.46ms | 7.59ms | 0.979 | [0.964, 0.993] | SLOWER |
| micro/dsg/process_delta_tg/equi/b0/d10/L7 | call | 64.92ms | 66.12ms | 0.987 | [0.975, 1.000] | SLOWER |
| micro/dsg/process_delta_tg/equi/b1/d20/L6 | call | 124.09us | 124.78us | 0.997 | [0.976, 1.019] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d20/L6/s256 | call | 54.78ms | 54.83ms | 1.002 | [0.983, 1.021] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b1/d15/L7/s128 | call | 91.26ms | 91.07ms | 1.006 | [0.994, 1.018] | ~ (noise) |
| micro/dsg/process_delta_tgs/equi/b0/d10/L6/s64 | call | 286.88ms | 289.71ms | 0.992 | [0.986, 0.998] | SLOWER |
| micro/dsg/process_delta_tgs/equi/b0/d10/L7/s256 | call | 226.52ms | 227.95ms | 1.008 | [0.969, 1.049] | ~ (noise) |
| micro/dsg/row_loop/equi/b0/d10/L7/s256 | call | 129.22ms | 173.12ms | 0.778 | [0.709, 0.855] | SLOWER |
| micro/dsg/row_loop/equi/b0/d7/L10/s64 | call | 89.75ms | 94.30ms | 0.976 | [0.920, 1.036] | ~ (noise) |
| micro/dsg/row_loop/cc/b0/d7/L10/s64 | call | 103.80ms | 99.90ms | 0.993 | [0.909, 1.085] | ~ (noise) |
| micro/dsg/row_loop/equi/b1/d20/L6/s256 | call | 30.99ms | 37.76ms | 0.867 | [0.812, 0.926] | SLOWER |
| micro/interp/global_tg/cc/b0/d5/L6 | call | 910.52us | 907.12us | 1.004 | [0.996, 1.013] | ~ (noise) |
| micro/interp/global_tg/cheb1/b0/d5/L4 | call | 243.66us | 242.16us | 1.006 | [0.992, 1.020] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d10/L2 | call | 39.37ms | 39.18ms | 1.003 | [0.997, 1.010] | ~ (noise) |
| micro/interp/global_tg/cc/b0/d2/L12 | call | 924.23us | 912.45us | 1.015 | [1.008, 1.022] | faster |
| micro/interp/global_tg/equi/b0/d3/L5 | call | 69.60us | 69.04us | 1.008 | [1.006, 1.011] | faster |

Sum of medians (call, common cases): A = 1.951s, B = 2.009s, saved = -57439210.3ns (0.971x)
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.4%, 0.2%, 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 25, 25, 25, 25, 25, 25, 26, 26 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 203s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
