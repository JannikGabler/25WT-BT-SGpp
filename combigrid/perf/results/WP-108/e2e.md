A/B `e2e`: A=`WP-108-before` B=`WP-108-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 257.73ms | 253.68ms | 1.007 | [0.902, 1.124] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.76ms | 238.43ms | 1.003 | [0.898, 1.120] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.82ms | 15.85ms | 1.004 | [0.885, 1.140] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.21ms | 244.63ms | 0.994 | [0.982, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.76ms | 244.21ms | 0.994 | [0.982, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 390.06us | 373.09us | 1.027 | [0.900, 1.172] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.28ms | 493.49ms | 0.998 | [0.987, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.78ms | 493.02ms | 0.998 | [0.987, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 417.44us | 399.49us | 1.034 | [0.977, 1.094] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 895.12ms | 899.24ms | 0.994 | [0.988, 0.999] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 894.87ms | 898.99ms | 0.994 | [0.987, 1.000] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | generation | 203.31us | 204.15us | 1.020 | [0.857, 1.215] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.51ms | 240.04ms | 1.002 | [0.997, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.40ms | 237.96ms | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.71ms | 1.73ms | 0.987 | [0.816, 1.194] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.77ms | 485.78ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.96ms | 480.85ms | 1.000 | [0.986, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.57ms | 3.61ms | 0.981 | [0.876, 1.099] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 208.17ms | 207.74ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 202.15ms | 201.58ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.50ms | 4.50ms | 1.000 | [0.740, 1.351] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.384s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.384s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 434.27us | 427.57us | 1.012 | [0.911, 1.125] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 466.53ms | 435.53ms | 1.064 | [0.998, 1.133] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 409.59ms | 379.21ms | 1.070 | [1.005, 1.140] | faster |
| quad/sg/cc-uq/b0/d2/L20 | generation | 52.66ms | 52.21ms | 0.995 | [0.838, 1.180] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.05ms | 72.39ms | 0.981 | [0.928, 1.037] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.98ms | 70.90ms | 1.001 | [0.989, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.04ms | 1.07ms | 0.649 | [0.204, 2.064] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.37ms | 319.93ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.95ms | 319.50ms | 0.999 | [0.994, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 370.02us | 382.31us | 0.836 | [0.517, 1.350] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 685.98ms | 687.97ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 685.49ms | 687.47ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 415.20us | 412.13us | 1.005 | [0.932, 1.084] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.302s | 1.313s | 0.991 | [0.984, 0.999] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.301s | 1.313s | 0.991 | [0.984, 0.999] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | generation | 204.56us | 206.52us | 0.985 | [0.741, 1.309] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.55ms | 653.84ms | 1.001 | [0.949, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.03ms | 650.32ms | 1.001 | [0.949, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.49ms | 1.48ms | 1.001 | [0.989, 1.014] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.84ms | 323.76ms | 1.000 | [0.984, 1.016] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.59ms | 313.56ms | 1.000 | [0.977, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.33ms | 4.33ms | 1.007 | [0.984, 1.031] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 100.27ms | 105.40ms | 0.701 | [0.294, 1.668] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.09ms | 17.06ms | 1.006 | [0.956, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 80.61ms | 83.74ms | 0.429 | [0.047, 3.941] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 17.29ms | 11.60ms | 1.180 | [0.173, 8.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 0.826 | [0.267, 2.553] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 15.57ms | 9.92ms | 1.225 | [0.161, 9.300] | ~ (noise) |

Sum of medians (total, common cases): A = 9.149s, B = 9.133s, saved = 16.48ms (1.002x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 106.6 MiB | 90.3 MiB | 0.846 | 22.1% / 16.0% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.2 MiB | 13.4 MiB | 1.016 | 3.2% / 2.3% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.1 MiB | 13.3 MiB | 1.012 | 1.4% / 1.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 0.998 | 1.5% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.7 MiB | 13.9 MiB | 1.015 | 1.3% / 2.8% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 15.9 MiB | 15.9 MiB | 1.002 | 2.1% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.8 MiB | 16.9 MiB | 1.004 | 1.3% / 1.1% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.2 MiB | 13.3 MiB | 1.012 | 2.8% / 1.4% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 176.5 MiB | 184.4 MiB | 1.045 | 12.4% / 11.5% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.4 MiB | 15.1 MiB | 0.983 | 6.2% / 3.5% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.2 MiB | 13.3 MiB | 1.005 | 0.5% / 3.3% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.3 MiB | 1.007 | 3.8% / 2.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.4 MiB | 1.014 | 3.4% / 3.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.8 MiB | 13.9 MiB | 1.006 | 2.9% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.8 MiB | 15.0 MiB | 1.014 | 1.6% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.2 MiB | 13.3 MiB | 1.006 | 2.9% / 3.0% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 13.1 MiB | 13.2 MiB | 1.010 | 0.9% / 1.8% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `quad/sg/cc-uq/b0/d2/L20` 176.5 MiB -> 184.4 MiB (1.045x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.4%, 0.1%, 0.1%, 0.1%
Round durations (s): 39, 40, 39, 39, 39 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 197s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
