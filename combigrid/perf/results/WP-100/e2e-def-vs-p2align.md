A/B `e2e`: A=`v-def` B=`v-p2align`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 86.05ms | 82.88ms | 1.044 | [1.015, 1.075] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 83.06ms | 80.01ms | 1.045 | [1.014, 1.077] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 570.25us | 544.55us | 1.072 | [0.876, 1.311] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 205.09ms | 196.24ms | 1.045 | [1.040, 1.051] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 204.03ms | 195.25ms | 1.045 | [1.041, 1.050] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 519.69us | 499.64us | 0.964 | [0.747, 1.244] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.185s | 1.138s | 1.042 | [1.036, 1.047] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.183s | 1.136s | 1.042 | [1.037, 1.048] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 408.57us | 765.18us | 0.882 | [0.309, 2.514] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.537s | 5.379s | 1.030 | [1.026, 1.034] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.536s | 5.377s | 1.030 | [1.026, 1.034] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 363.38us | 895.92us | 0.486 | [0.296, 0.799] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.194s | 1.171s | 1.017 | [1.011, 1.023] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.179s | 1.156s | 1.017 | [1.011, 1.024] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.64ms | 5.67ms | 0.995 | [0.853, 1.162] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.156s | 1.146s | 1.009 | [1.003, 1.015] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.129s | 1.119s | 1.009 | [1.003, 1.015] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.76ms | 12.84ms | 1.001 | [0.971, 1.031] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.65ms | 239.71ms | 1.030 | [1.024, 1.035] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.62ms | 238.64ms | 1.030 | [1.026, 1.034] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 582.12us | 589.74us | 0.912 | [0.705, 1.180] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.479s | 1.435s | 1.031 | [1.027, 1.034] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.477s | 1.434s | 1.030 | [1.027, 1.034] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 341.73us | 273.50us | 1.177 | [0.960, 1.443] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.974s | 6.857s | 1.014 | [1.004, 1.023] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.973s | 6.856s | 1.014 | [1.004, 1.023] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 353.47us | 353.53us | 0.985 | [0.423, 2.297] | ~ (noise) |

Sum of medians (total, common cases): A = 18.062s, B = 17.645s, saved = 417.45ms (1.024x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.4 MiB | 45.1 MiB | 0.994 | 3.8% / 2.3% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.5 MiB | 18.9 MiB | 1.021 | 5.3% / 2.5% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.5 MiB | 28.0 MiB | 0.983 | 8.5% / 4.1% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 26.8 MiB | 0.956 | 3.6% / 5.5% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 1.000 | 0.2% / 0.2% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.3 MiB | 1.000 | 0.2% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 18.8 MiB | 1.004 | 3.2% / 1.7% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.6 MiB | 29.9 MiB | 1.048 | 6.9% / 7.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.6 MiB | 29.3 MiB | 1.026 | 4.5% / 6.7% | ~ |

Peak memory (common cases): geomean B/A = 1.003; largest B/A: `quad/dsg/cc-uq/b0/d7/L10` 28.6 MiB -> 29.9 MiB (1.048x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 73, 73, 73, 73, 73 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 366s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
