A/B `e2e`: A=`WP-110-before` B=`WP-110-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 160.57ms | 159.81ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 42.46us | 42.53us | 1.005 | [0.918, 1.101] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 156.85ms | 156.39ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.30ms | 21.16ms | 1.006 | [1.000, 1.013] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 89.60ms | 89.50ms | 1.003 | [0.995, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 40.65us | 40.65us | 1.000 | [0.970, 1.031] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 86.75ms | 86.64ms | 1.003 | [0.995, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.63ms | 4.64ms | 0.991 | [0.966, 1.016] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 79.44ms | 79.63ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 33.17us | 32.90us | 1.017 | [0.970, 1.066] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 77.92ms | 78.13ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.61ms | 10.64ms | 0.997 | [0.986, 1.008] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 260.95ms | 259.03ms | 1.010 | [0.986, 1.035] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 47.28us | 46.30us | 1.013 | [0.951, 1.079] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 254.21ms | 252.20ms | 1.010 | [0.985, 1.036] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.69ms | 35.47ms | 1.010 | [0.999, 1.022] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 336.45ms | 335.16ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 36.18us | 34.92us | 0.943 | [0.737, 1.207] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 333.36ms | 332.07ms | 1.003 | [0.998, 1.008] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 541.68us | 533.37us | 1.014 | [0.970, 1.060] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 69.30ms | 68.99ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 26.26us | 26.68us | 0.990 | [0.916, 1.069] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.06ms | 68.76ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.97ms | 2.95ms | 1.007 | [1.000, 1.015] | faster |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 172.71ms | 173.76ms | 0.998 | [0.975, 1.023] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 38.13us | 34.85us | 1.109 | [0.908, 1.354] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 142.08ms | 143.67ms | 0.998 | [0.974, 1.022] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.54ms | 8.70ms | 0.962 | [0.872, 1.060] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 122.89ms | 122.62ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 39.04us | 39.67us | 1.001 | [0.961, 1.043] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 120.31ms | 120.09ms | 1.006 | [0.994, 1.018] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.13ms | 3.15ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 57.94ms | 58.14ms | 1.003 | [0.973, 1.034] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 83.04us | 81.44us | 1.037 | [0.941, 1.143] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.58ms | 52.76ms | 1.004 | [0.972, 1.037] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 231.80us | 250.24us | 0.940 | [0.874, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 161.48ms | 161.65ms | 0.990 | [0.966, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 24.79us | 24.37us | 1.004 | [0.922, 1.094] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 161.43ms | 161.60ms | 0.990 | [0.966, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 70.54us | 67.68us | 1.010 | [0.841, 1.214] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 107.50ms | 107.79ms | 1.014 | [0.970, 1.059] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 28.63us | 27.66us | 1.075 | [0.976, 1.184] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 107.29ms | 107.67ms | 1.013 | [0.970, 1.059] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 609.99us | 575.21us | 1.071 | [0.989, 1.159] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 186.58ms | 184.19ms | 1.017 | [1.001, 1.033] | faster |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.09us | 36.53us | 0.949 | [0.728, 1.238] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 154.05ms | 153.60ms | 1.011 | [0.992, 1.030] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.45ms | 8.34ms | 1.009 | [0.979, 1.041] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 240.37ms | 237.62ms | 1.008 | [0.987, 1.030] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 73.27ms | 72.19ms | 1.006 | [0.988, 1.025] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 50.91us | 50.91us | 1.006 | [0.936, 1.082] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 161.28ms | 159.31ms | 1.008 | [0.989, 1.028] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.45ms | 21.40ms | 1.001 | [0.993, 1.010] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 212.03ms | 212.80ms | 0.996 | [0.964, 1.030] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.87ms | 41.76ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 37.16us | 37.16us | 0.975 | [0.778, 1.222] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 141.58ms | 141.76ms | 1.003 | [0.973, 1.034] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.85ms | 8.80ms | 1.000 | [0.973, 1.026] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.47ms | 194.51ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.95ms | 32.94ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 24.79us | 24.86us | 0.989 | [0.856, 1.143] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.44ms | 161.49ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 123.62us | 119.71us | 1.030 | [0.947, 1.120] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 1.237s, B = 1.230s, saved = 6.94ms (1.006x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.216s, B = 1.215s, saved = 145.41us (1.000x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.4 MiB | 33.5 MiB | 1.003 | 0.7% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 30.2 MiB | 30.2 MiB | 1.002 | 0.7% / 1.3% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.1 MiB | 22.3 MiB | 1.009 | 1.5% / 0.8% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 55.0 MiB | 55.0 MiB | 1.000 | 0.2% / 0.2% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.6 MiB | 38.7 MiB | 1.003 | 0.5% / 0.3% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.4 MiB | 1.004 | 1.0% / 1.7% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.0 MiB | 194.3 MiB | 1.001 | 0.1% / 0.1% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 28.1 MiB | 28.2 MiB | 1.002 | 0.7% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.0 MiB | 42.0 MiB | 1.000 | 1.1% / 0.9% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 13.0 MiB | 13.1 MiB | 1.006 | 2.7% / 3.9% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.1 MiB | 15.3 MiB | 1.009 | 1.3% / 1.4% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.3 MiB | 204.3 MiB | 1.000 | 0.3% / 0.5% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 46.3 MiB | 46.5 MiB | 1.003 | 0.3% / 0.4% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.6 MiB | 197.0 MiB | 1.002 | 0.6% / 0.5% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.1 MiB | 13.2 MiB | 1.008 | 1.2% / 1.1% | ~ |

Peak memory (common cases): geomean B/A = 1.003; largest B/A: `refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap` 22.1 MiB -> 22.3 MiB (1.009x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 11.0 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.1%, 0.4%, 0.1%
Round durations (s): 14, 14, 14, 14, 14 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 71s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
