A/B `e2e`: A=`WP-117-before` B=`WP-117-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 253.52ms | 253.70ms | 1.011 | [0.906, 1.129] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 238.11ms | 236.72ms | 1.016 | [0.909, 1.135] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.92ms | 17.52ms | 0.952 | [0.829, 1.094] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.57ms | 245.30ms | 0.995 | [0.984, 1.007] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 242.87ms | 243.49ms | 0.996 | [0.985, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.49ms | 1.74ms | 0.857 | [0.422, 1.739] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.02ms | 494.77ms | 0.999 | [0.985, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 490.57ms | 492.53ms | 1.000 | [0.987, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.35ms | 1.58ms | 0.727 | [0.447, 1.182] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.42ms | 900.85ms | 0.988 | [0.978, 0.998] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | operator | 889.72ms | 898.03ms | 0.989 | [0.979, 0.998] | SLOWER |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.00ms | 2.33ms | 0.814 | [0.684, 0.969] | SLOWER |
| quad/sg/equi-exp/b1/d10/L7 | total | 239.92ms | 240.03ms | 1.005 | [0.988, 1.022] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 237.85ms | 237.91ms | 1.005 | [0.988, 1.022] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.36ms | 1.46ms | 0.927 | [0.767, 1.121] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 489.22ms | 489.57ms | 1.000 | [0.987, 1.013] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 480.89ms | 481.01ms | 1.000 | [0.986, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 5.97ms | 6.24ms | 0.952 | [0.850, 1.066] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 213.58ms | 212.82ms | 1.003 | [0.990, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 203.07ms | 201.74ms | 1.007 | [1.002, 1.013] | faster |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.70ms | 8.27ms | 0.902 | [0.667, 1.218] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.384s | 2.382s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.382s | 2.381s | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.44ms | 1.68ms | 0.891 | [0.784, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 420.95ms | 429.59ms | 0.970 | [0.911, 1.033] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 361.71ms | 377.58ms | 0.967 | [0.885, 1.058] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.52ms | 51.41ms | 1.025 | [0.881, 1.193] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.75ms | 71.92ms | 0.999 | [0.985, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.71ms | 70.91ms | 1.000 | [0.987, 1.012] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 977.77us | 1.02ms | 0.956 | [0.921, 0.993] | SLOWER |
| quad/sg/cc-uq/b0/d5/L10 | total | 319.02ms | 319.40ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 317.37ms | 317.51ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.55ms | 1.80ms | 0.813 | [0.423, 1.563] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 687.04ms | 689.13ms | 0.993 | [0.972, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 685.40ms | 687.21ms | 0.993 | [0.973, 1.013] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.55ms | 1.67ms | 0.985 | [0.487, 1.990] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.297s | 1.308s | 0.986 | [0.975, 0.998] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.294s | 1.305s | 0.986 | [0.974, 0.999] | SLOWER |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.08ms | 2.30ms | 0.883 | [0.525, 1.484] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.05ms | 83.63ms | 0.997 | [0.988, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.04ms | 80.56ms | 0.997 | [0.990, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 591.90us | 613.28us | 0.992 | [0.811, 1.214] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 197.02ms | 197.00ms | 0.997 | [0.990, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.15ms | 196.02ms | 0.998 | [0.991, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 504.39us | 609.92us | 0.818 | [0.634, 1.056] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.137s | 1.135s | 1.001 | [0.998, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.136s | 1.134s | 1.002 | [0.998, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 394.18us | 813.23us | 0.607 | [0.239, 1.546] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.377s | 5.377s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.376s | 5.375s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 391.53us | 395.30us | 1.667 | [0.567, 4.899] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.166s | 1.163s | 1.003 | [1.000, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.151s | 1.147s | 1.003 | [1.000, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.04ms | 6.34ms | 0.950 | [0.814, 1.108] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.141s | 1.137s | 1.003 | [0.999, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.112s | 1.108s | 1.004 | [1.000, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.41ms | 13.43ms | 0.987 | [0.958, 1.017] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 239.77ms | 239.91ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.82ms | 238.75ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 612.29us | 740.73us | 0.837 | [0.779, 0.899] | SLOWER |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.436s | 1.436s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.435s | 1.435s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 492.17us | 913.38us | 0.675 | [0.499, 0.913] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.823s | 6.826s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.822s | 6.824s | 1.000 | [0.995, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 346.55us | 410.66us | 0.736 | [0.376, 1.441] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | total | 84.15ms | 84.17ms | 1.001 | [0.982, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | operator | 83.75ms | 83.78ms | 1.001 | [0.983, 1.020] | ~ (noise) |
| interp/sg/cc/b0/d2/L12/p64 | generation | 322.32us | 318.69us | 0.988 | [0.901, 1.083] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | total | 167.78ms | 167.04ms | 1.002 | [0.981, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | operator | 167.68ms | 166.92ms | 1.002 | [0.982, 1.022] | ~ (noise) |
| interp/sg/cc/b0/d3/L9/p64 | generation | 61.32us | 76.76us | 0.816 | [0.738, 0.901] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.119s | 1.121s | 1.000 | [0.993, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.119s | 1.121s | 1.000 | [0.993, 1.007] | ~ (noise) |
| interp/sg/cc/b0/d5/L6/p64 | generation | 92.33us | 145.48us | 0.623 | [0.496, 0.781] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | total | 986.76ms | 984.54ms | 1.006 | [0.991, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | operator | 986.64ms | 984.32ms | 1.006 | [0.991, 1.021] | ~ (noise) |
| interp/sg/cc/b0/d7/L4/p16 | generation | 85.28us | 131.16us | 0.629 | [0.576, 0.686] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | total | 1.623s | 1.628s | 0.993 | [0.985, 1.001] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | operator | 1.623s | 1.628s | 0.993 | [0.985, 1.001] | ~ (noise) |
| interp/sg/cc/b0/d10/L2/p8 | generation | 75.36us | 85.77us | 0.853 | [0.785, 0.927] | SLOWER |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 22.13ms | 22.10ms | 1.002 | [0.996, 1.007] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 22.04ms | 22.01ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 46.37us | 52.52us | 0.878 | [0.613, 1.256] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 108.33ms | 108.27ms | 0.989 | [0.954, 1.026] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 108.23ms | 108.16ms | 0.990 | [0.954, 1.026] | ~ (noise) |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 48.96us | 71.66us | 0.676 | [0.525, 0.870] | SLOWER |
| interp/sg/equi/b0/d3/L5/p64 | total | 7.43ms | 7.51ms | 0.963 | [0.896, 1.036] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | operator | 7.35ms | 7.41ms | 0.964 | [0.895, 1.038] | ~ (noise) |
| interp/sg/equi/b0/d3/L5/p64 | generation | 43.30us | 49.66us | 0.868 | [0.730, 1.032] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 51.64ms | 51.34ms | 0.986 | [0.936, 1.037] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 51.39ms | 51.08ms | 0.986 | [0.937, 1.038] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 149.46us | 159.66us | 0.938 | [0.919, 0.958] | SLOWER |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.68ms | 42.72ms | 1.057 | [0.900, 1.243] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.52ms | 42.55ms | 1.058 | [0.900, 1.244] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 62.93us | 83.32us | 0.755 | [0.701, 0.813] | SLOWER |
| interp/dsg/cc/b0/d5/L6/p64 | total | 173.09ms | 173.34ms | 1.002 | [0.989, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 172.96ms | 173.15ms | 1.002 | [0.989, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 76.89us | 122.43us | 0.617 | [0.567, 0.671] | SLOWER |
| interp/dsg/cc/b0/d7/L4/p16 | total | 150.40ms | 150.43ms | 0.999 | [0.986, 1.013] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | operator | 150.29ms | 150.26ms | 1.000 | [0.986, 1.014] | ~ (noise) |
| interp/dsg/cc/b0/d7/L4/p16 | generation | 74.31us | 110.84us | 0.654 | [0.574, 0.746] | SLOWER |
| interp/dsg/cc/b0/d10/L2/p8 | total | 393.81ms | 394.82ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | operator | 393.73ms | 394.72ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d10/L2/p8 | generation | 58.18us | 68.31us | 0.870 | [0.803, 0.942] | SLOWER |
| interp/dsg/equi/b0/d3/L5/p64 | total | 6.52ms | 6.53ms | 0.999 | [0.991, 1.006] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 6.45ms | 6.44ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 40.09us | 47.35us | 0.840 | [0.829, 0.852] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 105.89ms | 105.71ms | 1.000 | [0.963, 1.038] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 98.93ms | 99.09ms | 0.998 | [0.958, 1.040] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 2.34ms | 2.23ms | 1.036 | [0.953, 1.126] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 368.74ms | 369.09ms | 0.999 | [0.974, 1.025] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 368.17ms | 368.40ms | 1.000 | [0.974, 1.026] | ~ (noise) |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 118.73us | 240.39us | 0.503 | [0.442, 0.572] | SLOWER |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.181s | 1.191s | 0.991 | [0.969, 1.014] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.179s | 1.189s | 0.992 | [0.970, 1.014] | ~ (noise) |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.16ms | 2.47ms | 0.806 | [0.432, 1.504] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | total | 1.801s | 1.804s | 0.997 | [0.977, 1.018] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 1.799s | 1.803s | 0.997 | [0.977, 1.018] | ~ (noise) |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.66ms | 1.64ms | 1.125 | [0.692, 1.829] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | 152.27ms | 153.67ms | 0.980 | [0.937, 1.024] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | operator | 148.16ms | 149.38ms | 0.980 | [0.936, 1.026] | ~ (noise) |
| interplin/dsg/equi/b1/d2/L16/p16384 | generation | 1.19ms | 1.26ms | 0.935 | [0.833, 1.049] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | 121.63ms | 121.64ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | operator | 120.98ms | 120.94ms | 1.001 | [0.991, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d5/L8/p1024 | generation | 145.97us | 209.52us | 0.680 | [0.625, 0.741] | SLOWER |
| interplin/dsg/equi/b1/d8/L5/p256 | total | 237.63ms | 238.42ms | 0.999 | [0.988, 1.010] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | operator | 235.35ms | 235.51ms | 1.001 | [0.985, 1.018] | ~ (noise) |
| interplin/dsg/equi/b1/d8/L5/p256 | generation | 2.16ms | 2.23ms | 0.841 | [0.562, 1.257] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | total | 271.43ms | 273.64ms | 0.984 | [0.958, 1.011] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | operator | 269.43ms | 272.01ms | 0.984 | [0.961, 1.008] | ~ (noise) |
| interplin/dsg/equi/b1/d10/L5/p32 | generation | 1.51ms | 1.67ms | 0.905 | [0.461, 1.775] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 655.41ms | 653.85ms | 1.002 | [0.950, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 652.28ms | 649.97ms | 1.003 | [0.951, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.60ms | 2.69ms | 0.875 | [0.720, 1.062] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 321.25ms | 322.36ms | 0.997 | [0.981, 1.013] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 313.68ms | 313.69ms | 0.999 | [0.976, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.05ms | 7.23ms | 0.918 | [0.770, 1.093] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.63ms | 19.67ms | 0.728 | [0.303, 1.753] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.10ms | 17.05ms | 1.002 | [0.952, 1.054] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.36ms | 2.43ms | 0.487 | [0.071, 3.336] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.11ms | 2.18ms | 0.948 | [0.870, 1.033] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 0.998 | [0.921, 1.081] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 770.48us | 837.67us | 0.876 | [0.717, 1.069] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | 1.532s | 1.533s | 1.001 | [0.993, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | operator | 1.530s | 1.530s | 1.001 | [0.994, 1.008] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | generation | 1.89ms | 2.28ms | 0.788 | [0.363, 1.711] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | 571.12ms | 570.00ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | operator | 567.97ms | 567.90ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | generation | 3.16ms | 2.11ms | 1.338 | [0.844, 2.123] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | 1.036s | 1.035s | 1.001 | [0.986, 1.016] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | operator | 1.033s | 1.033s | 1.001 | [0.987, 1.015] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | generation | 2.08ms | 2.24ms | 1.026 | [0.703, 1.498] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | 520.08ms | 520.47ms | 0.999 | [0.975, 1.024] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | operator | 518.03ms | 518.10ms | 1.000 | [0.979, 1.021] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | generation | 1.89ms | 2.17ms | 0.872 | [0.391, 1.945] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.565s | 1.564s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.563s | 1.563s | 1.000 | [0.996, 1.004] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.14ms | 1.19ms | 0.963 | [0.947, 0.979] | SLOWER |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.99ms | 551.67ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.66ms | 550.28ms | 0.998 | [0.992, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 1.12ms | 1.21ms | 0.926 | [0.894, 0.959] | SLOWER |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | operator | 1.027s | 1.027s | 1.000 | [0.986, 1.014] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | generation | 77.73us | 113.42us | 0.646 | [0.536, 0.779] | SLOWER |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | 502.84ms | 503.05ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | operator | 502.76ms | 502.92ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | generation | 50.15us | 89.05us | 0.550 | [0.483, 0.627] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | 819.74ms | 819.33ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | operator | 819.67ms | 819.20ms | 1.000 | [0.973, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | generation | 39.46us | 98.62us | 0.402 | [0.360, 0.448] | SLOWER |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | 345.24ms | 345.29ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | operator | 345.17ms | 345.20ms | 0.999 | [0.994, 1.004] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | generation | 38.06us | 64.39us | 0.611 | [0.569, 0.655] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.846s | 1.845s | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.844s | 1.844s | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 1.16ms | 1.20ms | 0.962 | [0.942, 0.984] | SLOWER |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | 331.91ms | 331.85ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | operator | 331.84ms | 331.77ms | 1.002 | [0.995, 1.009] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | generation | 45.61us | 55.45us | 0.783 | [0.647, 0.948] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | 1.094s | 1.104s | 0.996 | [0.964, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | operator | 1.094s | 1.104s | 0.996 | [0.964, 1.028] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | generation | 45.05us | 104.97us | 0.425 | [0.378, 0.478] | SLOWER |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | 1.153s | 1.153s | 1.000 | [0.979, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | operator | 1.150s | 1.150s | 1.000 | [0.979, 1.021] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | generation | 1.70ms | 1.71ms | 0.988 | [0.962, 1.015] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | 350.07ms | 349.74ms | 1.000 | [0.992, 1.009] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | operator | 348.78ms | 348.33ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | generation | 457.81us | 589.88us | 0.770 | [0.725, 0.818] | SLOWER |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 494.96ms | 495.26ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 491.46ms | 491.62ms | 1.000 | [0.976, 1.024] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.31ms | 3.43ms | 0.964 | [0.945, 0.984] | SLOWER |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 314.83ms | 315.55ms | 0.998 | [0.994, 1.001] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.28ms | 311.36ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 3.24ms | 3.80ms | 0.842 | [0.816, 0.868] | SLOWER |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | 253.59ms | 254.07ms | 0.984 | [0.807, 1.201] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | operator | 250.26ms | 251.89ms | 0.984 | [0.811, 1.194] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.92ms | 2.21ms | 1.003 | [0.677, 1.486] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | 98.84ms | 99.78ms | 0.997 | [0.971, 1.023] | ~ (noise) |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | operator | 96.76ms | 96.07ms | 1.007 | [1.002, 1.012] | faster |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | generation | 2.05ms | 3.70ms | 0.703 | [0.303, 1.632] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | 1.062s | 1.061s | 1.001 | [0.886, 1.130] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | operator | 1.060s | 1.058s | 1.001 | [0.886, 1.131] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | generation | 1.88ms | 2.34ms | 0.855 | [0.684, 1.069] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | 208.13ms | 208.28ms | 0.999 | [0.987, 1.011] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | operator | 206.12ms | 206.11ms | 1.002 | [0.995, 1.010] | ~ (noise) |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | generation | 2.04ms | 2.10ms | 0.798 | [0.267, 2.386] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | 622.63ms | 622.44ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | operator | 618.32ms | 617.94ms | 1.000 | [0.997, 1.004] | ~ (noise) |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | generation | 2.15ms | 2.21ms | 0.960 | [0.611, 1.509] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | 72.15ms | 72.12ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | operator | 72.03ms | 71.98ms | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | generation | 48.47us | 74.31us | 0.650 | [0.612, 0.691] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | 166.05ms | 177.56ms | 0.932 | [0.850, 1.021] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | operator | 165.94ms | 177.43ms | 0.931 | [0.850, 1.021] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | generation | 37.02us | 63.42us | 0.585 | [0.503, 0.680] | SLOWER |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | 143.19ms | 141.52ms | 1.012 | [0.983, 1.041] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | operator | 134.44ms | 132.13ms | 1.013 | [0.990, 1.037] | ~ (noise) |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | generation | 63.90us | 112.03us | 0.570 | [0.549, 0.593] | SLOWER |

Sum of medians (total, common cases, group suite): A = 35.779s, B = 35.829s, saved = -50133165.0ns (0.999x)
Sum of medians (total, common cases, group expensive/): A = 15.677s, B = 15.686s, saved = -9705398.0ns (0.999x)
Sum of medians (total, common cases, group expensive/ cached): A = 1.004s, B = 1.014s, saved = -9620293.0ns (0.991x)
Result sanity (rel. error vs exact): worst growth in `interp/dsg/equi/b0/d3/L5/p64`: A 1.27e-02 -> B 1.65e-02 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 98.8 MiB | 106.7 MiB | 1.080 | 17.8% / 22.7% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.9 MiB | 13.2 MiB | 1.022 | 2.7% / 1.3% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.011 | 1.7% / 5.1% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 13.2 MiB | 1.018 | 1.9% / 1.2% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.4 MiB | 13.5 MiB | 1.010 | 2.5% / 1.5% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.5 MiB | 18.9 MiB | 1.022 | 1.5% / 1.2% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.2 MiB | 20.8 MiB | 1.027 | 1.6% / 2.0% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 12.8 MiB | 13.1 MiB | 1.019 | 3.3% / 2.3% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 175.9 MiB | 179.6 MiB | 1.021 | 7.1% / 11.7% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.5 MiB | 14.9 MiB | 0.963 | 7.6% / 2.4% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.0 MiB | 13.2 MiB | 1.020 | 1.2% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.1 MiB | 13.2 MiB | 1.005 | 1.3% / 3.0% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.1 MiB | 13.3 MiB | 1.014 | 3.3% / 2.4% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.0 MiB | 45.3 MiB | 1.008 | 3.4% / 2.1% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 18.5 MiB | 18.9 MiB | 1.019 | 3.3% / 2.6% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.3 MiB | 29.3 MiB | 1.002 | 7.9% / 5.9% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.9 MiB | 27.3 MiB | 0.978 | 3.1% / 8.1% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 51.9 MiB | 0.955 | 0.6% / 0.4% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 86.3 MiB | 84.7 MiB | 0.981 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.9 MiB | 19.0 MiB | 1.007 | 2.3% / 5.0% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 28.9 MiB | 29.8 MiB | 1.030 | 4.4% / 5.3% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.6 MiB | 28.5 MiB | 0.996 | 5.3% / 11.8% | ~ |
| interp/sg/cc/b0/d2/L12/p64 | 14.6 MiB | 14.8 MiB | 1.018 | 2.4% / 3.8% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.5 MiB | 12.7 MiB | 1.013 | 1.3% / 1.6% | ~ |
| interp/sg/cc/b0/d5/L6/p64 | 12.6 MiB | 12.7 MiB | 1.012 | 1.6% / 1.1% | ~ |
| interp/sg/cc/b0/d7/L4/p16 | 12.5 MiB | 12.5 MiB | 0.997 | 0.4% / 1.1% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 12.2 MiB | 12.4 MiB | 1.016 | 2.1% / 2.7% | ~ |
| interp/sg/cheb1/b0/d3/L6/p64 | 12.5 MiB | 12.5 MiB | 1.004 | 2.4% / 4.0% | ~ |
| interp/sg/cheb1/b0/d5/L4/p64 | 12.3 MiB | 12.5 MiB | 1.011 | 2.5% / 1.6% | ~ |
| interp/sg/equi/b0/d3/L5/p64 | 12.4 MiB | 12.5 MiB | 1.007 | 3.0% / 2.0% | ~ |
| interp/dsg/cc/b0/d2/L12/p64 | 15.9 MiB | 15.8 MiB | 0.992 | 3.4% / 2.4% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 12.9 MiB | 12.9 MiB | 1.006 | 0.9% / 1.7% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 12.7 MiB | 12.8 MiB | 1.009 | 2.1% / 1.2% | ~ |
| interp/dsg/cc/b0/d7/L4/p16 | 12.6 MiB | 12.7 MiB | 1.006 | 2.0% / 1.8% | ~ |
| interp/dsg/cc/b0/d10/L2/p8 | 12.4 MiB | 12.6 MiB | 1.013 | 0.2% / 2.2% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.6 MiB | 12.6 MiB | 1.000 | 3.7% / 0.6% | ~ |
| interplin/sg/equi/b1/d2/L16/p16384 | 21.8 MiB | 21.5 MiB | 0.984 | 10.4% / 12.6% | ~ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.1 MiB | 13.4 MiB | 1.020 | 1.5% / 3.4% | ~ |
| interplin/sg/equi/b1/d8/L5/p256 | 13.0 MiB | 13.1 MiB | 1.004 | 1.5% / 1.8% | ~ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.0 MiB | 12.9 MiB | 0.993 | 2.6% / 1.5% | ~ |
| interplin/dsg/equi/b1/d2/L16/p16384 | 18.6 MiB | 18.5 MiB | 0.993 | 3.4% / 1.7% | ~ |
| interplin/dsg/equi/b1/d5/L8/p1024 | 13.4 MiB | 13.5 MiB | 1.010 | 1.4% / 1.8% | ~ |
| interplin/dsg/equi/b1/d8/L5/p256 | 12.3 MiB | 12.5 MiB | 1.019 | 3.1% / 3.2% | ~ |
| interplin/dsg/equi/b1/d10/L5/p32 | 16.0 MiB | 16.0 MiB | 1.000 | 1.4% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.5 MiB | 13.6 MiB | 1.010 | 1.0% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.1 MiB | 15.4 MiB | 1.018 | 1.8% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.3 MiB | 13.6 MiB | 1.016 | 1.1% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.9 MiB | 1.009 | 1.5% / 0.9% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 13.1 MiB | 13.2 MiB | 1.008 | 1.0% / 3.6% | ~ |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 13.3 MiB | 13.4 MiB | 1.007 | 1.5% / 1.6% | ~ |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 13.1 MiB | 13.3 MiB | 1.015 | 2.0% / 2.0% | ~ |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 13.4 MiB | 13.6 MiB | 1.009 | 0.6% / 0.7% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.7 MiB | 12.9 MiB | 1.010 | 2.5% / 2.2% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.9 MiB | 12.9 MiB | 1.001 | 2.2% / 0.9% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 12.4 MiB | 12.6 MiB | 1.010 | 2.5% / 1.7% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 12.6 MiB | 12.6 MiB | 1.004 | 0.9% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 12.4 MiB | 12.6 MiB | 1.011 | 2.3% / 0.8% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 12.5 MiB | 12.5 MiB | 0.998 | 2.3% / 2.7% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.7 MiB | 12.9 MiB | 1.017 | 2.5% / 1.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 12.4 MiB | 12.6 MiB | 1.016 | 1.4% / 2.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 12.5 MiB | 12.6 MiB | 1.009 | 1.5% / 1.1% | ~ |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 13.9 MiB | 13.9 MiB | 1.003 | 1.5% / 0.9% | ~ |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 16.2 MiB | 16.3 MiB | 1.004 | 0.8% / 1.9% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 13.3 MiB | 13.4 MiB | 1.010 | 1.1% / 2.6% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.6 MiB | 13.8 MiB | 1.015 | 0.8% / 2.3% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 13.0 MiB | 13.1 MiB | 1.004 | 1.4% / 2.3% | ~ |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 13.2 MiB | 13.3 MiB | 1.011 | 1.9% / 1.8% | ~ |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 12.8 MiB | 13.2 MiB | 1.028 | 2.5% / 2.0% | ~ |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 14.5 MiB | 14.3 MiB | 0.986 | 6.2% / 2.3% | ~ |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 20.9 MiB | 21.1 MiB | 1.011 | 3.6% / 1.0% | ~ |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 13.7 MiB | 14.0 MiB | 1.022 | 3.7% / 4.1% | ~ |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 13.6 MiB | 13.8 MiB | 1.022 | 3.8% / 4.3% | ~ |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 59.6 MiB | 59.9 MiB | 1.004 | 0.5% / 0.4% | ~ |

Peak memory (common cases): geomean B/A = 1.008; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 98.8 MiB -> 106.7 MiB (1.080x); 0 MEM+, 1 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.1%, 0.2%
Round durations (s): 225, 225, 226, 226, 225 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1128s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
