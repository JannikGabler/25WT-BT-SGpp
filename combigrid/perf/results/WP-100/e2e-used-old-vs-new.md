A/B `e2e`: A=`v-used-old` B=`v-used`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.87ms | 83.81ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.91ms | 80.85ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 564.03us | 560.89us | 0.745 | [0.343, 1.618] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 197.04ms | 198.01ms | 0.993 | [0.981, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.15ms | 197.13ms | 0.993 | [0.981, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 517.94us | 511.16us | 1.013 | [0.785, 1.307] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.136s | 1.141s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.135s | 1.140s | 0.997 | [0.993, 1.000] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 415.76us | 328.95us | 1.388 | [0.455, 4.232] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.377s | 5.389s | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.376s | 5.387s | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 366.25us | 376.44us | 0.687 | [0.358, 1.320] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.166s | 1.172s | 0.993 | [0.985, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.151s | 1.157s | 0.993 | [0.985, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.74ms | 5.68ms | 1.023 | [0.876, 1.193] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.140s | 1.140s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.111s | 1.112s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.13ms | 13.21ms | 0.998 | [0.968, 1.028] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.70ms | 240.09ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.80ms | 239.08ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 585.48us | 608.73us | 0.965 | [0.898, 1.037] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.437s | 1.437s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.435s | 1.436s | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 483.65us | 273.78us | 1.537 | [0.931, 2.535] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.822s | 6.827s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.821s | 6.826s | 1.000 | [0.995, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 355.70us | 352.84us | 0.889 | [0.582, 1.359] | ~ (noise) |

Sum of medians (total, common cases): A = 17.599s, B = 17.629s, saved = -30004356.0ns (0.998x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 44.9 MiB | 45.0 MiB | 1.003 | 2.8% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.8 MiB | 18.7 MiB | 0.994 | 2.6% / 2.0% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.1 MiB | 29.8 MiB | 1.026 | 8.1% / 8.5% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.5 MiB | 27.9 MiB | 1.014 | 4.9% / 2.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 0.999 | 0.2% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.4 MiB | 1.000 | 0.4% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.9 MiB | 18.7 MiB | 0.991 | 4.3% / 3.6% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.6 MiB | 28.3 MiB | 0.958 | 11.7% / 9.3% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.3 MiB | 29.2 MiB | 1.030 | 6.0% / 5.4% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `quad/dsg/cc-uq/b0/d10/L7` 28.3 MiB -> 29.2 MiB (1.030x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.2 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.1%, 0.1%, 0.1%
Round durations (s): 72, 72, 72, 72, 72 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 361s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
