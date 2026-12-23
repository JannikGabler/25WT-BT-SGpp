A/B `e2e`: A=`WP-141-before` B=`WP-141-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 175.61ms | 172.98ms | 1.015 | [1.012, 1.017] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.28us | 46.16us | 1.013 | [0.953, 1.077] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 173.27ms | 170.64ms | 1.015 | [1.012, 1.017] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 22.84ms | 22.56ms | 1.010 | [1.005, 1.016] | faster |

Sum of medians (total, common cases, group refine/): A = 175.61ms, B = 172.98ms, saved = 2.63ms (1.015x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 27.6 MiB | 27.5 MiB | 0.996 | 1.1% / 0.8% | ~ |

Peak memory (common cases): geomean B/A = 0.996; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap` 27.6 MiB -> 27.5 MiB (0.996x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.0%, 0.1%, 0.1%, 0.1%, 0.0%, 0.1%, 0.1%
Round durations (s): 1, 1, 1, 1, 1, 1, 1, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 8s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
