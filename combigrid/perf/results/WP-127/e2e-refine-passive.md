A/B `e2e`: A=`WP-127-before` B=`WP-127-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 177.16ms | 152.33ms | 1.153 | [0.854, 1.557] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 173.85ms | 148.97ms | 1.157 | [0.852, 1.570] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 49.33ms | 25.90ms | 1.932 | [1.629, 2.290] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 89.74ms | 88.64ms | 1.003 | [0.969, 1.038] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 86.53ms | 85.41ms | 1.003 | [0.968, 1.039] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.55ms | 4.58ms | 1.214 | [1.208, 1.220] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 88.32ms | 79.79ms | 1.078 | [0.993, 1.171] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 87.00ms | 78.48ms | 1.080 | [0.993, 1.173] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 21.92ms | 13.17ms | 1.667 | [1.657, 1.677] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 273.52ms | 232.41ms | 1.156 | [1.086, 1.229] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 267.07ms | 226.88ms | 1.154 | [1.083, 1.230] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 70.57ms | 38.25ms | 1.831 | [1.749, 1.916] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.10ms | 335.24ms | 0.992 | [0.972, 1.013] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.21ms | 332.84ms | 0.991 | [0.970, 1.013] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 545.53us | 586.39us | 0.941 | [0.877, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 71.11ms | 70.48ms | 1.010 | [1.005, 1.014] | faster |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 70.88ms | 70.26ms | 1.009 | [1.005, 1.014] | faster |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.23ms | 2.63ms | 1.227 | [1.202, 1.251] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 182.94ms | 174.87ms | 1.048 | [1.024, 1.074] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 152.64ms | 144.67ms | 1.058 | [1.033, 1.084] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 17.23ms | 10.30ms | 1.674 | [1.647, 1.703] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 126.34ms | 125.79ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.65ms | 123.04ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.69ms | 3.16ms | 1.165 | [1.152, 1.178] | faster |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.92ms | 59.00ms | 1.070 | [0.880, 1.301] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 54.51ms | 54.40ms | 1.078 | [0.871, 1.333] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 276.08us | 232.36us | 1.189 | [1.121, 1.262] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 531.70ms | 532.11ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 531.64ms | 532.06ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 56.71us | 67.12us | 0.876 | [0.734, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 549.55ms | 550.01ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 549.36ms | 549.85ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 564.24us | 576.61us | 0.999 | [0.947, 1.055] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 195.05ms | 182.01ms | 1.087 | [1.020, 1.160] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 164.80ms | 153.68ms | 1.095 | [1.019, 1.177] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 15.53ms | 9.69ms | 1.616 | [1.567, 1.666] | faster |

Sum of medians (total, common cases, group refine/): A = 1.035s, B = 958.89ms, saved = 76.05ms (1.079x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.644s, B = 1.624s, saved = 20.71ms (1.013x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.4 MiB | 35.3 MiB | 0.998 | 0.6% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.3 MiB | 1.000 | 1.2% / 0.5% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.1 MiB | 22.2 MiB | 1.003 | 0.5% / 1.3% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.7 MiB | 46.5 MiB | 0.835 | 0.4% / 0.8% | MEM- |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.4 MiB | 1.002 | 0.5% / 0.6% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.5 MiB | 0.997 | 0.9% / 1.8% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.7 MiB | 194.2 MiB | 0.998 | 0.1% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.2 MiB | 0.999 | 0.5% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 42.1 MiB | 1.003 | 1.5% / 1.5% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.9 MiB | 12.9 MiB | 1.002 | 2.2% / 1.7% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 14.4 MiB | 0.999 | 1.4% / 1.0% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.6 MiB | 204.5 MiB | 0.999 | 0.5% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 0.985; largest B/A: `refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached` 41.9 MiB -> 42.1 MiB (1.003x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.4%, 0.3%, 0.1%, 0.1%
Round durations (s): 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 66s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
