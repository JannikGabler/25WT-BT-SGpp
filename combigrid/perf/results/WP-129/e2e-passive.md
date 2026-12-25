A/B `e2e`: A=`WP-129-before` B=`WP-129-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 140.77ms | 140.70ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 35.41us | 36.60us | 1.045 | [0.834, 1.308] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 138.30ms | 138.25ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 20.75ms | 20.74ms | 0.997 | [0.986, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 87.07ms | 87.05ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 33.80us | 35.20us | 0.971 | [0.939, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 83.80ms | 83.84ms | 1.001 | [0.994, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.54ms | 4.56ms | 0.997 | [0.989, 1.004] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 76.48ms | 76.38ms | 1.001 | [0.993, 1.009] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 29.54us | 29.54us | 0.992 | [0.960, 1.025] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 75.16ms | 75.03ms | 1.000 | [0.993, 1.008] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.79ms | 10.77ms | 1.001 | [0.993, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 223.42ms | 221.76ms | 1.003 | [0.989, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 38.69us | 39.60us | 0.963 | [0.899, 1.030] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 218.46ms | 216.53ms | 1.004 | [0.990, 1.017] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 33.36ms | 33.27ms | 1.004 | [0.991, 1.017] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 220.12ms | 220.17ms | 1.002 | [0.981, 1.024] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 71.54ms | 71.51ms | 1.000 | [0.984, 1.016] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 40.93us | 40.72us | 1.125 | [0.808, 1.568] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 143.47ms | 142.97ms | 1.004 | [0.990, 1.018] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 20.91ms | 20.83ms | 1.005 | [0.990, 1.020] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 747.87ms, B = 746.07ms, saved = 1.80ms (1.002x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 30.8 MiB | 30.8 MiB | 1.000 | 1.2% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 35.4 MiB | 1.001 | 0.5% / 0.9% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.3 MiB | 22.2 MiB | 0.999 | 0.5% / 0.9% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.4 MiB | 46.4 MiB | 1.001 | 0.8% / 0.5% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 48.3 MiB | 48.3 MiB | 1.000 | 0.9% / 0.2% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap` 35.4 MiB -> 35.4 MiB (1.001x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.1%, 0.0%, 0.0%, 0.0%
Round durations (s): 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 21s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
