A/B `e2e`: A=`WP-144-before` B=`WP-144-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 158.88ms | 158.27ms | 1.004 | [0.995, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 44.28us | 44.42us | 0.923 | [0.760, 1.122] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 156.05ms | 155.15ms | 1.005 | [0.996, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.32ms | 21.33ms | 1.009 | [0.988, 1.030] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 95.58ms | 95.71ms | 0.991 | [0.971, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 41.07us | 40.65us | 0.995 | [0.970, 1.022] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 91.90ms | 92.02ms | 0.991 | [0.970, 1.013] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.68ms | 4.64ms | 1.009 | [1.001, 1.017] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 80.03ms | 79.97ms | 1.006 | [0.990, 1.023] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 33.80us | 33.17us | 1.012 | [0.978, 1.047] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.52ms | 78.45ms | 1.006 | [0.991, 1.023] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.65ms | 10.59ms | 1.004 | [0.984, 1.025] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 253.27ms | 251.43ms | 1.005 | [0.994, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 46.37us | 45.19us | 1.024 | [0.958, 1.095] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 247.66ms | 245.99ms | 1.005 | [0.993, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.98ms | 35.57ms | 1.030 | [0.966, 1.097] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.42ms | 336.08ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 32.90us | 34.78us | 0.982 | [0.937, 1.029] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.74ms | 333.41ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 547.90us | 536.87us | 1.028 | [0.983, 1.075] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.05ms | 69.18ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 28.56us | 26.12us | 1.156 | [0.924, 1.445] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 68.80ms | 68.95ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.95ms | 2.97ms | 1.001 | [0.985, 1.018] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 172.06ms | 171.73ms | 1.005 | [0.982, 1.030] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 35.76us | 37.30us | 1.002 | [0.898, 1.118] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 141.69ms | 142.14ms | 1.003 | [0.980, 1.027] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.65ms | 8.41ms | 1.041 | [0.981, 1.103] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 126.58ms | 126.28ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 40.02us | 41.14us | 0.968 | [0.949, 0.987] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.12ms | 123.27ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.15ms | 3.13ms | 1.005 | [0.997, 1.013] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.01ms | 57.86ms | 1.003 | [0.970, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 82.69us | 82.06us | 0.983 | [0.911, 1.060] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.71ms | 52.62ms | 1.000 | [0.969, 1.031] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 225.17us | 225.86us | 0.987 | [0.871, 1.118] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.36ms | 161.26ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 24.23us | 23.96us | 0.999 | [0.949, 1.052] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.31ms | 161.21ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 66.98us | 65.37us | 1.054 | [0.915, 1.214] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.28ms | 107.42ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 27.66us | 27.45us | 1.011 | [0.957, 1.068] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.14ms | 107.26ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 604.96us | 576.54us | 0.998 | [0.814, 1.223] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 182.38ms | 183.31ms | 0.982 | [0.939, 1.027] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.81us | 37.30us | 0.985 | [0.838, 1.158] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 151.76ms | 151.40ms | 0.981 | [0.934, 1.030] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.44ms | 8.39ms | 1.034 | [0.949, 1.127] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | total | 169.07ms | 169.33ms | 1.003 | [0.888, 1.132] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | operator | 22.22ms | 22.26ms | 0.983 | [0.902, 1.070] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | generation | 39.95us | 42.60us | 0.949 | [0.880, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | refine | 143.82ms | 144.07ms | 1.005 | [0.883, 1.145] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | update | 15.54ms | 15.47ms | 1.013 | [0.987, 1.041] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | total | 183.53ms | 185.28ms | 1.086 | [0.852, 1.385] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | operator | 21.84ms | 21.58ms | 1.045 | [0.897, 1.217] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | generation | 39.74us | 38.55us | 1.041 | [0.924, 1.172] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | refine | 135.65ms | 135.83ms | 1.103 | [0.824, 1.477] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | update | 6.28ms | 6.18ms | 1.246 | [0.666, 2.332] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 241.40ms | 239.58ms | 1.015 | [0.983, 1.048] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.87ms | 72.47ms | 1.005 | [0.989, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 50.15us | 49.66us | 1.008 | [0.937, 1.084] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 162.61ms | 161.84ms | 1.019 | [0.976, 1.064] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.47ms | 21.47ms | 1.003 | [0.992, 1.013] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 211.30ms | 209.48ms | 0.999 | [0.967, 1.033] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.79ms | 41.75ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 37.30us | 36.18us | 1.040 | [0.955, 1.132] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 141.90ms | 139.58ms | 1.000 | [0.970, 1.032] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.89ms | 8.80ms | 1.061 | [0.924, 1.219] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.54ms | 194.57ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.89ms | 32.87ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 26.26us | 27.66us | 0.924 | [0.798, 1.069] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.49ms | 161.62ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 126.83us | 127.67us | 0.983 | [0.893, 1.081] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 1.403s, B = 1.400s, saved = 3.14ms (1.002x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.397s, B = 1.397s, saved = -133257.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 30.7 MiB | 30.8 MiB | 1.003 | 0.5% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.002 | 0.1% / 0.4% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 22.2 MiB | 1.002 | 1.0% / 0.9% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.3 MiB | 46.4 MiB | 1.001 | 0.5% / 0.7% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.6 MiB | 1.002 | 0.4% / 0.8% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.5 MiB | 1.002 | 0.6% / 1.2% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.0 MiB | 194.3 MiB | 1.001 | 0.3% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 31.3 MiB | 1.005 | 0.4% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 42.3 MiB | 1.008 | 0.7% / 1.8% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.0 MiB | 12.9 MiB | 0.990 | 3.6% / 3.8% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.2 MiB | 15.2 MiB | 1.000 | 2.5% / 1.5% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.5 MiB | 1.000 | 0.1% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | 31.8 MiB | 31.8 MiB | 1.001 | 0.5% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | 166.3 MiB | 165.9 MiB | 0.997 | 0.5% / 0.7% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 48.2 MiB | 48.2 MiB | 0.999 | 0.1% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.9 MiB | 196.9 MiB | 1.000 | 0.3% / 0.1% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.1 MiB | 13.1 MiB | 1.004 | 1.3% / 1.9% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached` 41.9 MiB -> 42.3 MiB (1.008x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.4%, 0.1%, 0.2%
Round durations (s): 16, 16, 16, 16, 16 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 81s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
