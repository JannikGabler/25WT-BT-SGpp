A/B `e2e`: A=`WP-122-before` B=`WP-122-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | total | 485.45ms | 486.46ms | 0.998 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.56ms | 481.14ms | 0.999 | [0.990, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.61ms | 4.06ms | 0.888 | [0.823, 0.959] | SLOWER |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.83ms | 208.24ms | 0.998 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.76ms | 201.65ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.50ms | 4.95ms | 0.922 | [0.753, 1.130] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.189s | 1.193s | 0.999 | [0.992, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.175s | 1.176s | 1.001 | [0.995, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.47ms | 8.53ms | 0.642 | [0.579, 0.713] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.149s | 1.155s | 0.994 | [0.992, 0.997] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.122s | 1.123s | 0.998 | [0.996, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.14ms | 17.27ms | 0.760 | [0.745, 0.775] | SLOWER |

Sum of medians (total, common cases): A = 3.031s, B = 3.043s, saved = -11541329.0ns (0.996x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b1/d15/L6`: A 2.01e-10 -> B 2.01e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | 14.8 MiB | 15.9 MiB | 1.075 | 2.5% / 1.2% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 15.9 MiB | 17.0 MiB | 1.070 | 1.5% / 1.6% | MEM+ |
| quad/dsg/equi-exp/b1/d15/L7 | 49.3 MiB | 51.2 MiB | 1.039 | 0.6% / 0.3% | MEM+ |
| quad/dsg/equi-exp/b1/d20/L6 | 79.8 MiB | 82.8 MiB | 1.038 | 0.3% / 0.1% | MEM+ |

Peak memory (common cases): geomean B/A = 1.055; largest B/A: `quad/sg/equi-exp/b1/d15/L6` 14.8 MiB -> 15.9 MiB (1.075x); 4 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.7 MiB, B 9.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.1%, 0.2%, 0.1%, 0.2%
Round durations (s): 12, 12, 12, 12, 12, 12, 12, 12 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 99s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
