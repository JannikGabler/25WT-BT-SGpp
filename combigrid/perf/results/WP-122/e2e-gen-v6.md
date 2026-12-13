A/B `e2e`: A=`WP-122-before` B=`WP-122-v6`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | total | 485.80ms | 486.16ms | 0.998 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.95ms | 481.14ms | 0.999 | [0.990, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.59ms | 3.77ms | 0.905 | [0.803, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.71ms | 208.49ms | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.66ms | 202.11ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.50ms | 4.67ms | 0.966 | [0.789, 1.184] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.188s | 1.191s | 0.998 | [0.995, 1.000] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.174s | 1.175s | 0.999 | [0.997, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.45ms | 7.56ms | 0.757 | [0.672, 0.852] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.149s | 1.154s | 0.996 | [0.994, 0.999] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.122s | 1.123s | 0.999 | [0.996, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.15ms | 16.04ms | 0.811 | [0.779, 0.844] | SLOWER |

Sum of medians (total, common cases): A = 3.031s, B = 3.039s, saved = -8587158.5ns (0.997x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b1/d15/L6`: A 2.01e-10 -> B 2.01e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | 15.8 MiB | 16.1 MiB | 1.019 | 1.9% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.8 MiB | 17.1 MiB | 1.019 | 1.5% / 1.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.3 MiB | 51.8 MiB | 1.029 | 0.4% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 80.9 MiB | 82.7 MiB | 1.022 | 0.5% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 1.022; largest B/A: `quad/dsg/equi-exp/b1/d15/L7` 50.3 MiB -> 51.8 MiB (1.029x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.1%, 0.1%, 0.1%, 0.2%, 0.2%, 0.2%
Round durations (s): 13, 13, 13, 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 104s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
