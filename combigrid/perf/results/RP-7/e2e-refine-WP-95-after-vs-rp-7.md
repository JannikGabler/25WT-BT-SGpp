A/B `e2e`: A=`WP-95-after` B=`rp-7`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 200.59ms | 175.49ms | 1.149 | [1.099, 1.202] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 196.82ms | 171.79ms | 1.152 | [1.102, 1.205] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | indicator | 47.34ms | 49.78ms | 1.015 | [0.858, 1.201] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | engine | 93.81ms | 93.48ms | 1.001 | [0.996, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 54.55ms | 28.52ms | 1.881 | [1.803, 1.962] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 102.25ms | 101.39ms | 1.013 | [0.979, 1.048] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 98.76ms | 97.92ms | 1.013 | [0.979, 1.049] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | indicator | 42.40ms | 42.78ms | 1.001 | [0.926, 1.082] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | engine | 50.67ms | 50.65ms | 1.005 | [0.999, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.69ms | 4.66ms | 1.222 | [1.212, 1.233] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 98.85ms | 87.98ms | 1.129 | [1.084, 1.177] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 97.38ms | 86.48ms | 1.132 | [1.086, 1.180] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | indicator | 32.21ms | 31.57ms | 1.031 | [0.916, 1.161] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | engine | 39.27ms | 39.26ms | 1.000 | [0.989, 1.012] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 25.74ms | 15.39ms | 1.668 | [1.653, 1.683] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 311.80ms | 267.84ms | 1.158 | [1.112, 1.206] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 305.23ms | 262.46ms | 1.157 | [1.111, 1.206] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | indicator | 61.82ms | 51.14ms | 1.200 | [1.030, 1.398] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | engine | 168.37ms | 168.30ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 73.74ms | 42.90ms | 1.703 | [1.615, 1.797] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 338.27ms | 339.20ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 335.11ms | 336.34ms | 0.999 | [0.988, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | indicator | 312.26ms | 313.64ms | 0.998 | [0.987, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | engine | 22.35ms | 22.40ms | 1.002 | [0.990, 1.014] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 436.64us | 459.41us | 0.960 | [0.918, 1.003] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 72.61ms | 72.44ms | 0.994 | [0.941, 1.050] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 72.37ms | 72.18ms | 0.994 | [0.941, 1.051] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | indicator | 61.53ms | 61.66ms | 0.986 | [0.923, 1.052] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | engine | 7.21ms | 7.43ms | 0.982 | [0.955, 1.010] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.63ms | 3.00ms | 1.206 | [1.193, 1.218] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 191.26ms | 181.30ms | 1.062 | [0.966, 1.169] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 163.01ms | 153.10ms | 1.075 | [0.966, 1.197] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 115.11ms | 111.10ms | 1.032 | [0.897, 1.188] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | engine | 29.42ms | 28.90ms | 1.001 | [0.943, 1.063] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 20.18ms | 12.11ms | 1.654 | [1.609, 1.700] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 137.43ms | 137.66ms | 0.993 | [0.963, 1.024] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 133.73ms | 134.62ms | 0.991 | [0.962, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | indicator | 94.90ms | 96.79ms | 0.982 | [0.943, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | engine | 34.78ms | 34.68ms | 0.997 | [0.981, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.70ms | 3.16ms | 1.177 | [1.154, 1.201] | faster |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 60.45ms | 60.12ms | 1.007 | [0.978, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 54.95ms | 54.28ms | 1.009 | [0.974, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | indicator | 51.53ms | 50.84ms | 1.009 | [0.973, 1.046] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | engine | 3.08ms | 3.16ms | 0.996 | [0.960, 1.032] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 308.42us | 277.69us | 1.149 | [1.005, 1.313] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.29ms | 530.47ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.24ms | 530.42ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | indicator | 529.79ms | 529.94ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | engine | 394.95us | 405.71us | 0.979 | [0.900, 1.065] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 60.97us | 68.65us | 0.913 | [0.793, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 548.28ms | 548.40ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 548.14ms | 548.26ms | 1.000 | [0.994, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | indicator | 546.49ms | 546.63ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | engine | 1.09ms | 1.04ms | 1.036 | [0.970, 1.106] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 606.50us | 615.30us | 0.976 | [0.887, 1.074] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 206.60ms | 191.44ms | 1.075 | [1.009, 1.146] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 176.63ms | 161.07ms | 1.080 | [1.003, 1.163] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 125.29ms | 118.27ms | 1.030 | [0.935, 1.135] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | engine | 32.76ms | 30.29ms | 1.074 | [1.011, 1.141] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 18.73ms | 11.52ms | 1.618 | [1.570, 1.669] | faster |

Sum of medians (total, common cases, group refine/): A = 1.124s, B = 1.044s, saved = 80.02ms (1.077x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.674s, B = 1.649s, saved = 24.92ms (1.015x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.002 | 1.2% / 0.8% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.3 MiB | 35.4 MiB | 1.003 | 0.4% / 0.5% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 22.2 MiB | 1.000 | 1.0% / 0.7% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.8 MiB | 46.5 MiB | 0.833 | 0.4% / 0.3% | MEM- |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.5 MiB | 1.001 | 0.6% / 0.7% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.4 MiB | 1.002 | 0.6% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.5 MiB | 194.2 MiB | 0.999 | 0.4% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 31.2 MiB | 1.000 | 0.5% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 41.9 MiB | 0.999 | 1.1% / 1.4% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.8 MiB | 12.9 MiB | 1.011 | 2.0% / 1.9% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.2 MiB | 14.5 MiB | 1.016 | 2.0% / 1.6% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.2 MiB | 204.2 MiB | 1.000 | 0.2% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 0.988; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.2 MiB -> 14.5 MiB (1.016x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.5%, 0.5%, 0.5%, 0.5%
Round durations (s): 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 70s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
