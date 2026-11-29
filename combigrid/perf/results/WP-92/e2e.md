A/B `e2e`: A=`WP-92-before` B=`WP-92-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 283.16ms | 258.27ms | 1.125 | [1.008, 1.255] | faster |
| quad/sg/equi-exp/b0/d2/L20 | operator | 246.92ms | 242.21ms | 1.039 | [0.930, 1.161] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 37.35ms | 15.71ms | 2.427 | [2.090, 2.819] | faster |
| quad/sg/equi-exp/b0/d5/L10 | total | 245.10ms | 244.51ms | 0.992 | [0.966, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.53ms | 242.92ms | 0.990 | [0.956, 1.024] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.57ms | 1.55ms | 1.271 | [0.665, 2.428] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 496.16ms | 492.68ms | 1.009 | [0.979, 1.039] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 494.67ms | 491.12ms | 1.006 | [0.986, 1.027] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.46ms | 1.53ms | 1.231 | [0.323, 4.691] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 894.35ms | 898.29ms | 1.005 | [0.991, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 892.62ms | 896.43ms | 1.005 | [0.992, 1.018] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 1.94ms | 1.98ms | 1.031 | [0.784, 1.357] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 244.49ms | 247.76ms | 1.000 | [0.943, 1.061] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 242.38ms | 245.67ms | 0.999 | [0.958, 1.043] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.37ms | 3.67ms | 0.912 | [0.141, 5.907] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 509.69ms | 506.91ms | 0.994 | [0.962, 1.026] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 498.18ms | 494.83ms | 0.994 | [0.965, 1.023] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 8.44ms | 9.60ms | 1.004 | [0.782, 1.288] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 215.24ms | 212.25ms | 1.004 | [0.992, 1.017] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 204.09ms | 201.13ms | 1.003 | [0.995, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.83ms | 7.95ms | 1.002 | [0.741, 1.353] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.399s | 2.400s | 0.994 | [0.978, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.396s | 2.398s | 0.994 | [0.979, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.67ms | 2.34ms | 0.886 | [0.354, 2.214] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 439.62ms | 456.33ms | 0.976 | [0.914, 1.044] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 361.07ms | 396.71ms | 0.923 | [0.848, 1.005] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 68.85ms | 53.20ms | 1.316 | [1.139, 1.521] | faster |
| quad/sg/cc-uq/b0/d3/L14 | total | 75.55ms | 72.26ms | 1.021 | [0.995, 1.048] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 73.33ms | 71.26ms | 1.009 | [0.977, 1.043] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.33ms | 975.75us | 1.682 | [0.903, 3.134] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 321.05ms | 320.76ms | 0.990 | [0.969, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.03ms | 317.61ms | 0.990 | [0.968, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.72ms | 1.60ms | 1.028 | [0.522, 2.024] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 686.58ms | 686.28ms | 0.999 | [0.986, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 684.37ms | 683.68ms | 0.998 | [0.986, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.45ms | 1.43ms | 1.194 | [0.809, 1.760] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.300s | 1.299s | 1.002 | [0.993, 1.011] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.298s | 1.294s | 1.002 | [0.995, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.18ms | 2.01ms | 0.954 | [0.433, 2.099] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.95ms | 83.44ms | 1.009 | [1.003, 1.015] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.83ms | 80.59ms | 1.005 | [1.001, 1.010] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 916.17us | 572.77us | 1.548 | [1.190, 2.015] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | total | 196.99ms | 197.04ms | 0.999 | [0.993, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.07ms | 196.19ms | 0.998 | [0.993, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 571.58us | 505.86us | 1.105 | [0.856, 1.425] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.135s | 1.150s | 0.992 | [0.983, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.134s | 1.149s | 0.992 | [0.984, 1.000] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 772.65us | 314.56us | 1.170 | [0.370, 3.699] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.380s | 5.396s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.379s | 5.395s | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 335.45us | 550.49us | 0.619 | [0.319, 1.203] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.166s | 1.174s | 0.993 | [0.985, 1.001] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.149s | 1.158s | 0.993 | [0.988, 0.998] | SLOWER |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.39ms | 6.70ms | 0.916 | [0.549, 1.531] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.155s | 1.143s | 1.004 | [0.984, 1.025] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.124s | 1.114s | 1.003 | [0.982, 1.024] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.78ms | 13.27ms | 1.015 | [0.912, 1.130] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 240.04ms | 240.15ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.92ms | 239.18ms | 1.000 | [0.995, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 730.54us | 598.40us | 1.226 | [1.141, 1.318] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.442s | 1.438s | 1.003 | [0.999, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.441s | 1.437s | 1.002 | [0.999, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 366.81us | 317.71us | 1.975 | [0.431, 9.051] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.831s | 6.829s | 1.006 | [0.989, 1.024] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.831s | 6.827s | 1.006 | [0.989, 1.024] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 353.88us | 530.37us | 0.778 | [0.509, 1.189] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.03ms | 84.18ms | 0.999 | [0.981, 1.018] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.78ms | 83.81ms | 1.000 | [0.982, 1.019] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 215.11us | 309.74us | 0.698 | [0.639, 0.762] | SLOWER |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.37ms | 165.87ms | 1.009 | [0.979, 1.041] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.23ms | 165.76ms | 1.009 | [0.979, 1.041] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 90.23us | 64.95us | 1.379 | [1.280, 1.484] | faster |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.129s | 1.107s | 1.017 | [0.989, 1.045] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.129s | 1.107s | 1.017 | [0.989, 1.045] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 71.87us | 95.75us | 0.784 | [0.625, 0.983] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | total | 987.44ms | 972.05ms | 1.007 | [0.984, 1.031] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 987.33ms | 971.91ms | 1.007 | [0.984, 1.031] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 69.56us | 96.87us | 0.711 | [0.590, 0.856] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.627s | 1.607s | 1.007 | [0.983, 1.032] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.626s | 1.607s | 1.008 | [0.983, 1.032] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 51.26us | 79.20us | 0.680 | [0.615, 0.752] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.17ms | 22.14ms | 1.003 | [0.993, 1.012] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.09ms | 22.06ms | 1.004 | [0.994, 1.014] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 40.93us | 54.27us | 0.732 | [0.512, 1.048] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.27ms | 106.71ms | 0.996 | [0.926, 1.072] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.19ms | 106.61ms | 0.996 | [0.926, 1.072] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 39.04us | 49.24us | 0.758 | [0.589, 0.976] | SLOWER |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.60ms | 7.51ms | 0.889 | [0.650, 1.217] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.51ms | 7.43ms | 0.890 | [0.649, 1.220] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 35.20us | 47.35us | 0.767 | [0.617, 0.955] | SLOWER |
| interp/dsg/cc/b0/d2/L12/p64 | total | 52.36ms | 51.71ms | 0.970 | [0.447, 2.105] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 52.01ms | 51.45ms | 0.971 | [0.449, 2.100] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 223.98us | 157.35us | 0.869 | [0.216, 3.500] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 43.38ms | 42.97ms | 1.008 | [0.998, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 43.22ms | 42.83ms | 1.008 | [0.998, 1.019] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 62.58us | 61.95us | 0.985 | [0.871, 1.115] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.02ms | 174.84ms | 0.999 | [0.973, 1.026] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 174.91ms | 174.70ms | 0.999 | [0.973, 1.026] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 53.85us | 75.01us | 0.710 | [0.695, 0.725] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | total | 152.08ms | 151.64ms | 1.003 | [0.995, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 152.00ms | 151.54ms | 1.004 | [0.995, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 44.84us | 72.56us | 0.615 | [0.541, 0.699] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | total | 397.85ms | 398.97ms | 0.988 | [0.962, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 397.79ms | 398.88ms | 0.988 | [0.962, 1.016] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 38.13us | 57.69us | 0.693 | [0.573, 0.838] | SLOWER |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.57ms | 6.80ms | 0.838 | [0.547, 1.284] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.50ms | 6.73ms | 0.839 | [0.546, 1.290] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 26.61us | 40.02us | 0.662 | [0.638, 0.688] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 104.48ms | 103.35ms | 1.038 | [0.975, 1.105] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 97.95ms | 96.61ms | 1.042 | [0.974, 1.115] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.34ms | 2.32ms | 1.024 | [0.942, 1.114] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 372.02ms | 367.34ms | 1.043 | [0.958, 1.135] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 371.46ms | 366.79ms | 1.043 | [0.958, 1.135] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 99.52us | 116.28us | 0.866 | [0.761, 0.984] | SLOWER |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.203s | 1.185s | 0.967 | [0.832, 1.123] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.198s | 1.183s | 0.966 | [0.831, 1.122] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.27ms | 1.94ms | 1.278 | [0.615, 2.652] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.813s | 1.802s | 1.000 | [0.977, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.810s | 1.800s | 0.999 | [0.977, 1.023] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.54ms | 1.50ms | 1.086 | [0.686, 1.719] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 158.44ms | 157.73ms | 1.004 | [0.993, 1.016] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 152.58ms | 152.61ms | 1.003 | [0.989, 1.018] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.39ms | 1.17ms | 1.219 | [0.992, 1.498] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.93ms | 122.12ms | 0.998 | [0.985, 1.012] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 121.27ms | 121.40ms | 0.996 | [0.986, 1.005] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 154.84us | 181.52us | 0.854 | [0.781, 0.934] | SLOWER |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 238.32ms | 238.14ms | 0.807 | [0.442, 1.472] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.29ms | 235.86ms | 0.805 | [0.440, 1.471] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 2.04ms | 2.08ms | 1.103 | [0.772, 1.578] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 271.18ms | 273.55ms | 0.998 | [0.980, 1.016] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.58ms | 272.08ms | 0.998 | [0.980, 1.016] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.50ms | 1.38ms | 1.073 | [1.021, 1.128] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 654.93ms | 657.22ms | 0.982 | [0.931, 1.036] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.71ms | 652.98ms | 0.982 | [0.931, 1.036] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.68ms | 2.61ms | 0.963 | [0.783, 1.185] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 322.58ms | 322.22ms | 1.002 | [0.985, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 314.47ms | 314.58ms | 1.000 | [0.977, 1.024] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.18ms | 7.06ms | 1.049 | [0.970, 1.135] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.66ms | 19.60ms | 1.006 | [0.993, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.08ms | 17.04ms | 1.006 | [0.956, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.40ms | 2.38ms | 1.008 | [1.002, 1.014] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.14ms | 2.18ms | 1.019 | [0.833, 1.247] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 0.970 | [0.895, 1.050] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 769.79us | 766.92us | 1.090 | [0.705, 1.685] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.533s | 1.533s | 1.002 | [0.992, 1.013] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.531s | 1.530s | 1.003 | [0.992, 1.013] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 2.14ms | 3.38ms | 0.921 | [0.387, 2.192] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 571.19ms | 571.63ms | 0.995 | [0.983, 1.008] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 568.97ms | 568.19ms | 0.997 | [0.985, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 2.12ms | 3.40ms | 0.707 | [0.513, 0.973] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.035s | 1.036s | 0.990 | [0.970, 1.011] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.034s | 0.990 | [0.969, 1.011] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 2.10ms | 2.14ms | 0.994 | [0.853, 1.159] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.02ms | 521.66ms | 1.002 | [0.978, 1.027] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 517.90ms | 517.73ms | 1.004 | [0.984, 1.025] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 1.82ms | 2.03ms | 0.718 | [0.322, 1.602] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.565s | 1.564s | 0.991 | [0.965, 1.017] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.564s | 1.563s | 0.991 | [0.965, 1.017] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.16ms | 1.17ms | 0.997 | [0.977, 1.017] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 552.59ms | 551.32ms | 1.007 | [0.996, 1.018] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 551.24ms | 549.97ms | 1.007 | [0.995, 1.018] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.14ms | 1.13ms | 1.008 | [0.974, 1.044] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.028s | 1.027s | 1.002 | [0.985, 1.019] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.028s | 1.027s | 1.002 | [0.985, 1.019] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 65.79us | 69.56us | 1.015 | [0.898, 1.147] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.46ms | 504.31ms | 0.987 | [0.960, 1.015] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.39ms | 504.24ms | 0.987 | [0.960, 1.015] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 46.58us | 47.49us | 1.012 | [0.844, 1.213] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 851.04ms | 821.64ms | 1.009 | [0.952, 1.068] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 850.97ms | 821.56ms | 1.009 | [0.952, 1.068] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 50.63us | 39.53us | 1.271 | [1.039, 1.555] | faster |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.34ms | 345.78ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.27ms | 345.71ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 37.64us | 43.09us | 0.886 | [0.697, 1.126] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.845s | 1.845s | 0.999 | [0.992, 1.006] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.843s | 0.999 | [0.992, 1.007] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.15ms | 1.17ms | 0.988 | [0.968, 1.007] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 332.30ms | 331.92ms | 1.001 | [0.984, 1.018] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 332.23ms | 331.84ms | 1.001 | [0.984, 1.018] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 43.79us | 50.63us | 0.837 | [0.691, 1.013] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.095s | 1.093s | 0.985 | [0.928, 1.045] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.095s | 1.093s | 0.985 | [0.928, 1.045] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 52.38us | 44.21us | 1.246 | [1.048, 1.480] | faster |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.154s | 1.152s | 1.004 | [0.984, 1.025] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.151s | 1.150s | 1.004 | [0.984, 1.025] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.71ms | 1.68ms | 1.015 | [0.987, 1.043] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 349.78ms | 350.41ms | 1.000 | [0.977, 1.024] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.50ms | 349.06ms | 1.002 | [0.981, 1.023] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 382.31us | 451.31us | 0.599 | [0.218, 1.647] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 495.45ms | 495.10ms | 1.004 | [0.980, 1.028] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.54ms | 491.59ms | 1.003 | [0.980, 1.028] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.46ms | 3.33ms | 1.090 | [0.952, 1.249] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 315.12ms | 314.83ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.47ms | 311.30ms | 1.000 | [0.996, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.30ms | 3.22ms | 1.027 | [1.013, 1.040] | faster |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 254.50ms | 252.41ms | 0.993 | [0.814, 1.212] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 250.84ms | 250.30ms | 0.993 | [0.818, 1.205] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.01ms | 2.05ms | 0.965 | [0.546, 1.705] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.90ms | 98.85ms | 0.995 | [0.962, 1.028] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.96ms | 96.86ms | 0.997 | [0.973, 1.022] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 1.97ms | 1.95ms | 0.918 | [0.443, 1.900] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.061s | 1.062s | 0.998 | [0.884, 1.127] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.059s | 1.060s | 0.998 | [0.883, 1.128] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 1.97ms | 1.90ms | 1.154 | [0.864, 1.542] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 210.55ms | 207.85ms | 1.049 | [0.942, 1.168] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 208.43ms | 205.85ms | 1.050 | [0.948, 1.163] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.07ms | 1.96ms | 0.998 | [0.334, 2.986] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 623.04ms | 621.53ms | 1.012 | [0.983, 1.042] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 617.65ms | 617.94ms | 1.011 | [0.981, 1.042] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 3.10ms | 2.18ms | 1.142 | [0.511, 2.553] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.42ms | 72.00ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.28ms | 71.91ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 47.70us | 46.16us | 1.059 | [0.953, 1.177] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 179.37ms | 166.63ms | 1.050 | [0.958, 1.151] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 179.20ms | 166.53ms | 1.050 | [0.958, 1.151] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 39.67us | 39.04us | 1.000 | [0.848, 1.179] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 143.28ms | 141.95ms | 0.939 | [0.766, 1.152] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 134.22ms | 133.21ms | 0.937 | [0.767, 1.146] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 61.11us | 64.32us | 0.921 | [0.784, 1.081] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 35.983s, B = 35.897s, saved = 85.72ms (1.002x)
Sum of medians (total, common cases, group expensive/): A = 15.716s, B = 15.680s, saved = 35.55ms (1.002x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.018s, B = 1.002s, saved = 15.99ms (1.016x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 131.3 MiB | 102.2 MiB | 0.778 | 43.4% / 22.4% | MEM- |
| quad/sg/equi-exp/b0/d5/L10 | 12.8 MiB | 12.8 MiB | 0.996 | 1.7% / 1.4% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 12.9 MiB | 0.996 | 1.9% / 1.7% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 12.9 MiB | 0.998 | 1.2% / 3.1% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.5 MiB | 13.5 MiB | 0.999 | 1.2% / 2.3% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.5 MiB | 18.5 MiB | 1.001 | 2.2% / 0.5% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.3 MiB | 20.4 MiB | 1.007 | 0.9% / 1.2% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.9 MiB | 12.8 MiB | 0.989 | 2.3% / 5.1% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 199.2 MiB | 178.7 MiB | 0.897 | 8.1% / 12.7% | MEM- |
| quad/sg/cc-uq/b0/d3/L14 | 15.3 MiB | 14.9 MiB | 0.972 | 3.7% / 4.9% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.0 MiB | 12.9 MiB | 0.993 | 2.2% / 2.1% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.0 MiB | 13.2 MiB | 1.011 | 1.3% / 3.5% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 13.2 MiB | 1.010 | 2.4% / 4.1% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.4 MiB | 44.8 MiB | 0.988 | 1.4% / 3.5% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.7 MiB | 18.8 MiB | 1.006 | 3.1% / 2.7% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.6 MiB | 29.2 MiB | 1.023 | 5.0% / 3.0% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 28.0 MiB | 27.7 MiB | 0.990 | 7.1% / 7.4% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.4 MiB | 0.998 | 0.6% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 86.4 MiB | 1.001 | 0.2% / 0.4% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.9 MiB | 18.6 MiB | 0.984 | 2.2% / 3.3% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.5 MiB | 29.3 MiB | 0.993 | 9.5% / 8.1% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 29.3 MiB | 28.7 MiB | 0.979 | 4.0% / 10.6% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.6 MiB | 1.005 | 1.9% / 2.3% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.4 MiB | 12.6 MiB | 1.017 | 2.8% / 1.2% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.3 MiB | 12.7 MiB | 1.028 | 0.9% / 2.2% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.3 MiB | 12.4 MiB | 1.006 | 2.1% / 2.0% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.3 MiB | 12.4 MiB | 1.013 | 1.5% / 1.3% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.4 MiB | 12.5 MiB | 1.011 | 2.7% / 1.6% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.4 MiB | 12.4 MiB | 1.004 | 2.2% / 1.4% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.3 MiB | 12.5 MiB | 1.013 | 1.4% / 1.3% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.6 MiB | 15.5 MiB | 0.991 | 1.9% / 2.8% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.8 MiB | 12.9 MiB | 1.006 | 2.5% / 1.5% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.5 MiB | 12.7 MiB | 1.020 | 1.9% / 2.6% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.6 MiB | 0.997 | 1.1% / 1.9% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.5 MiB | 1.004 | 2.3% / 3.3% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.4 MiB | 0.991 | 0.7% / 1.9% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 20.2 MiB | 22.0 MiB | 1.092 | 6.7% / 13.9% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.0 MiB | 13.1 MiB | 1.011 | 1.7% / 1.3% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.7 MiB | 13.1 MiB | 1.029 | 4.9% / 4.3% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 12.7 MiB | 12.9 MiB | 1.018 | 1.8% / 2.9% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 21.4 MiB | 22.3 MiB | 1.043 | 1.3% / 4.0% | MEM+ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.1 MiB | 13.3 MiB | 1.012 | 2.1% / 2.6% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.7 MiB | 12.6 MiB | 0.992 | 3.0% / 1.1% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.1 MiB | 16.1 MiB | 1.003 | 3.2% / 2.2% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.5 MiB | 13.5 MiB | 1.003 | 1.2% / 1.9% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.0 MiB | 15.2 MiB | 1.010 | 0.9% / 1.9% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.4 MiB | 0.995 | 2.9% / 1.4% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.7 MiB | 12.8 MiB | 1.008 | 2.8% / 3.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.1 MiB | 0.996 | 2.5% / 2.2% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.2 MiB | 13.3 MiB | 1.010 | 3.6% / 2.6% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.0 MiB | 12.9 MiB | 0.995 | 3.7% / 3.0% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.3 MiB | 13.4 MiB | 1.010 | 5.6% / 0.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.6 MiB | 12.7 MiB | 1.008 | 1.4% / 3.5% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.8 MiB | 12.8 MiB | 1.002 | 1.3% / 2.7% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.4 MiB | 12.4 MiB | 1.005 | 1.5% / 1.6% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.5 MiB | 12.6 MiB | 1.008 | 2.0% / 0.8% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.3 MiB | 12.5 MiB | 1.015 | 3.8% / 1.6% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.5 MiB | 12.6 MiB | 1.005 | 1.5% / 2.3% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.7 MiB | 12.6 MiB | 0.998 | 1.5% / 1.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.4 MiB | 12.4 MiB | 1.002 | 2.2% / 1.2% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.3 MiB | 12.4 MiB | 1.009 | 3.2% / 1.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.8 MiB | 13.8 MiB | 1.001 | 2.0% / 1.0% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.1 MiB | 16.3 MiB | 1.009 | 1.6% / 0.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.1 MiB | 13.2 MiB | 1.011 | 1.5% / 1.0% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.7 MiB | 13.7 MiB | 0.999 | 2.1% / 0.6% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 12.8 MiB | 13.0 MiB | 1.013 | 2.9% / 2.8% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.1 MiB | 13.3 MiB | 1.016 | 1.1% / 1.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 12.9 MiB | 12.9 MiB | 0.998 | 2.1% / 2.9% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.2 MiB | 14.1 MiB | 0.991 | 4.4% / 2.6% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 20.9 MiB | 21.0 MiB | 1.001 | 4.0% / 1.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.7 MiB | 13.7 MiB | 1.004 | 4.1% / 4.4% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.6 MiB | 13.9 MiB | 1.021 | 3.4% / 2.5% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.6 MiB | 59.7 MiB | 1.001 | 0.9% / 0.6% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `interplin/sg/equi/b1/d2/L16/p16384` 20.2 MiB -> 22.0 MiB (1.092x); 1 MEM+, 2 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.4%, 1.8%, 0.5%, 1.2%, 0.4%
Round durations (s): 226, 233, 227, 228, 226 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1140s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
