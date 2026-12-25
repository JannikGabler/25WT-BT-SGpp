A/B `e2e`: A=`WP-129-before` B=`WP-129-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 157.67ms | 158.43ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 43.86us | 45.12us | 0.986 | [0.900, 1.080] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 154.85ms | 155.68ms | 0.996 | [0.988, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.26ms | 21.68ms | 0.982 | [0.965, 0.999] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 95.97ms | 95.85ms | 0.999 | [0.992, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 41.41us | 40.02us | 1.140 | [0.917, 1.417] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 92.28ms | 92.13ms | 0.999 | [0.992, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.63ms | 4.65ms | 0.992 | [0.988, 0.997] | SLOWER |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 80.12ms | 79.88ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 32.48us | 32.41us | 1.000 | [0.938, 1.065] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.65ms | 78.35ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.57ms | 10.62ms | 0.994 | [0.989, 1.000] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 249.44ms | 249.82ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 45.47us | 44.77us | 1.011 | [0.949, 1.077] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 243.91ms | 244.28ms | 0.996 | [0.987, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.40ms | 35.51ms | 0.996 | [0.986, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.18ms | 335.07ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 32.48us | 32.90us | 0.983 | [0.938, 1.030] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.49ms | 332.40ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 547.76us | 544.97us | 1.001 | [0.957, 1.046] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.29ms | 69.28ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 26.19us | 25.77us | 0.993 | [0.926, 1.063] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.05ms | 69.02ms | 0.998 | [0.990, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.94ms | 2.97ms | 0.992 | [0.975, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 173.88ms | 173.13ms | 1.005 | [0.981, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 38.48us | 36.74us | 1.034 | [0.921, 1.161] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 142.91ms | 142.16ms | 1.005 | [0.981, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.59ms | 8.57ms | 0.999 | [0.973, 1.025] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 126.25ms | 126.31ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 39.53us | 40.02us | 0.978 | [0.950, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.17ms | 123.24ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.14ms | 3.15ms | 0.996 | [0.989, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 57.94ms | 57.85ms | 1.002 | [0.977, 1.027] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 81.02us | 81.09us | 0.993 | [0.955, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.56ms | 52.43ms | 1.001 | [0.970, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 226.70us | 226.15us | 0.992 | [0.883, 1.114] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.40ms | 161.44ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 24.30us | 24.23us | 1.000 | [0.912, 1.096] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.35ms | 161.39ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 67.19us | 66.07us | 1.020 | [0.885, 1.174] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.25ms | 107.25ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 26.68us | 26.61us | 0.984 | [0.895, 1.082] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.11ms | 107.11ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 584.01us | 596.58us | 0.963 | [0.874, 1.061] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 184.41ms | 183.78ms | 1.004 | [0.988, 1.020] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.65us | 36.74us | 1.022 | [0.869, 1.201] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 152.60ms | 152.08ms | 1.001 | [0.984, 1.019] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.43ms | 8.46ms | 1.004 | [0.974, 1.035] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | total | 168.27ms | 168.81ms | 1.005 | [0.987, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | operator | 22.20ms | 22.25ms | 0.996 | [0.984, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | generation | 41.07us | 40.65us | 1.005 | [0.932, 1.083] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | refine | 143.03ms | 143.54ms | 1.006 | [0.985, 1.027] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | update | 15.42ms | 15.46ms | 1.053 | [0.910, 1.218] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | total | 184.54ms | 183.75ms | 1.003 | [0.980, 1.027] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | operator | 21.65ms | 21.78ms | 0.988 | [0.948, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | generation | 38.55us | 39.11us | 0.910 | [0.755, 1.096] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | refine | 136.68ms | 136.53ms | 1.007 | [0.987, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | update | 6.20ms | 6.23ms | 1.013 | [0.908, 1.130] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 241.29ms | 240.67ms | 1.002 | [0.981, 1.024] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 73.23ms | 72.54ms | 1.005 | [0.989, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 51.26us | 51.61us | 0.950 | [0.835, 1.082] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 161.91ms | 161.89ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.37ms | 21.52ms | 0.993 | [0.986, 1.000] | SLOWER |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 213.07ms | 212.68ms | 1.002 | [0.969, 1.035] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.85ms | 41.84ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 36.67us | 37.78us | 0.892 | [0.712, 1.118] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 141.52ms | 141.43ms | 1.002 | [0.972, 1.034] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.80ms | 8.85ms | 1.051 | [0.919, 1.202] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.55ms | 194.77ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.93ms | 32.94ms | 0.988 | [0.956, 1.020] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 25.70us | 23.40us | 1.036 | [0.960, 1.119] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.53ms | 161.70ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 122.78us | 124.60us | 0.973 | [0.884, 1.071] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 1.397s, B = 1.398s, saved = -585685.0ns (1.000x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.403s, B = 1.401s, saved = 2.34ms (1.002x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 30.8 MiB | 30.8 MiB | 0.999 | 0.8% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 35.4 MiB | 1.000 | 0.4% / 0.4% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.3 MiB | 22.3 MiB | 0.999 | 0.9% / 1.3% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.4 MiB | 46.4 MiB | 0.999 | 0.2% / 0.5% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.6 MiB | 38.6 MiB | 1.000 | 0.3% / 0.2% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.6 MiB | 1.003 | 1.6% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.1 MiB | 194.2 MiB | 1.001 | 0.3% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.3 MiB | 0.999 | 0.6% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.0 MiB | 42.0 MiB | 1.000 | 1.1% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.1 MiB | 13.0 MiB | 0.993 | 1.9% / 3.4% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.2 MiB | 15.3 MiB | 1.004 | 3.2% / 2.8% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.4 MiB | 1.000 | 0.3% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | 31.8 MiB | 31.9 MiB | 1.002 | 0.5% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | 166.7 MiB | 166.4 MiB | 0.998 | 0.7% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 48.2 MiB | 48.3 MiB | 1.001 | 0.6% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.9 MiB | 196.9 MiB | 1.000 | 0.3% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.3 MiB | 13.1 MiB | 0.990 | 1.1% / 2.6% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 15.2 MiB -> 15.3 MiB (1.004x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 16, 16, 16, 16, 16 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 81s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
