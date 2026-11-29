A/B `e2e`: A=`WP-99-scratch-A` B=`WP-99-scratch-B`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 255.99ms | 255.84ms | 0.989 | [0.886, 1.104] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.41ms | 240.02ms | 0.989 | [0.886, 1.105] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.83ms | 16.02ms | 0.985 | [0.885, 1.097] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.75ms | 246.73ms | 0.993 | [0.982, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 242.72ms | 243.80ms | 0.994 | [0.983, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.39ms | 1.49ms | 0.896 | [0.354, 2.268] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 491.95ms | 495.04ms | 0.993 | [0.983, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 490.42ms | 493.49ms | 0.994 | [0.984, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.35ms | 1.48ms | 0.832 | [0.558, 1.239] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.53ms | 902.87ms | 0.987 | [0.981, 0.993] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 890.18ms | 898.94ms | 0.988 | [0.982, 0.994] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.15ms | 3.59ms | 0.757 | [0.470, 1.219] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.05ms | 241.76ms | 0.992 | [0.987, 0.997] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.01ms | 239.75ms | 0.992 | [0.984, 1.000] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.36ms | 1.39ms | 0.986 | [0.815, 1.192] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.21ms | 490.25ms | 0.998 | [0.986, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.68ms | 481.95ms | 0.998 | [0.984, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 6.01ms | 6.00ms | 1.010 | [0.902, 1.132] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 211.90ms | 212.34ms | 1.012 | [0.972, 1.054] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.33ms | 201.75ms | 1.006 | [0.982, 1.032] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.74ms | 7.72ms | 1.135 | [0.801, 1.608] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.386s | 2.390s | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.384s | 2.388s | 0.998 | [0.990, 1.006] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.49ms | 1.45ms | 1.173 | [0.850, 1.618] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 424.52ms | 419.75ms | 1.013 | [0.912, 1.126] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 373.73ms | 367.05ms | 1.011 | [0.919, 1.112] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 57.57ms | 52.02ms | 1.045 | [0.886, 1.233] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.91ms | 71.71ms | 1.002 | [0.988, 1.017] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.88ms | 70.66ms | 1.003 | [0.990, 1.015] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 980.99us | 989.23us | 0.995 | [0.945, 1.048] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.17ms | 319.42ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.33ms | 317.48ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.58ms | 1.59ms | 0.975 | [0.846, 1.124] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 684.36ms | 689.40ms | 0.991 | [0.986, 0.996] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | operator | 682.85ms | 687.86ms | 0.991 | [0.986, 0.996] | SLOWER |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.43ms | 1.40ms | 1.011 | [0.879, 1.162] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.298s | 1.304s | 0.995 | [0.989, 1.001] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.296s | 1.302s | 0.995 | [0.990, 1.000] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.21ms | 1.96ms | 1.167 | [0.809, 1.683] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.16ms | 85.40ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.20ms | 82.73ms | 0.995 | [0.982, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 586.10us | 463.04us | 1.813 | [0.755, 4.354] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.65ms | 203.80ms | 1.005 | [1.000, 1.009] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.76ms | 202.94ms | 1.005 | [1.001, 1.008] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 515.50us | 509.00us | 1.002 | [0.777, 1.293] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.182s | 1.182s | 1.001 | [0.991, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.181s | 1.181s | 1.001 | [0.991, 1.011] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 764.76us | 291.93us | 1.624 | [0.853, 3.089] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.537s | 5.573s | 0.993 | [0.990, 0.997] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.535s | 5.572s | 0.993 | [0.990, 0.997] | SLOWER |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 358.35us | 356.19us | 1.055 | [0.441, 2.526] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.196s | 1.179s | 1.015 | [1.011, 1.019] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.181s | 1.163s | 1.015 | [1.012, 1.019] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.13ms | 6.14ms | 0.989 | [0.848, 1.155] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.159s | 1.148s | 1.011 | [1.003, 1.018] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.130s | 1.120s | 1.011 | [1.003, 1.019] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.46ms | 13.43ms | 0.998 | [0.969, 1.028] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.88ms | 246.78ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.95ms | 245.68ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 586.87us | 600.84us | 0.942 | [0.814, 1.091] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.481s | 1.482s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.479s | 1.481s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 353.05us | 370.85us | 0.965 | [0.720, 1.293] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 7.000s | 7.036s | 0.993 | [0.983, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.998s | 7.035s | 0.993 | [0.983, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 364.29us | 360.45us | 1.216 | [0.632, 2.342] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.58ms | 85.21ms | 0.971 | [0.903, 1.043] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 84.18ms | 84.80ms | 0.970 | [0.903, 1.043] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 305.20us | 305.41us | 0.998 | [0.914, 1.090] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.43ms | 167.64ms | 1.000 | [0.979, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 166.34ms | 167.54ms | 1.000 | [0.979, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 60.55us | 60.55us | 0.981 | [0.911, 1.056] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.111s | 1.110s | 1.000 | [0.971, 1.030] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.111s | 1.110s | 1.000 | [0.971, 1.030] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 95.75us | 92.54us | 1.072 | [0.855, 1.344] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 972.82ms | 975.50ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 972.68ms | 975.39ms | 0.999 | [0.986, 1.012] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 83.46us | 86.74us | 1.035 | [0.910, 1.178] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.598s | 1.606s | 0.997 | [0.987, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.598s | 1.606s | 0.997 | [0.987, 1.008] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 73.47us | 77.73us | 0.961 | [0.892, 1.034] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.03ms | 22.12ms | 0.996 | [0.989, 1.003] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 21.95ms | 22.04ms | 0.996 | [0.990, 1.003] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 41.91us | 41.21us | 1.003 | [0.701, 1.436] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.89ms | 107.47ms | 0.991 | [0.978, 1.004] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 106.80ms | 107.38ms | 0.991 | [0.978, 1.004] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 48.12us | 48.26us | 1.004 | [0.780, 1.292] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.43ms | 7.41ms | 0.988 | [0.916, 1.066] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.34ms | 7.33ms | 0.988 | [0.915, 1.066] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 45.75us | 44.35us | 1.033 | [0.888, 1.202] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 52.01ms | 53.73ms | 1.039 | [0.661, 1.633] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.72ms | 53.48ms | 1.029 | [0.671, 1.579] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 152.39us | 162.66us | 1.766 | [0.235, 13.271] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.46ms | 43.34ms | 1.000 | [0.988, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.31ms | 43.19ms | 1.000 | [0.988, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 63.42us | 63.00us | 1.050 | [0.964, 1.143] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 178.54ms | 177.24ms | 1.009 | [0.971, 1.049] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 178.41ms | 177.10ms | 1.009 | [0.971, 1.049] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 77.31us | 76.41us | 0.997 | [0.955, 1.040] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 152.97ms | 154.53ms | 0.990 | [0.984, 0.996] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 152.86ms | 154.41ms | 0.990 | [0.984, 0.996] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 73.33us | 73.05us | 0.993 | [0.855, 1.152] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 402.40ms | 405.09ms | 0.994 | [0.983, 1.006] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 402.32ms | 405.00ms | 0.994 | [0.983, 1.006] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 55.38us | 56.71us | 0.990 | [0.918, 1.067] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.57ms | 6.58ms | 1.014 | [0.976, 1.054] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.49ms | 6.48ms | 1.015 | [0.978, 1.054] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 40.37us | 42.04us | 0.885 | [0.722, 1.085] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 655.47ms | 661.12ms | 0.991 | [0.939, 1.045] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 652.35ms | 657.98ms | 0.991 | [0.939, 1.045] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.60ms | 2.62ms | 0.990 | [0.976, 1.004] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.43ms | 322.94ms | 0.995 | [0.979, 1.011] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.72ms | 315.20ms | 0.996 | [0.973, 1.020] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.14ms | 7.16ms | 0.947 | [0.823, 1.090] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.62ms | 19.66ms | 0.999 | [0.993, 1.006] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.05ms | 17.10ms | 0.997 | [0.948, 1.049] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.39ms | 2.39ms | 1.012 | [0.975, 1.050] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.12ms | 2.15ms | 0.980 | [0.906, 1.061] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 1.010 | [0.920, 1.109] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 774.12us | 782.22us | 0.934 | [0.840, 1.039] | ~ (noise) |

Sum of medians (total, common cases): A = 32.005s, B = 32.103s, saved = -97895981.0ns (0.997x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 99.2 MiB | 105.2 MiB | 1.060 | 21.7% / 18.2% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.9 MiB | 12.9 MiB | 1.002 | 1.9% / 2.2% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 12.9 MiB | 0.992 | 2.2% / 2.8% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.0 MiB | 12.9 MiB | 0.993 | 1.2% / 1.8% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.5 MiB | 1.000 | 1.4% / 2.0% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.4 MiB | 18.3 MiB | 0.994 | 0.4% / 1.3% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.4 MiB | 20.4 MiB | 1.001 | 1.8% / 0.8% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.9 MiB | 13.0 MiB | 1.004 | 2.8% / 2.2% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 179.0 MiB | 170.4 MiB | 0.952 | 12.8% / 11.4% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.0 MiB | 14.7 MiB | 0.978 | 3.4% / 4.5% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 0.995 | 2.6% / 2.4% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 12.9 MiB | 0.984 | 2.9% / 0.8% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.1 MiB | 13.1 MiB | 0.997 | 0.7% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.0 MiB | 44.8 MiB | 0.996 | 1.3% / 1.8% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.8 MiB | 18.9 MiB | 1.010 | 1.5% / 1.4% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.2 MiB | 28.3 MiB | 0.969 | 4.2% / 9.4% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.7 MiB | 28.6 MiB | 1.032 | 7.9% / 3.7% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 0.999 | 0.3% / 0.3% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.3 MiB | 0.999 | 0.1% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.1 MiB | 18.8 MiB | 0.988 | 1.7% / 4.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.0 MiB | 29.4 MiB | 1.012 | 7.2% / 4.6% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.9 MiB | 28.6 MiB | 0.990 | 5.1% / 6.0% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.5 MiB | 0.997 | 1.8% / 2.4% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.6 MiB | 12.5 MiB | 0.998 | 2.0% / 0.7% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.5 MiB | 12.5 MiB | 0.998 | 3.1% / 1.7% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.4 MiB | 12.4 MiB | 1.000 | 0.9% / 1.5% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.3 MiB | 12.4 MiB | 1.007 | 1.6% / 0.4% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.5 MiB | 12.5 MiB | 1.002 | 2.1% / 1.7% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.5 MiB | 12.4 MiB | 0.995 | 0.8% / 1.8% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.4 MiB | 0.994 | 2.5% / 1.6% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.9 MiB | 15.9 MiB | 1.000 | 2.1% / 3.8% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.8 MiB | 1.000 | 2.4% / 0.5% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.7 MiB | 0.999 | 1.3% / 2.2% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.7 MiB | 12.5 MiB | 0.990 | 1.5% / 1.7% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.4 MiB | 0.995 | 0.7% / 1.6% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.000 | 2.6% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.6 MiB | 13.5 MiB | 0.999 | 0.6% / 2.9% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.2 MiB | 15.4 MiB | 1.009 | 1.9% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.5 MiB | 1.007 | 2.0% / 3.1% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.8 MiB | 1.007 | 2.1% / 1.9% | ~ |

Peak memory (common cases): geomean B/A = 0.999; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 99.2 MiB -> 105.2 MiB (1.060x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.6 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.3%, 0.5%
Round durations (s): 137, 137, 137, 137, 137 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 684s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
