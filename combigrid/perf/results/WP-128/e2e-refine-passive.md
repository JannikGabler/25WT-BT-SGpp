A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 151.90ms | 146.65ms | 1.049 | [1.033, 1.064] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 33.38us | 38.06us | 0.812 | [0.659, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 148.63ms | 143.71ms | 1.047 | [1.032, 1.063] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 25.82ms | 20.75ms | 1.248 | [1.233, 1.264] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 88.45ms | 86.64ms | 1.012 | [0.991, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 31.92us | 37.09us | 0.813 | [0.675, 0.980] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 85.29ms | 83.69ms | 1.009 | [0.989, 1.030] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.56ms | 4.56ms | 0.999 | [0.980, 1.019] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 79.85ms | 78.62ms | 0.999 | [0.936, 1.066] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 25.63us | 31.92us | 0.816 | [0.769, 0.866] | SLOWER |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.53ms | 77.39ms | 0.998 | [0.935, 1.066] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 13.15ms | 10.79ms | 1.196 | [1.136, 1.259] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 232.40ms | 224.81ms | 1.031 | [1.024, 1.038] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 37.71us | 39.95us | 0.998 | [0.810, 1.230] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 227.52ms | 220.05ms | 1.032 | [1.025, 1.039] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 38.20ms | 33.25ms | 1.154 | [1.142, 1.167] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 336.05ms | 335.37ms | 0.999 | [0.989, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 29.05us | 32.48us | 0.882 | [0.842, 0.924] | SLOWER |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 333.29ms | 333.52ms | 0.997 | [0.987, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 558.87us | 692.55us | 0.816 | [0.772, 0.863] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 70.19ms | 72.53ms | 0.955 | [0.917, 0.995] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 20.60us | 26.26us | 0.833 | [0.697, 0.996] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.94ms | 72.31ms | 0.955 | [0.917, 0.995] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.63ms | 3.56ms | 0.654 | [0.440, 0.971] | SLOWER |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 170.74ms | 166.76ms | 1.018 | [0.994, 1.043] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 38.69us | 40.09us | 0.926 | [0.657, 1.305] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 143.15ms | 139.49ms | 1.013 | [0.982, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 10.25ms | 8.91ms | 1.147 | [1.104, 1.192] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 125.96ms | 119.55ms | 1.054 | [1.048, 1.061] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 30.94us | 36.74us | 0.785 | [0.647, 0.952] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.01ms | 117.17ms | 1.052 | [1.046, 1.058] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.13ms | 3.15ms | 0.992 | [0.981, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.56ms | 57.48ms | 1.019 | [0.994, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 76.34us | 72.56us | 1.045 | [0.997, 1.095] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 54.20ms | 53.14ms | 1.020 | [0.989, 1.053] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 218.39us | 337.26us | 0.657 | [0.591, 0.730] | SLOWER |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.92ms | 165.14ms | 3.218 | [3.206, 3.230] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 23.82us | 23.40us | 0.965 | [0.823, 1.132] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.87ms | 165.08ms | 3.219 | [3.207, 3.231] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 60.97us | 125.37us | 0.497 | [0.432, 0.573] | SLOWER |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 549.21ms | 109.64ms | 5.005 | [4.986, 5.023] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 27.17us | 26.75us | 1.057 | [0.896, 1.247] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 549.03ms | 109.50ms | 5.010 | [4.992, 5.029] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 570.60us | 596.58us | 0.946 | [0.884, 1.013] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 180.67ms | 175.17ms | 1.034 | [1.012, 1.055] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.60us | 38.55us | 0.989 | [0.841, 1.162] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 152.93ms | 147.05ms | 1.042 | [1.015, 1.070] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 9.75ms | 8.77ms | 1.126 | [1.087, 1.165] | faster |

Sum of medians (total, common cases, group refine/): A = 958.84ms, B = 944.62ms, saved = 14.22ms (1.015x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.616s, B = 793.74ms, saved = 822.33ms (2.036x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.2 MiB | 33.6 MiB | 0.954 | 1.0% / 0.8% | MEM- |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 33.6 MiB | 0.952 | 0.7% / 0.7% | MEM- |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 22.0 MiB | 0.992 | 1.0% / 1.2% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.4 MiB | 46.1 MiB | 0.994 | 0.8% / 0.5% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.4 MiB | 0.998 | 0.4% / 0.9% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.4 MiB | 1.002 | 2.6% / 1.2% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.2 MiB | 194.1 MiB | 0.999 | 0.6% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.1 MiB | 29.4 MiB | 0.944 | 0.7% / 0.8% | MEM- |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.8 MiB | 41.9 MiB | 1.002 | 1.1% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.9 MiB | 12.9 MiB | 1.005 | 3.2% / 1.6% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.3 MiB | 15.2 MiB | 1.061 | 1.8% / 2.5% | MEM+ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.5 MiB | 204.8 MiB | 1.001 | 0.4% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 0.992; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.3 MiB -> 15.2 MiB (1.061x); 1 MEM+, 3 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 11, 11, 11, 12, 11 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 57s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
