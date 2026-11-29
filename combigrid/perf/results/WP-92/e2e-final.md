A/B `e2e`: A=`WP-92-after` B=`WP-92-final`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 259.90ms | 253.99ms | 1.003 | [0.899, 1.119] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 244.56ms | 238.14ms | 1.000 | [0.895, 1.117] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.51ms | 15.58ms | 1.050 | [0.943, 1.169] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.22ms | 212.53ms | 0.997 | [0.985, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.15ms | 201.67ms | 0.995 | [0.986, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.94ms | 7.72ms | 1.056 | [0.782, 1.427] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 431.48ms | 436.67ms | 0.973 | [0.907, 1.045] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 380.23ms | 384.59ms | 0.965 | [0.898, 1.037] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.76ms | 52.04ms | 1.035 | [0.896, 1.196] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.377s | 5.380s | 1.005 | [0.990, 1.019] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.375s | 5.379s | 1.005 | [0.990, 1.019] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 356.89us | 360.31us | 1.217 | [0.734, 2.018] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.144s | 1.140s | 0.996 | [0.985, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.114s | 1.111s | 0.997 | [0.987, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.50ms | 13.45ms | 0.965 | [0.822, 1.132] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.826s | 6.840s | 1.002 | [0.986, 1.019] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.824s | 6.839s | 1.002 | [0.986, 1.019] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 912.26us | 535.19us | 1.192 | [0.208, 6.830] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.606s | 1.607s | 0.998 | [0.993, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.606s | 1.607s | 0.998 | [0.993, 1.004] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 83.88us | 85.35us | 1.042 | [0.894, 1.216] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.804s | 1.807s | 1.005 | [0.978, 1.032] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.801s | 1.806s | 1.004 | [0.977, 1.032] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 2.94ms | 1.58ms | 1.456 | [0.893, 2.376] | ~ (noise) |

Sum of medians (total, common cases): A = 17.660s, B = 17.679s, saved = -19003431.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 105.6 MiB | 103.5 MiB | 0.979 | 6.1% / 17.3% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.2 MiB | 20.3 MiB | 1.007 | 1.0% / 1.4% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 181.1 MiB | 180.7 MiB | 0.998 | 6.6% / 12.4% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.9 MiB | 28.2 MiB | 1.011 | 4.6% / 4.8% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.3 MiB | 1.000 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.5 MiB | 28.0 MiB | 0.983 | 5.9% / 9.4% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.4 MiB | 1.003 | 1.0% / 1.7% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.0 MiB | 12.8 MiB | 0.985 | 3.6% / 2.6% | ~ |

Peak memory (common cases): geomean B/A = 0.996; largest B/A: `quad/dsg/equi-exp/b0/d10/L7` 27.9 MiB -> 28.2 MiB (1.011x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.3%, 0.9%, 1.5%, 0.3%
Round durations (s): 72, 72, 73, 73, 72 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 363s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
