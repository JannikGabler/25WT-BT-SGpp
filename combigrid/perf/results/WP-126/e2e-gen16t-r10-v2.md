A/B `e2e`: A=`WP-126-before` B=`WP-126-after`, 16 thread(s), 10 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | total | 486.09ms | 485.84ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.34ms | 480.62ms | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.51ms | 3.86ms | 0.900 | [0.843, 0.961] | SLOWER |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.64ms | 207.80ms | 0.999 | [0.992, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.55ms | 201.66ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.46ms | 4.55ms | 0.968 | [0.814, 1.151] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.184s | 1.179s | 1.010 | [0.995, 1.026] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.182s | 1.178s | 1.009 | [0.997, 1.020] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.17ms | 1.08ms | 1.298 | [0.697, 2.415] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.186s | 1.192s | 0.997 | [0.994, 1.000] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.172s | 1.176s | 0.998 | [0.995, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.18ms | 6.37ms | 0.789 | [0.722, 0.862] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.148s | 1.149s | 0.998 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.121s | 1.122s | 0.998 | [0.996, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.86ms | 13.25ms | 0.965 | [0.948, 0.981] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.152s | 1.152s | 1.001 | [0.989, 1.013] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.151s | 1.150s | 1.001 | [0.989, 1.013] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.09ms | 1.17ms | 0.929 | [0.902, 0.958] | SLOWER |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 349.68ms | 349.93ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.19ms | 348.38ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 643.90us | 721.53us | 0.912 | [0.816, 1.020] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 4.211s, B = 4.214s, saved = -3454324.5ns (0.999x)
Sum of medians (total, common cases, group expensive/): A = 1.502s, B = 1.502s, saved = 246.23us (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b1/d15/L6`: A 2.01e-10 -> B 2.01e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | 14.4 MiB | 14.9 MiB | 1.034 | 2.0% / 2.3% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 15.3 MiB | 15.9 MiB | 1.039 | 2.1% / 1.5% | MEM+ |
| quad/dsg/equi-exp/b0/d7/L10 | 27.3 MiB | 27.7 MiB | 1.014 | 6.9% / 6.2% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 48.1 MiB | 49.3 MiB | 1.025 | 0.5% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 79.2 MiB | 79.7 MiB | 1.007 | 0.4% / 0.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 12.6 MiB | 12.7 MiB | 1.009 | 3.5% / 4.1% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 14.6 MiB | 14.9 MiB | 1.020 | 2.1% / 1.4% | ~ |

Peak memory (common cases): geomean B/A = 1.021; largest B/A: `quad/sg/equi-exp/b1/d20/L5` 15.3 MiB -> 15.9 MiB (1.039x); 2 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.6 MiB, B 9.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.2%, 0.2%, 0.2%, 0.5%, 0.2%, 0.2%, 0.2%, 0.2%, 0.5%
Round durations (s): 23, 23, 23, 23, 23, 23, 23, 23, 23, 23 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 232s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
