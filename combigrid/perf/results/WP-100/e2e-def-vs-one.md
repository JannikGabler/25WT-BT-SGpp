A/B `e2e`: A=`v-def` B=`v-one`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.21ms | 87.29ms | 0.979 | [0.974, 0.984] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.36ms | 84.35ms | 0.979 | [0.975, 0.983] | SLOWER |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 540.78us | 523.81us | 1.042 | [0.852, 1.275] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.74ms | 204.80ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.88ms | 203.95ms | 0.997 | [0.985, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 508.65us | 485.95us | 1.028 | [0.796, 1.326] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.182s | 1.199s | 0.981 | [0.967, 0.996] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.198s | 0.981 | [0.967, 0.996] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 288.58us | 402.77us | 0.714 | [0.449, 1.135] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.538s | 5.605s | 0.990 | [0.985, 0.995] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.536s | 5.604s | 0.990 | [0.985, 0.995] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 359.75us | 380.42us | 0.987 | [0.432, 2.256] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.193s | 1.211s | 0.986 | [0.982, 0.990] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.179s | 1.196s | 0.986 | [0.982, 0.990] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.68ms | 5.66ms | 1.015 | [0.870, 1.185] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.154s | 1.163s | 0.989 | [0.982, 0.997] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.126s | 1.136s | 0.989 | [0.981, 0.996] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.81ms | 12.92ms | 0.991 | [0.961, 1.021] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.80ms | 241.97ms | 1.018 | [1.015, 1.022] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.84ms | 241.06ms | 1.019 | [1.015, 1.022] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 590.72us | 590.51us | 1.011 | [0.941, 1.087] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.480s | 1.463s | 1.010 | [1.005, 1.016] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.479s | 1.462s | 1.010 | [1.005, 1.015] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 316.73us | 495.80us | 0.816 | [0.414, 1.606] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.975s | 7.025s | 0.993 | [0.988, 0.999] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.974s | 7.024s | 0.993 | [0.989, 0.998] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 351.93us | 387.13us | 0.681 | [0.379, 1.223] | ~ (noise) |

Sum of medians (total, common cases): A = 18.058s, B = 18.201s, saved = -142317025.0ns (0.992x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 44.9 MiB | 44.9 MiB | 1.000 | 4.2% / 3.4% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.6 MiB | 18.8 MiB | 1.008 | 4.5% / 3.2% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.2 MiB | 29.5 MiB | 1.011 | 5.6% / 4.7% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 28.2 MiB | 1.007 | 1.3% / 8.0% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.3 MiB | 54.6 MiB | 1.005 | 0.6% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.6 MiB | 1.003 | 0.3% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 18.9 MiB | 1.013 | 2.9% / 1.3% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.1 MiB | 28.9 MiB | 1.028 | 4.5% / 6.5% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.7 MiB | 29.2 MiB | 1.018 | 2.7% / 4.6% | ~ |

Peak memory (common cases): geomean B/A = 1.010; largest B/A: `quad/dsg/cc-uq/b0/d7/L10` 28.1 MiB -> 28.9 MiB (1.028x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 74, 74, 74, 74, 74 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 371s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
