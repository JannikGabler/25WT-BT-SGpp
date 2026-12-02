A/B `e2e`: A=`v-nocf-old` B=`v-nocf`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.75ms | 85.52ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.65ms | 82.50ms | 0.999 | [0.990, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 596.65us | 553.63us | 1.685 | [0.663, 4.280] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.56ms | 204.75ms | 1.006 | [0.982, 1.030] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.71ms | 203.89ms | 1.006 | [0.982, 1.031] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 496.43us | 516.20us | 0.971 | [0.753, 1.253] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.182s | 1.182s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.181s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 327.83us | 384.68us | 0.886 | [0.497, 1.578] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.536s | 5.536s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.534s | 5.535s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 375.32us | 374.98us | 1.006 | [0.757, 1.335] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.193s | 1.195s | 0.998 | [0.994, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.178s | 1.180s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.67ms | 5.68ms | 0.992 | [0.850, 1.158] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.155s | 1.155s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.126s | 1.127s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.03ms | 12.99ms | 1.003 | [0.973, 1.033] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.67ms | 247.70ms | 0.996 | [0.992, 1.000] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.72ms | 246.74ms | 0.996 | [0.992, 1.000] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 591.06us | 604.19us | 0.984 | [0.916, 1.058] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.479s | 1.479s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.478s | 1.478s | 1.002 | [0.998, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 296.89us | 326.72us | 1.013 | [0.460, 2.231] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.977s | 6.978s | 1.002 | [0.987, 1.017] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.976s | 6.976s | 1.002 | [0.987, 1.017] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 397.81us | 360.80us | 1.105 | [0.398, 3.067] | ~ (noise) |

Sum of medians (total, common cases): A = 18.058s, B = 18.063s, saved = -4424144.0ns (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.1 MiB | 45.1 MiB | 0.999 | 2.1% / 3.2% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.8 MiB | 18.5 MiB | 0.985 | 1.9% / 3.6% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.3 MiB | 29.1 MiB | 0.995 | 4.1% / 5.1% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.3 MiB | 28.6 MiB | 1.049 | 4.9% / 6.1% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.3 MiB | 0.998 | 0.2% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.3 MiB | 1.000 | 0.2% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.8 MiB | 18.6 MiB | 0.986 | 2.4% / 1.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.9 MiB | 29.4 MiB | 1.017 | 1.6% / 4.6% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.3 MiB | 28.3 MiB | 1.000 | 6.3% / 4.2% | ~ |

Peak memory (common cases): geomean B/A = 1.003; largest B/A: `quad/dsg/equi-exp/b0/d10/L7` 27.3 MiB -> 28.6 MiB (1.049x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.3%, 0.1%, 0.1%
Round durations (s): 74, 74, 74, 74, 74 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 371s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
