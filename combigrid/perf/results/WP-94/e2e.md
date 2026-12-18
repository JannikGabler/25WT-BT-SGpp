A/B `e2e`: A=`WP-94-before` B=`WP-94-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| interp/sg/cc/b0/d2/L12/p64 | total | 83.63ms | 82.88ms | 1.008 | [0.989, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.30ms | 82.48ms | 1.008 | [0.990, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 260.09us | 286.21us | 0.861 | [0.760, 0.975] | SLOWER |
| interp/sg/cc/b0/d3/L9/p64 | total | 169.01ms | 166.93ms | 1.019 | [0.968, 1.074] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 168.82ms | 166.75ms | 1.019 | [0.968, 1.074] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 145.69us | 145.97us | 1.018 | [0.946, 1.096] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.119s | 1.105s | 1.014 | [1.009, 1.020] | faster |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.119s | 1.105s | 1.014 | [1.009, 1.020] | faster |
| interp/sg/cc/b0/d5/L6/p64 | generation | 168.60us | 175.37us | 1.006 | [0.802, 1.261] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 990.38ms | 969.26ms | 1.031 | [0.979, 1.086] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 990.20ms | 969.08ms | 1.031 | [0.979, 1.086] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 141.29us | 142.20us | 0.998 | [0.921, 1.081] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.623s | 1.616s | 1.009 | [0.992, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.623s | 1.616s | 1.009 | [0.992, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 107.97us | 95.89us | 1.072 | [0.934, 1.230] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.19ms | 22.28ms | 0.992 | [0.961, 1.023] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.09ms | 22.18ms | 0.992 | [0.961, 1.023] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 71.52us | 73.40us | 0.953 | [0.666, 1.364] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 107.85ms | 106.60ms | 1.011 | [0.998, 1.024] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 107.72ms | 106.47ms | 1.011 | [0.998, 1.024] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 81.71us | 81.57us | 0.972 | [0.755, 1.251] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.50ms | 7.55ms | 1.004 | [0.927, 1.088] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.40ms | 7.43ms | 1.005 | [0.926, 1.091] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 64.88us | 67.05us | 0.920 | [0.791, 1.071] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.49ms | 50.19ms | 1.017 | [0.980, 1.055] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 50.19ms | 49.86ms | 1.017 | [0.980, 1.055] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 185.15us | 179.28us | 1.050 | [0.967, 1.141] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.26ms | 42.15ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.03ms | 41.95ms | 0.999 | [0.991, 1.007] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 128.16us | 126.41us | 1.009 | [0.916, 1.111] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 174.76ms | 175.33ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.54ms | 175.14ms | 0.997 | [0.988, 1.006] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 138.42us | 137.45us | 1.148 | [0.757, 1.742] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.34ms | 148.41ms | 1.005 | [0.990, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.18ms | 148.26ms | 1.005 | [0.990, 1.021] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 123.34us | 116.63us | 1.075 | [0.953, 1.213] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 392.02ms | 391.72ms | 0.998 | [0.982, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 391.91ms | 391.62ms | 0.998 | [0.982, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 82.90us | 74.52us | 1.083 | [0.913, 1.284] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.68ms | 6.66ms | 1.035 | [0.942, 1.138] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.58ms | 6.57ms | 1.036 | [0.941, 1.140] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 58.67us | 59.92us | 0.990 | [0.951, 1.030] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.000 | [0.987, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.987, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 108.25us | 100.22us | 1.031 | [0.911, 1.165] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.03ms | 502.83ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.90ms | 502.73ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 86.53us | 79.41us | 1.117 | [1.026, 1.215] | faster |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.94ms | 331.74ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.86ms | 331.64ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 57.76us | 55.66us | 0.960 | [0.793, 1.162] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 251.99ms | 251.89ms | 1.000 | [0.819, 1.220] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 251.78ms | 251.67ms | 1.000 | [0.824, 1.213] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 164.89us | 174.04us | 0.969 | [0.726, 1.295] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 96.46ms | 96.36ms | 0.999 | [0.991, 1.008] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.27ms | 96.18ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 150.02us | 149.67us | 0.985 | [0.908, 1.068] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.14ms | 72.22ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.01ms | 72.08ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 75.71us | 74.52us | 0.998 | [0.940, 1.060] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 4.938s, B = 4.891s, saved = 46.76ms (1.010x)
Sum of medians (total, common cases, group expensive/): A = 2.211s, B = 2.210s, saved = 752.12us (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 72.14ms, B = 72.22ms, saved = -76546.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `interp/sg/cc/b0/d2/L12/p64`: A 1.90e-15 -> B 1.90e-15 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| interp/sg/cc/b0/d2/L12/p64 | 15.0 MiB | 14.4 MiB | 0.959 | 2.4% / 4.5% | MEM- |
| interp/sg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.9 MiB | 1.009 | 1.8% / 2.5% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.9 MiB | 1.018 | 1.5% / 1.6% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.8 MiB | 12.9 MiB | 1.013 | 2.4% / 1.4% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 0.998 | 3.3% / 2.8% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.8 MiB | 12.9 MiB | 1.004 | 1.4% / 2.2% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.8 MiB | 12.9 MiB | 1.009 | 2.1% / 3.6% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 1.003 | 2.3% / 2.7% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.2 MiB | 15.9 MiB | 0.976 | 2.5% / 3.7% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.004 | 1.8% / 2.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.0 MiB | 1.000 | 1.5% / 0.8% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 13.0 MiB | 0.998 | 1.3% / 2.1% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.9 MiB | 1.006 | 0.7% / 1.8% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 1.002 | 3.0% / 1.8% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.9 MiB | 1.005 | 1.0% / 2.4% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.8 MiB | 12.8 MiB | 1.003 | 2.8% / 2.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 13.0 MiB | 12.7 MiB | 0.982 | 2.3% / 2.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.8 MiB | 12.9 MiB | 1.007 | 2.4% / 1.5% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 13.0 MiB | 1.008 | 1.4% / 2.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 14.0 MiB | 14.1 MiB | 1.006 | 4.2% / 6.3% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `interp/sg/cc/b0/d5/L6/p64` 12.7 MiB -> 12.9 MiB (1.018x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.9%, 0.2%, 0.2%
Round durations (s): 33, 33, 34, 33, 33 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 167s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
