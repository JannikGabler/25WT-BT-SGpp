A/B `e2e`: A=`WP-139c-before` B=`WP-139c-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d2/L20 | total | 425.37ms | 431.45ms | 1.007 | [0.926, 1.095] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 374.19ms | 379.86ms | 1.004 | [0.917, 1.100] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.27ms | 51.60ms | 1.011 | [0.917, 1.114] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.098s | 1.110s | 0.991 | [0.987, 0.994] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.098s | 1.110s | 0.991 | [0.987, 0.994] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | generation | 179.77us | 183.65us | 0.988 | [0.849, 1.151] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 973.03ms | 986.18ms | 0.987 | [0.978, 0.995] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | operator | 972.85ms | 985.99ms | 0.987 | [0.978, 0.995] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | generation | 146.35us | 145.90us | 1.004 | [0.962, 1.048] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.621s | 1.636s | 0.991 | [0.986, 0.996] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.621s | 1.636s | 0.991 | [0.986, 0.996] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | generation | 108.53us | 104.73us | 1.019 | [0.951, 1.091] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 251.91ms | 256.92ms | 0.983 | [0.967, 1.000] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 47.98us | 47.60us | 0.992 | [0.865, 1.138] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 246.47ms | 250.37ms | 0.987 | [0.971, 1.004] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.38ms | 35.31ms | 1.002 | [0.997, 1.007] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 4.118s, B = 4.164s, saved = -46160663.0ns (0.989x)
Sum of medians (total, common cases, group refine/): A = 251.91ms, B = 256.92ms, saved = -5012312.5ns (0.980x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/cc-uq/b0/d2/L20`: A 3.64e-13 -> B 3.64e-13 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d2/L20 | 174.5 MiB | 179.5 MiB | 1.028 | 8.6% / 10.8% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 13.0 MiB | 1.004 | 2.1% / 2.5% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.8 MiB | 0.995 | 1.5% / 2.0% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.9 MiB | 0.997 | 2.0% / 2.0% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.2 MiB | 55.3 MiB | 1.198 | 0.4% / 0.2% | MEM+ |

Peak memory (common cases): geomean B/A = 1.042; largest B/A: `refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap` 46.2 MiB -> 55.3 MiB (1.198x); 1 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.1%, 0.1%, 0.2%, 0.1%, 0.1%
Round durations (s): 19, 19, 19, 19, 19, 19, 19, 19 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 149s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
