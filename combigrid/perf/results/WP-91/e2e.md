A/B `e2e`: A=`WP-91-before` B=`WP-91-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 84.36ms | 84.86ms | 0.995 | [0.986, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.94ms | 81.25ms | 0.997 | [0.986, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 1.06ms | 1.10ms | 0.868 | [0.622, 1.211] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 197.16ms | 197.45ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.26ms | 196.48ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 557.47us | 555.02us | 1.006 | [0.780, 1.298] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.137s | 1.136s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.136s | 1.135s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 406.61us | 289.56us | 1.169 | [0.577, 2.368] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.376s | 5.376s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.374s | 5.375s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 371.34us | 370.65us | 1.004 | [0.655, 1.539] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.168s | 1.166s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.152s | 1.150s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.93ms | 5.87ms | 0.996 | [0.854, 1.163] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.143s | 1.141s | 1.003 | [0.999, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.112s | 1.110s | 1.002 | [0.999, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.70ms | 13.38ms | 1.030 | [0.990, 1.072] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 240.21ms | 240.24ms | 0.993 | [0.974, 1.013] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.00ms | 239.13ms | 0.993 | [0.974, 1.013] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 710.63us | 726.90us | 0.935 | [0.836, 1.046] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.437s | 1.437s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.435s | 1.435s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 325.39us | 567.74us | 0.674 | [0.336, 1.350] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.828s | 6.847s | 0.999 | [0.993, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.827s | 6.846s | 0.999 | [0.994, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 330.70us | 375.32us | 0.935 | [0.612, 1.429] | ~ (noise) |

Sum of medians (total, common cases): A = 17.611s, B = 17.626s, saved = -15395643.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.3 MiB | 46.1 MiB | 1.018 | 1.9% / 2.0% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.8 MiB | 19.0 MiB | 1.013 | 2.0% / 2.4% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 30.0 MiB | 28.9 MiB | 0.964 | 3.9% / 5.2% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.5 MiB | 28.2 MiB | 1.026 | 6.2% / 6.5% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.3 MiB | 54.5 MiB | 1.003 | 0.2% / 0.7% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.4 MiB | 1.001 | 0.2% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 18.8 MiB | 1.009 | 4.7% / 2.6% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.0 MiB | 29.5 MiB | 1.017 | 8.1% / 1.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.5 MiB | 29.4 MiB | 1.031 | 8.9% / 9.2% | ~ |

Peak memory (common cases): geomean B/A = 1.009; largest B/A: `quad/dsg/cc-uq/b0/d10/L7` 28.5 MiB -> 29.4 MiB (1.031x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.1 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 72, 72, 72, 72, 72 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 361s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
