A/B `e2e`: A=`WP-104-before` B=`WP-104-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.96ms | 259.84ms | 0.990 | [0.887, 1.104] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 240.74ms | 243.36ms | 0.991 | [0.887, 1.107] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.00ms | 16.04ms | 0.970 | [0.872, 1.080] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 246.41ms | 246.72ms | 0.999 | [0.985, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.80ms | 245.21ms | 0.998 | [0.987, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.63ms | 1.44ms | 1.117 | [0.349, 3.578] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 493.37ms | 495.29ms | 1.001 | [0.990, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.73ms | 492.39ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.52ms | 1.50ms | 1.101 | [0.505, 2.403] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 897.93ms | 898.92ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 894.37ms | 896.81ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 3.52ms | 2.00ms | 1.444 | [0.865, 2.410] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.82ms | 240.72ms | 1.001 | [0.996, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.86ms | 238.75ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.36ms | 1.35ms | 1.003 | [0.829, 1.213] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.86ms | 489.58ms | 0.999 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 481.38ms | 481.14ms | 0.998 | [0.984, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.93ms | 5.99ms | 0.993 | [0.887, 1.113] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 213.57ms | 214.28ms | 0.999 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 202.98ms | 203.51ms | 0.999 | [0.993, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.67ms | 7.69ms | 1.000 | [0.740, 1.351] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.386s | 2.385s | 1.000 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.384s | 2.384s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.58ms | 1.56ms | 1.545 | [0.654, 3.646] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.70ms | 433.79ms | 1.029 | [0.976, 1.084] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 379.60ms | 375.90ms | 1.031 | [0.977, 1.088] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.55ms | 51.21ms | 1.015 | [0.878, 1.173] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.82ms | 72.26ms | 0.992 | [0.977, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.76ms | 71.23ms | 0.991 | [0.976, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.00ms | 970.86us | 1.017 | [0.972, 1.064] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.01ms | 318.77ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.38ms | 317.20ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.60ms | 1.55ms | 0.901 | [0.589, 1.380] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 684.84ms | 684.41ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 683.29ms | 682.69ms | 1.001 | [0.996, 1.006] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.45ms | 1.54ms | 0.964 | [0.825, 1.126] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.301s | 1.298s | 1.005 | [0.999, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.299s | 1.295s | 1.006 | [1.000, 1.011] | faster |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.15ms | 2.31ms | 0.929 | [0.475, 1.817] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.71ms | 83.25ms | 1.006 | [1.000, 1.013] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.58ms | 80.55ms | 1.004 | [0.996, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 582.68us | 528.77us | 1.795 | [0.684, 4.713] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.83ms | 197.20ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 195.93ms | 196.32ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 518.43us | 505.58us | 1.010 | [0.783, 1.303] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.137s | 1.137s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.135s | 1.136s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 339.85us | 339.64us | 1.068 | [0.404, 2.826] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.379s | 5.377s | 0.996 | [0.986, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.377s | 5.376s | 0.996 | [0.986, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 898.64us | 906.74us | 0.900 | [0.678, 1.195] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.167s | 1.165s | 0.998 | [0.990, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.151s | 1.149s | 0.998 | [0.989, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.00ms | 6.00ms | 1.001 | [0.858, 1.169] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.139s | 1.142s | 0.998 | [0.994, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.110s | 1.112s | 0.998 | [0.994, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.39ms | 13.44ms | 1.003 | [0.974, 1.033] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.82ms | 239.81ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.84ms | 238.85ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 575.00us | 595.88us | 0.979 | [0.911, 1.052] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.438s | 1.437s | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.436s | 1.436s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 502.93us | 332.30us | 1.506 | [0.460, 4.927] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.826s | 6.825s | 0.987 | [0.956, 1.020] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.825s | 6.823s | 0.987 | [0.956, 1.020] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 324.62us | 576.54us | 0.568 | [0.315, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 664.85ms | 665.40ms | 0.998 | [0.946, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 661.49ms | 662.26ms | 0.998 | [0.946, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.61ms | 2.61ms | 1.014 | [0.963, 1.069] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.01ms | 323.48ms | 0.999 | [0.982, 1.015] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 315.40ms | 315.79ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.05ms | 7.11ms | 0.978 | [0.930, 1.029] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.62ms | 19.63ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.09ms | 17.06ms | 1.000 | [0.951, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.37ms | 2.40ms | 0.987 | [0.975, 0.999] | SLOWER |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.12ms | 2.13ms | 0.945 | [0.816, 1.096] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 0.990 | [0.915, 1.073] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 758.33us | 779.77us | 0.880 | [0.654, 1.185] | ~ (noise) |

Sum of medians (total, common cases): A = 26.652s, B = 26.652s, saved = 367.78us (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 92.0 MiB | 107.9 MiB | 1.172 | 22.7% / 20.4% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.9 MiB | 12.9 MiB | 0.999 | 0.9% / 3.2% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 12.9 MiB | 0.994 | 2.8% / 2.6% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.2 MiB | 1.012 | 2.9% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.6 MiB | 1.006 | 1.3% / 1.8% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.3 MiB | 18.4 MiB | 1.005 | 1.6% / 0.7% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.5 MiB | 20.3 MiB | 0.993 | 0.5% / 1.1% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.0 MiB | 12.9 MiB | 0.994 | 1.4% / 2.7% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 174.9 MiB | 173.6 MiB | 0.992 | 11.9% / 12.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.8 MiB | 15.4 MiB | 1.044 | 7.7% / 4.3% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.000 | 1.6% / 3.3% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 1.000 | 3.0% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 1.000 | 1.7% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.4 MiB | 44.9 MiB | 0.989 | 2.5% / 1.9% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.0 MiB | 18.7 MiB | 0.985 | 3.1% / 4.1% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.6 MiB | 28.3 MiB | 0.991 | 7.9% / 9.2% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 27.7 MiB | 0.992 | 3.4% / 7.1% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.5 MiB | 1.002 | 0.4% / 0.2% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.4 MiB | 1.000 | 0.4% / 0.1% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.8 MiB | 18.6 MiB | 0.990 | 1.8% / 2.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.0 MiB | 28.1 MiB | 0.970 | 5.9% / 8.9% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.8 MiB | 29.2 MiB | 1.015 | 9.6% / 6.4% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.5 MiB | 13.6 MiB | 1.008 | 1.6% / 0.6% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.3 MiB | 15.3 MiB | 1.002 | 0.7% / 3.0% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 1.006 | 2.8% / 0.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.9 MiB | 12.8 MiB | 0.996 | 2.3% / 1.3% | ~ |

Peak memory (common cases): geomean B/A = 1.005; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 92.0 MiB -> 107.9 MiB (1.172x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 112, 112, 112, 112, 112 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 560s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
