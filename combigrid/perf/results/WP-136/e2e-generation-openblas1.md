A/B `e2e`: A=`WP-136-before` B=`WP-136-extract`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.42ms | 55.09ms | 0.952 | [0.864, 1.049] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.07ms | 434.56ms | 1.003 | [0.981, 1.025] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.04ms | 1.07ms | 0.980 | [0.931, 1.033] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.47ms | 71.55ms | 0.996 | [0.984, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 576.50us | 628.53us | 0.864 | [0.494, 1.510] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.22ms | 83.10ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.15ms | 1.18ms | 0.986 | [0.900, 1.080] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.387s | 1.386s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.29ms | 1.30ms | 0.989 | [0.743, 1.316] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.681s | 6.677s | 1.001 | [0.997, 1.005] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.18ms | 1.16ms | 1.047 | [0.983, 1.114] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.14ms | 20.07ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 401.27us | 396.49us | 1.121 | [0.841, 1.493] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.06ms | 2.08ms | 1.030 | [0.950, 1.118] | ~ (noise) |

Sum of medians (total, common cases): A = 8.680s, B = 8.674s, saved = 5.76ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/cc-uq/b0/d2/L20`: A 3.64e-13 -> B 3.64e-13 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/cc-uq/b0/d2/L20 | 169.2 MiB | 170.1 MiB | 1.006 | 10.1% / 13.9% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.0 MiB | 14.1 MiB | 1.007 | 5.2% / 6.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.7 MiB | 44.8 MiB | 1.001 | 3.5% / 2.4% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 27.7 MiB | 27.6 MiB | 0.997 | 5.6% / 3.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 25.3 MiB | 25.7 MiB | 1.016 | 4.7% / 3.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.3 MiB | 12.4 MiB | 1.004 | 2.5% / 3.5% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.4 MiB | 12.3 MiB | 0.998 | 1.4% / 1.1% | ~ |

Peak memory (common cases): geomean B/A = 1.004; largest B/A: `quad/dsg/cc-uq/b0/d10/L7` 25.3 MiB -> 25.7 MiB (1.016x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.2 MiB, B 10.1 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.1%, 0.2%, 0.2%, 0.1%, 0.1%, 0.1%
Round durations (s): 35, 35, 35, 35, 35, 35, 35, 35 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 280s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
