A/B `e2e`: A=`WP-99-before` B=`WP-99-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.80ms | 256.59ms | 0.984 | [0.881, 1.097] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 237.88ms | 240.75ms | 0.978 | [0.876, 1.093] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.20ms | 15.82ms | 1.062 | [0.954, 1.183] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 245.31ms | 244.42ms | 1.003 | [0.992, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.50ms | 242.80ms | 1.004 | [0.992, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.56ms | 1.54ms | 1.008 | [0.530, 1.918] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.97ms | 491.72ms | 0.997 | [0.986, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.49ms | 490.39ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.37ms | 1.45ms | 0.961 | [0.783, 1.180] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 901.40ms | 892.19ms | 1.012 | [1.003, 1.020] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 897.36ms | 889.42ms | 1.011 | [1.003, 1.019] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.02ms | 1.90ms | 1.187 | [0.512, 2.751] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.89ms | 239.98ms | 0.993 | [0.967, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.95ms | 238.02ms | 0.994 | [0.970, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.38ms | 1.36ms | 0.897 | [0.646, 1.247] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.15ms | 488.68ms | 1.005 | [0.992, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.87ms | 480.42ms | 1.004 | [0.990, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.89ms | 5.92ms | 0.997 | [0.890, 1.117] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 211.76ms | 211.82ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.08ms | 201.29ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.71ms | 7.72ms | 1.003 | [0.742, 1.355] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.384s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.382s | 0.999 | [0.991, 1.007] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.56ms | 1.51ms | 0.997 | [0.517, 1.924] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 434.51ms | 423.95ms | 1.017 | [0.916, 1.129] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 381.44ms | 372.99ms | 1.033 | [0.923, 1.158] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 50.94ms | 52.64ms | 0.965 | [0.823, 1.132] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.80ms | 71.82ms | 0.987 | [0.960, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.82ms | 70.83ms | 0.997 | [0.958, 1.037] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 962.97us | 984.27us | 0.730 | [0.324, 1.647] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 318.89ms | 318.88ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.36ms | 317.19ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.45ms | 1.59ms | 0.932 | [0.870, 0.999] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | total | 687.29ms | 682.62ms | 1.012 | [0.995, 1.030] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 685.53ms | 681.04ms | 1.012 | [0.994, 1.031] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.48ms | 1.44ms | 0.970 | [0.785, 1.198] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.305s | 1.301s | 0.990 | [0.957, 1.025] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.302s | 1.299s | 0.990 | [0.956, 1.026] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.15ms | 2.21ms | 0.876 | [0.371, 2.068] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.75ms | 86.21ms | 0.986 | [0.931, 1.045] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 81.03ms | 83.34ms | 0.982 | [0.937, 1.028] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 580.17us | 580.94us | 1.166 | [0.303, 4.492] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.96ms | 204.80ms | 0.971 | [0.936, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.12ms | 203.95ms | 0.969 | [0.939, 1.000] | SLOWER |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 517.59us | 509.77us | 1.439 | [0.534, 3.876] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.145s | 1.182s | 0.966 | [0.953, 0.978] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.143s | 1.181s | 0.965 | [0.953, 0.978] | SLOWER |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 410.45us | 276.64us | 1.571 | [0.935, 2.639] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.373s | 5.535s | 0.970 | [0.966, 0.974] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.371s | 5.534s | 0.970 | [0.966, 0.974] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 360.94us | 919.52us | 0.737 | [0.456, 1.191] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.165s | 1.197s | 0.973 | [0.968, 0.978] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.150s | 1.181s | 0.974 | [0.970, 0.977] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.06ms | 6.12ms | 0.801 | [0.487, 1.319] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.142s | 1.158s | 0.988 | [0.973, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.113s | 1.130s | 0.987 | [0.971, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.48ms | 13.39ms | 1.002 | [0.972, 1.032] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.61ms | 247.60ms | 0.964 | [0.948, 0.980] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.67ms | 246.43ms | 0.965 | [0.948, 0.981] | SLOWER |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 599.10us | 583.87us | 0.854 | [0.465, 1.570] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.436s | 1.482s | 0.970 | [0.966, 0.974] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.435s | 1.480s | 0.970 | [0.966, 0.974] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 282.79us | 338.66us | 0.854 | [0.339, 2.155] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.823s | 6.978s | 0.977 | [0.971, 0.983] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.823s | 6.976s | 0.977 | [0.973, 0.981] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 548.11us | 341.10us | 1.794 | [1.069, 3.010] | faster |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.19ms | 84.16ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.78ms | 83.76ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 305.21us | 315.19us | 0.979 | [0.897, 1.069] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.01ms | 166.16ms | 0.991 | [0.962, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 165.90ms | 166.06ms | 0.991 | [0.962, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 65.16us | 61.53us | 1.055 | [0.884, 1.260] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.109s | 1.110s | 1.004 | [0.982, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.109s | 1.110s | 1.004 | [0.982, 1.027] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 91.91us | 93.03us | 0.951 | [0.759, 1.193] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 969.77ms | 973.55ms | 0.992 | [0.973, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 969.66ms | 973.43ms | 0.992 | [0.973, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 90.37us | 81.08us | 1.097 | [1.039, 1.158] | faster |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.598s | 1.603s | 1.000 | [0.985, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.598s | 1.603s | 1.000 | [0.985, 1.015] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 75.22us | 75.01us | 1.033 | [0.911, 1.172] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.08ms | 22.00ms | 1.033 | [0.919, 1.161] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.00ms | 21.92ms | 1.032 | [0.918, 1.160] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 52.10us | 41.00us | 1.220 | [0.852, 1.745] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.70ms | 106.79ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 106.60ms | 106.68ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 53.92us | 49.10us | 1.054 | [0.785, 1.416] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.54ms | 7.38ms | 0.954 | [0.792, 1.149] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.45ms | 7.29ms | 0.953 | [0.790, 1.151] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 52.73us | 54.82us | 0.989 | [0.850, 1.151] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.84ms | 51.90ms | 1.148 | [0.661, 1.994] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.53ms | 51.65ms | 1.148 | [0.660, 1.999] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 154.21us | 151.21us | 1.024 | [0.943, 1.112] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.00ms | 43.18ms | 1.000 | [0.982, 1.018] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.85ms | 43.03ms | 1.000 | [0.982, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 61.04us | 62.09us | 0.984 | [0.931, 1.040] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.61ms | 176.61ms | 0.994 | [0.991, 0.998] | SLOWER |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.48ms | 176.47ms | 0.995 | [0.991, 0.998] | SLOWER |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 73.54us | 75.22us | 0.977 | [0.913, 1.046] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 151.76ms | 152.88ms | 0.993 | [0.987, 0.998] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 151.65ms | 152.77ms | 0.993 | [0.987, 0.998] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 72.42us | 73.54us | 0.994 | [0.965, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 400.92ms | 400.71ms | 1.001 | [0.990, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 400.83ms | 400.63ms | 1.001 | [0.990, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 54.82us | 55.87us | 0.988 | [0.972, 1.005] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.56ms | 6.60ms | 1.027 | [0.945, 1.117] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.48ms | 6.52ms | 1.027 | [0.945, 1.117] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 39.11us | 38.27us | 1.058 | [0.910, 1.230] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 108.20ms | 105.17ms | 1.026 | [0.960, 1.096] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 100.91ms | 98.51ms | 1.026 | [0.955, 1.103] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.23ms | 2.26ms | 1.018 | [0.936, 1.106] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 368.83ms | 369.85ms | 1.001 | [0.962, 1.042] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 368.25ms | 369.29ms | 1.001 | [0.962, 1.042] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 126.41us | 118.45us | 1.014 | [0.892, 1.153] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.190s | 1.181s | 1.004 | [0.982, 1.028] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.187s | 1.178s | 1.005 | [0.983, 1.027] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.12ms | 2.49ms | 0.880 | [0.506, 1.533] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.823s | 1.801s | 1.012 | [0.992, 1.033] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.821s | 1.799s | 1.012 | [0.992, 1.033] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.63ms | 1.61ms | 0.940 | [0.784, 1.126] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 157.19ms | 152.04ms | 1.031 | [1.024, 1.038] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 151.62ms | 147.94ms | 1.023 | [1.016, 1.029] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.18ms | 1.21ms | 1.058 | [0.915, 1.224] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.67ms | 121.91ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 120.98ms | 121.26ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 166.50us | 137.52us | 1.198 | [1.101, 1.304] | faster |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 239.04ms | 238.30ms | 1.006 | [0.984, 1.029] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.98ms | 234.44ms | 1.006 | [0.981, 1.032] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 2.14ms | 2.02ms | 1.051 | [0.507, 2.177] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 271.37ms | 270.93ms | 1.001 | [0.997, 1.006] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.24ms | 269.35ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.49ms | 1.52ms | 1.226 | [0.686, 2.189] | ~ (noise) |

Sum of medians (total, common cases): A = 34.813s, B = 35.223s, saved = -410123125.0ns (0.988x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 104.1 MiB | 99.9 MiB | 0.960 | 5.6% / 17.7% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.8 MiB | 13.0 MiB | 1.014 | 1.6% / 1.7% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.9 MiB | 12.9 MiB | 1.006 | 1.6% / 1.2% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.1 MiB | 1.008 | 1.7% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.3 MiB | 13.5 MiB | 1.013 | 1.8% / 2.2% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.4 MiB | 18.4 MiB | 1.004 | 1.0% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.4 MiB | 20.3 MiB | 0.998 | 0.6% / 1.0% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.9 MiB | 13.0 MiB | 1.002 | 2.8% / 2.8% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 184.7 MiB | 180.1 MiB | 0.975 | 12.0% / 9.1% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.3 MiB | 14.9 MiB | 0.972 | 3.4% / 4.8% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.2 MiB | 1.003 | 2.6% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 12.9 MiB | 13.1 MiB | 1.009 | 2.0% / 1.2% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.3 MiB | 1.010 | 2.6% / 3.2% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.2 MiB | 45.8 MiB | 1.013 | 2.4% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.6 MiB | 18.7 MiB | 1.005 | 3.8% / 3.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.6 MiB | 28.9 MiB | 1.011 | 4.7% / 7.3% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 28.4 MiB | 1.014 | 1.0% / 6.6% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.5 MiB | 54.4 MiB | 0.998 | 0.2% / 0.6% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.4 MiB | 1.000 | 0.4% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 18.8 MiB | 1.004 | 2.1% / 4.8% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.0 MiB | 29.5 MiB | 1.016 | 5.9% / 6.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.8 MiB | 28.7 MiB | 0.997 | 8.2% / 6.7% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.6 MiB | 1.002 | 1.2% / 0.9% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.5 MiB | 12.5 MiB | 1.002 | 2.0% / 1.5% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.5 MiB | 12.4 MiB | 0.997 | 2.2% / 2.3% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.4 MiB | 12.3 MiB | 0.997 | 3.3% / 3.3% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.3 MiB | 12.4 MiB | 1.002 | 2.4% / 3.5% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.4 MiB | 12.5 MiB | 1.006 | 1.9% / 1.6% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.4 MiB | 12.5 MiB | 1.009 | 0.7% / 2.7% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.5 MiB | 1.009 | 3.2% / 2.7% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.8 MiB | 15.9 MiB | 1.002 | 4.5% / 3.5% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.9 MiB | 1.014 | 1.1% / 1.1% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.7 MiB | 1.003 | 1.8% / 1.1% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.6 MiB | 1.000 | 1.8% / 1.2% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.4 MiB | 0.999 | 1.2% / 1.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.5 MiB | 1.008 | 2.6% / 1.3% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 22.0 MiB | 22.2 MiB | 1.008 | 10.9% / 7.4% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.0 MiB | 13.1 MiB | 1.003 | 2.7% / 2.0% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.9 MiB | 12.9 MiB | 1.004 | 1.2% / 3.3% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.8 MiB | 12.9 MiB | 1.005 | 3.0% / 3.1% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 22.9 MiB | 18.5 MiB | 0.811 | 6.7% / 4.9% | MEM- |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.4 MiB | 1.001 | 1.7% / 0.5% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.7 MiB | 1.009 | 2.7% / 3.2% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.1 MiB | 16.2 MiB | 1.009 | 2.0% / 3.5% | ~ |

Peak memory (common cases): geomean B/A = 0.998; largest B/A: `quad/dsg/cc-uq/b0/d7/L10` 29.0 MiB -> 29.5 MiB (1.016x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.6 MiB, B 10.4 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 0.3%, 0.5%, 0.2%, 0.1%
Round durations (s): 150, 150, 150, 150, 150 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 749s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
