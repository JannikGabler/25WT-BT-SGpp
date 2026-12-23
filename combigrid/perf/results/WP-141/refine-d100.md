A/B `e2e`: A=`WP-141-before` B=`WP-141-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 161.34ms | 161.36ms | 1.002 | [0.991, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.28us | 47.00us | 1.063 | [0.944, 1.198] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 157.96ms | 157.91ms | 1.002 | [0.992, 1.012] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.32ms | 21.33ms | 1.002 | [0.986, 1.019] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 161.34ms, B = 161.36ms, saved = -21336.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.4 MiB | 33.6 MiB | 1.008 | 1.0% / 1.1% | ~ |

Peak memory (common cases): geomean B/A = 1.008; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap` 33.4 MiB -> 33.6 MiB (1.008x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.1%, 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 1, 1, 1, 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 8s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
