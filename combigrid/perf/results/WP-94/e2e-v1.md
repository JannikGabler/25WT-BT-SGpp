A/B `e2e`: A=`WP-94-before` B=`WP-94-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| interp/sg/cc/b0/d2/L12/p64 | total | 83.33ms | 83.55ms | 1.002 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 82.98ms | 82.61ms | 1.004 | [0.985, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 261.00us | 325.25us | 0.683 | [0.324, 1.438] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.87ms | 166.60ms | 1.009 | [0.989, 1.030] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.68ms | 166.42ms | 1.009 | [0.989, 1.030] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 144.01us | 145.27us | 0.973 | [0.904, 1.048] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.118s | 1.103s | 1.014 | [1.006, 1.022] | faster |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.117s | 1.102s | 1.014 | [1.006, 1.022] | faster |
| interp/sg/cc/b0/d5/L6/p64 | generation | 163.22us | 168.53us | 0.968 | [0.772, 1.214] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 983.24ms | 969.00ms | 1.015 | [1.002, 1.028] | faster |
| interp/sg/cc/b0/d7/L4/p16 | operator | 983.06ms | 968.83ms | 1.015 | [1.002, 1.028] | faster |
| interp/sg/cc/b0/d7/L4/p16 | generation | 145.34us | 141.08us | 1.014 | [0.942, 1.092] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.623s | 1.615s | 1.007 | [1.001, 1.012] | faster |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.623s | 1.615s | 1.007 | [1.002, 1.012] | faster |
| interp/sg/cc/b0/d10/L2/p8 | generation | 93.10us | 94.91us | 0.924 | [0.787, 1.084] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.15ms | 22.33ms | 0.993 | [0.986, 0.999] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.04ms | 22.22ms | 0.993 | [0.986, 0.999] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 72.35us | 78.22us | 0.953 | [0.666, 1.363] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 107.87ms | 106.45ms | 1.010 | [0.997, 1.023] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.72ms | 106.32ms | 1.010 | [0.997, 1.023] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 93.10us | 82.48us | 1.097 | [0.852, 1.412] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.55ms | 7.50ms | 1.000 | [0.974, 1.028] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.44ms | 7.39ms | 1.001 | [0.975, 1.028] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 65.37us | 65.72us | 0.986 | [0.848, 1.148] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.41ms | 50.07ms | 0.977 | [0.893, 1.068] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 50.09ms | 49.74ms | 0.977 | [0.893, 1.069] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 179.35us | 179.28us | 1.001 | [0.953, 1.052] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.18ms | 42.11ms | 1.004 | [0.994, 1.015] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.97ms | 41.91ms | 1.004 | [0.994, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 127.81us | 126.55us | 1.032 | [0.912, 1.167] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 174.32ms | 173.78ms | 1.004 | [0.996, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.12ms | 173.59ms | 1.004 | [0.996, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 137.03us | 136.96us | 1.002 | [0.918, 1.095] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.43ms | 148.50ms | 0.998 | [0.988, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.27ms | 148.36ms | 0.998 | [0.988, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 124.46us | 115.66us | 1.087 | [1.044, 1.131] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | total | 391.21ms | 391.55ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 391.08ms | 391.45ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 88.56us | 72.63us | 1.198 | [1.063, 1.350] | faster |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.63ms | 6.64ms | 1.001 | [0.982, 1.021] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.53ms | 6.53ms | 1.001 | [0.982, 1.022] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 59.09us | 59.09us | 0.994 | [0.965, 1.024] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 108.67us | 101.97us | 1.054 | [0.919, 1.210] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.26ms | 502.98ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 503.15ms | 502.87ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 89.12us | 76.69us | 1.117 | [0.953, 1.309] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.87ms | 331.94ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.79ms | 331.87ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 54.76us | 55.73us | 0.986 | [0.814, 1.194] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 251.86ms | 252.08ms | 0.996 | [0.816, 1.215] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 251.64ms | 251.87ms | 0.996 | [0.820, 1.208] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 175.65us | 171.88us | 1.015 | [0.760, 1.356] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 96.54ms | 96.47ms | 1.005 | [0.996, 1.014] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.35ms | 96.28ms | 1.005 | [0.997, 1.013] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 150.30us | 148.48us | 1.024 | [0.944, 1.111] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.02ms | 72.17ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 71.89ms | 72.03ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 74.03us | 74.73us | 0.995 | [0.937, 1.057] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 4.926s, B = 4.885s, saved = 40.58ms (1.008x)
Sum of medians (total, common cases, group expensive/): A = 2.211s, B = 2.210s, saved = 277.51us (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 72.02ms, B = 72.17ms, saved = -149250.0ns (0.998x)
Result sanity (rel. error vs exact): worst growth in `interp/sg/cc/b0/d2/L12/p64`: A 1.90e-15 -> B 1.90e-15 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| interp/sg/cc/b0/d2/L12/p64 | 15.0 MiB | 14.6 MiB | 0.972 | 3.7% / 3.0% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.7 MiB | 12.9 MiB | 1.011 | 1.4% / 1.7% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.006 | 3.1% / 4.0% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.8 MiB | 0.998 | 2.0% / 1.4% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.9 MiB | 1.007 | 1.3% / 1.4% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.8 MiB | 0.992 | 2.0% / 1.1% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.8 MiB | 12.9 MiB | 1.006 | 1.8% / 1.9% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 0.998 | 1.7% / 2.3% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.7 MiB | 15.9 MiB | 1.009 | 3.0% / 5.6% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.000 | 2.5% / 0.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.0 MiB | 1.002 | 1.7% / 1.3% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.9 MiB | 13.0 MiB | 1.003 | 1.6% / 2.1% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.9 MiB | 1.004 | 1.9% / 1.0% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 0.999 | 2.0% / 2.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 0.997 | 0.7% / 2.4% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.9 MiB | 12.9 MiB | 0.999 | 3.5% / 0.8% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.8 MiB | 12.9 MiB | 1.009 | 1.6% / 1.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.8 MiB | 12.8 MiB | 0.999 | 2.2% / 2.1% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 13.0 MiB | 1.008 | 2.0% / 1.1% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.2 MiB | 14.0 MiB | 0.988 | 5.3% / 3.3% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `interp/sg/cc/b0/d3/L9/p64` 12.7 MiB -> 12.9 MiB (1.011x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 33, 33, 33, 33, 33 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 166s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
