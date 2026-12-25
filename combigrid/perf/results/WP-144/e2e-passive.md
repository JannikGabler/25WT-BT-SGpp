A/B `e2e`: A=`WP-144-before` B=`WP-144-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 140.52ms | 139.55ms | 1.014 | [0.982, 1.047] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 35.76us | 35.69us | 1.007 | [0.919, 1.103] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 138.07ms | 137.10ms | 1.014 | [0.981, 1.048] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 20.71ms | 20.73ms | 1.041 | [0.916, 1.183] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 86.70ms | 86.83ms | 1.001 | [0.994, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 33.87us | 34.78us | 0.987 | [0.962, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 83.47ms | 83.63ms | 1.001 | [0.994, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.55ms | 4.55ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 76.38ms | 76.56ms | 0.996 | [0.984, 1.009] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 29.12us | 29.33us | 1.003 | [0.944, 1.065] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 75.02ms | 75.22ms | 0.996 | [0.984, 1.009] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 10.78ms | 10.74ms | 1.006 | [0.996, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 221.78ms | 222.87ms | 1.000 | [0.980, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 38.27us | 36.32us | 1.031 | [0.948, 1.121] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 216.68ms | 217.43ms | 1.000 | [0.981, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 33.22ms | 33.37ms | 0.994 | [0.986, 1.002] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 333.21ms | 334.06ms | 0.997 | [0.989, 1.004] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 29.61us | 29.54us | 1.002 | [0.917, 1.093] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 330.78ms | 331.64ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 555.03us | 534.14us | 1.021 | [0.959, 1.087] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 70.59ms | 70.83ms | 0.996 | [0.992, 1.001] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 24.37us | 24.23us | 1.002 | [0.901, 1.113] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 70.35ms | 70.61ms | 0.996 | [0.992, 1.001] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.57ms | 3.59ms | 1.001 | [0.981, 1.020] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 169.26ms | 168.11ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.32us | 38.20us | 0.956 | [0.889, 1.028] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 140.33ms | 139.53ms | 1.005 | [0.982, 1.030] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 9.17ms | 9.07ms | 1.019 | [0.954, 1.089] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 119.82ms | 119.97ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 34.29us | 33.45us | 0.913 | [0.681, 1.224] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 117.14ms | 117.28ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.12ms | 3.15ms | 1.003 | [0.963, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 57.10ms | 57.29ms | 0.999 | [0.974, 1.024] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 69.56us | 69.21us | 1.005 | [0.966, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 52.68ms | 52.55ms | 1.001 | [0.971, 1.033] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 340.05us | 353.88us | 0.994 | [0.889, 1.112] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 163.91ms | 164.06ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 22.00us | 21.37us | 1.036 | [0.984, 1.090] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 163.86ms | 164.01ms | 0.999 | [0.988, 1.011] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 80.39us | 75.78us | 1.029 | [0.844, 1.255] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 108.28ms | 108.37ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 33.38us | 25.42us | 1.206 | [0.737, 1.974] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 108.13ms | 108.24ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 520.38us | 491.89us | 1.062 | [0.918, 1.228] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 175.38ms | 178.15ms | 1.000 | [0.963, 1.038] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.81us | 36.32us | 0.976 | [0.830, 1.148] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 147.44ms | 148.95ms | 1.001 | [0.956, 1.048] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.95ms | 8.81ms | 1.021 | [0.990, 1.053] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | total | 153.22ms | 153.86ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | operator | 22.05ms | 22.10ms | 1.001 | [0.989, 1.014] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | generation | 33.80us | 34.78us | 0.892 | [0.690, 1.154] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | refine | 128.53ms | 129.14ms | 0.998 | [0.985, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | update | 14.90ms | 14.87ms | 1.003 | [0.960, 1.047] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | total | 175.77ms | 177.15ms | 1.001 | [0.954, 1.050] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | operator | 21.75ms | 21.82ms | 1.015 | [0.970, 1.062] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | generation | 37.30us | 38.06us | 1.032 | [0.933, 1.143] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | refine | 131.56ms | 132.34ms | 1.002 | [0.958, 1.047] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | update | 6.59ms | 6.56ms | 1.003 | [0.972, 1.034] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 220.79ms | 220.56ms | 1.004 | [0.983, 1.026] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.19ms | 71.77ms | 1.010 | [0.994, 1.026] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 40.44us | 41.90us | 0.946 | [0.824, 1.086] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 143.48ms | 143.31ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 20.94ms | 20.86ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 199.55ms | 203.77ms | 0.989 | [0.954, 1.024] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.01ms | 41.14ms | 0.997 | [0.990, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 39.11us | 37.57us | 1.055 | [0.885, 1.257] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 134.57ms | 135.71ms | 0.994 | [0.964, 1.025] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.84ms | 9.04ms | 0.979 | [0.947, 1.012] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 197.17ms | 196.40ms | 1.003 | [0.999, 1.006] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.99ms | 33.02ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 34.43us | 42.04us | 0.987 | [0.527, 1.849] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 164.11ms | 163.28ms | 1.004 | [0.999, 1.008] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 140.87us | 133.12us | 1.083 | [0.864, 1.358] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 1.303s, B = 1.305s, saved = -1936409.0ns (0.999x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.366s, B = 1.373s, saved = -7020954.0ns (0.995x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 30.7 MiB | 30.8 MiB | 1.003 | 0.4% / 0.1% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 35.4 MiB | 1.001 | 0.7% / 1.2% | ~ |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.0 MiB | 22.2 MiB | 1.012 | 1.7% / 0.8% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.3 MiB | 46.4 MiB | 1.003 | 0.2% / 0.1% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.5 MiB | 38.5 MiB | 0.998 | 0.4% / 0.8% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.6 MiB | 1.004 | 1.7% / 1.3% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.1 MiB | 194.2 MiB | 1.000 | 0.2% / 0.2% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 31.3 MiB | 1.002 | 1.3% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 42.1 MiB | 42.2 MiB | 1.003 | 0.6% / 0.8% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.9 MiB | 13.1 MiB | 1.015 | 4.3% / 1.1% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 15.1 MiB | 15.2 MiB | 1.008 | 1.2% / 2.2% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.7 MiB | 204.3 MiB | 0.998 | 0.5% / 0.3% | ~ |
| refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap | 31.8 MiB | 31.8 MiB | 1.001 | 0.6% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | 165.8 MiB | 165.4 MiB | 0.998 | 0.9% / 0.9% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 48.2 MiB | 48.3 MiB | 1.003 | 0.2% / 0.5% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.8 MiB | 196.8 MiB | 1.000 | 0.3% / 0.5% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.2 MiB | 12.9 MiB | 0.982 | 3.3% / 2.2% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us` 12.9 MiB -> 13.1 MiB (1.015x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.9 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 15, 15, 15, 15, 15 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 74s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
