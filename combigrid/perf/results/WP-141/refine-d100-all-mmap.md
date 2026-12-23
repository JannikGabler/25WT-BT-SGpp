A/B `e2e`: A=`WP-141-before` B=`WP-141-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 176.33ms | 172.78ms | 1.050 | [0.994, 1.109] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 47.00us | 47.56us | 1.067 | [0.867, 1.313] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 173.96ms | 170.44ms | 1.050 | [0.994, 1.110] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 22.82ms | 22.52ms | 1.035 | [0.972, 1.104] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 105.10ms | 105.18ms | 1.027 | [0.955, 1.105] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 42.32us | 43.44us | 0.985 | [0.928, 1.047] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 102.83ms | 102.87ms | 1.028 | [0.954, 1.107] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 6.02ms | 6.11ms | 0.988 | [0.976, 0.999] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 283.59ms | 285.94ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 48.26us | 47.70us | 1.017 | [0.955, 1.083] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 279.70ms | 282.06ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 38.27ms | 39.14ms | 0.978 | [0.972, 0.984] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 133.34ms | 133.38ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 42.95us | 43.02us | 1.016 | [0.954, 1.082] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 131.79ms | 131.80ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.95ms | 3.95ms | 0.924 | [0.746, 1.143] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 565.03ms, B = 563.90ms, saved = 1.13ms (1.002x)
Sum of medians (total, common cases, group refine/ expensive): A = 133.34ms, B = 133.38ms, saved = -33035.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 27.7 MiB | 27.5 MiB | 0.994 | 0.8% / 0.5% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 27.9 MiB | 28.0 MiB | 1.004 | 0.4% / 0.5% | ~ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 38.1 MiB | 38.4 MiB | 1.008 | 0.3% / 0.7% | ~ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 23.5 MiB | 23.5 MiB | 0.999 | 0.5% / 0.3% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap` 38.1 MiB -> 38.4 MiB (1.008x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.2%
Round durations (s): 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 20s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
