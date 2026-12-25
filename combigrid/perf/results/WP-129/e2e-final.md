A/B `e2e`: A=`WP-129-before` B=`WP-129-final`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 157.74ms | 157.70ms | 1.002 | [0.988, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 44.35us | 44.63us | 1.002 | [0.914, 1.097] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 154.96ms | 154.93ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.27ms | 21.44ms | 0.995 | [0.988, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 95.88ms | 95.52ms | 1.006 | [0.999, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 40.02us | 40.30us | 0.991 | [0.965, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 92.26ms | 91.82ms | 1.007 | [0.999, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.62ms | 4.66ms | 0.990 | [0.973, 1.007] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 80.63ms | 79.99ms | 1.006 | [0.998, 1.014] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 33.31us | 33.87us | 0.913 | [0.710, 1.175] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 79.08ms | 78.47ms | 1.006 | [0.998, 1.014] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.57ms | 10.63ms | 0.996 | [0.988, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 250.85ms | 249.27ms | 0.997 | [0.981, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 45.54us | 46.58us | 0.922 | [0.737, 1.155] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 245.02ms | 243.73ms | 0.997 | [0.981, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.37ms | 35.65ms | 0.989 | [0.968, 1.011] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.09ms | 335.49ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 34.36us | 34.99us | 1.055 | [0.812, 1.369] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.37ms | 332.71ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 541.76us | 548.18us | 0.982 | [0.933, 1.032] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.25ms | 69.03ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 26.19us | 26.68us | 0.973 | [0.927, 1.021] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.02ms | 68.79ms | 1.002 | [0.995, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.96ms | 2.97ms | 0.996 | [0.977, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 176.76ms | 172.26ms | 1.019 | [0.995, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 35.76us | 37.09us | 1.017 | [0.817, 1.266] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 145.19ms | 142.38ms | 1.016 | [0.992, 1.040] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.59ms | 8.43ms | 1.035 | [0.990, 1.082] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 126.15ms | 126.27ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 39.53us | 40.44us | 0.971 | [0.936, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.09ms | 123.19ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.13ms | 3.15ms | 1.006 | [0.963, 1.052] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 57.69ms | 57.42ms | 1.015 | [0.986, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 81.43us | 81.16us | 1.003 | [0.965, 1.043] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.35ms | 52.05ms | 1.017 | [0.986, 1.050] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 236.55us | 226.63us | 1.049 | [1.012, 1.088] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.29ms | 161.59ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 24.79us | 23.82us | 0.916 | [0.690, 1.217] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.24ms | 161.53ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 68.65us | 69.70us | 0.970 | [0.843, 1.118] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.39ms | 107.32ms | 0.998 | [0.988, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 26.26us | 27.24us | 0.962 | [0.910, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.20ms | 107.20ms | 0.998 | [0.987, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 609.92us | 557.19us | 1.110 | [1.014, 1.216] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 183.69ms | 184.04ms | 0.999 | [0.984, 1.015] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.57us | 36.81us | 1.017 | [0.865, 1.195] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 152.08ms | 152.13ms | 1.000 | [0.982, 1.017] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.40ms | 8.44ms | 1.000 | [0.970, 1.031] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | total | 168.83ms | 169.18ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | operator | 22.26ms | 22.22ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | generation | 41.21us | 39.25us | 1.014 | [0.923, 1.115] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | refine | 143.53ms | 143.46ms | 0.998 | [0.985, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | update | 15.46ms | 15.50ms | 0.986 | [0.957, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | total | 182.46ms | 184.19ms | 1.003 | [0.953, 1.055] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | operator | 21.64ms | 21.70ms | 0.985 | [0.940, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | generation | 37.57us | 38.62us | 0.981 | [0.922, 1.043] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | refine | 134.99ms | 135.77ms | 1.008 | [0.944, 1.078] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | update | 6.11ms | 6.36ms | 0.964 | [0.941, 0.988] | SLOWER |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 238.90ms | 240.20ms | 1.000 | [0.979, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 73.18ms | 72.52ms | 1.008 | [0.992, 1.023] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 50.01us | 51.19us | 0.987 | [0.918, 1.061] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 160.19ms | 161.88ms | 0.996 | [0.971, 1.021] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.35ms | 21.51ms | 0.991 | [0.959, 1.023] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 212.71ms | 211.95ms | 1.004 | [0.972, 1.038] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.75ms | 41.82ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 37.22us | 37.92us | 0.986 | [0.768, 1.267] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 141.81ms | 140.47ms | 1.013 | [0.982, 1.044] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.81ms | 8.93ms | 0.991 | [0.965, 1.018] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.97ms | 194.40ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.93ms | 32.87ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 25.28us | 25.91us | 0.973 | [0.888, 1.066] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.96ms | 161.45ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 122.78us | 122.99us | 0.976 | [0.898, 1.061] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 1.397s, B = 1.396s, saved = 802.40us (1.001x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.403s, B = 1.399s, saved = 3.65ms (1.003x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 30.7 MiB | 30.8 MiB | 1.002 | 0.7% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.002 | 0.1% / 0.7% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 22.3 MiB | 1.003 | 0.5% / 2.2% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.4 MiB | 46.4 MiB | 1.000 | 0.3% / 0.3% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.6 MiB | 38.6 MiB | 1.000 | 0.4% / 0.7% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.6 MiB | 14.5 MiB | 0.993 | 1.1% / 1.2% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.2 MiB | 194.3 MiB | 1.001 | 0.2% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.3 MiB | 1.001 | 1.0% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.1 MiB | 42.0 MiB | 0.998 | 0.8% / 1.6% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.1 MiB | 13.1 MiB | 1.001 | 2.7% / 1.4% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.2 MiB | 15.4 MiB | 1.012 | 1.0% / 0.8% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.4 MiB | 204.3 MiB | 1.000 | 0.5% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | 31.8 MiB | 31.9 MiB | 1.002 | 0.4% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | 166.2 MiB | 166.2 MiB | 1.000 | 0.6% / 0.6% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 48.3 MiB | 48.3 MiB | 1.001 | 0.5% / 0.3% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.7 MiB | 196.8 MiB | 1.000 | 0.1% / 0.1% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.2 MiB | 13.2 MiB | 1.002 | 2.2% / 1.9% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 15.2 MiB -> 15.4 MiB (1.012x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.1%, 0.1%
Round durations (s): 16, 16, 16, 16, 16 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 81s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
