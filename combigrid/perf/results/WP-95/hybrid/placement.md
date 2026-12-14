A/B `e2e`: A=`WP-95-before` B=`WP-95-hyb-noreset`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d7/L7 | total | 687.53ms | 692.15ms | 0.996 | [0.990, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 687.03ms | 691.60ms | 0.996 | [0.990, 1.002] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 420.30us | 431.34us | 0.962 | [0.893, 1.038] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.476s | 1.488s | 0.992 | [0.988, 0.996] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.474s | 1.486s | 0.992 | [0.988, 0.996] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.16ms | 1.41ms | 0.958 | [0.614, 1.494] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.972s | 7.057s | 0.987 | [0.981, 0.992] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.970s | 7.056s | 0.987 | [0.982, 0.991] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 973.30us | 1.21ms | 0.845 | [0.464, 1.539] | ~ (noise) |

Sum of medians (total, common cases): A = 9.135s, B = 9.237s, saved = -102122955.0ns (0.989x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/cc-uq/b0/d7/L7`: A 4.36e-12 -> B 4.36e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d7/L7 | 13.4 MiB | 13.4 MiB | 1.002 | 2.6% / 1.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.4 MiB | 29.2 MiB | 0.994 | 2.8% / 4.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.1 MiB | 28.1 MiB | 1.000 | 8.0% / 6.8% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `quad/sg/cc-uq/b0/d7/L7` 13.4 MiB -> 13.4 MiB (1.002x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.2%, 0.2%
Round durations (s): 37, 37, 37, 37, 37 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 187s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
