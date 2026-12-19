A/B `e2e`: A=`WP-136-before` B=`WP-136-extract`, 16 thread(s), 10 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 172.94ms | 172.30ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.04us | 43.02us | 1.052 | [0.972, 1.139] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 170.57ms | 169.98ms | 1.003 | [0.997, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 22.82ms | 22.63ms | 1.018 | [0.994, 1.042] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 102.94ms | 103.10ms | 1.004 | [0.993, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 44.52us | 41.07us | 1.083 | [1.056, 1.110] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 100.68ms | 100.84ms | 1.004 | [0.992, 1.015] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 6.10ms | 6.11ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 281.44ms | 283.45ms | 0.992 | [0.986, 0.998] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 49.48us | 44.66us | 1.171 | [1.052, 1.303] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 277.14ms | 279.60ms | 0.991 | [0.986, 0.997] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 38.57ms | 38.88ms | 0.991 | [0.982, 1.001] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 132.11ms | 132.35ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 44.00us | 40.68us | 1.111 | [1.011, 1.221] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 130.54ms | 130.77ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 4.04ms | 4.03ms | 1.007 | [1.000, 1.014] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 557.32ms, B = 558.85ms, saved = -1537651.0ns (0.997x)
Sum of medians (total, common cases, group refine/ expensive): A = 132.11ms, B = 132.35ms, saved = -239310.0ns (0.998x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 27.6 MiB | 27.7 MiB | 1.002 | 1.3% / 1.0% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 27.8 MiB | 28.0 MiB | 1.007 | 0.6% / 0.7% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 38.0 MiB | 38.1 MiB | 1.002 | 1.7% / 1.1% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 23.4 MiB | 23.3 MiB | 0.995 | 0.8% / 0.8% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap` 27.8 MiB -> 28.0 MiB (1.007x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.1%, 0.2%, 0.2%, 0.2%, 0.2%, 0.2%, 0.2%, 0.3%
Round durations (s): 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 40s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
