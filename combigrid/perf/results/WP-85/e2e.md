A/B `e2e`: A=`WP-85-before` B=`WP-85-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 256.61ms | 255.38ms | 0.999 | [0.895, 1.115] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.85ms | 239.91ms | 0.995 | [0.891, 1.112] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.80ms | 15.72ms | 1.048 | [0.941, 1.166] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.56ms | 246.28ms | 0.994 | [0.982, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 242.75ms | 244.66ms | 0.992 | [0.981, 1.003] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.63ms | 1.52ms | 1.240 | [0.857, 1.795] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 491.95ms | 493.93ms | 0.995 | [0.984, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 490.29ms | 491.90ms | 0.995 | [0.985, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.41ms | 1.43ms | 0.872 | [0.600, 1.269] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 893.14ms | 896.87ms | 0.995 | [0.989, 1.001] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 891.11ms | 894.20ms | 0.995 | [0.989, 1.002] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.09ms | 2.15ms | 0.875 | [0.708, 1.081] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.80ms | 240.80ms | 1.002 | [0.988, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.76ms | 238.82ms | 1.001 | [0.987, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.38ms | 1.35ms | 1.167 | [0.780, 1.748] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 488.70ms | 489.42ms | 0.997 | [0.984, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.59ms | 481.29ms | 0.997 | [0.983, 1.011] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.82ms | 5.88ms | 0.996 | [0.889, 1.116] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 212.29ms | 213.35ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.66ms | 202.85ms | 1.000 | [0.980, 1.021] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.64ms | 7.68ms | 0.995 | [0.736, 1.344] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.384s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.383s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.58ms | 1.54ms | 1.036 | [0.784, 1.369] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 430.63ms | 432.43ms | 0.992 | [0.914, 1.076] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 379.46ms | 376.88ms | 0.999 | [0.906, 1.101] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.56ms | 51.27ms | 0.972 | [0.842, 1.124] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.86ms | 71.91ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.83ms | 70.82ms | 1.000 | [0.988, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 965.90us | 979.17us | 0.993 | [0.956, 1.031] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.32ms | 318.80ms | 1.001 | [0.996, 1.007] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.67ms | 317.17ms | 0.999 | [0.990, 1.008] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.59ms | 1.57ms | 1.333 | [0.763, 2.328] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 684.97ms | 685.21ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 682.36ms | 683.47ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.57ms | 1.44ms | 1.399 | [0.792, 2.469] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.297s | 1.300s | 1.010 | [0.975, 1.047] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.295s | 1.298s | 1.011 | [0.974, 1.049] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 1.90ms | 2.08ms | 0.938 | [0.508, 1.731] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 85.30ms | 83.21ms | 1.065 | [0.952, 1.191] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 82.52ms | 80.37ms | 1.060 | [0.964, 1.164] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 562.57us | 538.75us | 1.336 | [0.664, 2.685] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 204.46ms | 196.75ms | 1.033 | [1.012, 1.054] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 203.62ms | 195.88ms | 1.033 | [1.012, 1.055] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 500.34us | 510.33us | 1.004 | [0.778, 1.295] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.183s | 1.137s | 1.040 | [1.036, 1.044] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.182s | 1.136s | 1.040 | [1.036, 1.044] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 319.38us | 391.88us | 0.777 | [0.464, 1.301] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.536s | 5.410s | 1.026 | [1.019, 1.034] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.535s | 5.409s | 1.026 | [1.019, 1.034] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 360.10us | 564.87us | 0.631 | [0.362, 1.100] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.196s | 1.166s | 1.026 | [1.022, 1.029] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.181s | 1.151s | 1.026 | [1.022, 1.030] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.00ms | 5.99ms | 1.000 | [0.857, 1.168] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.157s | 1.139s | 1.014 | [1.006, 1.021] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.128s | 1.110s | 1.015 | [1.011, 1.019] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.46ms | 13.32ms | 1.008 | [0.978, 1.038] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 246.78ms | 239.71ms | 1.030 | [1.027, 1.034] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 245.81ms | 238.61ms | 1.031 | [1.027, 1.034] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 620.75us | 600.56us | 1.016 | [0.946, 1.092] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.480s | 1.438s | 1.029 | [1.025, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.479s | 1.437s | 1.029 | [1.026, 1.033] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 274.55us | 496.29us | 0.723 | [0.408, 1.282] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.974s | 6.829s | 1.021 | [1.015, 1.027] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.973s | 6.828s | 1.021 | [1.016, 1.025] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 356.26us | 552.44us | 0.821 | [0.403, 1.674] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.29ms | 84.30ms | 0.968 | [0.876, 1.070] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.90ms | 83.92ms | 0.968 | [0.875, 1.070] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 309.95us | 311.91us | 0.994 | [0.910, 1.086] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 166.01ms | 166.72ms | 0.998 | [0.978, 1.019] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 165.90ms | 166.62ms | 0.999 | [0.978, 1.019] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 59.57us | 61.46us | 1.002 | [0.916, 1.095] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.107s | 1.121s | 0.987 | [0.981, 0.992] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.107s | 1.121s | 0.987 | [0.981, 0.992] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | generation | 93.03us | 89.54us | 1.024 | [0.816, 1.284] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | total | 974.50ms | 988.15ms | 0.987 | [0.974, 1.000] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | operator | 974.38ms | 988.03ms | 0.987 | [0.974, 1.000] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | generation | 81.78us | 83.04us | 1.011 | [0.958, 1.067] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.596s | 1.624s | 0.980 | [0.965, 0.996] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.596s | 1.624s | 0.980 | [0.965, 0.996] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | generation | 77.17us | 76.41us | 0.992 | [0.876, 1.122] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 21.91ms | 22.14ms | 0.995 | [0.988, 1.002] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 21.84ms | 22.06ms | 0.995 | [0.988, 1.002] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 41.48us | 40.65us | 1.026 | [0.717, 1.468] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 106.59ms | 107.82ms | 0.989 | [0.976, 1.002] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 106.49ms | 107.73ms | 0.989 | [0.976, 1.002] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 46.72us | 47.98us | 0.937 | [0.728, 1.206] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.38ms | 7.44ms | 0.845 | [0.539, 1.324] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.29ms | 7.35ms | 0.843 | [0.536, 1.327] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 49.59us | 42.88us | 1.123 | [0.965, 1.307] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.75ms | 51.65ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.51ms | 51.39ms | 1.002 | [0.996, 1.008] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 149.39us | 148.27us | 1.006 | [0.984, 1.029] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.24ms | 42.59ms | 0.989 | [0.915, 1.069] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.10ms | 42.44ms | 0.989 | [0.915, 1.069] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 59.57us | 62.51us | 0.903 | [0.803, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 177.49ms | 172.44ms | 1.036 | [1.013, 1.060] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 177.36ms | 172.31ms | 1.036 | [1.013, 1.060] | faster |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 76.89us | 75.01us | 1.004 | [0.913, 1.104] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | total | 153.10ms | 150.27ms | 1.019 | [1.015, 1.023] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 152.98ms | 150.15ms | 1.019 | [1.015, 1.023] | faster |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 72.91us | 71.38us | 1.005 | [0.960, 1.053] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | total | 400.50ms | 394.31ms | 1.016 | [1.012, 1.021] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 400.42ms | 394.23ms | 1.016 | [1.012, 1.021] | faster |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 54.34us | 56.36us | 1.012 | [0.888, 1.152] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.58ms | 6.52ms | 0.970 | [0.872, 1.080] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.50ms | 6.44ms | 0.970 | [0.871, 1.080] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 39.18us | 39.18us | 0.998 | [0.972, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 104.67ms | 105.02ms | 0.994 | [0.957, 1.032] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 98.05ms | 98.36ms | 0.994 | [0.953, 1.036] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.28ms | 2.30ms | 1.011 | [0.923, 1.108] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 365.79ms | 366.35ms | 0.996 | [0.971, 1.021] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 365.21ms | 365.79ms | 0.996 | [0.970, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 129.07us | 120.20us | 1.017 | [0.895, 1.156] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.187s | 1.187s | 0.970 | [0.886, 1.062] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.183s | 1.183s | 0.970 | [0.886, 1.062] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.07ms | 2.05ms | 1.178 | [0.778, 1.782] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.800s | 1.797s | 1.002 | [0.981, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.798s | 1.795s | 1.002 | [0.981, 1.022] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.49ms | 1.60ms | 0.990 | [0.891, 1.101] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.36ms | 151.97ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.24ms | 147.76ms | 1.002 | [0.999, 1.006] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.16ms | 1.20ms | 0.948 | [0.920, 0.975] | SLOWER |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.92ms | 121.94ms | 1.005 | [0.986, 1.024] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.26ms | 121.26ms | 1.005 | [0.986, 1.025] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 144.64us | 147.78us | 0.976 | [0.746, 1.275] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 240.29ms | 240.94ms | 1.105 | [0.821, 1.488] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 236.23ms | 237.21ms | 1.103 | [0.816, 1.491] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 3.38ms | 2.11ms | 1.253 | [0.846, 1.854] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 272.24ms | 273.68ms | 0.989 | [0.966, 1.013] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 270.50ms | 272.27ms | 0.987 | [0.969, 1.006] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.48ms | 1.49ms | 1.293 | [0.606, 2.758] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.39ms | 664.74ms | 0.984 | [0.933, 1.038] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.25ms | 661.63ms | 0.984 | [0.933, 1.038] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.60ms | 2.60ms | 1.000 | [0.988, 1.011] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.14ms | 323.10ms | 0.994 | [0.978, 1.010] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.49ms | 315.39ms | 0.994 | [0.971, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.05ms | 7.10ms | 0.992 | [0.977, 1.008] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.60ms | 19.64ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.05ms | 17.05ms | 1.000 | [0.950, 1.052] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.38ms | 2.38ms | 0.974 | [0.899, 1.056] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.12ms | 2.12ms | 0.901 | [0.673, 1.206] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 0.854 | [0.552, 1.321] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 765.32us | 766.78us | 0.998 | [0.986, 1.011] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.534s | 1.532s | 1.002 | [0.994, 1.009] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.530s | 1.530s | 1.001 | [0.994, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 3.92ms | 1.93ms | 1.609 | [1.041, 2.487] | faster |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 570.43ms | 571.50ms | 1.019 | [0.963, 1.079] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 568.14ms | 569.30ms | 1.017 | [0.966, 1.071] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 2.09ms | 2.08ms | 1.380 | [0.591, 3.219] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.036s | 1.000 | [0.985, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.033s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 2.10ms | 2.04ms | 0.919 | [0.639, 1.320] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 521.03ms | 520.28ms | 0.999 | [0.974, 1.023] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 517.81ms | 518.04ms | 0.997 | [0.977, 1.018] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 3.47ms | 1.97ms | 1.279 | [0.573, 2.853] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.565s | 1.564s | 0.998 | [0.991, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.563s | 0.998 | [0.991, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.15ms | 1.14ms | 1.004 | [0.987, 1.020] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.64ms | 551.71ms | 1.003 | [0.993, 1.013] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.33ms | 550.40ms | 1.003 | [0.993, 1.013] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.12ms | 1.12ms | 0.996 | [0.962, 1.032] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.028s | 1.028s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 67.26us | 71.66us | 0.952 | [0.716, 1.266] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 503.04ms | 502.91ms | 0.994 | [0.976, 1.012] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.97ms | 502.83ms | 0.994 | [0.976, 1.012] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 49.17us | 48.68us | 0.992 | [0.890, 1.106] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.58ms | 819.31ms | 1.001 | [0.974, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.52ms | 819.25ms | 1.001 | [0.974, 1.029] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 38.27us | 40.44us | 1.006 | [0.892, 1.133] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.58ms | 345.31ms | 0.996 | [0.982, 1.010] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.51ms | 345.25ms | 0.996 | [0.982, 1.010] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 39.11us | 37.78us | 0.949 | [0.768, 1.173] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.848s | 1.843s | 1.002 | [0.998, 1.006] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.847s | 1.842s | 1.002 | [0.998, 1.006] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.15ms | 1.15ms | 0.996 | [0.982, 1.010] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 332.08ms | 331.77ms | 1.006 | [0.995, 1.017] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 332.02ms | 331.72ms | 1.006 | [0.995, 1.017] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 39.53us | 38.55us | 1.082 | [0.893, 1.310] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.094s | 1.093s | 0.987 | [0.945, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.094s | 1.093s | 0.987 | [0.945, 1.030] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 44.63us | 42.88us | 0.977 | [0.813, 1.175] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.153s | 1.153s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.150s | 1.150s | 1.000 | [0.980, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.67ms | 1.67ms | 1.005 | [0.978, 1.033] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 350.22ms | 350.00ms | 0.995 | [0.980, 1.011] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.90ms | 348.70ms | 0.994 | [0.974, 1.014] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 454.94us | 463.60us | 1.445 | [0.473, 4.411] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.15ms | 495.10ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.62ms | 491.57ms | 0.999 | [0.975, 1.023] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.34ms | 3.33ms | 0.999 | [0.979, 1.019] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.05ms | 314.99ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.51ms | 311.45ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.24ms | 3.22ms | 1.004 | [0.997, 1.011] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 259.23ms | 252.39ms | 1.023 | [0.838, 1.248] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 257.05ms | 250.41ms | 1.021 | [0.842, 1.239] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.01ms | 1.99ms | 1.164 | [0.815, 1.664] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.88ms | 98.78ms | 0.997 | [0.980, 1.014] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.84ms | 96.74ms | 1.007 | [0.991, 1.023] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 1.98ms | 2.03ms | 0.730 | [0.398, 1.340] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.061s | 1.061s | 1.004 | [0.889, 1.134] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.059s | 1.058s | 1.004 | [0.888, 1.135] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 1.94ms | 1.94ms | 1.034 | [0.814, 1.315] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 207.79ms | 207.66ms | 1.004 | [0.991, 1.018] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 205.68ms | 205.62ms | 1.003 | [0.994, 1.012] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.07ms | 2.00ms | 1.130 | [0.378, 3.378] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 622.27ms | 621.23ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 617.69ms | 617.58ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 2.07ms | 2.04ms | 1.073 | [0.755, 1.525] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.10ms | 71.98ms | 1.010 | [0.980, 1.042] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.00ms | 71.88ms | 1.010 | [0.980, 1.042] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 46.09us | 46.23us | 1.059 | [0.899, 1.247] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 166.08ms | 165.84ms | 1.001 | [0.913, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 165.93ms | 165.75ms | 1.001 | [0.913, 1.098] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 34.78us | 35.27us | 1.021 | [0.857, 1.216] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 142.21ms | 140.47ms | 1.107 | [0.880, 1.392] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 132.92ms | 131.08ms | 1.115 | [0.873, 1.423] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 63.21us | 62.44us | 1.103 | [0.944, 1.288] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 36.215s, B = 35.862s, saved = 352.83ms (1.010x)
Sum of medians (total, common cases, group expensive/): A = 15.687s, B = 15.671s, saved = 15.67ms (1.001x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.003s, B = 999.52ms, saved = 3.14ms (1.003x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 106.5 MiB | 100.7 MiB | 0.945 | 4.7% / 25.9% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.9 MiB | 12.9 MiB | 1.001 | 4.2% / 3.0% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.9 MiB | 13.0 MiB | 1.007 | 2.7% / 1.3% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.3 MiB | 1.015 | 1.1% / 1.4% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.4 MiB | 13.5 MiB | 1.008 | 1.4% / 1.6% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.4 MiB | 18.6 MiB | 1.011 | 1.7% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.3 MiB | 20.4 MiB | 1.003 | 0.8% / 0.9% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.8 MiB | 13.1 MiB | 1.024 | 2.7% / 1.1% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 178.0 MiB | 170.6 MiB | 0.958 | 11.3% / 10.0% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 14.7 MiB | 15.1 MiB | 1.024 | 3.4% / 4.2% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.0 MiB | 13.1 MiB | 1.007 | 5.7% / 1.4% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.1 MiB | 0.999 | 1.3% / 1.9% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.3 MiB | 1.005 | 2.3% / 1.4% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 44.9 MiB | 45.0 MiB | 1.003 | 1.3% / 1.7% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.9 MiB | 18.9 MiB | 0.998 | 3.4% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.3 MiB | 29.9 MiB | 1.019 | 4.1% / 5.5% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 28.0 MiB | 0.997 | 1.3% / 2.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.3 MiB | 54.4 MiB | 1.003 | 0.5% / 0.6% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.4 MiB | 1.001 | 0.2% / 0.1% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.8 MiB | 19.0 MiB | 1.011 | 2.9% / 4.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.6 MiB | 28.4 MiB | 0.959 | 2.9% / 2.3% | MEM- |
| quad/dsg/cc-uq/b0/d10/L7 | 28.2 MiB | 29.1 MiB | 1.032 | 5.3% / 5.9% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.8 MiB | 1.014 | 2.4% / 1.3% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.7 MiB | 12.6 MiB | 0.993 | 2.2% / 0.8% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.6 MiB | 12.7 MiB | 1.009 | 2.0% / 2.1% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.5 MiB | 1.001 | 1.3% / 1.8% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.5 MiB | 1.005 | 1.5% / 2.1% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.4 MiB | 12.5 MiB | 1.006 | 2.1% / 2.4% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.4 MiB | 12.5 MiB | 1.009 | 1.2% / 0.6% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.6 MiB | 1.018 | 4.4% / 3.3% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 16.0 MiB | 15.9 MiB | 0.995 | 4.6% / 3.9% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.8 MiB | 1.001 | 1.6% / 0.8% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.8 MiB | 1.009 | 2.0% / 1.8% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.7 MiB | 1.009 | 2.5% / 1.9% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.5 MiB | 12.5 MiB | 1.003 | 1.3% / 1.7% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.5 MiB | 12.5 MiB | 1.004 | 2.5% / 2.5% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.8 MiB | 21.8 MiB | 1.000 | 13.3% / 10.0% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.1 MiB | 13.3 MiB | 1.020 | 0.6% / 4.1% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.9 MiB | 13.1 MiB | 1.016 | 2.4% / 1.1% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.9 MiB | 12.9 MiB | 1.001 | 1.8% / 1.4% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.3 MiB | 19.0 MiB | 1.039 | 2.2% / 3.2% | MEM+ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.2 MiB | 13.4 MiB | 1.010 | 1.4% / 1.1% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.6 MiB | 12.4 MiB | 0.984 | 1.3% / 1.8% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.1 MiB | 16.2 MiB | 1.005 | 3.1% / 4.2% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.5 MiB | 13.7 MiB | 1.014 | 1.2% / 1.3% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.2 MiB | 15.4 MiB | 1.012 | 1.2% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.5 MiB | 1.012 | 1.6% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.7 MiB | 12.8 MiB | 1.005 | 2.1% / 2.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.1 MiB | 13.1 MiB | 1.003 | 2.3% / 1.3% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.3 MiB | 1.004 | 2.3% / 3.0% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.2 MiB | 13.2 MiB | 1.000 | 2.5% / 4.5% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.3 MiB | 13.5 MiB | 1.016 | 2.1% / 2.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.7 MiB | 12.8 MiB | 1.007 | 2.6% / 1.4% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.8 MiB | 13.0 MiB | 1.021 | 0.3% / 1.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.5 MiB | 12.5 MiB | 0.999 | 2.7% / 3.1% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.6 MiB | 12.6 MiB | 1.005 | 2.5% / 2.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.3 MiB | 12.4 MiB | 1.009 | 2.8% / 0.7% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.5 MiB | 12.6 MiB | 1.006 | 1.0% / 2.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.7 MiB | 12.7 MiB | 1.006 | 1.4% / 3.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.5 MiB | 12.5 MiB | 1.006 | 1.7% / 2.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.3 MiB | 12.5 MiB | 1.013 | 2.1% / 1.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.8 MiB | 14.0 MiB | 1.011 | 1.0% / 1.8% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 16.3 MiB | 1.011 | 1.0% / 1.4% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.3 MiB | 13.3 MiB | 1.003 | 3.3% / 1.5% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.7 MiB | 13.8 MiB | 1.004 | 1.5% / 1.5% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 13.1 MiB | 0.992 | 3.5% / 1.0% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.3 MiB | 13.3 MiB | 0.999 | 2.0% / 1.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 12.9 MiB | 0.996 | 2.7% / 2.9% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.3 MiB | 14.0 MiB | 0.979 | 4.0% / 4.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 20.9 MiB | 21.1 MiB | 1.011 | 3.6% / 2.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.6 MiB | 13.8 MiB | 1.018 | 2.8% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 14.0 MiB | 13.9 MiB | 0.994 | 3.7% / 5.6% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.7 MiB | 59.7 MiB | 1.000 | 0.7% / 0.7% | ~ |

Peak memory (common cases): geomean B/A = 1.005; largest B/A: `interplin/dsg/equi/b1/d2/L16/p16384` 18.3 MiB -> 19.0 MiB (1.039x); 1 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.2%, 0.3%
Round durations (s): 226, 226, 226, 227, 227 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1133s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
