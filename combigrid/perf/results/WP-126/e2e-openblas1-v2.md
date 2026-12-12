A/B `e2e`: A=`WP-126-before` B=`WP-126-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.80ms | 253.38ms | 1.000 | [0.896, 1.116] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 237.75ms | 237.04ms | 0.995 | [0.890, 1.111] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.24ms | 15.88ms | 1.083 | [0.896, 1.308] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.74ms | 244.83ms | 1.006 | [0.967, 1.048] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.35ms | 244.38ms | 1.008 | [0.972, 1.046] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 370.16us | 379.24us | 0.704 | [0.211, 2.348] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 497.34ms | 493.33ms | 1.005 | [0.990, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 496.81ms | 492.86ms | 1.005 | [0.990, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 430.78us | 408.85us | 1.056 | [0.963, 1.157] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 902.27ms | 903.15ms | 0.997 | [0.979, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 902.03ms | 902.90ms | 0.997 | [0.979, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 201.56us | 213.71us | 0.924 | [0.776, 1.100] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.07ms | 240.27ms | 1.006 | [0.992, 1.021] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.98ms | 238.19ms | 1.005 | [0.993, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.69ms | 1.77ms | 1.091 | [0.730, 1.631] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 485.54ms | 485.59ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.72ms | 480.50ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.55ms | 3.85ms | 0.918 | [0.820, 1.028] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.54ms | 207.76ms | 0.982 | [0.944, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.55ms | 201.57ms | 0.982 | [0.944, 1.022] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.44ms | 4.62ms | 0.964 | [0.714, 1.303] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.382s | 2.386s | 0.994 | [0.975, 1.014] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.385s | 0.994 | [0.975, 1.014] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 482.04us | 406.96us | 0.797 | [0.247, 2.563] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 432.81ms | 443.42ms | 0.969 | [0.905, 1.037] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 375.01ms | 376.55ms | 0.976 | [0.895, 1.064] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.82ms | 51.88ms | 0.982 | [0.850, 1.135] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.07ms | 72.27ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.99ms | 71.20ms | 1.000 | [0.987, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.07ms | 1.03ms | 1.027 | [0.985, 1.071] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.83ms | 319.98ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 319.27ms | 319.56ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 363.38us | 360.03us | 0.988 | [0.922, 1.058] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 693.84ms | 687.90ms | 1.002 | [0.993, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 693.34ms | 687.41ms | 1.002 | [0.993, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 415.97us | 409.76us | 1.082 | [0.945, 1.240] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.304s | 1.311s | 0.998 | [0.984, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.304s | 1.311s | 0.999 | [0.984, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 204.84us | 208.89us | 0.644 | [0.174, 2.385] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.48ms | 85.54ms | 1.001 | [0.992, 1.010] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.63ms | 82.56ms | 0.998 | [0.993, 1.002] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 654.13us | 613.34us | 1.109 | [0.407, 3.024] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.76ms | 204.94ms | 1.004 | [0.992, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.98ms | 204.12ms | 1.005 | [0.992, 1.017] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 453.41us | 484.84us | 0.961 | [0.744, 1.239] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.183s | 1.182s | 1.004 | [0.997, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.180s | 1.005 | [0.997, 1.012] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 968.27us | 1.35ms | 0.744 | [0.610, 0.906] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.559s | 5.543s | 1.001 | [0.989, 1.013] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.557s | 5.541s | 1.001 | [0.989, 1.013] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.63ms | 1.22ms | 1.090 | [0.821, 1.447] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.189s | 1.190s | 0.999 | [0.979, 1.018] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.175s | 1.176s | 1.000 | [0.983, 1.017] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.21ms | 6.37ms | 0.753 | [0.497, 1.142] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.146s | 1.153s | 0.995 | [0.976, 1.014] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.119s | 1.126s | 0.996 | [0.977, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 12.77ms | 13.24ms | 0.926 | [0.815, 1.052] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.49ms | 246.50ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.82ms | 245.80ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 567.88us | 564.80us | 1.155 | [0.762, 1.751] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.477s | 1.481s | 0.993 | [0.979, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.475s | 1.479s | 0.993 | [0.979, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.09ms | 1.17ms | 0.922 | [0.661, 1.288] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.976s | 6.981s | 0.994 | [0.978, 1.010] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.973s | 6.979s | 0.994 | [0.978, 1.010] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 886.14us | 1.37ms | 0.662 | [0.433, 1.012] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.807s | 1.813s | 1.016 | [0.974, 1.060] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.806s | 1.812s | 1.016 | [0.974, 1.060] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 397.67us | 403.40us | 1.006 | [0.931, 1.087] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.76ms | 654.14ms | 1.005 | [0.953, 1.061] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.01ms | 650.51ms | 1.003 | [0.951, 1.059] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.52ms | 1.59ms | 1.316 | [0.536, 3.226] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 324.13ms | 324.11ms | 1.002 | [0.985, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.40ms | 313.72ms | 1.001 | [0.977, 1.025] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 4.53ms | 4.38ms | 1.030 | [1.017, 1.042] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.56ms | 20.32ms | 1.030 | [0.976, 1.087] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.11ms | 17.15ms | 0.998 | [0.948, 1.050] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.51ms | 1.46ms | 1.214 | [0.721, 2.043] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.33ms | 2.12ms | 0.988 | [0.734, 1.331] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 0.856 | [0.545, 1.345] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 571.51us | 475.27us | 1.222 | [1.189, 1.256] | faster |

Sum of medians (total, common cases): A = 28.912s, B = 28.929s, saved = -16930771.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 91.7 MiB | 91.0 MiB | 0.992 | 15.4% / 18.7% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.2 MiB | 12.2 MiB | 1.000 | 1.5% / 2.4% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.3 MiB | 12.2 MiB | 0.993 | 3.3% / 1.7% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.3 MiB | 12.3 MiB | 1.000 | 1.5% / 3.2% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 12.6 MiB | 12.8 MiB | 1.018 | 1.5% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 14.5 MiB | 14.9 MiB | 1.030 | 1.7% / 2.3% | MEM+ |
| quad/sg/equi-exp/b1/d20/L5 | 15.5 MiB | 15.9 MiB | 1.027 | 1.0% / 2.1% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.3 MiB | 12.3 MiB | 1.003 | 0.4% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 174.4 MiB | 177.0 MiB | 1.015 | 13.8% / 8.5% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.0 MiB | 13.7 MiB | 0.977 | 2.4% / 7.4% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 12.4 MiB | 12.4 MiB | 1.003 | 1.2% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 12.4 MiB | 12.3 MiB | 0.997 | 2.0% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 12.4 MiB | 12.3 MiB | 1.000 | 3.0% / 2.4% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.6 MiB | 44.5 MiB | 0.996 | 1.7% / 1.5% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.6 MiB | 18.4 MiB | 0.989 | 3.2% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.4 MiB | 27.5 MiB | 0.969 | 7.9% / 5.4% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.9 MiB | 26.9 MiB | 1.002 | 5.5% / 10.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 48.2 MiB | 49.3 MiB | 1.024 | 0.6% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 79.1 MiB | 79.8 MiB | 1.009 | 0.2% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.0 MiB | 19.4 MiB | 1.020 | 2.5% / 3.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 27.9 MiB | 28.4 MiB | 1.018 | 1.7% / 4.4% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 26.7 MiB | 26.7 MiB | 0.999 | 6.3% / 3.1% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.2 MiB | 12.3 MiB | 1.010 | 3.2% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.3 MiB | 12.6 MiB | 1.019 | 2.2% / 1.6% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 13.5 MiB | 13.9 MiB | 1.026 | 1.5% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.1 MiB | 12.2 MiB | 1.003 | 2.7% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.2 MiB | 12.1 MiB | 0.993 | 1.3% / 2.0% | ~ |

Peak memory (common cases): geomean B/A = 1.005; largest B/A: `quad/sg/equi-exp/b1/d15/L6` 14.5 MiB -> 14.9 MiB (1.030x); 1 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.8 MiB, B 9.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 1.5%, 0.7%, 0.6%, 0.2%, 0.2%
Round durations (s): 118, 117, 117, 117, 117 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 586s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
