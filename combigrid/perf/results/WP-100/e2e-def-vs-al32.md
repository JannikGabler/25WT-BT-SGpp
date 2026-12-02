A/B `e2e`: A=`v-def` B=`v-al32`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.43ms | 86.01ms | 0.994 | [0.989, 1.000] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.83ms | 83.09ms | 0.996 | [0.991, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 558.52us | 547.97us | 0.756 | [0.366, 1.561] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.52ms | 197.67ms | 1.035 | [1.029, 1.040] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.63ms | 196.81ms | 1.035 | [1.030, 1.039] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 497.06us | 510.19us | 0.988 | [0.766, 1.275] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.182s | 1.148s | 1.031 | [1.027, 1.035] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.147s | 1.031 | [1.027, 1.035] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 418.63us | 753.09us | 0.728 | [0.281, 1.886] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.538s | 5.414s | 1.023 | [1.019, 1.027] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.537s | 5.412s | 1.023 | [1.019, 1.027] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 895.50us | 910.59us | 0.996 | [0.326, 3.037] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.195s | 1.191s | 1.002 | [0.998, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.181s | 1.177s | 1.003 | [0.998, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.99ms | 6.02ms | 0.981 | [0.840, 1.144] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.154s | 1.154s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.126s | 1.125s | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.99ms | 13.23ms | 0.986 | [0.957, 1.016] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 247.10ms | 235.90ms | 1.047 | [1.043, 1.051] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 246.11ms | 234.97ms | 1.047 | [1.043, 1.051] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 609.57us | 590.23us | 1.103 | [0.845, 1.440] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.480s | 1.420s | 1.041 | [1.035, 1.046] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.479s | 1.418s | 1.041 | [1.035, 1.046] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 483.16us | 278.18us | 1.442 | [0.794, 2.620] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.972s | 6.810s | 1.025 | [1.019, 1.031] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.971s | 6.809s | 1.025 | [1.020, 1.029] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 359.47us | 343.76us | 1.129 | [0.739, 1.726] | ~ (noise) |

Sum of medians (total, common cases): A = 18.059s, B = 17.656s, saved = 402.55ms (1.023x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.1 MiB | 45.2 MiB | 1.002 | 3.0% / 1.2% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.9 MiB | 1.016 | 2.9% / 1.1% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.8 MiB | 29.1 MiB | 1.010 | 4.0% / 7.4% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.3 MiB | 27.4 MiB | 0.967 | 7.9% / 10.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 1.001 | 0.4% / 0.2% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.4 MiB | 1.001 | 0.2% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.6 MiB | 18.7 MiB | 1.006 | 2.5% / 1.4% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.3 MiB | 28.7 MiB | 0.981 | 7.6% / 11.7% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.2 MiB | 28.8 MiB | 1.023 | 3.4% / 7.1% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `quad/dsg/cc-uq/b0/d10/L7` 28.2 MiB -> 28.8 MiB (1.023x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 73, 73, 73, 73, 73 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 366s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
