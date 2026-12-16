A/B `e2e`: A=`WP-44-part1` B=`WP-44-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.49ms | 80.83ms | 1.033 | [1.021, 1.045] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.63ms | 77.84ms | 1.035 | [1.022, 1.047] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 640.30us | 662.72us | 0.950 | [0.662, 1.364] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 197.26ms | 185.63ms | 1.061 | [1.041, 1.081] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.41ms | 184.78ms | 1.060 | [1.042, 1.080] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 513.82us | 522.06us | 1.093 | [0.847, 1.410] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.139s | 1.082s | 1.052 | [1.044, 1.060] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.138s | 1.080s | 1.053 | [1.044, 1.061] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.42ms | 1.42ms | 0.797 | [0.394, 1.612] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.400s | 5.152s | 1.046 | [1.042, 1.051] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.398s | 5.150s | 1.047 | [1.042, 1.051] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.11ms | 1.18ms | 0.857 | [0.440, 1.668] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.167s | 1.129s | 1.032 | [1.027, 1.037] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.153s | 1.116s | 1.032 | [1.026, 1.038] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.04ms | 5.85ms | 1.045 | [0.895, 1.219] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.140s | 1.111s | 1.024 | [1.016, 1.031] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.111s | 1.084s | 1.023 | [1.017, 1.029] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.41ms | 13.33ms | 1.054 | [0.911, 1.221] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 240.76ms | 230.98ms | 1.040 | [1.024, 1.057] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.69ms | 229.94ms | 1.040 | [1.024, 1.056] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 700.71us | 672.36us | 1.029 | [0.957, 1.106] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.452s | 1.399s | 1.039 | [1.030, 1.048] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.450s | 1.397s | 1.038 | [1.030, 1.048] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.38ms | 1.16ms | 1.109 | [0.968, 1.270] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.937s | 6.697s | 1.036 | [1.030, 1.042] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.935s | 6.693s | 1.036 | [1.031, 1.041] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.21ms | 1.20ms | 1.034 | [0.559, 1.913] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.67ms | 51.68ms | 0.988 | [0.916, 1.067] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.25ms | 51.28ms | 0.989 | [0.915, 1.068] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 261.83us | 283.00us | 0.953 | [0.895, 1.015] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.97ms | 42.01ms | 1.213 | [0.859, 1.711] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.74ms | 41.78ms | 1.214 | [0.859, 1.715] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 130.18us | 128.30us | 1.019 | [0.960, 1.081] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 178.64ms | 176.61ms | 0.959 | [0.868, 1.061] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 178.45ms | 176.42ms | 0.959 | [0.868, 1.061] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 135.91us | 137.73us | 0.954 | [0.887, 1.027] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 150.52ms | 148.59ms | 1.041 | [0.983, 1.102] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 150.35ms | 148.39ms | 1.041 | [0.983, 1.102] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 127.32us | 130.25us | 0.969 | [0.899, 1.045] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 396.64ms | 392.03ms | 1.013 | [0.993, 1.034] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 396.53ms | 391.92ms | 1.013 | [0.993, 1.034] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 85.14us | 80.04us | 1.026 | [0.868, 1.213] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.60ms | 6.59ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.50ms | 6.49ms | 1.002 | [0.996, 1.007] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 62.02us | 61.11us | 1.016 | [0.989, 1.043] | ~ (noise) |

Sum of medians (total, common cases): A = 18.584s, B = 17.886s, saved = 697.98ms (1.039x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 45.3 MiB | 45.5 MiB | 1.004 | 2.8% / 2.3% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.5 MiB | 19.7 MiB | 1.009 | 2.4% / 1.0% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.5 MiB | 29.6 MiB | 1.006 | 1.7% / 2.7% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.9 MiB | 27.9 MiB | 1.000 | 2.6% / 3.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 50.6 MiB | 50.7 MiB | 1.002 | 0.3% / 0.3% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 81.2 MiB | 81.1 MiB | 1.000 | 0.4% / 0.2% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.7 MiB | 19.7 MiB | 0.999 | 1.5% / 3.5% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.2 MiB | 29.1 MiB | 0.997 | 2.5% / 3.6% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.9 MiB | 28.4 MiB | 0.984 | 6.4% / 3.4% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.1 MiB | 16.2 MiB | 1.006 | 2.3% / 1.4% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.0 MiB | 13.1 MiB | 1.006 | 1.7% / 1.6% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.9 MiB | 13.0 MiB | 1.001 | 1.4% / 1.3% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 12.9 MiB | 0.994 | 1.9% / 0.6% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.8 MiB | 12.8 MiB | 1.001 | 1.2% / 1.7% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.7 MiB | 12.8 MiB | 1.012 | 2.6% / 0.8% | ~ |

Peak memory (common cases): geomean B/A = 1.001; largest B/A: `interp/dsg/equi/b0/d3/L5/p64` 12.7 MiB -> 12.8 MiB (1.012x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.6%, 0.5%, 0.4%, 0.4%
Round durations (s): 77, 77, 76, 76, 76 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 382s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
