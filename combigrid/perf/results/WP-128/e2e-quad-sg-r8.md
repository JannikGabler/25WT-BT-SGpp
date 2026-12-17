A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.99ms | 254.82ms | 0.996 | [0.925, 1.073] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.12ms | 238.19ms | 0.997 | [0.925, 1.074] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.84ms | 16.11ms | 0.983 | [0.914, 1.056] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.48ms | 244.49ms | 0.999 | [0.991, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.05ms | 244.09ms | 0.999 | [0.991, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 374.10us | 342.53us | 1.088 | [0.995, 1.189] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.10ms | 499.08ms | 0.975 | [0.948, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.58ms | 498.64ms | 0.975 | [0.948, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 431.97us | 352.38us | 1.193 | [1.096, 1.298] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 893.48ms | 898.31ms | 0.996 | [0.989, 1.002] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 893.25ms | 898.08ms | 0.996 | [0.989, 1.002] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 192.31us | 191.78us | 1.013 | [0.901, 1.140] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.97ms | 249.22ms | 0.968 | [0.957, 0.979] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.90ms | 247.15ms | 0.968 | [0.957, 0.979] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.70ms | 1.72ms | 0.991 | [0.872, 1.126] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.80ms | 492.59ms | 0.983 | [0.930, 1.039] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 482.94ms | 487.36ms | 0.983 | [0.929, 1.040] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.61ms | 3.65ms | 0.971 | [0.900, 1.048] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.60ms | 208.55ms | 0.988 | [0.970, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.48ms | 202.45ms | 0.987 | [0.969, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.53ms | 4.51ms | 0.998 | [0.815, 1.222] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.385s | 1.001 | [0.994, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.384s | 2.385s | 1.001 | [0.994, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 461.93us | 392.65us | 1.176 | [1.095, 1.262] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.59ms | 443.19ms | 0.966 | [0.915, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 384.08ms | 385.55ms | 0.974 | [0.920, 1.032] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.48ms | 52.49ms | 0.956 | [0.867, 1.053] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.86ms | 71.77ms | 1.006 | [0.991, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.80ms | 70.69ms | 1.006 | [0.991, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.06ms | 0.991 | [0.968, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.30ms | 318.68ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.80ms | 318.26ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 456.03us | 361.57us | 1.265 | [1.199, 1.334] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 692.21ms | 692.53ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 691.68ms | 692.08ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 448.87us | 358.95us | 1.254 | [1.192, 1.319] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.306s | 1.315s | 0.984 | [0.958, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.305s | 1.315s | 0.984 | [0.958, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 211.51us | 190.07us | 1.101 | [0.909, 1.334] | ~ (noise) |

Sum of medians (total, common cases): A = 8.029s, B = 8.074s, saved = -44553247.0ns (0.994x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 104.3 MiB | 105.9 MiB | 1.015 | 24.9% / 22.3% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.3 MiB | 13.0 MiB | 0.982 | 2.6% / 2.2% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.3 MiB | 12.9 MiB | 0.973 | 2.1% / 2.2% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.3 MiB | 12.9 MiB | 0.972 | 3.2% / 2.6% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 13.9 MiB | 1.004 | 1.6% / 2.8% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.1 MiB | 16.1 MiB | 1.002 | 1.8% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.2 MiB | 0.999 | 1.2% / 1.7% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.3 MiB | 13.1 MiB | 0.978 | 3.0% / 1.8% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 178.4 MiB | 176.5 MiB | 0.989 | 10.3% / 11.2% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.3 MiB | 15.4 MiB | 1.008 | 5.6% / 7.0% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.4 MiB | 13.0 MiB | 0.974 | 1.9% / 1.0% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.3 MiB | 13.0 MiB | 0.978 | 1.6% / 3.8% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.4 MiB | 12.9 MiB | 0.958 | 1.6% / 2.8% | MEM- |

Peak memory (common cases): geomean B/A = 0.987; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 104.3 MiB -> 105.9 MiB (1.015x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 35, 35, 35, 35, 35, 35, 35, 35 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 278s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
