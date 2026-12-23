A/B `e2e`: A=`WP-139b2-before` B=`WP-139b2-after3`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 265.10ms | 268.62ms | 0.986 | [0.884, 1.101] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 243.38ms | 247.72ms | 0.992 | [0.888, 1.108] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.96ms | 16.21ms | 0.968 | [0.850, 1.102] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 245.20ms | 245.91ms | 0.996 | [0.984, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.81ms | 245.47ms | 0.996 | [0.985, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 339.43us | 342.15us | 0.992 | [0.869, 1.132] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.56ms | 494.93ms | 0.999 | [0.988, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.13ms | 494.51ms | 0.999 | [0.988, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 350.11us | 351.65us | 0.997 | [0.906, 1.097] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 911.12ms | 907.48ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 910.91ms | 907.26ms | 1.003 | [0.997, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 179.70us | 169.85us | 0.542 | [0.089, 3.312] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 244.37ms | 244.93ms | 0.997 | [0.993, 1.002] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 242.29ms | 242.84ms | 0.997 | [0.989, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.70ms | 1.71ms | 1.000 | [0.827, 1.209] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 492.80ms | 493.12ms | 0.999 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 487.96ms | 488.33ms | 0.999 | [0.985, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.57ms | 3.58ms | 0.998 | [0.891, 1.118] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 209.35ms | 209.37ms | 1.002 | [0.985, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 203.27ms | 203.33ms | 1.002 | [0.984, 1.021] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.49ms | 4.45ms | 0.995 | [0.737, 1.345] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.386s | 2.389s | 0.999 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.386s | 2.388s | 0.999 | [0.991, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 369.25us | 357.17us | 1.014 | [0.913, 1.127] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.39ms | 429.26ms | 0.997 | [0.903, 1.102] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 383.85ms | 369.29ms | 1.003 | [0.906, 1.110] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.24ms | 51.89ms | 0.958 | [0.829, 1.107] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.56ms | 71.08ms | 1.002 | [0.986, 1.018] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.49ms | 69.94ms | 1.002 | [0.985, 1.019] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.10ms | 0.990 | [0.934, 1.048] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 315.32ms | 314.37ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 314.84ms | 313.95ms | 1.004 | [0.996, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 402.77us | 365.97us | 1.082 | [0.993, 1.180] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 691.10ms | 690.09ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 690.64ms | 689.63ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 359.33us | 360.10us | 0.993 | [0.920, 1.070] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.308s | 1.302s | 1.003 | [0.997, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.307s | 1.302s | 1.003 | [0.997, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 185.92us | 167.76us | 1.103 | [0.830, 1.465] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.46ms | 83.40ms | 0.999 | [0.994, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.45ms | 80.45ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 624.24us | 569.06us | 1.213 | [0.456, 3.225] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.63ms | 186.15ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 184.86ms | 185.50ms | 0.998 | [0.992, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 449.50us | 439.23us | 1.021 | [0.791, 1.317] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.083s | 1.083s | 1.003 | [0.994, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.081s | 1.080s | 1.003 | [0.995, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.26ms | 1.25ms | 0.843 | [0.439, 1.620] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.198s | 5.200s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.196s | 5.199s | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.14ms | 1.28ms | 0.941 | [0.709, 1.250] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.130s | 1.130s | 0.999 | [0.991, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.111s | 1.112s | 0.999 | [0.992, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 10.94ms | 10.98ms | 0.996 | [0.853, 1.162] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.081s | 1.084s | 0.998 | [0.994, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.048s | 1.051s | 0.997 | [0.993, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 19.77ms | 20.13ms | 1.018 | [0.944, 1.098] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 224.93ms | 225.37ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 224.28ms | 224.51ms | 0.999 | [0.995, 1.002] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 531.98us | 524.57us | 1.016 | [0.945, 1.092] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.385s | 1.384s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.383s | 1.383s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.29ms | 1.14ms | 1.132 | [0.949, 1.349] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.686s | 6.685s | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.684s | 6.683s | 1.001 | [0.997, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.30ms | 1.32ms | 0.928 | [0.607, 1.418] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 83.29ms | 83.14ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 82.92ms | 82.77ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 322.87us | 275.59us | 1.053 | [0.819, 1.356] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.38ms | 167.03ms | 1.005 | [0.985, 1.026] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.19ms | 166.84ms | 1.005 | [0.985, 1.026] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 152.60us | 153.58us | 1.004 | [0.929, 1.084] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.104s | 1.105s | 1.000 | [0.994, 1.005] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.104s | 1.105s | 1.000 | [0.994, 1.005] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 174.18us | 173.41us | 0.975 | [0.778, 1.223] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 969.94ms | 969.68ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 969.77ms | 969.51ms | 0.999 | [0.987, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 142.47us | 136.89us | 1.007 | [0.955, 1.063] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.612s | 1.611s | 0.998 | [0.991, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.611s | 1.611s | 0.998 | [0.991, 1.006] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 93.66us | 95.40us | 0.953 | [0.898, 1.012] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 12.44ms | 12.45ms | 1.005 | [0.987, 1.023] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 12.30ms | 12.32ms | 1.005 | [0.987, 1.023] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 88.77us | 89.68us | 1.001 | [0.700, 1.433] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 104.17ms | 104.44ms | 0.999 | [0.986, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 104.04ms | 104.31ms | 0.999 | [0.986, 1.013] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 79.62us | 84.37us | 1.009 | [0.784, 1.298] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 5.38ms | 5.40ms | 0.930 | [0.744, 1.163] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 5.26ms | 5.28ms | 0.929 | [0.740, 1.166] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 71.87us | 69.00us | 1.024 | [0.880, 1.192] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.37ms | 50.36ms | 1.006 | [0.986, 1.026] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 50.03ms | 50.03ms | 1.005 | [0.986, 1.026] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 179.98us | 184.03us | 0.983 | [0.922, 1.048] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.19ms | 42.41ms | 0.996 | [0.992, 1.000] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 41.99ms | 42.21ms | 0.996 | [0.992, 1.000] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 124.04us | 129.77us | 0.969 | [0.910, 1.031] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 176.20ms | 175.91ms | 1.007 | [0.980, 1.035] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 176.01ms | 175.72ms | 1.007 | [0.980, 1.035] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 135.07us | 137.52us | 0.977 | [0.958, 0.996] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | total | 149.64ms | 149.97ms | 0.998 | [0.994, 1.002] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 149.50ms | 149.81ms | 0.998 | [0.995, 1.002] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 112.51us | 119.08us | 0.954 | [0.892, 1.022] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 395.74ms | 396.27ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 395.64ms | 396.17ms | 0.998 | [0.994, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 69.77us | 73.61us | 0.929 | [0.876, 0.985] | SLOWER |
| interp/dsg/equi/b0/d3/L5/p64 | total | 2.73ms | 2.74ms | 0.996 | [0.985, 1.006] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 2.63ms | 2.64ms | 0.994 | [0.983, 1.005] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 57.20us | 60.97us | 0.987 | [0.856, 1.138] | ~ (noise) |

Sum of medians (total, common cases): A = 30.000s, B = 29.997s, saved = 2.60ms (1.000x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 92.1 MiB | 103.0 MiB | 1.119 | 14.7% / 17.1% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.1 MiB | 13.0 MiB | 0.998 | 1.3% / 0.7% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 12.9 MiB | 0.999 | 1.3% / 2.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 12.7 MiB | 0.987 | 2.5% / 2.3% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 14.0 MiB | 1.010 | 1.8% / 1.6% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.2 MiB | 16.2 MiB | 0.998 | 2.9% / 1.3% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.2 MiB | 17.2 MiB | 1.005 | 0.7% / 1.2% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.0 MiB | 13.2 MiB | 1.013 | 1.8% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 181.8 MiB | 174.3 MiB | 0.959 | 8.2% / 7.1% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.5 MiB | 15.7 MiB | 1.013 | 2.0% / 5.1% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.004 | 2.8% / 2.2% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.1 MiB | 1.001 | 1.9% / 0.4% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 13.0 MiB | 0.995 | 1.2% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 46.8 MiB | 46.4 MiB | 0.991 | 2.1% / 1.3% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 20.0 MiB | 19.9 MiB | 0.999 | 4.7% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.5 MiB | 28.5 MiB | 1.002 | 2.5% / 3.1% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.0 MiB | 26.0 MiB | 0.997 | 5.0% / 6.3% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 34.3 MiB | 34.4 MiB | 1.002 | 1.5% / 1.8% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 52.5 MiB | 52.5 MiB | 1.000 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 20.1 MiB | 19.9 MiB | 0.990 | 1.3% / 5.9% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.1 MiB | 28.8 MiB | 0.990 | 6.2% / 3.2% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 27.1 MiB | 26.4 MiB | 0.976 | 7.1% / 4.1% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.7 MiB | 1.011 | 3.8% / 2.7% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.8 MiB | 13.0 MiB | 1.011 | 2.5% / 0.5% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.9 MiB | 12.9 MiB | 1.003 | 0.6% / 2.2% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.9 MiB | 12.9 MiB | 1.000 | 1.4% / 1.9% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.9 MiB | 1.003 | 2.0% / 1.9% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.9 MiB | 12.9 MiB | 1.000 | 2.0% / 2.0% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.9 MiB | 12.8 MiB | 0.992 | 1.6% / 2.1% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 0.998 | 2.7% / 1.7% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.1 MiB | 16.1 MiB | 1.003 | 2.0% / 2.9% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.2 MiB | 1.003 | 1.3% / 0.5% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.1 MiB | 13.1 MiB | 1.001 | 1.7% / 0.8% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 13.0 MiB | 13.0 MiB | 0.999 | 1.7% / 2.8% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.9 MiB | 12.9 MiB | 0.998 | 0.9% / 1.4% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.9 MiB | 12.9 MiB | 0.998 | 0.7% / 1.4% | ~ |

Peak memory (common cases): geomean B/A = 1.002; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 92.1 MiB -> 103.0 MiB (1.119x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.9 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 128, 128, 128, 128, 128 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 638s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
