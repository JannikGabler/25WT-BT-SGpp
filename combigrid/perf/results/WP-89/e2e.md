A/B `e2e`: A=`WP-89-before` B=`WP-89-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d10/L7 | total | 241.05ms | 241.33ms | 0.999 | [0.995, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.99ms | 239.23ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.37ms | 1.38ms | 0.931 | [0.769, 1.125] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.392s | 5.375s | 1.003 | [0.999, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.391s | 5.374s | 1.003 | [0.999, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 341.87us | 323.01us | 1.044 | [0.786, 1.386] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.124s | 1.124s | 1.002 | [0.996, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.123s | 1.124s | 1.002 | [0.996, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 69.56us | 70.96us | 0.970 | [0.773, 1.216] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 174.68ms | 174.51ms | 1.001 | [0.992, 1.010] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.57ms | 174.40ms | 1.001 | [0.992, 1.010] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 54.76us | 55.24us | 0.995 | [0.942, 1.051] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.198s | 1.193s | 0.998 | [0.975, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.196s | 1.190s | 0.999 | [0.977, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 1.99ms | 2.12ms | 0.726 | [0.460, 1.144] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.22ms | 237.91ms | 1.016 | [0.976, 1.059] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.91ms | 235.61ms | 1.017 | [0.977, 1.059] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 1.97ms | 2.03ms | 0.958 | [0.786, 1.168] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.67ms | 322.66ms | 1.000 | [0.984, 1.017] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 315.02ms | 314.98ms | 1.000 | [0.977, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.08ms | 7.10ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 314.90ms | 315.19ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.31ms | 311.55ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.28ms | 3.29ms | 0.973 | [0.906, 1.046] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 8.690s, B = 8.669s, saved = 20.90ms (1.002x)
Sum of medians (total, common cases, group expensive/): A = 314.90ms, B = 315.19ms, saved = -284811.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b1/d10/L7`: A 4.97e-12 -> B 4.97e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d10/L7 | 13.4 MiB | 13.5 MiB | 1.008 | 4.3% / 1.9% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.8 MiB | 28.1 MiB | 1.009 | 3.6% / 3.7% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.3 MiB | 12.3 MiB | 1.003 | 2.5% / 1.6% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.6 MiB | 12.6 MiB | 0.998 | 1.1% / 2.3% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.9 MiB | 12.9 MiB | 0.999 | 3.2% / 2.1% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.7 MiB | 12.5 MiB | 0.987 | 4.4% / 2.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.1 MiB | 15.1 MiB | 1.001 | 2.3% / 1.5% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.7 MiB | 13.6 MiB | 0.996 | 2.4% / 0.9% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `quad/dsg/equi-exp/b0/d10/L7` 27.8 MiB -> 28.1 MiB (1.009x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.2%, 0.1%
Round durations (s): 38, 38, 38, 38, 38 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 189s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
