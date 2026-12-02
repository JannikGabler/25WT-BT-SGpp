A/B `e2e`: A=`v-def` B=`v-1to1`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.53ms | 81.50ms | 1.050 | [1.043, 1.057] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.67ms | 78.59ms | 1.050 | [1.042, 1.057] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 563.83us | 495.87us | 1.094 | [0.894, 1.339] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.79ms | 196.92ms | 1.040 | [1.035, 1.045] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.94ms | 196.08ms | 1.040 | [1.036, 1.044] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 497.76us | 486.16us | 1.008 | [0.781, 1.301] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.181s | 1.135s | 1.041 | [1.037, 1.045] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.134s | 1.041 | [1.037, 1.045] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 339.15us | 318.19us | 1.031 | [0.437, 2.434] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.537s | 5.439s | 1.021 | [1.014, 1.028] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.536s | 5.434s | 1.021 | [1.014, 1.028] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 357.31us | 360.73us | 0.639 | [0.138, 2.972] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.196s | 1.164s | 1.028 | [1.021, 1.035] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.180s | 1.149s | 1.029 | [1.023, 1.035] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.65ms | 5.67ms | 0.995 | [0.853, 1.162] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.154s | 1.147s | 1.010 | [0.998, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.126s | 1.119s | 1.010 | [1.000, 1.021] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.87ms | 12.90ms | 1.043 | [0.905, 1.203] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.63ms | 236.43ms | 1.045 | [1.038, 1.052] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.69ms | 235.50ms | 1.046 | [1.038, 1.053] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 583.59us | 581.43us | 1.005 | [0.935, 1.080] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.479s | 1.424s | 1.039 | [1.035, 1.043] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.478s | 1.423s | 1.039 | [1.035, 1.042] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 478.27us | 322.81us | 1.014 | [0.659, 1.560] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.982s | 6.830s | 1.022 | [1.016, 1.028] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.981s | 6.828s | 1.022 | [1.018, 1.027] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 349.41us | 337.96us | 0.995 | [0.651, 1.521] | ~ (noise) |

Sum of medians (total, common cases): A = 18.067s, B = 17.653s, saved = 413.44ms (1.023x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.1 MiB | 45.0 MiB | 0.998 | 2.8% / 1.4% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.9 MiB | 1.010 | 4.0% / 2.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.7 MiB | 29.3 MiB | 1.024 | 6.1% / 7.4% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.6 MiB | 27.9 MiB | 0.975 | 5.8% / 5.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 1.001 | 0.3% / 0.6% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.5 MiB | 1.001 | 0.1% / 0.1% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 19.0 MiB | 1.018 | 5.2% / 6.3% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.4 MiB | 28.6 MiB | 1.006 | 8.2% / 5.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.1 MiB | 29.5 MiB | 1.049 | 7.9% / 3.8% | ~ |

Peak memory (common cases): geomean B/A = 1.009; largest B/A: `quad/dsg/cc-uq/b0/d10/L7` 28.1 MiB -> 29.5 MiB (1.049x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.3 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.1%, 0.2%, 0.1%
Round durations (s): 73, 73, 73, 73, 73 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 366s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
