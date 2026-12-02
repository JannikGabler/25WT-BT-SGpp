A/B `e2e`: A=`v-def` B=`v-used`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.72ms | 83.55ms | 1.026 | [1.013, 1.038] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.76ms | 80.64ms | 1.027 | [1.016, 1.038] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 556.42us | 569.69us | 0.964 | [0.788, 1.180] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.49ms | 197.98ms | 1.033 | [1.028, 1.039] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.62ms | 197.11ms | 1.034 | [1.030, 1.038] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 497.83us | 507.95us | 0.985 | [0.764, 1.271] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181s | 1.140s | 1.036 | [1.032, 1.040] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.180s | 1.139s | 1.036 | [1.032, 1.040] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 385.03us | 396.07us | 0.889 | [0.562, 1.407] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.545s | 5.389s | 1.029 | [1.025, 1.033] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.543s | 5.388s | 1.029 | [1.025, 1.033] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 360.59us | 885.51us | 0.828 | [0.323, 2.127] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.193s | 1.166s | 1.023 | [1.019, 1.028] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.178s | 1.152s | 1.024 | [1.019, 1.028] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.67ms | 5.64ms | 1.004 | [0.860, 1.172] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.153s | 1.138s | 1.013 | [1.009, 1.017] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.124s | 1.111s | 1.013 | [1.009, 1.017] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.83ms | 12.75ms | 1.015 | [0.985, 1.046] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.94ms | 239.96ms | 1.023 | [1.005, 1.042] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.97ms | 239.02ms | 1.023 | [1.005, 1.042] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 603.22us | 587.78us | 1.022 | [0.951, 1.098] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.479s | 1.437s | 1.029 | [1.025, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.478s | 1.435s | 1.029 | [1.026, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 277.06us | 485.95us | 0.763 | [0.401, 1.451] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.979s | 6.823s | 1.023 | [1.017, 1.029] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.977s | 6.822s | 1.023 | [1.019, 1.028] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 529.67us | 357.03us | 1.143 | [0.550, 2.377] | ~ (noise) |

Sum of medians (total, common cases): A = 18.066s, B = 17.615s, saved = 451.63ms (1.026x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.1 MiB | 45.2 MiB | 1.002 | 3.8% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.6 MiB | 18.6 MiB | 1.004 | 1.9% / 2.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.0 MiB | 29.0 MiB | 1.001 | 7.5% / 5.0% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 27.7 MiB | 0.989 | 4.0% / 6.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.3 MiB | 54.4 MiB | 1.001 | 0.4% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.3 MiB | 0.999 | 0.4% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.6 MiB | 18.8 MiB | 1.007 | 2.0% / 1.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.5 MiB | 30.0 MiB | 1.018 | 8.7% / 9.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.5 MiB | 28.6 MiB | 1.003 | 5.4% / 4.9% | ~ |

Peak memory (common cases): geomean B/A = 1.003; largest B/A: `quad/dsg/cc-uq/b0/d7/L10` 29.5 MiB -> 30.0 MiB (1.018x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.3 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 73, 73, 73, 73, 73 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 366s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
