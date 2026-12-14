A/B `e2e`: A=`WP-95-hyb-noreset` B=`WP-95-hyb-reset`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d7/L7 | total | 692.86ms | 692.37ms | 1.000 | [0.990, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 692.34ms | 691.83ms | 1.000 | [0.990, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 433.01us | 443.07us | 0.970 | [0.900, 1.046] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.490s | 1.489s | 1.003 | [0.997, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.488s | 1.487s | 1.003 | [0.997, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.39ms | 1.46ms | 0.940 | [0.821, 1.077] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 7.053s | 7.054s | 1.002 | [0.987, 1.017] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 7.051s | 7.052s | 1.002 | [0.987, 1.017] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 978.26us | 982.24us | 1.089 | [0.713, 1.665] | ~ (noise) |

Sum of medians (total, common cases): A = 9.235s, B = 9.236s, saved = -354651.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/cc-uq/b0/d7/L7`: A 4.36e-12 -> B 4.36e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d7/L7 | 13.6 MiB | 13.5 MiB | 0.991 | 2.6% / 2.1% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.1 MiB | 29.3 MiB | 1.009 | 4.8% / 3.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.7 MiB | 29.4 MiB | 1.061 | 7.0% / 8.5% | ~ |

Peak memory (common cases): geomean B/A = 1.020; largest B/A: `quad/dsg/cc-uq/b0/d10/L7` 27.7 MiB -> 29.4 MiB (1.061x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 11.1 MiB, B 10.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 38, 37, 37, 38, 38 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 188s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
