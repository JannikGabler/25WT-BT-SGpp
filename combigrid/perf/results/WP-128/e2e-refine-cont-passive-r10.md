A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 10 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 336.35ms | 335.66ms | 1.006 | [0.999, 1.013] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 29.37us | 33.73us | 0.879 | [0.843, 0.917] | SLOWER |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 333.83ms | 333.81ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 580.52us | 668.55us | 0.868 | [0.844, 0.893] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 70.17ms | 72.59ms | 0.968 | [0.962, 0.975] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 20.32us | 26.30us | 0.755 | [0.723, 0.789] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.96ms | 72.37ms | 0.968 | [0.962, 0.975] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 2.63ms | 3.58ms | 0.736 | [0.730, 0.741] | SLOWER |

Sum of medians (total, common cases, group refine/): A = 406.53ms, B = 408.24ms, saved = -1717390.0ns (0.996x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap`: A 2.29e-10 -> B 2.29e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 38.4 MiB | 38.4 MiB | 0.998 | 0.6% / 0.8% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 14.4 MiB | 14.4 MiB | 0.994 | 2.5% / 1.8% | ~ |

Peak memory (common cases): geomean B/A = 0.996; largest B/A: `refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap` 38.4 MiB -> 38.4 MiB (0.998x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.0%, 0.0%, 0.1%, 0.0%, 0.0%, 0.3%, 0.0%, 0.0%, 0.0%
Round durations (s): 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 21s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
