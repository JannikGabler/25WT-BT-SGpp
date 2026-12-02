A/B `e2e`: A=`v-def` B=`v-cfnone`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.30ms | 85.00ms | 1.007 | [1.002, 1.012] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.39ms | 82.17ms | 1.007 | [1.003, 1.011] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 562.43us | 560.26us | 1.025 | [0.838, 1.254] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.78ms | 204.81ms | 0.988 | [0.961, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.94ms | 203.93ms | 0.991 | [0.974, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 486.37us | 513.61us | 0.627 | [0.191, 2.061] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181s | 1.187s | 0.995 | [0.991, 0.999] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.180s | 1.186s | 0.995 | [0.991, 0.999] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 388.67us | 328.11us | 1.232 | [0.893, 1.701] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.534s | 5.536s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.532s | 5.534s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 896.13us | 885.44us | 0.999 | [0.319, 3.131] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.193s | 1.181s | 1.010 | [1.006, 1.014] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.179s | 1.167s | 1.010 | [1.007, 1.014] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.64ms | 5.66ms | 0.989 | [0.847, 1.154] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.154s | 1.149s | 1.004 | [1.000, 1.008] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.126s | 1.121s | 1.004 | [1.000, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.07ms | 12.68ms | 0.992 | [0.886, 1.111] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.88ms | 243.25ms | 1.021 | [1.005, 1.037] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.85ms | 242.33ms | 1.021 | [1.005, 1.037] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 590.85us | 579.54us | 1.000 | [0.931, 1.075] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.480s | 1.473s | 1.005 | [1.001, 1.008] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.478s | 1.471s | 1.005 | [1.001, 1.009] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 480.93us | 506.14us | 0.924 | [0.415, 2.056] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.985s | 6.929s | 1.016 | [1.000, 1.033] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.984s | 6.928s | 1.016 | [1.000, 1.033] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 340.41us | 349.90us | 0.900 | [0.589, 1.376] | ~ (noise) |

Sum of medians (total, common cases): A = 18.064s, B = 17.988s, saved = 76.21ms (1.004x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.0 MiB | 45.0 MiB | 1.000 | 1.9% / 1.1% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.7 MiB | 1.001 | 3.2% / 1.1% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.5 MiB | 29.3 MiB | 0.995 | 12.7% / 7.6% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.4 MiB | 27.7 MiB | 1.012 | 10.3% / 9.1% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 1.000 | 0.2% / 0.3% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.3 MiB | 0.999 | 0.1% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.8 MiB | 18.5 MiB | 0.984 | 3.4% / 4.1% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.8 MiB | 29.3 MiB | 1.017 | 6.3% / 5.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.1 MiB | 28.8 MiB | 1.025 | 7.5% / 9.1% | ~ |

Peak memory (common cases): geomean B/A = 1.004; largest B/A: `quad/dsg/cc-uq/b0/d10/L7` 28.1 MiB -> 28.8 MiB (1.025x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.2%, 0.1%
Round durations (s): 74, 74, 74, 74, 74 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 370s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
