A/B `e2e`: A=`v-def` B=`v-1to1`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.77ms | 246.66ms | 1.049 | [0.940, 1.170] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.99ms | 229.06ms | 1.055 | [0.944, 1.179] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.91ms | 17.67ms | 0.964 | [0.841, 1.105] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.50ms | 246.92ms | 0.984 | [0.963, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 242.84ms | 244.87ms | 0.985 | [0.970, 1.001] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.59ms | 1.62ms | 0.836 | [0.345, 2.024] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.33ms | 495.28ms | 0.986 | [0.972, 0.999] | SLOWER |
| quad/sg/equi-exp/b0/d7/L7 | operator | 490.83ms | 493.82ms | 0.988 | [0.977, 1.000] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.39ms | 2.95ms | 0.550 | [0.253, 1.197] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 894.30ms | 909.47ms | 0.981 | [0.973, 0.990] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 890.79ms | 907.35ms | 0.981 | [0.972, 0.991] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | generation | 1.91ms | 2.07ms | 1.009 | [0.633, 1.609] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 241.53ms | 245.21ms | 0.986 | [0.973, 0.998] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | operator | 239.57ms | 243.16ms | 0.986 | [0.974, 0.998] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.36ms | 1.36ms | 0.921 | [0.738, 1.150] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.12ms | 489.51ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.75ms | 481.26ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.88ms | 5.91ms | 0.995 | [0.889, 1.115] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.15ms | 215.03ms | 0.993 | [0.980, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.61ms | 204.42ms | 0.992 | [0.978, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.66ms | 7.66ms | 0.997 | [0.738, 1.347] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.380s | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.379s | 1.002 | [0.994, 1.010] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.42ms | 1.44ms | 0.988 | [0.889, 1.097] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 444.07ms | 426.28ms | 1.048 | [0.964, 1.140] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 377.36ms | 374.94ms | 1.047 | [0.946, 1.160] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 56.19ms | 51.31ms | 1.022 | [0.868, 1.204] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.82ms | 71.08ms | 1.012 | [0.998, 1.026] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.83ms | 70.04ms | 1.013 | [1.000, 1.026] | faster |
| quad/sg/cc-uq/b0/d3/L14 | generation | 967.79us | 1.01ms | 0.964 | [0.929, 1.001] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.08ms | 314.73ms | 1.016 | [1.010, 1.022] | faster |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.65ms | 313.04ms | 1.015 | [1.011, 1.019] | faster |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.58ms | 1.58ms | 1.118 | [0.674, 1.854] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 682.45ms | 686.92ms | 0.994 | [0.989, 0.999] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | operator | 680.93ms | 685.38ms | 0.994 | [0.989, 0.999] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.49ms | 1.44ms | 1.030 | [0.934, 1.136] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.299s | 1.306s | 0.995 | [0.990, 1.001] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.297s | 1.304s | 0.995 | [0.990, 1.000] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.12ms | 1.93ms | 1.226 | [0.851, 1.766] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.43ms | 81.74ms | 1.030 | [0.990, 1.072] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.46ms | 78.84ms | 1.029 | [0.989, 1.071] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 568.30us | 557.54us | 1.038 | [0.848, 1.270] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.75ms | 196.83ms | 1.041 | [1.036, 1.046] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.88ms | 195.96ms | 1.041 | [1.037, 1.045] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 495.45us | 503.06us | 0.983 | [0.762, 1.268] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.182s | 1.137s | 1.037 | [1.027, 1.047] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.180s | 1.135s | 1.037 | [1.027, 1.046] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 389.01us | 318.61us | 1.061 | [0.431, 2.615] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.538s | 5.438s | 1.018 | [1.014, 1.022] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.537s | 5.436s | 1.018 | [1.014, 1.022] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 373.72us | 881.81us | 0.748 | [0.286, 1.958] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.195s | 1.164s | 1.026 | [1.022, 1.030] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.180s | 1.149s | 1.027 | [1.023, 1.030] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.68ms | 5.67ms | 0.987 | [0.845, 1.152] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.155s | 1.148s | 1.006 | [1.003, 1.010] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.127s | 1.120s | 1.006 | [1.002, 1.010] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.11ms | 13.06ms | 1.012 | [0.982, 1.043] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.84ms | 236.83ms | 1.041 | [1.034, 1.048] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.86ms | 235.71ms | 1.041 | [1.035, 1.048] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 594.14us | 584.85us | 1.008 | [0.938, 1.084] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.480s | 1.424s | 1.040 | [1.036, 1.043] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.479s | 1.423s | 1.040 | [1.036, 1.043] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 330.14us | 317.08us | 1.038 | [0.468, 2.303] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.972s | 6.835s | 1.020 | [1.014, 1.026] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.971s | 6.834s | 1.020 | [1.016, 1.025] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 355.77us | 356.68us | 1.025 | [0.439, 2.393] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.10ms | 83.66ms | 1.014 | [0.993, 1.036] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.73ms | 83.29ms | 1.014 | [0.993, 1.036] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 308.70us | 305.69us | 1.020 | [0.934, 1.114] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.67ms | 165.88ms | 1.001 | [0.980, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.56ms | 165.78ms | 1.001 | [0.980, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 63.00us | 59.16us | 1.037 | [0.963, 1.117] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.108s | 1.108s | 1.001 | [0.995, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.108s | 1.108s | 1.001 | [0.995, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 88.63us | 89.19us | 0.995 | [0.793, 1.248] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 971.68ms | 969.34ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 971.55ms | 969.23ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 91.00us | 89.12us | 1.062 | [0.968, 1.164] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.598s | 1.602s | 0.999 | [0.992, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.598s | 1.602s | 0.999 | [0.992, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 70.54us | 76.20us | 0.892 | [0.719, 1.106] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.01ms | 22.04ms | 1.003 | [0.991, 1.016] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 21.93ms | 21.96ms | 1.003 | [0.991, 1.016] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 41.62us | 41.07us | 1.013 | [0.708, 1.450] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.84ms | 106.74ms | 1.013 | [0.977, 1.052] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 106.74ms | 106.65ms | 1.014 | [0.977, 1.052] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 47.77us | 48.54us | 0.991 | [0.770, 1.275] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.39ms | 7.38ms | 0.998 | [0.989, 1.008] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.30ms | 7.29ms | 0.998 | [0.989, 1.006] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 51.96us | 43.51us | 1.132 | [0.853, 1.503] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.79ms | 51.37ms | 0.992 | [0.939, 1.049] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.54ms | 51.11ms | 0.992 | [0.939, 1.048] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 147.99us | 148.76us | 0.986 | [0.952, 1.022] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.34ms | 43.15ms | 1.003 | [0.975, 1.032] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.17ms | 43.01ms | 1.003 | [0.975, 1.032] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 61.46us | 63.91us | 0.966 | [0.912, 1.024] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.36ms | 174.79ms | 1.007 | [1.004, 1.011] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.21ms | 174.64ms | 1.007 | [1.004, 1.011] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 75.78us | 76.48us | 1.004 | [0.895, 1.126] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 152.91ms | 151.61ms | 1.009 | [1.005, 1.013] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 152.80ms | 151.51ms | 1.009 | [1.005, 1.013] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 72.14us | 71.94us | 1.003 | [0.967, 1.040] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 400.04ms | 398.92ms | 1.005 | [1.000, 1.010] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 399.96ms | 398.84ms | 1.005 | [1.000, 1.010] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 56.15us | 54.34us | 0.995 | [0.918, 1.079] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.55ms | 6.54ms | 0.997 | [0.969, 1.025] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.46ms | 6.46ms | 0.996 | [0.969, 1.024] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 39.46us | 40.02us | 1.056 | [0.897, 1.243] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 104.97ms | 103.41ms | 1.009 | [0.972, 1.048] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 97.85ms | 96.77ms | 1.008 | [0.967, 1.050] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.39ms | 2.26ms | 1.053 | [0.969, 1.145] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 367.62ms | 365.43ms | 1.011 | [0.969, 1.055] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 367.05ms | 364.87ms | 1.011 | [0.969, 1.055] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 128.58us | 119.29us | 1.072 | [0.943, 1.218] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.183s | 1.185s | 0.999 | [0.976, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.179s | 1.183s | 0.998 | [0.976, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.11ms | 2.08ms | 1.154 | [0.572, 2.330] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.801s | 1.800s | 1.002 | [0.982, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.799s | 1.798s | 1.002 | [0.981, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.46ms | 1.59ms | 1.085 | [0.644, 1.826] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.17ms | 151.58ms | 1.004 | [1.000, 1.009] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 147.93ms | 147.18ms | 1.005 | [1.001, 1.008] | faster |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.22ms | 1.21ms | 1.014 | [0.847, 1.213] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 122.05ms | 121.62ms | 1.031 | [0.974, 1.091] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.38ms | 120.93ms | 1.031 | [0.974, 1.092] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 149.46us | 143.17us | 0.972 | [0.849, 1.111] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.32ms | 237.27ms | 1.006 | [0.994, 1.017] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.42ms | 234.83ms | 1.003 | [0.993, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 3.42ms | 2.11ms | 1.247 | [0.905, 1.719] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 271.69ms | 271.25ms | 1.010 | [0.987, 1.033] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.33ms | 268.95ms | 1.013 | [0.991, 1.035] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.44ms | 1.39ms | 0.716 | [0.379, 1.349] | ~ (noise) |

Sum of medians (total, common cases): A = 35.229s, B = 34.821s, saved = 407.86ms (1.012x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 104.2 MiB | 103.6 MiB | 0.995 | 18.1% / 21.5% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.8 MiB | 12.8 MiB | 1.002 | 2.5% / 2.8% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 12.9 MiB | 1.000 | 3.0% / 0.5% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 13.0 MiB | 1.006 | 3.2% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.5 MiB | 0.996 | 1.5% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.6 MiB | 18.6 MiB | 1.001 | 1.0% / 0.8% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.3 MiB | 20.4 MiB | 1.003 | 1.8% / 0.9% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.9 MiB | 13.1 MiB | 1.017 | 2.7% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 170.5 MiB | 171.2 MiB | 1.004 | 8.7% / 7.9% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.2 MiB | 14.7 MiB | 0.966 | 2.2% / 4.3% | MEM- |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.001 | 2.1% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 12.9 MiB | 0.987 | 1.6% / 1.8% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 13.2 MiB | 1.012 | 1.8% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.8 MiB | 45.3 MiB | 1.011 | 1.7% / 0.8% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.8 MiB | 1.008 | 2.4% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.6 MiB | 29.1 MiB | 1.015 | 2.5% / 6.0% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.6 MiB | 28.0 MiB | 1.017 | 4.0% / 4.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.5 MiB | 1.002 | 0.3% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.5 MiB | 1.002 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.8 MiB | 19.0 MiB | 1.006 | 3.3% / 2.1% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 30.1 MiB | 29.6 MiB | 0.982 | 6.9% / 8.8% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.7 MiB | 28.1 MiB | 1.014 | 8.2% / 5.0% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.5 MiB | 14.7 MiB | 1.014 | 2.2% / 2.5% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.5 MiB | 12.5 MiB | 1.001 | 1.2% / 2.0% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.3 MiB | 12.4 MiB | 1.010 | 3.0% / 2.7% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.3 MiB | 12.5 MiB | 1.015 | 2.0% / 2.0% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.5 MiB | 1.008 | 1.4% / 1.6% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.4 MiB | 12.3 MiB | 0.999 | 1.3% / 2.1% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.4 MiB | 12.3 MiB | 0.991 | 1.9% / 2.3% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.5 MiB | 0.998 | 3.2% / 3.0% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.9 MiB | 15.8 MiB | 0.994 | 4.5% / 1.9% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.8 MiB | 0.995 | 1.9% / 1.9% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.7 MiB | 1.002 | 1.4% / 0.8% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.6 MiB | 1.009 | 1.8% / 1.0% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.5 MiB | 1.000 | 2.3% / 3.1% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.5 MiB | 1.002 | 2.3% / 1.7% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 22.0 MiB | 21.4 MiB | 0.976 | 9.8% / 8.0% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.1 MiB | 13.3 MiB | 1.014 | 1.8% / 2.4% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.9 MiB | 12.9 MiB | 1.005 | 0.5% / 2.0% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.7 MiB | 13.0 MiB | 1.025 | 1.7% / 2.2% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.7 MiB | 18.7 MiB | 1.004 | 3.7% / 7.8% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.4 MiB | 1.003 | 1.6% / 3.3% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.5 MiB | 0.997 | 0.8% / 1.6% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.1 MiB | 16.1 MiB | 1.000 | 2.2% / 2.1% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `interplin/sg/equi/b1/d10/L5/p32` 12.7 MiB -> 13.0 MiB (1.025x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.3 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.2%, 0.1%, 0.2%, 0.1%
Round durations (s): 150, 150, 150, 150, 150 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 748s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
