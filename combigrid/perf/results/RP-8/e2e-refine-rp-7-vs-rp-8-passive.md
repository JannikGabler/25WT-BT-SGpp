A/B `e2e`: A=`rp-7` B=`rp-8`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 152.72ms | 146.32ms | 1.034 | [1.012, 1.056] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 32.90us | 38.69us | 0.854 | [0.779, 0.935] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 149.44ms | 143.35ms | 1.033 | [1.011, 1.054] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 25.80ms | 20.69ms | 1.245 | [1.230, 1.261] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 88.76ms | 86.53ms | 1.028 | [1.021, 1.036] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 31.01us | 37.09us | 0.944 | [0.695, 1.282] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 85.54ms | 83.57ms | 1.026 | [1.018, 1.034] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.57ms | 4.56ms | 1.002 | [0.988, 1.017] | ~ (noise) |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | 79.84ms | 78.92ms | 1.013 | [1.005, 1.021] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | generation | 24.79us | 29.12us | 0.827 | [0.792, 0.865] | SLOWER |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | refine | 78.55ms | 77.69ms | 1.012 | [1.005, 1.020] | faster |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | update | 13.22ms | 10.76ms | 1.228 | [1.222, 1.233] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 232.71ms | 222.41ms | 1.042 | [1.032, 1.052] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 35.34us | 40.51us | 0.879 | [0.826, 0.936] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 227.44ms | 217.60ms | 1.043 | [1.032, 1.053] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 38.30ms | 33.07ms | 1.154 | [1.142, 1.166] | faster |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 335.19ms | 335.47ms | 1.000 | [0.993, 1.006] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 30.03us | 34.29us | 0.953 | [0.728, 1.247] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 332.82ms | 333.57ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 594.83us | 688.49us | 0.872 | [0.820, 0.928] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 70.07ms | 72.41ms | 0.969 | [0.965, 0.972] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 20.04us | 26.33us | 0.778 | [0.740, 0.817] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.83ms | 72.18ms | 0.969 | [0.965, 0.972] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.63ms | 3.53ms | 0.741 | [0.723, 0.759] | SLOWER |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 172.08ms | 168.90ms | 1.020 | [0.995, 1.044] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.67us | 41.07us | 0.877 | [0.805, 0.954] | SLOWER |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 143.49ms | 140.05ms | 1.021 | [0.997, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 10.30ms | 8.86ms | 1.155 | [1.122, 1.190] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 125.29ms | 118.95ms | 1.054 | [1.049, 1.059] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 29.96us | 36.32us | 0.839 | [0.814, 0.865] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 122.64ms | 116.57ms | 1.053 | [1.049, 1.057] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.14ms | 3.14ms | 0.998 | [0.991, 1.006] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | 58.57ms | 57.81ms | 1.011 | [0.986, 1.036] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | generation | 72.84us | 73.68us | 0.995 | [0.957, 1.035] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | refine | 54.21ms | 53.36ms | 1.013 | [0.983, 1.045] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | update | 221.95us | 369.67us | 0.631 | [0.583, 0.684] | SLOWER |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | 531.85ms | 165.36ms | 3.215 | [3.203, 3.227] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | generation | 21.02us | 23.89us | 0.899 | [0.765, 1.058] | ~ (noise) |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | refine | 531.81ms | 165.31ms | 3.216 | [3.204, 3.228] | faster |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | update | 59.01us | 143.17us | 0.431 | [0.372, 0.499] | SLOWER |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | 549.71ms | 109.90ms | 5.009 | [4.983, 5.035] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | generation | 27.17us | 27.03us | 1.026 | [0.828, 1.271] | ~ (noise) |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | refine | 549.54ms | 109.77ms | 5.014 | [4.988, 5.040] | faster |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | update | 565.64us | 543.50us | 1.001 | [0.793, 1.263] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 185.10ms | 178.56ms | 1.032 | [0.988, 1.079] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 37.78us | 40.16us | 0.955 | [0.812, 1.122] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 154.90ms | 149.90ms | 1.039 | [0.997, 1.082] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 10.19ms | 8.70ms | 1.143 | [1.097, 1.191] | faster |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | (not in A) | 222.27ms | - | - | new case |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | (not in A) | 207.93ms | - | - | new case |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | (not in A) | 198.19ms | - | - | new case |

Sum of medians (total, common cases, group refine/): A = 959.29ms, B = 942.07ms, saved = 17.22ms (1.018x)
Sum of medians (total, common cases, group refine/ expensive): A = 1.623s, B = 799.49ms, saved = 823.12ms (2.030x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 35.3 MiB | 33.9 MiB | 0.961 | 0.8% / 0.6% | MEM- |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 33.6 MiB | 0.950 | 0.3% / 0.2% | MEM- |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 22.2 MiB | 21.9 MiB | 0.988 | 1.4% / 1.7% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.4 MiB | 46.3 MiB | 0.998 | 0.7% / 0.4% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.6 MiB | 1.004 | 0.8% / 0.4% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.5 MiB | 14.4 MiB | 0.997 | 1.6% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.2 MiB | 194.1 MiB | 1.000 | 0.4% / 0.1% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.3 MiB | 29.6 MiB | 0.948 | 0.5% / 0.3% | MEM- |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 41.9 MiB | 41.9 MiB | 1.000 | 1.2% / 0.6% | ~ |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 12.9 MiB | 13.0 MiB | 1.008 | 2.1% / 4.2% | ~ |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 14.4 MiB | 15.3 MiB | 1.063 | 1.8% / 2.9% | MEM+ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.2 MiB | 204.1 MiB | 1.000 | 0.7% / 0.3% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | (not in A) | 46.8 MiB | - | - | new case |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | (not in A) | 196.7 MiB | - | - | new case |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | (not in A) | 13.1 MiB | - | - | new case |

Peak memory (common cases): geomean B/A = 0.993; largest B/A: `refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached` 14.4 MiB -> 15.3 MiB (1.063x); 1 MEM+, 3 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.0%, 0.0%
Round durations (s): 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 66s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
