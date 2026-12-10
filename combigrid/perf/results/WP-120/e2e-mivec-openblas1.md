A/B `e2e`: A=`WP-120-before` B=`WP-120-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 663.78ms | 664.07ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 660.58ms | 660.75ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.69ms | 2.73ms | 0.983 | [0.971, 0.994] | SLOWER |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.82ms | 322.56ms | 0.998 | [0.982, 1.014] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 314.92ms | 314.38ms | 0.999 | [0.975, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.29ms | 7.65ms | 0.956 | [0.944, 0.967] | SLOWER |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.79ms | 19.95ms | 0.982 | [0.900, 1.072] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.15ms | 17.14ms | 0.984 | [0.895, 1.081] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.46ms | 2.55ms | 0.997 | [0.932, 1.067] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.22ms | 2.16ms | 1.025 | [0.985, 1.067] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 0.999 | [0.922, 1.081] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 885.37us | 782.29us | 1.112 | [1.033, 1.196] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.567s | 1.567s | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.566s | 1.567s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.19ms | 722.43us | 1.645 | [1.598, 1.693] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.48ms | 550.86ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.08ms | 549.99ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.22ms | 682.07us | 1.795 | [1.733, 1.859] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.844s | 1.844s | 1.006 | [0.992, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.843s | 1.843s | 1.006 | [0.992, 1.020] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.21ms | 734.38us | 1.646 | [1.632, 1.660] | faster |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.33ms | 495.24ms | 0.998 | [0.975, 1.022] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.70ms | 491.86ms | 0.998 | [0.975, 1.023] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.45ms | 3.16ms | 1.004 | [0.777, 1.296] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.67ms | 314.79ms | 1.003 | [0.999, 1.007] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.58ms | 311.29ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.79ms | 3.11ms | 1.216 | [1.206, 1.225] | faster |

Sum of medians (total, common cases, group suite): A = 1.009s, B = 1.009s, saved = -110278.0ns (1.000x)
Sum of medians (total, common cases, group expensive/): A = 4.774s, B = 4.773s, saved = 1.36ms (1.000x)
Result sanity (rel. error vs exact): worst growth in `mivec/sg/cc-exp/b1/d5/S16/n1000`: A 1.34e-13 -> B 1.34e-13 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.7 MiB | 12.4 MiB | 0.977 | 1.6% / 3.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.4 MiB | 13.7 MiB | 0.951 | 1.3% / 1.4% | MEM- |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.5 MiB | 12.0 MiB | 0.955 | 1.9% / 2.5% | MEM- |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 11.9 MiB | 12.0 MiB | 1.010 | 1.7% / 0.7% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 11.9 MiB | 12.0 MiB | 1.006 | 2.8% / 2.3% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.0 MiB | 12.0 MiB | 1.002 | 3.4% / 2.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 11.9 MiB | 11.9 MiB | 1.000 | 2.4% / 2.5% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 12.5 MiB | 12.4 MiB | 0.992 | 2.0% / 2.1% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 12.9 MiB | 12.6 MiB | 0.976 | 1.9% / 1.1% | ~ |

Peak memory (common cases): geomean B/A = 0.985; largest B/A: `mivec/sg/cc-exp/b1/d20/S7/n300` 11.9 MiB -> 12.0 MiB (1.010x); 0 MEM+, 2 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.4 MiB, B 9.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.1%, 0.3%, 0.2%
Round durations (s): 23, 23, 23, 23, 23 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 117s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
