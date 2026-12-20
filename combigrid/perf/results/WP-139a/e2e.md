A/B `e2e`: A=`WP-139a-before` B=`WP-139a-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| interp/sg/cc/b0/d2/L12/p64 | total | 83.03ms | 83.02ms | 1.005 | [0.986, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 82.71ms | 82.68ms | 1.005 | [0.987, 1.024] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 279.64us | 325.81us | 0.997 | [0.746, 1.332] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.76ms | 167.04ms | 0.996 | [0.976, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.57ms | 166.85ms | 0.996 | [0.976, 1.017] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 146.81us | 148.48us | 0.993 | [0.922, 1.069] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.103s | 1.103s | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.103s | 1.103s | 1.002 | [0.997, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 171.88us | 169.15us | 0.975 | [0.777, 1.223] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 969.63ms | 969.70ms | 0.998 | [0.985, 1.011] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 969.46ms | 969.51ms | 0.998 | [0.985, 1.011] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 147.85us | 139.54us | 1.027 | [0.969, 1.088] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.611s | 1.616s | 1.000 | [0.993, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.611s | 1.616s | 1.000 | [0.993, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 84.02us | 89.26us | 0.969 | [0.860, 1.092] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 12.57ms | 12.66ms | 0.994 | [0.979, 1.010] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 12.47ms | 12.54ms | 0.995 | [0.980, 1.010] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 75.71us | 79.48us | 0.950 | [0.664, 1.359] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 104.40ms | 104.37ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 104.29ms | 104.25ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 71.80us | 71.17us | 1.044 | [0.811, 1.343] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 5.43ms | 5.41ms | 1.050 | [0.889, 1.240] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 5.34ms | 5.31ms | 1.052 | [0.889, 1.245] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 57.76us | 62.79us | 0.906 | [0.778, 1.054] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.23ms | 50.09ms | 1.000 | [0.991, 1.009] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 49.87ms | 49.76ms | 1.000 | [0.991, 1.009] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 192.27us | 179.98us | 1.024 | [0.930, 1.128] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.15ms | 42.27ms | 0.992 | [0.973, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.95ms | 42.08ms | 0.992 | [0.973, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 124.46us | 125.37us | 1.025 | [0.968, 1.085] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 174.38ms | 174.95ms | 0.999 | [0.984, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.19ms | 174.76ms | 0.999 | [0.984, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 133.47us | 132.91us | 1.025 | [0.973, 1.081] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 148.64ms | 148.47ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 148.50ms | 148.31ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 112.58us | 110.28us | 1.049 | [1.001, 1.100] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | total | 391.60ms | 390.97ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 391.49ms | 390.87ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 69.14us | 68.23us | 1.015 | [0.841, 1.224] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 2.68ms | 2.70ms | 0.991 | [0.980, 1.003] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 2.58ms | 2.61ms | 0.991 | [0.979, 1.003] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 57.62us | 58.18us | 0.988 | [0.978, 0.998] | SLOWER |

Sum of medians (total, common cases): A = 4.866s, B = 4.871s, saved = -4850860.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `interp/sg/cc/b0/d2/L12/p64`: A 1.90e-15 -> B 1.90e-15 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| interp/sg/cc/b0/d2/L12/p64 | 14.5 MiB | 14.3 MiB | 0.989 | 3.2% / 4.7% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.9 MiB | 1.010 | 1.7% / 1.4% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.8 MiB | 12.9 MiB | 1.009 | 1.9% / 0.5% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.9 MiB | 1.003 | 3.7% / 3.3% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 1.005 | 1.5% / 1.7% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.8 MiB | 12.9 MiB | 1.004 | 2.7% / 1.7% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.8 MiB | 12.9 MiB | 1.007 | 4.4% / 0.5% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.9 MiB | 1.003 | 1.0% / 0.9% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 15.8 MiB | 0.988 | 4.3% / 1.9% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.0 MiB | 0.993 | 1.3% / 2.5% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 1.002 | 2.1% / 1.9% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 12.9 MiB | 0.997 | 1.4% / 2.4% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.9 MiB | 0.997 | 1.5% / 1.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.9 MiB | 1.005 | 1.5% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `interp/sg/cc/b0/d3/L9/p64` 12.8 MiB -> 12.9 MiB (1.010x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 23, 23, 23, 23, 23 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 114s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
