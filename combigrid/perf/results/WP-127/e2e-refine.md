A/B `e2e`: A=`WP-127-before` B=`WP-127-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 195.95ms | 171.68ms | 1.194 | [0.905, 1.576] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 192.21ms | 167.92ms | 1.199 | [0.904, 1.589] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | indicator | 47.10ms | 45.99ms | 1.177 | [0.574, 2.415] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | engine | 93.16ms | 93.73ms | 0.974 | [0.901, 1.054] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 52.72ms | 28.54ms | 1.904 | [1.656, 2.190] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 98.85ms | 98.19ms | 1.164 | [0.882, 1.537] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 95.26ms | 94.53ms | 1.171 | [0.881, 1.557] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | indicator | 38.73ms | 39.19ms | 1.310 | [0.770, 2.230] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | engine | 50.84ms | 50.71ms | 1.018 | [0.986, 1.052] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.69ms | 4.67ms | 1.303 | [1.100, 1.544] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 95.16ms | 85.01ms | 1.125 | [1.110, 1.140] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 93.73ms | 83.59ms | 1.127 | [1.112, 1.142] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | indicator | 29.02ms | 29.02ms | 1.011 | [0.970, 1.055] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | engine | 38.96ms | 39.10ms | 0.997 | [0.991, 1.003] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 25.75ms | 15.37ms | 1.675 | [1.669, 1.682] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 298.80ms | 260.09ms | 1.136 | [1.096, 1.177] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 292.13ms | 254.67ms | 1.133 | [1.092, 1.176] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | indicator | 50.34ms | 43.46ms | 1.080 | [0.890, 1.310] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | engine | 167.75ms | 168.16ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 73.96ms | 43.02ms | 1.726 | [1.702, 1.751] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 334.87ms | 335.92ms | 0.981 | [0.945, 1.019] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.24ms | 333.24ms | 0.981 | [0.944, 1.020] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | indicator | 309.46ms | 310.39ms | 0.982 | [0.947, 1.019] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | engine | 22.31ms | 22.36ms | 0.970 | [0.906, 1.039] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 444.75us | 454.17us | 0.972 | [0.904, 1.044] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.89ms | 69.49ms | 0.910 | [0.671, 1.233] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.66ms | 69.26ms | 0.909 | [0.671, 1.233] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | indicator | 58.74ms | 58.91ms | 0.890 | [0.629, 1.257] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | engine | 7.22ms | 7.20ms | 1.001 | [0.975, 1.028] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.65ms | 3.02ms | 1.206 | [1.197, 1.215] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 189.59ms | 182.58ms | 0.993 | [0.873, 1.129] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 158.86ms | 150.38ms | 0.999 | [0.860, 1.160] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 108.29ms | 108.86ms | 0.932 | [0.776, 1.120] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | engine | 29.28ms | 29.18ms | 1.010 | [0.951, 1.073] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 20.18ms | 11.70ms | 1.688 | [1.636, 1.743] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.52ms | 132.08ms | 1.066 | [0.904, 1.256] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.51ms | 129.02ms | 1.068 | [0.904, 1.262] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | indicator | 91.54ms | 91.44ms | 1.088 | [0.870, 1.361] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | engine | 34.25ms | 34.41ms | 0.998 | [0.981, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.70ms | 3.16ms | 1.172 | [1.163, 1.181] | faster |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.87ms | 60.17ms | 0.981 | [0.936, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 54.21ms | 54.70ms | 0.979 | [0.931, 1.029] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | indicator | 50.90ms | 51.43ms | 0.974 | [0.924, 1.027] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | engine | 3.02ms | 3.01ms | 1.034 | [0.980, 1.091] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 301.64us | 251.85us | 1.209 | [1.167, 1.253] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.49ms | 530.58ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.43ms | 530.53ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | indicator | 529.93ms | 530.06ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | engine | 397.18us | 400.40us | 1.009 | [0.928, 1.098] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 56.57us | 62.58us | 0.921 | [0.766, 1.107] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.80ms | 547.86ms | 0.993 | [0.976, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.68ms | 547.70ms | 0.993 | [0.976, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | indicator | 545.95ms | 545.97ms | 0.993 | [0.976, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | engine | 1.06ms | 1.07ms | 0.988 | [0.922, 1.058] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 582.05us | 636.46us | 0.939 | [0.866, 1.017] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 198.91ms | 187.00ms | 1.101 | [1.001, 1.210] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 169.19ms | 157.38ms | 1.114 | [1.007, 1.232] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 118.77ms | 116.45ms | 1.075 | [0.943, 1.225] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | engine | 32.06ms | 29.48ms | 1.065 | [1.009, 1.125] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 18.40ms | 11.52ms | 1.618 | [1.569, 1.668] | faster |

Sum of medians (total, common cases, group refine/): A = 1.094s, B = 1.020s, saved = 73.13ms (1.072x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.659s, B = 1.640s, saved = 18.90ms (1.012x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.4 MiB | 35.5 MiB | 1.003 | 0.6% / 1.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.002 | 0.5% / 0.5% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.3 MiB | 22.1 MiB | 0.995 | 0.5% / 1.2% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.9 MiB | 46.5 MiB | 0.832 | 0.3% / 0.2% | MEM- |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.4 MiB | 0.998 | 0.5% / 0.4% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.5 MiB | 1.000 | 1.4% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.6 MiB | 194.2 MiB | 0.998 | 0.4% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 31.3 MiB | 1.001 | 1.0% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.8 MiB | 41.9 MiB | 1.002 | 0.8% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.8 MiB | 12.9 MiB | 1.002 | 2.1% / 1.7% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 14.5 MiB | 1.007 | 2.1% / 2.0% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.5 MiB | 204.7 MiB | 1.001 | 0.3% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 0.986; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.4 MiB -> 14.5 MiB (1.007x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 11.0 MiB, B 10.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.7%, 0.9%, 0.3%, 1.0%
Round durations (s): 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 71s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
