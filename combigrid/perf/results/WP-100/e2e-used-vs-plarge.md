A/B `e2e`: A=`v-used` B=`v-used-plarge`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.65ms | 83.49ms | 1.001 | [0.991, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.72ms | 80.63ms | 1.001 | [0.991, 1.010] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 579.82us | 558.24us | 1.017 | [0.831, 1.245] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 197.83ms | 196.90ms | 1.005 | [1.000, 1.010] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.97ms | 196.10ms | 1.005 | [1.001, 1.008] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 505.79us | 491.33us | 1.020 | [0.791, 1.316] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.142s | 1.136s | 1.005 | [1.001, 1.009] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.141s | 1.135s | 1.005 | [1.001, 1.009] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 338.73us | 385.24us | 0.958 | [0.694, 1.323] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.391s | 5.380s | 1.002 | [0.996, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.390s | 5.379s | 1.002 | [0.996, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 892.50us | 370.72us | 1.403 | [0.646, 3.046] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.165s | 1.166s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.151s | 1.152s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.67ms | 5.81ms | 0.970 | [0.831, 1.133] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.139s | 1.139s | 0.996 | [0.987, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.111s | 1.111s | 0.996 | [0.988, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.79ms | 12.90ms | 0.988 | [0.959, 1.018] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 240.07ms | 239.97ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.11ms | 239.04ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 582.75us | 567.81us | 1.029 | [0.957, 1.107] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.437s | 1.437s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.436s | 1.436s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 298.64us | 292.42us | 1.098 | [0.849, 1.419] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.825s | 6.828s | 0.996 | [0.989, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.824s | 6.827s | 0.996 | [0.989, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 389.85us | 344.39us | 1.051 | [0.476, 2.323] | ~ (noise) |

Sum of medians (total, common cases): A = 17.621s, B = 17.606s, saved = 14.90ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 44.4 MiB | 45.1 MiB | 1.016 | 3.2% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.6 MiB | 0.998 | 3.8% / 0.8% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.3 MiB | 28.9 MiB | 0.986 | 6.7% / 6.2% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.9 MiB | 27.9 MiB | 0.998 | 5.8% / 5.6% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.5 MiB | 54.3 MiB | 0.998 | 0.3% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.3 MiB | 0.999 | 0.6% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.9 MiB | 18.9 MiB | 0.999 | 2.7% / 4.3% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.6 MiB | 29.3 MiB | 0.988 | 9.2% / 5.7% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.7 MiB | 28.7 MiB | 1.002 | 5.2% / 5.8% | ~ |

Peak memory (common cases): geomean B/A = 0.998; largest B/A: `quad/dsg/equi-exp/b0/d3/L16` 44.4 MiB -> 45.1 MiB (1.016x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 72, 72, 72, 72, 72 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 361s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
