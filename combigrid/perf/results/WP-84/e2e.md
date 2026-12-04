A/B `e2e`: A=`WP-84-before` B=`WP-84-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 262.20ms | 252.49ms | 1.040 | [0.932, 1.160] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 245.74ms | 236.62ms | 1.043 | [0.933, 1.165] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.75ms | 15.85ms | 0.994 | [0.889, 1.111] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 246.65ms | 244.91ms | 1.004 | [0.993, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.00ms | 242.87ms | 1.002 | [0.991, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 2.94ms | 1.57ms | 1.227 | [0.555, 2.712] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 494.35ms | 491.91ms | 1.005 | [0.995, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.30ms | 490.46ms | 1.004 | [0.994, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.48ms | 1.35ms | 1.235 | [0.689, 2.214] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.63ms | 892.89ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 890.45ms | 890.70ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.14ms | 2.15ms | 1.058 | [0.844, 1.326] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.96ms | 240.12ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.00ms | 238.00ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.37ms | 1.35ms | 1.004 | [0.830, 1.214] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.26ms | 488.96ms | 1.001 | [0.988, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.75ms | 480.61ms | 1.000 | [0.986, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.87ms | 5.86ms | 1.027 | [0.917, 1.151] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 211.93ms | 211.79ms | 1.001 | [0.988, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.43ms | 201.17ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.67ms | 7.67ms | 1.000 | [0.740, 1.351] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.383s | 2.384s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.57ms | 1.51ms | 1.097 | [0.897, 1.342] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 442.23ms | 434.75ms | 1.005 | [0.932, 1.084] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 377.89ms | 376.12ms | 1.001 | [0.931, 1.076] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 59.16ms | 59.76ms | 0.976 | [0.845, 1.128] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 72.08ms | 71.82ms | 1.002 | [0.988, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 71.05ms | 70.74ms | 1.002 | [0.989, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 961.15us | 963.52us | 1.004 | [0.977, 1.032] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 320.02ms | 319.10ms | 1.003 | [0.998, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.21ms | 317.42ms | 1.001 | [0.998, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.59ms | 1.56ms | 1.187 | [0.738, 1.910] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 683.82ms | 684.45ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 682.09ms | 682.82ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.41ms | 1.50ms | 0.812 | [0.357, 1.847] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.298s | 1.299s | 0.999 | [0.993, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.296s | 1.296s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.11ms | 3.33ms | 0.824 | [0.435, 1.559] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.51ms | 85.64ms | 1.000 | [0.984, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.57ms | 82.73ms | 1.000 | [0.985, 1.015] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 583.87us | 558.10us | 0.997 | [0.815, 1.220] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.56ms | 204.58ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.68ms | 203.72ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 503.76us | 500.27us | 0.996 | [0.772, 1.285] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.182s | 1.183s | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.183s | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 387.83us | 409.27us | 0.833 | [0.465, 1.492] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.543s | 5.537s | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.541s | 5.536s | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 546.23us | 557.61us | 0.988 | [0.416, 2.346] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.196s | 1.198s | 0.998 | [0.991, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.180s | 1.183s | 0.997 | [0.990, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 5.67ms | 5.68ms | 1.046 | [0.896, 1.221] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.155s | 1.156s | 0.997 | [0.986, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.127s | 1.127s | 0.997 | [0.985, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.00ms | 12.95ms | 1.000 | [0.969, 1.033] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.79ms | 247.05ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.83ms | 246.06ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 580.52us | 599.72us | 1.000 | [0.930, 1.077] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.480s | 1.482s | 0.997 | [0.993, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.479s | 1.480s | 0.997 | [0.993, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 324.76us | 277.62us | 1.018 | [0.604, 1.716] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.978s | 6.998s | 0.997 | [0.990, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.977s | 6.996s | 0.997 | [0.990, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 383.77us | 361.92us | 0.950 | [0.621, 1.452] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.61ms | 654.69ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.48ms | 651.55ms | 1.000 | [0.948, 1.055] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.60ms | 2.61ms | 0.997 | [0.984, 1.010] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.22ms | 321.68ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.59ms | 313.99ms | 0.997 | [0.973, 1.021] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.08ms | 7.10ms | 1.004 | [0.977, 1.031] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.57ms | 19.58ms | 0.995 | [0.967, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.02ms | 17.01ms | 0.994 | [0.945, 1.045] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.39ms | 2.38ms | 1.005 | [0.995, 1.014] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.12ms | 2.11ms | 1.019 | [0.971, 1.069] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 1.029 | [0.946, 1.119] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 766.99us | 761.06us | 1.005 | [0.980, 1.031] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.533s | 0.999 | [0.991, 1.006] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.530s | 1.531s | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 2.12ms | 2.20ms | 0.992 | [0.418, 2.356] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 570.27ms | 570.85ms | 1.006 | [0.984, 1.029] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 568.06ms | 568.27ms | 1.007 | [0.985, 1.029] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 2.07ms | 2.07ms | 0.945 | [0.686, 1.302] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.036s | 1.036s | 1.000 | [0.985, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.034s | 1.034s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 2.19ms | 2.17ms | 0.885 | [0.547, 1.431] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.39ms | 520.95ms | 0.998 | [0.974, 1.023] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 518.35ms | 518.98ms | 0.998 | [0.978, 1.019] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 1.93ms | 1.95ms | 1.005 | [0.451, 2.242] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.565s | 1.565s | 1.003 | [0.997, 1.009] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.564s | 1.003 | [0.997, 1.009] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.15ms | 1.16ms | 0.996 | [0.980, 1.013] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.83ms | 551.99ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.53ms | 550.68ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.13ms | 1.12ms | 1.003 | [0.969, 1.039] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.846s | 1.846s | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.845s | 1.844s | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.15ms | 1.15ms | 0.991 | [0.973, 1.009] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.153s | 1.153s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.151s | 1.151s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.69ms | 1.69ms | 0.969 | [0.883, 1.064] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 350.37ms | 350.49ms | 1.000 | [0.991, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 349.10ms | 349.23ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 444.40us | 454.45us | 1.000 | [0.942, 1.062] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.31ms | 495.46ms | 0.999 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.74ms | 491.94ms | 0.999 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.34ms | 3.36ms | 0.995 | [0.974, 1.015] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 314.90ms | 315.27ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.34ms | 311.62ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.23ms | 3.28ms | 0.948 | [0.860, 1.045] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 622.68ms | 622.00ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 618.62ms | 618.38ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 2.17ms | 1.96ms | 1.135 | [0.797, 1.618] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 27.105s, B = 27.105s, saved = 794.43us (1.000x)
Sum of medians (total, common cases, group expensive/): A = 9.937s, B = 9.938s, saved = -1030523.0ns (1.000x)
Sum of medians (total, common cases, group expensive/ cached): A = 622.68ms, B = 622.00ms, saved = 680.95us (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 105.5 MiB | 106.2 MiB | 1.007 | 17.0% / 19.8% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.8 MiB | 12.9 MiB | 1.003 | 1.5% / 2.1% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.9 MiB | 12.8 MiB | 0.996 | 1.3% / 1.4% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.0 MiB | 0.992 | 2.9% / 0.7% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.5 MiB | 1.001 | 2.6% / 1.1% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.4 MiB | 18.4 MiB | 1.001 | 1.1% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.3 MiB | 20.4 MiB | 1.002 | 1.0% / 1.2% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.9 MiB | 13.1 MiB | 1.012 | 2.1% / 2.5% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 184.1 MiB | 169.7 MiB | 0.922 | 11.1% / 12.3% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.0 MiB | 14.9 MiB | 0.996 | 5.0% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.0 MiB | 13.1 MiB | 1.008 | 1.6% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.000 | 0.9% / 2.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 13.1 MiB | 1.008 | 2.1% / 3.1% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.9 MiB | 45.3 MiB | 1.010 | 3.4% / 2.6% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.7 MiB | 1.002 | 2.0% / 2.3% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.2 MiB | 28.7 MiB | 0.982 | 7.2% / 8.9% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.4 MiB | 28.2 MiB | 1.031 | 9.0% / 7.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.3 MiB | 54.5 MiB | 1.004 | 0.6% / 0.5% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.3 MiB | 1.000 | 0.2% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 18.6 MiB | 0.998 | 1.4% / 3.2% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 30.0 MiB | 29.5 MiB | 0.982 | 4.9% / 7.3% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.9 MiB | 28.3 MiB | 0.978 | 2.6% / 4.5% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.5 MiB | 13.5 MiB | 1.006 | 2.4% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.1 MiB | 15.3 MiB | 1.011 | 1.5% / 2.7% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 1.001 | 2.2% / 0.7% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.7 MiB | 12.7 MiB | 0.998 | 2.3% / 1.2% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.0 MiB | 13.0 MiB | 1.003 | 1.5% / 1.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.3 MiB | 1.007 | 1.4% / 0.8% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.0 MiB | 13.2 MiB | 1.011 | 1.8% / 1.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.2 MiB | 13.4 MiB | 1.009 | 1.9% / 2.6% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.6 MiB | 12.7 MiB | 1.002 | 2.0% / 2.4% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.7 MiB | 12.8 MiB | 1.004 | 1.5% / 1.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.6 MiB | 12.7 MiB | 1.004 | 1.4% / 1.4% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.8 MiB | 13.9 MiB | 1.009 | 1.6% / 0.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.2 MiB | 16.2 MiB | 0.999 | 0.5% / 1.8% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.2 MiB | 13.2 MiB | 1.002 | 1.1% / 1.8% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.6 MiB | 13.8 MiB | 1.012 | 1.8% / 1.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 20.8 MiB | 20.8 MiB | 1.002 | 6.3% / 3.7% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `quad/dsg/equi-exp/b0/d10/L7` 27.4 MiB -> 28.2 MiB (1.031x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.3 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.2%, 0.2%
Round durations (s): 158, 158, 158, 158, 158 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 790s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
