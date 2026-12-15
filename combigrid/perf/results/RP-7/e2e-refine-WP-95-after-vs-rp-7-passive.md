A/B `e2e`: A=`WP-95-after` B=`rp-7`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 181.51ms | 158.50ms | 1.157 | [1.116, 1.199] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 178.18ms | 155.18ms | 1.159 | [1.117, 1.204] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | indicator | 51.62ms | 52.72ms | 1.012 | [0.902, 1.134] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | engine | 76.00ms | 75.88ms | 1.004 | [0.991, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 49.40ms | 25.93ms | 1.908 | [1.881, 1.936] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 93.51ms | 92.37ms | 1.008 | [0.973, 1.043] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 90.28ms | 89.14ms | 1.008 | [0.972, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | indicator | 43.84ms | 43.68ms | 0.997 | [0.935, 1.064] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | engine | 40.61ms | 40.87ms | 0.996 | [0.986, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.55ms | 4.56ms | 1.215 | [1.206, 1.225] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 91.31ms | 83.21ms | 1.101 | [1.071, 1.131] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 89.96ms | 81.88ms | 1.102 | [1.073, 1.133] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | indicator | 34.28ms | 35.29ms | 0.988 | [0.920, 1.062] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | engine | 32.97ms | 33.47ms | 0.995 | [0.974, 1.016] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 22.02ms | 13.17ms | 1.673 | [1.648, 1.700] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 277.66ms | 236.96ms | 1.166 | [1.145, 1.189] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 271.51ms | 231.79ms | 1.165 | [1.143, 1.187] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | indicator | 62.14ms | 54.31ms | 1.094 | [0.979, 1.221] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | engine | 138.00ms | 138.06ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 72.17ms | 38.16ms | 1.861 | [1.765, 1.963] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 337.37ms | 339.82ms | 0.996 | [0.979, 1.013] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 334.67ms | 337.46ms | 0.995 | [0.978, 1.013] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | indicator | 315.67ms | 318.43ms | 0.996 | [0.978, 1.013] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | engine | 18.40ms | 18.42ms | 0.990 | [0.956, 1.026] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 565.78us | 579.26us | 0.964 | [0.877, 1.058] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 73.82ms | 73.16ms | 0.999 | [0.939, 1.063] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 73.59ms | 72.94ms | 0.999 | [0.939, 1.062] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | indicator | 63.77ms | 63.82ms | 0.987 | [0.920, 1.058] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | engine | 6.58ms | 6.53ms | 1.013 | [0.986, 1.040] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.27ms | 2.61ms | 1.255 | [1.227, 1.283] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 185.19ms | 179.29ms | 1.026 | [0.994, 1.058] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 156.13ms | 150.46ms | 1.027 | [0.997, 1.059] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 113.45ms | 115.76ms | 0.981 | [0.944, 1.019] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | engine | 24.73ms | 24.83ms | 0.987 | [0.929, 1.049] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 16.55ms | 10.01ms | 1.662 | [1.591, 1.737] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 131.75ms | 129.31ms | 1.007 | [0.987, 1.028] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.06ms | 126.67ms | 1.007 | [0.986, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | indicator | 95.79ms | 95.62ms | 0.999 | [0.970, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | engine | 27.81ms | 27.75ms | 1.003 | [0.985, 1.021] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.69ms | 3.15ms | 1.282 | [0.993, 1.655] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 63.35ms | 62.98ms | 1.043 | [0.909, 1.196] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 58.75ms | 58.34ms | 1.045 | [0.908, 1.203] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | indicator | 55.65ms | 52.61ms | 1.081 | [0.945, 1.237] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | engine | 2.80ms | 4.45ms | 0.664 | [0.395, 1.115] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 290.68us | 251.43us | 1.136 | [1.083, 1.191] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 531.44ms | 531.57ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 531.39ms | 531.50ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | indicator | 530.90ms | 530.97ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | engine | 425.96us | 452.85us | 0.941 | [0.865, 1.024] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 62.65us | 64.32us | 0.920 | [0.765, 1.105] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 549.56ms | 549.32ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 549.37ms | 549.15ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | indicator | 547.59ms | 547.44ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | engine | 1.16ms | 1.14ms | 1.026 | [0.976, 1.079] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 572.14us | 596.86us | 0.991 | [0.955, 1.029] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 194.93ms | 185.70ms | 1.054 | [1.008, 1.103] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 166.48ms | 156.80ms | 1.066 | [1.018, 1.117] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 123.28ms | 120.81ms | 1.021 | [0.965, 1.081] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | engine | 27.62ms | 24.62ms | 1.079 | [1.010, 1.152] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 15.55ms | 9.81ms | 1.588 | [1.540, 1.637] | faster |

Sum of medians (total, common cases, group refine/): A = 1.055s, B = 984.01ms, saved = 71.16ms (1.072x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.656s, B = 1.638s, saved = 18.04ms (1.011x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.003 | 0.5% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 35.3 MiB | 0.997 | 0.5% / 0.3% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 22.1 MiB | 0.995 | 0.9% / 1.4% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.7 MiB | 46.4 MiB | 0.834 | 0.2% / 0.4% | MEM- |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.3 MiB | 38.5 MiB | 1.006 | 0.8% / 0.4% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.3 MiB | 14.5 MiB | 1.010 | 1.9% / 1.3% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.3 MiB | 194.1 MiB | 0.999 | 0.4% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 31.3 MiB | 1.003 | 0.5% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.8 MiB | 42.0 MiB | 1.004 | 1.4% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.9 MiB | 12.8 MiB | 0.997 | 2.3% / 2.0% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.3 MiB | 14.5 MiB | 1.012 | 3.7% / 1.3% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.1 MiB | 204.6 MiB | 1.002 | 0.2% / 0.3% | ~ |

Peak memory (common cases): geomean B/A = 0.987; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.3 MiB -> 14.5 MiB (1.012x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.0%, 0.3%, 0.5%, 0.0%
Round durations (s): 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 66s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
