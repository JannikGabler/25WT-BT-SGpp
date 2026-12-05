A/B `e2e`: A=`WP-104-before` B=`WP-104-after-v2`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 258.30ms | 254.62ms | 1.015 | [0.910, 1.133] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 241.05ms | 239.19ms | 1.016 | [0.909, 1.135] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.26ms | 15.36ms | 1.006 | [0.904, 1.120] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 246.61ms | 244.66ms | 1.008 | [0.996, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.94ms | 243.09ms | 1.008 | [0.997, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.61ms | 1.39ms | 0.959 | [0.670, 1.372] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.08ms | 493.58ms | 1.001 | [0.991, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.53ms | 490.33ms | 1.004 | [0.993, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.42ms | 3.13ms | 0.637 | [0.326, 1.245] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 896.11ms | 892.54ms | 1.005 | [0.999, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 894.16ms | 890.28ms | 1.005 | [0.999, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.08ms | 2.22ms | 0.908 | [0.504, 1.635] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 241.36ms | 240.28ms | 1.004 | [0.999, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 239.32ms | 238.17ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.36ms | 1.35ms | 1.012 | [0.837, 1.224] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 490.18ms | 489.13ms | 1.002 | [0.989, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.88ms | 480.82ms | 1.002 | [0.988, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.93ms | 5.96ms | 0.995 | [0.889, 1.115] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 213.54ms | 213.70ms | 1.000 | [0.987, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 202.72ms | 202.87ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.77ms | 7.84ms | 0.988 | [0.731, 1.335] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.386s | 2.389s | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.384s | 2.384s | 0.999 | [0.990, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.45ms | 1.54ms | 0.657 | [0.315, 1.368] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 444.71ms | 434.77ms | 1.018 | [0.950, 1.091] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 384.38ms | 375.93ms | 1.027 | [0.960, 1.098] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 55.09ms | 51.30ms | 1.031 | [0.892, 1.192] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.11ms | 71.72ms | 1.009 | [0.995, 1.023] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.13ms | 70.65ms | 1.010 | [0.998, 1.023] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 975.40us | 988.74us | 0.930 | [0.787, 1.099] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.27ms | 320.68ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.61ms | 317.64ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.54ms | 2.23ms | 0.684 | [0.419, 1.118] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 685.83ms | 682.31ms | 1.002 | [0.990, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 684.46ms | 680.75ms | 1.002 | [0.990, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.41ms | 1.44ms | 0.949 | [0.880, 1.023] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.301s | 1.300s | 1.001 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.297s | 1.298s | 1.000 | [0.995, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.00ms | 2.19ms | 1.042 | [0.554, 1.960] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 82.98ms | 82.84ms | 1.003 | [0.997, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.10ms | 79.96ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 576.95us | 579.68us | 1.316 | [0.613, 2.825] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.95ms | 196.98ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.06ms | 196.12ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 508.37us | 510.74us | 1.009 | [0.782, 1.302] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.137s | 1.135s | 1.002 | [0.996, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.135s | 1.134s | 1.002 | [0.997, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 403.05us | 337.68us | 1.047 | [0.516, 2.126] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.378s | 5.373s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.377s | 5.371s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 584.43us | 913.03us | 0.721 | [0.507, 1.025] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.167s | 1.167s | 0.997 | [0.988, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.152s | 1.152s | 0.997 | [0.988, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.10ms | 6.01ms | 1.000 | [0.857, 1.167] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.139s | 1.139s | 1.001 | [0.997, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.110s | 1.111s | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.36ms | 13.48ms | 0.989 | [0.960, 1.019] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.99ms | 239.95ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 239.04ms | 238.98ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 584.08us | 601.96us | 0.991 | [0.922, 1.066] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.436s | 1.438s | 1.001 | [0.995, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.435s | 1.436s | 1.001 | [0.995, 1.008] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 485.74us | 499.15us | 0.861 | [0.524, 1.415] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.822s | 6.824s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.820s | 6.823s | 1.000 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 904.30us | 345.01us | 2.002 | [1.155, 3.471] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 665.74ms | 655.48ms | 1.017 | [0.964, 1.072] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 662.62ms | 652.33ms | 1.017 | [0.964, 1.073] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.60ms | 2.61ms | 0.992 | [0.978, 1.007] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.17ms | 322.35ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 315.38ms | 314.51ms | 1.002 | [0.979, 1.026] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.06ms | 7.07ms | 0.858 | [0.556, 1.324] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.66ms | 19.66ms | 0.806 | [0.518, 1.252] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.13ms | 17.11ms | 0.800 | [0.519, 1.234] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.38ms | 2.36ms | 0.847 | [0.475, 1.509] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.11ms | 2.12ms | 1.016 | [0.973, 1.062] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 1.022 | [0.944, 1.107] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 757.28us | 770.76us | 1.010 | [0.937, 1.090] | ~ (noise) |

Sum of medians (total, common cases): A = 26.658s, B = 26.623s, saved = 34.96ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 104.9 MiB | 91.7 MiB | 0.875 | 17.7% / 16.6% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.8 MiB | 12.9 MiB | 1.009 | 2.5% / 1.4% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 12.9 MiB | 0.995 | 0.6% / 2.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.0 MiB | 0.995 | 1.8% / 5.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.6 MiB | 13.4 MiB | 0.991 | 1.5% / 2.6% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.5 MiB | 18.5 MiB | 1.001 | 1.9% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.4 MiB | 20.4 MiB | 1.003 | 1.5% / 1.3% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.0 MiB | 12.8 MiB | 0.985 | 1.0% / 2.6% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 173.4 MiB | 171.6 MiB | 0.990 | 7.7% / 10.5% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.8 MiB | 15.3 MiB | 1.036 | 10.0% / 3.6% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.0 MiB | 0.991 | 1.1% / 3.7% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 1.000 | 2.6% / 2.1% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.1 MiB | 13.1 MiB | 0.999 | 1.5% / 2.4% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.4 MiB | 44.9 MiB | 0.990 | 1.8% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.0 MiB | 18.7 MiB | 0.985 | 4.4% / 2.9% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.8 MiB | 28.7 MiB | 0.996 | 5.1% / 6.4% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.8 MiB | 27.9 MiB | 1.003 | 6.1% / 7.3% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.5 MiB | 1.003 | 0.4% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.3 MiB | 0.999 | 0.2% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.0 MiB | 18.9 MiB | 0.993 | 2.8% / 2.4% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.2 MiB | 28.6 MiB | 0.980 | 1.6% / 9.9% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.7 MiB | 29.3 MiB | 1.023 | 7.0% / 8.9% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.6 MiB | 13.5 MiB | 0.995 | 1.2% / 2.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.3 MiB | 15.3 MiB | 1.000 | 2.5% / 0.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 0.999 | 1.3% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.8 MiB | 1.002 | 0.9% / 1.0% | ~ |

Peak memory (common cases): geomean B/A = 0.993; largest B/A: `quad/sg/cc-uq/b0/d3/L14` 14.8 MiB -> 15.3 MiB (1.036x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 112, 112, 112, 112, 112 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 558s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
