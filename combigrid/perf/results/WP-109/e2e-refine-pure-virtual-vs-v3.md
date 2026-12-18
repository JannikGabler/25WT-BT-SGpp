A/B `e2e`: A=`WP-109-staged` B=`WP-109-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 161.03ms | 162.16ms | 0.994 | [0.981, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.21us | 46.65us | 1.031 | [0.941, 1.129] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 157.69ms | 158.80ms | 0.993 | [0.981, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.41ms | 21.35ms | 1.012 | [0.981, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 93.18ms | 93.82ms | 0.997 | [0.989, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 43.79us | 42.53us | 0.957 | [0.822, 1.115] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 89.83ms | 90.02ms | 0.998 | [0.990, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.65ms | 4.65ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 79.27ms | 79.71ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 35.76us | 36.32us | 0.896 | [0.708, 1.133] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 77.92ms | 78.33ms | 0.997 | [0.990, 1.005] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.59ms | 10.61ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 250.43ms | 249.09ms | 0.997 | [0.987, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 48.54us | 48.26us | 1.074 | [0.934, 1.234] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 244.72ms | 243.67ms | 0.996 | [0.987, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.57ms | 35.51ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 336.71ms | 334.67ms | 1.012 | [0.970, 1.057] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 39.95us | 39.81us | 0.998 | [0.928, 1.074] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 334.62ms | 332.66ms | 1.013 | [0.970, 1.057] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 540.71us | 538.75us | 1.009 | [0.946, 1.076] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 68.87ms | 68.93ms | 0.958 | [0.853, 1.076] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 28.22us | 29.61us | 0.959 | [0.871, 1.056] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.63ms | 68.70ms | 0.958 | [0.852, 1.076] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.90ms | 2.91ms | 0.972 | [0.910, 1.038] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 173.62ms | 175.71ms | 0.977 | [0.947, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 38.83us | 39.53us | 0.944 | [0.878, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 143.66ms | 144.27ms | 0.974 | [0.932, 1.018] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.44ms | 8.62ms | 0.988 | [0.955, 1.022] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 124.65ms | 124.44ms | 0.982 | [0.931, 1.035] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 43.30us | 42.11us | 0.958 | [0.803, 1.144] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 121.98ms | 121.65ms | 0.981 | [0.929, 1.036] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.15ms | 3.17ms | 0.954 | [0.816, 1.116] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 57.80ms | 57.58ms | 1.003 | [0.978, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 85.42us | 88.70us | 0.930 | [0.856, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.44ms | 52.36ms | 1.001 | [0.971, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 241.30us | 227.12us | 1.049 | [0.959, 1.148] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.72ms | 161.59ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 28.14us | 27.59us | 0.987 | [0.909, 1.072] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.66ms | 161.53ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 98.76us | 101.34us | 0.943 | [0.819, 1.087] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.49ms | 107.56ms | 1.005 | [0.988, 1.022] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 29.96us | 30.03us | 1.047 | [0.814, 1.348] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.32ms | 107.38ms | 1.005 | [0.988, 1.022] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 614.25us | 596.58us | 1.027 | [0.857, 1.231] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 181.21ms | 184.34ms | 0.995 | [0.960, 1.032] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 38.62us | 40.44us | 0.914 | [0.762, 1.096] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 151.38ms | 152.64ms | 1.001 | [0.971, 1.032] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.28ms | 8.45ms | 0.989 | [0.957, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 235.62ms | 239.98ms | 0.958 | [0.873, 1.050] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 71.97ms | 72.79ms | 0.981 | [0.943, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 52.52us | 53.01us | 0.995 | [0.925, 1.070] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 158.25ms | 162.09ms | 0.947 | [0.842, 1.066] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.49ms | 21.76ms | 0.944 | [0.859, 1.037] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 212.56ms | 213.37ms | 0.973 | [0.935, 1.012] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.88ms | 41.83ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 38.97us | 39.46us | 1.001 | [0.919, 1.089] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 142.25ms | 143.24ms | 0.966 | [0.911, 1.024] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.78ms | 8.85ms | 0.981 | [0.944, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.84ms | 194.95ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.96ms | 32.95ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 28.08us | 28.56us | 0.979 | [0.914, 1.050] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.80ms | 161.88ms | 0.996 | [0.990, 1.002] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 118.66us | 120.61us | 0.987 | [0.908, 1.073] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 1.225s, B = 1.228s, saved = -3255281.0ns (0.997x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.214s, B = 1.220s, saved = -5632170.0ns (0.995x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.9 MiB | 33.9 MiB | 1.001 | 0.7% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 33.5 MiB | 33.6 MiB | 1.001 | 0.5% / 0.9% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.0 MiB | 22.0 MiB | 1.001 | 0.6% / 0.9% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.3 MiB | 46.2 MiB | 0.999 | 0.2% / 0.4% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.5 MiB | 1.003 | 0.5% / 1.2% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.4 MiB | 0.996 | 2.1% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.0 MiB | 194.4 MiB | 1.002 | 0.2% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 29.5 MiB | 29.5 MiB | 1.002 | 0.7% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 41.8 MiB | 0.998 | 1.5% / 1.3% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.0 MiB | 13.1 MiB | 1.010 | 1.4% / 1.9% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.2 MiB | 15.2 MiB | 1.004 | 2.4% / 1.5% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.5 MiB | 204.3 MiB | 0.999 | 0.2% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 46.9 MiB | 46.9 MiB | 1.001 | 0.4% / 0.3% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.9 MiB | 196.8 MiB | 1.000 | 0.3% / 0.1% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.2 MiB | 13.1 MiB | 0.995 | 2.9% / 2.3% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us` 13.0 MiB -> 13.1 MiB (1.010x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.7%, 0.2%, 0.1%
Round durations (s): 14, 14, 15, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 72s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
