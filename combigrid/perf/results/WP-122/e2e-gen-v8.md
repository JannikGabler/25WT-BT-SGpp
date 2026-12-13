A/B `e2e`: A=`WP-122-before` B=`WP-122-v8`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | total | 485.86ms | 485.80ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.05ms | 480.96ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.60ms | 3.58ms | 1.002 | [0.929, 1.082] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.95ms | 207.78ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.88ms | 201.73ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.51ms | 4.51ms | 0.998 | [0.815, 1.223] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.188s | 1.188s | 1.000 | [0.997, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.174s | 1.174s | 1.000 | [0.997, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.49ms | 5.48ms | 1.008 | [0.908, 1.118] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.150s | 1.149s | 1.001 | [0.998, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.122s | 1.121s | 1.001 | [0.998, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.25ms | 13.28ms | 1.004 | [0.984, 1.024] | ~ (noise) |

Sum of medians (total, common cases): A = 3.031s, B = 3.030s, saved = 894.42us (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b1/d15/L6`: A 2.01e-10 -> B 2.01e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | 15.8 MiB | 15.9 MiB | 1.009 | 3.8% / 1.8% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.8 MiB | 16.9 MiB | 1.008 | 2.3% / 0.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.4 MiB | 50.4 MiB | 1.001 | 0.5% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 80.8 MiB | 80.8 MiB | 1.000 | 0.7% / 0.2% | ~ |

Peak memory (common cases): geomean B/A = 1.005; largest B/A: `quad/sg/equi-exp/b1/d15/L6` 15.8 MiB -> 15.9 MiB (1.009x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.2%, 0.1%, 0.1%, 0.2%, 0.1%
Round durations (s): 13, 13, 13, 13, 13, 13, 13, 13 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 104s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
