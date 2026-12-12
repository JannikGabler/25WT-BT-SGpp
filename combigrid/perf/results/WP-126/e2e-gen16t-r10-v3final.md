A/B `e2e`: A=`WP-126-before` B=`WP-126-after`, 16 thread(s), 10 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | total | 485.59ms | 486.17ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.80ms | 480.77ms | 1.003 | [0.995, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.53ms | 3.62ms | 0.879 | [0.744, 1.038] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.90ms | 207.86ms | 0.994 | [0.972, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.85ms | 201.65ms | 0.995 | [0.977, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.43ms | 4.50ms | 0.966 | [0.798, 1.171] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.182s | 1.186s | 0.996 | [0.981, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.180s | 1.185s | 0.996 | [0.981, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.18ms | 1.19ms | 1.095 | [0.769, 1.560] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.189s | 1.190s | 1.002 | [0.988, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.176s | 1.176s | 1.003 | [0.989, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.25ms | 5.79ms | 0.858 | [0.748, 0.984] | SLOWER |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.155s | 1.153s | 1.003 | [0.990, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.128s | 1.124s | 1.003 | [0.991, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.08ms | 14.00ms | 0.938 | [0.801, 1.097] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.154s | 1.155s | 1.001 | [0.984, 1.019] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.152s | 1.153s | 1.001 | [0.984, 1.019] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.10ms | 1.11ms | 1.000 | [0.972, 1.029] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 349.69ms | 349.97ms | 0.990 | [0.967, 1.014] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.16ms | 348.49ms | 0.989 | [0.966, 1.012] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 634.05us | 651.13us | 1.196 | [0.744, 1.924] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 4.220s, B = 4.223s, saved = -2959224.0ns (0.999x)
Sum of medians (total, common cases, group expensive/): A = 1.503s, B = 1.505s, saved = -1404184.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b1/d15/L6`: A 2.01e-10 -> B 2.01e-10 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b1/d15/L6 | 14.5 MiB | 15.0 MiB | 1.034 | 2.4% / 2.7% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 15.4 MiB | 15.9 MiB | 1.036 | 2.0% / 2.2% | MEM+ |
| quad/dsg/equi-exp/b0/d7/L10 | 27.4 MiB | 27.7 MiB | 1.012 | 5.6% / 4.9% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 48.2 MiB | 49.4 MiB | 1.025 | 0.8% / 0.7% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 79.2 MiB | 79.9 MiB | 1.009 | 0.3% / 0.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 12.5 MiB | 12.8 MiB | 1.019 | 1.9% / 2.7% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 14.6 MiB | 14.9 MiB | 1.021 | 1.7% / 2.5% | ~ |

Peak memory (common cases): geomean B/A = 1.022; largest B/A: `quad/sg/equi-exp/b1/d20/L5` 15.4 MiB -> 15.9 MiB (1.036x); 2 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.6 MiB, B 9.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 1.0%, 0.8%, 0.8%, 1.0%, 1.0%, 0.8%, 0.8%, 0.8%, 1.2%
Round durations (s): 23, 23, 23, 23, 23, 23, 23, 23, 23, 23 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 233s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
