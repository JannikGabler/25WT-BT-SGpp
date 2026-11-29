A/B `e2e`: A=`WP-92-before` B=`WP-92-after`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 273.71ms | 254.77ms | 1.074 | [0.998, 1.157] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 236.16ms | 239.49ms | 0.991 | [0.919, 1.067] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 36.82ms | 15.48ms | 2.336 | [2.173, 2.512] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 433.41ms | 438.93ms | 0.978 | [0.948, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 361.33ms | 378.48ms | 0.933 | [0.895, 0.973] | SLOWER |
| quad/sg/cc-uq/b0/d2/L20 | generation | 68.38ms | 58.54ms | 1.211 | [1.099, 1.335] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.166s | 1.169s | 0.997 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.150s | 1.155s | 0.997 | [0.994, 1.000] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.22ms | 6.07ms | 0.981 | [0.881, 1.092] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 107.28ms | 104.15ms | 1.041 | [0.993, 1.092] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 100.70ms | 97.69ms | 1.042 | [0.993, 1.093] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.28ms | 2.16ms | 1.080 | [0.954, 1.223] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 158.28ms | 156.70ms | 1.014 | [0.984, 1.045] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 152.95ms | 151.46ms | 1.015 | [0.983, 1.047] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.23ms | 1.19ms | 1.015 | [0.961, 1.072] | ~ (noise) |

Sum of medians (total, common cases): A = 2.139s, B = 2.124s, saved = 15.06ms (1.007x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 116.1 MiB | 103.9 MiB | 0.895 | 23.7% / 19.2% | MEM- |
| quad/sg/cc-uq/b0/d2/L20 | 193.1 MiB | 169.6 MiB | 0.878 | 6.9% / 7.7% | MEM- |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 1.001 | 0.4% / 0.4% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 20.8 MiB | 21.7 MiB | 1.044 | 8.3% / 7.4% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 21.3 MiB | 22.2 MiB | 1.042 | 3.3% / 2.6% | MEM+ |

Peak memory (common cases): geomean B/A = 0.970; largest B/A: `interplin/sg/equi/b1/d2/L16/p16384` 20.8 MiB -> 21.7 MiB (1.044x); 1 MEM+, 2 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.0 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.3%, 0.2%, 0.2%, 0.3%, 0.2%, 0.2%, 0.2%
Round durations (s): 10, 10, 10, 10, 10, 10, 10, 10 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 78s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
