A/B `e2e`: A=`WP-44-before` B=`WP-44-part1`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.79ms | 84.26ms | 1.022 | [0.996, 1.050] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.66ms | 81.60ms | 1.012 | [0.983, 1.042] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 648.68us | 642.12us | 1.790 | [0.699, 4.583] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 205.36ms | 197.86ms | 1.033 | [1.017, 1.048] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 204.46ms | 196.98ms | 1.033 | [1.019, 1.048] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 527.51us | 527.65us | 0.878 | [0.612, 1.259] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.199s | 1.143s | 1.047 | [1.025, 1.069] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.196s | 1.141s | 1.045 | [1.026, 1.064] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.46ms | 1.14ms | 1.804 | [0.593, 5.485] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.559s | 5.396s | 1.030 | [1.024, 1.036] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.557s | 5.392s | 1.030 | [1.024, 1.036] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.17ms | 1.19ms | 0.856 | [0.500, 1.466] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.194s | 1.166s | 1.023 | [1.017, 1.029] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.178s | 1.152s | 1.024 | [1.019, 1.029] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.91ms | 6.16ms | 0.949 | [0.716, 1.259] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.158s | 1.140s | 1.015 | [1.007, 1.023] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.129s | 1.113s | 1.015 | [1.007, 1.022] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.68ms | 13.36ms | 1.009 | [0.870, 1.171] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 251.08ms | 240.26ms | 1.036 | [1.025, 1.047] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 249.97ms | 239.20ms | 1.036 | [1.025, 1.047] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 680.04us | 693.94us | 0.992 | [0.923, 1.066] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.493s | 1.460s | 1.025 | [1.016, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.492s | 1.458s | 1.025 | [1.016, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.11ms | 1.36ms | 0.943 | [0.755, 1.178] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 7.086s | 6.934s | 1.022 | [1.016, 1.028] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 7.083s | 6.932s | 1.023 | [1.018, 1.027] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.20ms | 1.71ms | 0.688 | [0.332, 1.425] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.77ms | 51.50ms | 1.018 | [0.972, 1.065] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.38ms | 51.09ms | 1.018 | [0.972, 1.065] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 260.51us | 275.59us | 0.992 | [0.920, 1.069] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 45.07ms | 42.72ms | 1.092 | [0.740, 1.611] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.37ms | 42.51ms | 1.083 | [0.721, 1.627] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 131.51us | 130.53us | 1.692 | [0.376, 7.619] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 197.45ms | 177.72ms | 1.041 | [0.894, 1.213] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 197.25ms | 177.53ms | 1.041 | [0.894, 1.213] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 136.26us | 139.40us | 0.988 | [0.934, 1.046] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.66ms | 154.86ms | 0.999 | [0.917, 1.089] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.49ms | 154.69ms | 0.999 | [0.917, 1.089] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 126.20us | 125.92us | 1.029 | [0.955, 1.109] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 396.03ms | 397.75ms | 1.001 | [0.941, 1.064] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 395.92ms | 397.63ms | 1.001 | [0.941, 1.064] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 77.87us | 78.92us | 0.959 | [0.887, 1.036] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.68ms | 6.66ms | 1.035 | [0.521, 2.055] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.57ms | 6.56ms | 1.035 | [0.517, 2.071] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 61.60us | 61.53us | 1.023 | [0.946, 1.107] | ~ (noise) |

Sum of medians (total, common cases): A = 19.080s, B = 18.592s, saved = 488.29ms (1.026x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 44.7 MiB | 45.6 MiB | 1.021 | 3.1% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.5 MiB | 19.7 MiB | 1.010 | 1.2% / 2.5% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.5 MiB | 28.9 MiB | 0.981 | 5.8% / 3.9% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.3 MiB | 28.1 MiB | 1.028 | 7.9% / 3.3% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.6 MiB | 50.6 MiB | 0.999 | 0.6% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.2 MiB | 81.1 MiB | 0.998 | 0.5% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.5 MiB | 19.5 MiB | 0.999 | 2.4% / 3.7% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.7 MiB | 29.0 MiB | 0.978 | 4.0% / 6.2% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.6 MiB | 28.3 MiB | 1.023 | 3.5% / 6.2% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.9 MiB | 16.0 MiB | 1.003 | 4.1% / 3.1% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.005 | 1.1% / 1.7% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 0.997 | 2.6% / 1.8% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.1 MiB | 12.9 MiB | 0.986 | 3.2% / 1.9% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 1.003 | 2.4% / 2.3% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 12.8 MiB | 0.994 | 1.4% / 1.3% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `quad/dsg/equi-exp/b0/d10/L7` 27.3 MiB -> 28.1 MiB (1.028x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.6%, 0.8%, 0.4%, 0.5%, 0.5%
Round durations (s): 79, 79, 79, 79, 79 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 394s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
