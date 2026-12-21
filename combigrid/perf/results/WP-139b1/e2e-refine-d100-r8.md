A/B `e2e`: A=`WP-139b1-before` B=`WP-139b1-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 158.68ms | 168.03ms | 0.936 | [0.905, 0.969] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 43.27us | 44.31us | 0.970 | [0.859, 1.097] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 155.51ms | 164.17ms | 0.940 | [0.906, 0.975] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.44ms | 21.23ms | 1.011 | [1.007, 1.015] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 96.02ms | 98.08ms | 0.973 | [0.952, 0.995] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 40.37us | 41.70us | 0.970 | [0.835, 1.127] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 92.25ms | 94.32ms | 0.972 | [0.951, 0.994] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.68ms | 4.67ms | 1.004 | [0.997, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 259.24ms | 265.56ms | 1.001 | [0.945, 1.060] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 45.50us | 45.19us | 1.007 | [0.966, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 252.48ms | 258.56ms | 1.003 | [0.945, 1.063] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 36.32ms | 35.48ms | 1.043 | [0.993, 1.095] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 126.93ms | 127.95ms | 0.990 | [0.987, 0.994] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 40.37us | 41.63us | 0.976 | [0.941, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 123.84ms | 124.84ms | 0.991 | [0.987, 0.994] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.17ms | 3.16ms | 1.068 | [0.967, 1.179] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 513.95ms, B = 531.67ms, saved = -17721105.0ns (0.967x)
Sum of medians (total, common cases, group refine/ expensive): A = 126.93ms, B = 127.95ms, saved = -1012902.0ns (0.992x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 30.3 MiB | 35.4 MiB | 1.167 | 0.9% / 0.6% | MEM+ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 35.4 MiB | 35.4 MiB | 1.001 | 0.8% / 0.5% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 51.7 MiB | 54.8 MiB | 1.061 | 0.3% / 0.3% | MEM+ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 31.2 MiB | 31.3 MiB | 1.002 | 0.5% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 1.056; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap` 30.3 MiB -> 35.4 MiB (1.167x); 2 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.5%, 0.6%, 0.2%, 0.2%, 0.2%, 0.1%
Round durations (s): 4, 4, 4, 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 31s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
