A/B `e2e`: A=`WP-122-before` B=`WP-122-after`, 16 thread(s), 10 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.21ms | 20.23ms | 0.993 | [0.955, 1.031] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.11ms | 17.07ms | 1.001 | [0.973, 1.031] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.46ms | 1.46ms | 1.042 | [0.823, 1.320] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.11ms | 2.11ms | 1.022 | [0.975, 1.071] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.21ms | 1.21ms | 1.021 | [0.967, 1.079] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 457.98us | 457.60us | 1.038 | [0.968, 1.114] | ~ (noise) |

Sum of medians (total, common cases): A = 22.32ms, B = 22.34ms, saved = -18542.5ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `mivec/sg/cc-exp/b1/d15/S10/n300`: A 1.92e-03 -> B 1.92e-03 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.2 MiB | 12.2 MiB | 0.999 | 2.4% / 3.2% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.1 MiB | 12.1 MiB | 1.003 | 1.6% / 2.5% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `mivec/sg/cc-exp/b1/d20/S7/n300` 12.1 MiB -> 12.1 MiB (1.003x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.5 MiB, B 9.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.0%, 0.9%, 0.7%, 0.8%, 0.1%, 0.0%, 0.3%, 0.9%, 0.0%
Round durations (s): 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
