A/B `e2e`: A=`WP-127-before` B=`WP-127-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 195.11ms | 172.01ms | 1.171 | [0.979, 1.400] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 191.34ms | 168.19ms | 1.174 | [0.979, 1.409] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | indicator | 45.79ms | 46.08ms | 1.070 | [0.664, 1.723] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | engine | 93.44ms | 93.41ms | 1.006 | [0.982, 1.031] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 52.09ms | 28.47ms | 1.908 | [1.730, 2.103] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 98.96ms | 97.86ms | 1.057 | [0.963, 1.160] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 95.31ms | 94.23ms | 1.059 | [0.962, 1.166] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | indicator | 38.87ms | 38.83ms | 1.105 | [0.928, 1.317] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | engine | 50.67ms | 50.67ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.72ms | 4.67ms | 1.203 | [0.927, 1.561] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 95.57ms | 85.07ms | 1.069 | [0.944, 1.210] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 94.13ms | 83.65ms | 1.070 | [0.944, 1.213] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | indicator | 29.05ms | 29.06ms | 0.918 | [0.724, 1.164] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | engine | 39.20ms | 39.24ms | 0.996 | [0.988, 1.003] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 25.79ms | 15.41ms | 1.673 | [1.668, 1.677] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 313.63ms | 259.63ms | 1.315 | [1.072, 1.614] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 306.84ms | 254.20ms | 1.317 | [1.070, 1.622] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | indicator | 62.80ms | 43.10ms | 1.684 | [0.990, 2.866] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | engine | 168.63ms | 168.14ms | 1.011 | [0.988, 1.034] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 75.86ms | 42.97ms | 1.914 | [1.681, 2.179] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 334.38ms | 334.60ms | 0.984 | [0.946, 1.023] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 331.70ms | 331.90ms | 0.984 | [0.946, 1.024] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | indicator | 308.75ms | 309.22ms | 0.983 | [0.942, 1.025] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | engine | 22.34ms | 22.33ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 442.30us | 461.79us | 0.956 | [0.905, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 70.00ms | 68.95ms | 1.088 | [0.948, 1.247] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.76ms | 68.72ms | 1.088 | [0.948, 1.247] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | indicator | 58.74ms | 58.48ms | 1.088 | [0.930, 1.273] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | engine | 7.29ms | 7.22ms | 1.011 | [0.992, 1.030] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.67ms | 3.02ms | 1.211 | [1.195, 1.227] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 187.11ms | 179.83ms | 1.080 | [1.001, 1.165] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 156.27ms | 149.86ms | 1.096 | [1.003, 1.198] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 107.30ms | 107.86ms | 1.067 | [0.946, 1.204] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | engine | 28.50ms | 29.50ms | 0.971 | [0.932, 1.011] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 19.97ms | 12.16ms | 1.641 | [1.602, 1.681] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.72ms | 132.19ms | 0.988 | [0.953, 1.025] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.67ms | 129.13ms | 0.988 | [0.952, 1.026] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | indicator | 91.43ms | 91.44ms | 0.980 | [0.934, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | engine | 34.37ms | 34.50ms | 0.987 | [0.962, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.71ms | 3.17ms | 1.233 | [1.093, 1.391] | faster |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.46ms | 59.25ms | 1.020 | [0.989, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 53.93ms | 53.87ms | 1.020 | [0.986, 1.054] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | indicator | 50.54ms | 50.61ms | 1.020 | [0.984, 1.056] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | engine | 2.99ms | 2.99ms | 1.004 | [0.986, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 299.58us | 256.98us | 1.154 | [1.086, 1.226] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.62ms | 530.57ms | 1.000 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.57ms | 530.51ms | 1.000 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | indicator | 530.11ms | 530.04ms | 1.000 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | engine | 408.29us | 405.01us | 1.013 | [0.957, 1.072] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 54.34us | 59.99us | 0.912 | [0.829, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 548.06ms | 547.65ms | 1.005 | [0.998, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.90ms | 547.47ms | 1.005 | [0.998, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | indicator | 546.17ms | 545.78ms | 1.005 | [0.998, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | engine | 1.12ms | 1.06ms | 1.044 | [1.008, 1.081] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 600.49us | 597.80us | 1.013 | [0.984, 1.043] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 200.32ms | 191.95ms | 1.058 | [1.023, 1.095] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 168.86ms | 161.21ms | 1.067 | [1.030, 1.105] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 118.16ms | 117.04ms | 1.021 | [0.989, 1.053] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | engine | 31.76ms | 30.91ms | 1.048 | [0.978, 1.123] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 18.48ms | 11.53ms | 1.583 | [1.550, 1.617] | faster |

Sum of medians (total, common cases, group refine/): A = 1.108s, B = 1.018s, saved = 89.52ms (1.088x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.658s, B = 1.641s, saved = 16.85ms (1.010x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.4 MiB | 35.3 MiB | 0.999 | 0.5% / 1.1% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.002 | 0.6% / 0.7% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.3 MiB | 22.1 MiB | 0.994 | 0.8% / 0.8% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.8 MiB | 46.5 MiB | 0.833 | 0.3% / 0.6% | MEM- |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.5 MiB | 1.000 | 0.5% / 0.3% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.5 MiB | 0.996 | 2.1% / 1.8% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.6 MiB | 194.2 MiB | 0.998 | 0.4% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.3 MiB | 1.000 | 0.7% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 41.8 MiB | 0.999 | 0.5% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.8 MiB | 12.9 MiB | 1.009 | 3.1% / 1.6% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 14.5 MiB | 1.009 | 1.2% / 3.1% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.3 MiB | 204.2 MiB | 0.999 | 0.7% / 0.8% | ~ |

Peak memory (common cases): geomean B/A = 0.985; largest B/A: `refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us` 12.8 MiB -> 12.9 MiB (1.009x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.9 MiB, B 10.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 1.2%, 0.4%, 0.8%, 0.4%, 0.5%, 1.0%, 0.4%, 0.4%
Round durations (s): 15, 14, 14, 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 114s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
