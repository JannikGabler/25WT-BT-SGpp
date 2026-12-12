A/B `e2e`: A=`WP-126-before` B=`WP-126-after`, 16 thread(s), 16 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.191s | 1.190s | 1.002 | [0.992, 1.013] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.177s | 1.176s | 1.002 | [0.992, 1.013] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.17ms | 5.44ms | 0.941 | [0.834, 1.061] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.151s | 1.153s | 0.993 | [0.983, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.124s | 1.125s | 0.994 | [0.985, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.83ms | 13.21ms | 0.975 | [0.876, 1.087] | ~ (noise) |

Sum of medians (total, common cases): A = 2.341s, B = 2.342s, saved = -777886.5ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b1/d15/L7`: A 8.38e-10 -> B 8.38e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b1/d15/L7 | 48.1 MiB | 49.4 MiB | 1.026 | 0.6% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 79.1 MiB | 79.8 MiB | 1.009 | 0.5% / 0.3% | ~ |

Peak memory (common cases): geomean B/A = 1.017; largest B/A: `quad/dsg/equi-exp/b1/d15/L7` 48.1 MiB -> 49.4 MiB (1.026x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.6 MiB, B 9.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 1.0%, 1.7%, 0.7%, 0.9%, 1.6%, 1.0%, 0.5%, 1.0%, 1.6%, 1.0%, 0.6%, 1.0%, 1.0%, 1.0%, 0.6%, 1.4%
Round durations (s): 10, 10, 10, 10, 10, 10, 9, 10, 10, 10, 9, 10, 10, 10, 10, 10 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 153s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
