A/B `e2e`: A=`WP-119-before` B=`WP-119-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.91ms | 257.01ms | 1.009 | [0.904, 1.126] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.46ms | 239.28ms | 1.012 | [0.906, 1.130] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.94ms | 17.70ms | 0.967 | [0.827, 1.131] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 247.31ms | 250.53ms | 0.993 | [0.982, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.50ms | 248.76ms | 0.993 | [0.982, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.82ms | 1.63ms | 1.049 | [0.919, 1.198] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.76ms | 497.70ms | 0.990 | [0.980, 1.001] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 490.98ms | 494.17ms | 0.992 | [0.981, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.52ms | 1.70ms | 0.723 | [0.455, 1.150] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 902.15ms | 902.06ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 900.13ms | 899.83ms | 1.003 | [0.995, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.13ms | 2.19ms | 1.100 | [0.532, 2.274] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.59ms | 240.58ms | 1.002 | [0.988, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.52ms | 238.49ms | 1.003 | [0.988, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.46ms | 1.48ms | 0.884 | [0.695, 1.124] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 493.30ms | 492.80ms | 0.997 | [0.983, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 484.59ms | 484.29ms | 0.996 | [0.982, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 6.34ms | 6.28ms | 1.006 | [0.898, 1.127] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 213.32ms | 213.38ms | 1.001 | [0.975, 1.029] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 202.18ms | 202.16ms | 1.000 | [0.974, 1.027] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 8.36ms | 8.30ms | 1.037 | [0.767, 1.401] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.397s | 2.397s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.395s | 2.395s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.68ms | 1.66ms | 0.849 | [0.483, 1.491] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 441.62ms | 436.15ms | 0.998 | [0.944, 1.056] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 376.88ms | 382.50ms | 0.982 | [0.923, 1.044] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 59.53ms | 51.81ms | 1.043 | [0.903, 1.206] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.95ms | 72.47ms | 0.974 | [0.912, 1.040] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.94ms | 70.74ms | 0.994 | [0.955, 1.035] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.02ms | 1.03ms | 0.647 | [0.189, 2.209] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 320.58ms | 319.53ms | 1.002 | [0.994, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.60ms | 317.83ms | 1.000 | [0.989, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.72ms | 1.79ms | 1.334 | [0.793, 2.244] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 686.19ms | 690.01ms | 0.998 | [0.992, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 684.48ms | 686.78ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.63ms | 1.64ms | 0.937 | [0.605, 1.451] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.306s | 1.310s | 1.001 | [0.991, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.304s | 1.307s | 1.001 | [0.992, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.28ms | 2.38ms | 0.859 | [0.621, 1.187] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 667.17ms | 666.73ms | 1.005 | [0.953, 1.060] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 663.95ms | 663.52ms | 1.005 | [0.952, 1.060] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.69ms | 2.68ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 324.49ms | 322.59ms | 1.005 | [0.988, 1.021] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 315.38ms | 314.78ms | 1.003 | [0.979, 1.027] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.38ms | 7.27ms | 1.077 | [0.900, 1.289] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.75ms | 19.94ms | 0.971 | [0.911, 1.034] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.13ms | 17.14ms | 0.997 | [0.948, 1.049] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.46ms | 2.45ms | 0.850 | [0.577, 1.253] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.18ms | 2.18ms | 0.519 | [0.090, 2.999] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 1.265 | [0.650, 2.464] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 828.45us | 826.08us | 0.356 | [0.023, 5.439] | ~ (noise) |

Sum of medians (total, common cases): A = 9.083s, B = 9.091s, saved = -7398242.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `mivec/sg/cc-exp/b1/d5/S16/n1000`: A 1.33e-13 -> B 1.34e-13 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 94.2 MiB | 91.8 MiB | 0.975 | 17.8% / 5.6% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.2 MiB | 13.3 MiB | 1.008 | 3.2% / 2.5% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.2 MiB | 13.1 MiB | 0.997 | 3.2% / 2.0% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.4 MiB | 13.3 MiB | 0.990 | 3.0% / 1.8% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.6 MiB | 13.6 MiB | 0.997 | 0.4% / 1.7% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 19.0 MiB | 18.8 MiB | 0.994 | 2.7% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.8 MiB | 20.9 MiB | 1.002 | 1.4% / 2.1% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.2 MiB | 13.2 MiB | 0.999 | 2.3% / 2.2% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 185.6 MiB | 185.1 MiB | 0.998 | 13.5% / 9.8% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.1 MiB | 15.2 MiB | 1.003 | 3.6% / 6.0% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.3 MiB | 1.009 | 0.8% / 1.4% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.3 MiB | 1.004 | 2.2% / 1.4% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.3 MiB | 13.5 MiB | 1.013 | 2.2% / 2.1% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.6 MiB | 13.7 MiB | 1.009 | 2.7% / 1.8% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.5 MiB | 15.4 MiB | 0.992 | 2.2% / 3.1% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.6 MiB | 13.6 MiB | 1.001 | 2.4% / 0.9% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.0 MiB | 12.9 MiB | 0.997 | 2.5% / 0.7% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `quad/sg/cc-uq/b0/d10/L4` 13.3 MiB -> 13.5 MiB (1.013x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.2 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.5%, 0.5%, 0.5%, 0.5%
Round durations (s): 40, 40, 40, 40, 40 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 199s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
