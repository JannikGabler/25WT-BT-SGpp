A/B `e2e`: A=`WP-95-after` B=`WP-95-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 195.30ms | 195.26ms | 1.000 | [0.994, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 42.92us | 42.01us | 1.060 | [0.891, 1.260] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 191.35ms | 191.51ms | 0.999 | [0.993, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | indicator | 46.05ms | 46.16ms | 0.997 | [0.974, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | engine | 93.22ms | 93.22ms | 0.999 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 52.13ms | 52.05ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 99.21ms | 98.99ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 36.70us | 37.37us | 0.988 | [0.965, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 95.60ms | 95.34ms | 1.002 | [0.995, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | indicator | 39.08ms | 38.78ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | engine | 50.68ms | 50.86ms | 1.002 | [0.994, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 5.70ms | 5.71ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 95.51ms | 95.28ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 29.72us | 30.07us | 0.981 | [0.960, 1.002] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 94.07ms | 93.85ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | indicator | 28.98ms | 29.03ms | 0.992 | [0.968, 1.016] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | engine | 39.24ms | 39.07ms | 1.003 | [0.999, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 25.77ms | 25.74ms | 1.001 | [0.998, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 298.93ms | 297.98ms | 1.002 | [0.999, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 44.03us | 43.34us | 1.049 | [0.932, 1.181] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 292.24ms | 291.33ms | 1.002 | [0.999, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | indicator | 50.42ms | 50.19ms | 1.005 | [0.998, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | engine | 167.56ms | 167.38ms | 1.002 | [0.999, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 73.83ms | 73.92ms | 0.999 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 336.04ms | 334.97ms | 1.002 | [1.000, 1.005] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 34.29us | 33.52us | 1.026 | [0.988, 1.066] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 333.23ms | 332.02ms | 1.002 | [1.000, 1.005] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | indicator | 309.98ms | 309.26ms | 1.002 | [0.999, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | engine | 22.38ms | 22.31ms | 1.008 | [0.996, 1.019] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 437.65us | 442.13us | 0.996 | [0.962, 1.031] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.85ms | 69.79ms | 1.001 | [0.998, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 23.22us | 22.42us | 1.029 | [0.996, 1.063] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.61ms | 69.55ms | 1.001 | [0.998, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | indicator | 58.62ms | 58.58ms | 1.001 | [0.998, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | engine | 7.21ms | 7.21ms | 0.998 | [0.979, 1.016] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.64ms | 3.63ms | 1.004 | [0.992, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 185.57ms | 185.30ms | 1.004 | [0.987, 1.021] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.85us | 38.06us | 0.926 | [0.767, 1.120] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 155.61ms | 155.64ms | 1.000 | [0.983, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 106.76ms | 107.26ms | 0.992 | [0.974, 1.011] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | engine | 28.91ms | 28.78ms | 1.016 | [0.984, 1.048] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 20.13ms | 19.66ms | 1.020 | [1.000, 1.041] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.53ms | 132.30ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 36.18us | 36.53us | 0.993 | [0.974, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 129.51ms | 129.27ms | 1.002 | [0.998, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | indicator | 91.33ms | 91.38ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | engine | 34.18ms | 34.13ms | 1.005 | [0.997, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.70ms | 3.70ms | 0.993 | [0.980, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 59.40ms | 59.54ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 83.88us | 85.38us | 1.001 | [0.915, 1.096] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 53.89ms | 53.93ms | 0.998 | [0.984, 1.013] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | indicator | 50.60ms | 50.62ms | 0.998 | [0.983, 1.013] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | engine | 3.00ms | 2.98ms | 1.001 | [0.988, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 309.36us | 307.54us | 1.000 | [0.968, 1.032] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 530.26ms | 530.61ms | 1.000 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 22.66us | 21.06us | 1.049 | [0.998, 1.102] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 530.22ms | 530.56ms | 1.000 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | indicator | 529.74ms | 530.09ms | 1.000 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | engine | 411.71us | 413.25us | 1.000 | [0.957, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 56.22us | 55.00us | 0.995 | [0.920, 1.077] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 547.34ms | 547.66ms | 0.999 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 28.88us | 29.79us | 0.932 | [0.798, 1.087] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 547.20ms | 547.50ms | 0.999 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | indicator | 545.51ms | 545.79ms | 0.999 | [0.997, 1.002] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | engine | 1.09ms | 1.09ms | 0.991 | [0.959, 1.024] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 591.83us | 590.47us | 1.003 | [0.982, 1.024] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 197.38ms | 199.12ms | 0.991 | [0.979, 1.003] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 39.53us | 39.84us | 1.035 | [0.914, 1.172] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 167.66ms | 168.90ms | 0.993 | [0.983, 1.003] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | indicator | 117.57ms | 118.59ms | 0.994 | [0.984, 1.005] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | engine | 31.35ms | 31.90ms | 0.987 | [0.959, 1.014] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 18.50ms | 18.45ms | 0.997 | [0.973, 1.023] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 1.095s, B = 1.092s, saved = 2.57ms (1.002x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.652s, B = 1.655s, saved = -2050944.5ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.4 MiB | 35.4 MiB | 1.000 | 0.7% / 0.8% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 35.4 MiB | 1.001 | 0.9% / 0.6% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 22.2 MiB | 1.000 | 1.2% / 1.0% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.8 MiB | 55.8 MiB | 1.000 | 0.5% / 0.5% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.5 MiB | 1.000 | 0.2% / 0.8% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.5 MiB | 0.998 | 1.0% / 3.0% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.7 MiB | 194.6 MiB | 0.999 | 0.2% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 31.3 MiB | 1.003 | 1.0% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.0 MiB | 41.9 MiB | 0.999 | 0.9% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.0 MiB | 12.9 MiB | 0.986 | 4.0% / 3.1% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.5 MiB | 14.4 MiB | 0.994 | 2.5% / 2.2% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.3 MiB | 204.4 MiB | 1.001 | 0.4% / 0.7% | ~ |

Peak memory (common cases): geomean B/A = 0.998; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us` 31.2 MiB -> 31.3 MiB (1.003x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%, 0.2%, 0.2%, 0.1%
Round durations (s): 14, 14, 14, 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 113s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
