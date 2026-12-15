A/B `e2e`: A=`baseline` B=`rp-7`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 719.92ms | 254.82ms | 2.829 | [2.535, 3.156] | faster |
| quad/sg/equi-exp/b0/d2/L20 | operator | 680.58ms | 239.26ms | 2.860 | [2.560, 3.195] | faster |
| quad/sg/equi-exp/b0/d2/L20 | generation | 30.38ms | 15.44ms | 1.961 | [1.762, 2.183] | faster |
| quad/sg/equi-exp/b0/d5/L10 | total | 705.63ms | 244.34ms | 2.883 | [2.849, 2.916] | faster |
| quad/sg/equi-exp/b0/d5/L10 | operator | 701.63ms | 243.91ms | 2.875 | [2.842, 2.908] | faster |
| quad/sg/equi-exp/b0/d5/L10 | generation | 2.35ms | 378.26us | 6.927 | [4.756, 10.089] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 1.627s | 491.88ms | 3.304 | [3.270, 3.338] | faster |
| quad/sg/equi-exp/b0/d7/L7 | operator | 1.625s | 491.37ms | 3.302 | [3.268, 3.336] | faster |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.93ms | 418.21us | 4.439 | [3.961, 4.975] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 3.324s | 894.27ms | 3.718 | [3.674, 3.762] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 3.321s | 894.03ms | 3.716 | [3.672, 3.760] | faster |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.49ms | 199.40us | 13.515 | [9.514, 19.200] | faster |
| quad/sg/equi-exp/b1/d10/L7 | total | 1.107s | 240.02ms | 4.679 | [4.564, 4.796] | faster |
| quad/sg/equi-exp/b1/d10/L7 | operator | 1.099s | 237.97ms | 4.682 | [4.568, 4.799] | faster |
| quad/sg/equi-exp/b1/d10/L7 | generation | 5.69ms | 1.71ms | 3.179 | [2.628, 3.844] | faster |
| quad/sg/equi-exp/b1/d15/L6 | total | 2.380s | 486.14ms | 4.876 | [4.815, 4.938] | faster |
| quad/sg/equi-exp/b1/d15/L6 | operator | 2.354s | 481.32ms | 4.871 | [4.803, 4.941] | faster |
| quad/sg/equi-exp/b1/d15/L6 | generation | 17.04ms | 3.56ms | 4.734 | [4.226, 5.303] | faster |
| quad/sg/equi-exp/b1/d20/L5 | total | 1.108s | 207.64ms | 5.344 | [5.276, 5.413] | faster |
| quad/sg/equi-exp/b1/d20/L5 | operator | 1.080s | 201.57ms | 5.357 | [5.328, 5.386] | faster |
| quad/sg/equi-exp/b1/d20/L5 | generation | 19.99ms | 4.47ms | 4.509 | [3.337, 6.093] | faster |
| quad/sg/equi-sin/b0/d7/L7 | total | 3.520s | 2.384s | 1.476 | [1.464, 1.488] | faster |
| quad/sg/equi-sin/b0/d7/L7 | operator | 3.518s | 2.384s | 1.475 | [1.463, 1.487] | faster |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.99ms | 439.86us | 4.486 | [4.038, 4.984] | faster |
| quad/sg/cc-uq/b0/d2/L20 | total | 1.396s | 446.18ms | 3.129 | [2.956, 3.311] | faster |
| quad/sg/cc-uq/b0/d2/L20 | operator | 1.302s | 395.45ms | 3.334 | [3.102, 3.583] | faster |
| quad/sg/cc-uq/b0/d2/L20 | generation | 82.74ms | 50.69ms | 1.523 | [1.318, 1.760] | faster |
| quad/sg/cc-uq/b0/d3/L14 | total | 180.64ms | 72.41ms | 2.479 | [2.426, 2.533] | faster |
| quad/sg/cc-uq/b0/d3/L14 | operator | 177.91ms | 71.36ms | 2.482 | [2.427, 2.539] | faster |
| quad/sg/cc-uq/b0/d3/L14 | generation | 2.05ms | 1.03ms | 1.989 | [1.901, 2.081] | faster |
| quad/sg/cc-uq/b0/d5/L10 | total | 777.94ms | 320.45ms | 2.429 | [2.418, 2.440] | faster |
| quad/sg/cc-uq/b0/d5/L10 | operator | 774.97ms | 319.91ms | 2.424 | [2.414, 2.435] | faster |
| quad/sg/cc-uq/b0/d5/L10 | generation | 2.43ms | 476.11us | 4.964 | [4.606, 5.348] | faster |
| quad/sg/cc-uq/b0/d7/L7 | total | 1.812s | 693.32ms | 2.617 | [2.602, 2.631] | faster |
| quad/sg/cc-uq/b0/d7/L7 | operator | 1.809s | 692.81ms | 2.615 | [2.600, 2.629] | faster |
| quad/sg/cc-uq/b0/d7/L7 | generation | 2.08ms | 429.73us | 4.713 | [4.370, 5.082] | faster |
| quad/sg/cc-uq/b0/d10/L4 | total | 3.612s | 1.312s | 2.749 | [2.721, 2.777] | faster |
| quad/sg/cc-uq/b0/d10/L4 | operator | 3.610s | 1.312s | 2.748 | [2.720, 2.776] | faster |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.46ms | 206.38us | 11.095 | [8.350, 14.743] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | total | 106.60ms | 85.37ms | 1.245 | [1.232, 1.257] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 105.29ms | 82.35ms | 1.274 | [1.261, 1.288] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 1.04ms | 620.75us | 1.682 | [1.375, 2.058] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | total | 223.59ms | 204.94ms | 1.089 | [1.082, 1.096] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 220.77ms | 204.07ms | 1.080 | [1.072, 1.087] | faster |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 1.61ms | 525.41us | 3.068 | [2.378, 3.958] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.230s | 1.180s | 1.038 | [1.027, 1.050] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.222s | 1.178s | 1.033 | [1.022, 1.045] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 3.62ms | 1.41ms | 2.812 | [2.350, 3.364] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.664s | 5.536s | 1.024 | [1.020, 1.029] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.654s | 5.534s | 1.023 | [1.018, 1.028] | faster |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 4.90ms | 1.19ms | 4.020 | [3.028, 5.338] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | total | 3.962s | 1.190s | 3.330 | [3.316, 3.345] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 3.894s | 1.176s | 3.310 | [3.298, 3.323] | faster |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 40.93ms | 5.51ms | 7.535 | [6.456, 8.795] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | total | 6.746s | 1.147s | 5.882 | [5.860, 5.904] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 6.639s | 1.120s | 5.927 | [5.905, 5.949] | faster |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 72.73ms | 13.17ms | 5.190 | [4.404, 6.117] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | total | 269.29ms | 247.05ms | 1.090 | [1.086, 1.094] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 265.63ms | 245.98ms | 1.079 | [1.075, 1.083] | faster |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 2.70ms | 683.04us | 3.837 | [3.499, 4.208] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.517s | 1.490s | 1.017 | [1.011, 1.022] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.507s | 1.488s | 1.011 | [1.005, 1.017] | faster |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 5.40ms | 1.12ms | 4.395 | [3.838, 5.033] | faster |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.962s | 7.053s | 0.987 | [0.982, 0.993] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.951s | 7.051s | 0.986 | [0.982, 0.991] | SLOWER |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 5.27ms | 1.19ms | 3.987 | [2.608, 6.094] | faster |
| interp/sg/cc/b0/d2/L12/p64 | total | 234.62ms | 83.47ms | 2.813 | [2.762, 2.866] | faster |
| interp/sg/cc/b0/d2/L12/p64 | operator | 234.19ms | 83.10ms | 2.820 | [2.769, 2.873] | faster |
| interp/sg/cc/b0/d2/L12/p64 | generation | 218.60us | 260.93us | 0.830 | [0.760, 0.907] | SLOWER |
| interp/sg/cc/b0/d3/L9/p64 | total | 309.60ms | 167.73ms | 1.840 | [1.803, 1.878] | faster |
| interp/sg/cc/b0/d3/L9/p64 | operator | 309.43ms | 167.53ms | 1.842 | [1.804, 1.880] | faster |
| interp/sg/cc/b0/d3/L9/p64 | generation | 77.17us | 150.02us | 0.529 | [0.475, 0.590] | SLOWER |
| interp/sg/cc/b0/d5/L6/p64 | total | 1.738s | 1.121s | 1.538 | [1.506, 1.571] | faster |
| interp/sg/cc/b0/d5/L6/p64 | operator | 1.738s | 1.121s | 1.538 | [1.506, 1.571] | faster |
| interp/sg/cc/b0/d5/L6/p64 | generation | 122.01us | 159.59us | 0.753 | [0.600, 0.944] | SLOWER |
| interp/sg/cc/b0/d7/L4/p16 | total | 1.470s | 983.82ms | 1.492 | [1.472, 1.511] | faster |
| interp/sg/cc/b0/d7/L4/p16 | operator | 1.470s | 983.63ms | 1.492 | [1.473, 1.511] | faster |
| interp/sg/cc/b0/d7/L4/p16 | generation | 77.87us | 135.49us | 0.565 | [0.531, 0.602] | SLOWER |
| interp/sg/cc/b0/d10/L2/p8 | total | 2.233s | 1.628s | 1.374 | [1.367, 1.381] | faster |
| interp/sg/cc/b0/d10/L2/p8 | operator | 2.233s | 1.628s | 1.374 | [1.367, 1.381] | faster |
| interp/sg/cc/b0/d10/L2/p8 | generation | 40.58us | 88.28us | 0.666 | [0.229, 1.940] | ~ (noise) |
| interp/sg/cheb1/b0/d3/L6/p64 | total | 186.84ms | 22.13ms | 9.123 | [7.375, 11.285] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | operator | 186.76ms | 22.02ms | 9.165 | [7.410, 11.335] | faster |
| interp/sg/cheb1/b0/d3/L6/p64 | generation | 30.52us | 72.15us | 0.440 | [0.308, 0.630] | SLOWER |
| interp/sg/cheb1/b0/d5/L4/p64 | total | 364.76ms | 107.97ms | 3.275 | [2.991, 3.586] | faster |
| interp/sg/cheb1/b0/d5/L4/p64 | operator | 364.65ms | 107.85ms | 3.278 | [2.993, 3.589] | faster |
| interp/sg/cheb1/b0/d5/L4/p64 | generation | 39.46us | 81.02us | 0.479 | [0.372, 0.617] | SLOWER |
| interp/sg/equi/b0/d3/L5/p64 | total | 53.26ms | 7.46ms | 7.167 | [6.999, 7.339] | faster |
| interp/sg/equi/b0/d3/L5/p64 | operator | 53.19ms | 7.36ms | 7.254 | [7.085, 7.427] | faster |
| interp/sg/equi/b0/d3/L5/p64 | generation | 24.79us | 60.06us | 0.405 | [0.296, 0.554] | SLOWER |
| interplin/sg/equi/b1/d2/L16/p16384 | total | 111.95ms | 106.51ms | 1.040 | [0.991, 1.092] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | operator | 105.82ms | 99.93ms | 1.047 | [0.992, 1.105] | ~ (noise) |
| interplin/sg/equi/b1/d2/L16/p16384 | generation | 1.74ms | 2.21ms | 0.818 | [0.678, 0.986] | SLOWER |
| interplin/sg/equi/b1/d5/L8/p1024 | total | 497.37ms | 366.16ms | 1.360 | [1.316, 1.406] | faster |
| interplin/sg/equi/b1/d5/L8/p1024 | operator | 494.40ms | 365.42ms | 1.353 | [1.310, 1.397] | faster |
| interplin/sg/equi/b1/d5/L8/p1024 | generation | 2.24ms | 276.99us | 10.039 | [6.388, 15.776] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | total | 1.699s | 1.194s | 1.541 | [1.205, 1.973] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | operator | 1.696s | 1.194s | 1.540 | [1.203, 1.971] | faster |
| interplin/sg/equi/b1/d8/L5/p256 | generation | 2.17ms | 266.51us | 7.716 | [5.100, 11.676] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | total | 2.675s | 1.803s | 1.489 | [1.459, 1.520] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | operator | 2.672s | 1.802s | 1.488 | [1.458, 1.519] | faster |
| interplin/sg/equi/b1/d10/L5/p32 | generation | 1.85ms | 414.09us | 4.423 | [4.094, 4.778] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 2.219s | 654.37ms | 3.407 | [3.230, 3.594] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 2.214s | 651.08ms | 3.416 | [3.238, 3.604] | faster |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 4.65ms | 1.33ms | 3.538 | [3.428, 3.651] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 3.233s | 323.05ms | 10.108 | [9.778, 10.449] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 1.863s | 313.48ms | 6.035 | [5.696, 6.394] | faster |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 1.370s | 3.54ms | 387.320 | [382.447, 392.256] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 1.888s | 27.94ms | 42.335 | [15.654, 114.493] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 100.85ms | 17.11ms | 5.768 | [5.384, 6.179] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.784s | 9.07ms | 117.984 | [13.451, 1034.891] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 1.898s | 11.95ms | 173.948 | [105.538, 286.702] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 10.14ms | 1.22ms | 5.492 | [1.662, 18.143] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 1.888s | 9.24ms | 292.029 | [100.839, 845.713] | faster |
| interp/dsg/cc/b0/d2/L12/p64 | total | (not in A) | 51.55ms | - | - | new case |
| interp/dsg/cc/b0/d3/L9/p64 | total | (not in A) | 43.13ms | - | - | new case |
| interp/dsg/cc/b0/d5/L6/p64 | total | (not in A) | 178.94ms | - | - | new case |
| interp/dsg/cc/b0/d7/L4/p16 | total | (not in A) | 151.12ms | - | - | new case |
| interp/dsg/cc/b0/d10/L2/p8 | total | (not in A) | 396.66ms | - | - | new case |
| interp/dsg/equi/b0/d3/L5/p64 | total | (not in A) | 6.64ms | - | - | new case |
| interplin/dsg/equi/b1/d2/L16/p16384 | total | (not in A) | 152.92ms | - | - | new case |
| interplin/dsg/equi/b1/d5/L8/p1024 | total | (not in A) | 123.59ms | - | - | new case |
| interplin/dsg/equi/b1/d8/L5/p256 | total | (not in A) | 235.91ms | - | - | new case |
| interplin/dsg/equi/b1/d10/L5/p32 | total | (not in A) | 271.15ms | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | total | (not in A) | 1.532s | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | total | (not in A) | 569.65ms | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | total | (not in A) | 1.035s | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | total | (not in A) | 519.73ms | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | (not in A) | 1.564s | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | (not in A) | 550.69ms | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | total | (not in A) | 1.026s | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | total | (not in A) | 503.37ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | total | (not in A) | 819.44ms | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | total | (not in A) | 345.49ms | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | (not in A) | 1.845s | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | total | (not in A) | 332.08ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | total | (not in A) | 1.104s | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | total | (not in A) | 1.155s | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | total | (not in A) | 351.33ms | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | (not in A) | 496.70ms | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | (not in A) | 316.11ms | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | total | (not in A) | 253.70ms | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | total | (not in A) | 98.67ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | total | (not in A) | 1.064s | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | total | (not in A) | 207.40ms | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | total | (not in A) | 621.05ms | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | total | (not in A) | 72.24ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | total | (not in A) | 177.33ms | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | total | (not in A) | 139.22ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | (not in A) | 173.23ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | (not in A) | 97.93ms | - | - | new case |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | total | (not in A) | 85.86ms | - | - | new case |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | (not in A) | 260.72ms | - | - | new case |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | (not in A) | 334.71ms | - | - | new case |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | (not in A) | 69.50ms | - | - | new case |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | (not in A) | 175.96ms | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | (not in A) | 132.19ms | - | - | new case |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | total | (not in A) | 59.72ms | - | - | new case |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | total | (not in A) | 530.89ms | - | - | new case |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | total | (not in A) | 548.18ms | - | - | new case |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | (not in A) | 188.65ms | - | - | new case |

Sum of medians (total, common cases): A = 69.762s, B = 34.789s, saved = 34.973s (2.005x)
Result sanity (rel. error vs exact): worst growth in `interp/sg/cc/b0/d3/L9/p64`: A 1.13e-16 -> B 6.33e-15 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 363.8 MiB | 91.7 MiB | 0.252 | 0.2% / 16.8% | MEM- |
| quad/sg/equi-exp/b0/d5/L10 | 15.4 MiB | 13.4 MiB | 0.874 | 2.6% / 1.9% | MEM- |
| quad/sg/equi-exp/b0/d7/L7 | 14.4 MiB | 13.2 MiB | 0.917 | 3.7% / 2.4% | MEM- |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 13.3 MiB | 1.030 | 2.9% / 3.3% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 25.8 MiB | 13.9 MiB | 0.538 | 4.0% / 1.0% | MEM- |
| quad/sg/equi-exp/b1/d15/L6 | 53.4 MiB | 16.1 MiB | 0.302 | 8.0% / 1.1% | MEM- |
| quad/sg/equi-exp/b1/d20/L5 | 57.9 MiB | 17.2 MiB | 0.297 | 5.9% / 1.6% | MEM- |
| quad/sg/equi-sin/b0/d7/L7 | 14.5 MiB | 13.3 MiB | 0.919 | 4.5% / 2.8% | MEM- |
| quad/sg/cc-uq/b0/d2/L20 | 824.1 MiB | 178.5 MiB | 0.217 | 8.4% / 10.5% | MEM- |
| quad/sg/cc-uq/b0/d3/L14 | 37.8 MiB | 15.0 MiB | 0.396 | 2.6% / 3.7% | MEM- |
| quad/sg/cc-uq/b0/d5/L10 | 17.4 MiB | 13.4 MiB | 0.770 | 4.4% / 1.9% | MEM- |
| quad/sg/cc-uq/b0/d7/L7 | 14.9 MiB | 13.4 MiB | 0.896 | 3.1% / 0.7% | MEM- |
| quad/sg/cc-uq/b0/d10/L4 | 12.9 MiB | 13.5 MiB | 1.046 | 2.4% / 1.6% | MEM+ |
| quad/dsg/equi-exp/b0/d3/L16 | 61.8 MiB | 45.8 MiB | 0.741 | 2.1% / 2.5% | MEM- |
| quad/dsg/equi-exp/b0/d5/L12 | 24.4 MiB | 19.9 MiB | 0.815 | 2.7% / 2.8% | MEM- |
| quad/dsg/equi-exp/b0/d7/L10 | 37.9 MiB | 29.3 MiB | 0.774 | 4.2% / 4.1% | MEM- |
| quad/dsg/equi-exp/b0/d10/L7 | 37.1 MiB | 28.4 MiB | 0.764 | 2.8% / 6.1% | MEM- |
| quad/dsg/equi-exp/b1/d15/L7 | 232.2 MiB | 50.7 MiB | 0.218 | 2.1% / 0.2% | MEM- |
| quad/dsg/equi-exp/b1/d20/L6 | 331.2 MiB | 81.1 MiB | 0.245 | 2.2% / 0.3% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 24.3 MiB | 19.5 MiB | 0.803 | 1.6% / 1.8% | MEM- |
| quad/dsg/cc-uq/b0/d7/L10 | 37.5 MiB | 29.4 MiB | 0.785 | 3.1% / 2.5% | MEM- |
| quad/dsg/cc-uq/b0/d10/L7 | 37.6 MiB | 28.2 MiB | 0.751 | 1.8% / 6.5% | MEM- |
| interp/sg/cc/b0/d2/L12/p64 | 14.9 MiB | 15.0 MiB | 1.010 | 3.0% / 3.6% | ~ |
| interp/sg/cc/b0/d3/L9/p64 | 12.1 MiB | 12.9 MiB | 1.061 | 2.3% / 2.3% | MEM+ |
| interp/sg/cc/b0/d5/L6/p64 | 12.1 MiB | 12.8 MiB | 1.061 | 1.6% / 2.3% | MEM+ |
| interp/sg/cc/b0/d7/L4/p16 | 13.1 MiB | 12.9 MiB | 0.981 | 2.1% / 1.2% | ~ |
| interp/sg/cc/b0/d10/L2/p8 | 24.1 MiB | 12.8 MiB | 0.532 | 3.1% / 1.9% | MEM- |
| interp/sg/cheb1/b0/d3/L6/p64 | 11.9 MiB | 12.8 MiB | 1.079 | 1.4% / 0.9% | MEM+ |
| interp/sg/cheb1/b0/d5/L4/p64 | 11.9 MiB | 12.8 MiB | 1.072 | 1.9% / 0.9% | MEM+ |
| interp/sg/equi/b0/d3/L5/p64 | 11.8 MiB | 12.8 MiB | 1.086 | 2.5% / 2.8% | MEM+ |
| interplin/sg/equi/b1/d2/L16/p16384 | 19.4 MiB | 21.9 MiB | 1.134 | 2.5% / 7.2% | MEM+ |
| interplin/sg/equi/b1/d5/L8/p1024 | 13.0 MiB | 13.5 MiB | 1.042 | 2.1% / 2.7% | MEM+ |
| interplin/sg/equi/b1/d8/L5/p256 | 12.8 MiB | 13.4 MiB | 1.050 | 2.3% / 1.3% | MEM+ |
| interplin/sg/equi/b1/d10/L5/p32 | 13.8 MiB | 13.2 MiB | 0.961 | 6.4% / 1.5% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 16.1 MiB | 13.8 MiB | 0.859 | 2.4% / 2.2% | MEM- |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 17.7 MiB | 14.9 MiB | 0.842 | 2.2% / 1.5% | MEM- |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.6 MiB | 13.5 MiB | 1.067 | 3.3% / 3.1% | MEM+ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.3 MiB | 13.3 MiB | 1.080 | 3.8% / 0.4% | MEM+ |
| interp/dsg/cc/b0/d2/L12/p64 | (not in A) | 16.0 MiB | - | - | new case |
| interp/dsg/cc/b0/d3/L9/p64 | (not in A) | 13.1 MiB | - | - | new case |
| interp/dsg/cc/b0/d5/L6/p64 | (not in A) | 12.9 MiB | - | - | new case |
| interp/dsg/cc/b0/d7/L4/p16 | (not in A) | 13.0 MiB | - | - | new case |
| interp/dsg/cc/b0/d10/L2/p8 | (not in A) | 12.9 MiB | - | - | new case |
| interp/dsg/equi/b0/d3/L5/p64 | (not in A) | 12.9 MiB | - | - | new case |
| interplin/dsg/equi/b1/d2/L16/p16384 | (not in A) | 19.4 MiB | - | - | new case |
| interplin/dsg/equi/b1/d5/L8/p1024 | (not in A) | 13.5 MiB | - | - | new case |
| interplin/dsg/equi/b1/d8/L5/p256 | (not in A) | 13.4 MiB | - | - | new case |
| interplin/dsg/equi/b1/d10/L5/p32 | (not in A) | 16.5 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | (not in A) | 13.5 MiB | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | (not in A) | 13.7 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | (not in A) | 13.6 MiB | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | (not in A) | 13.8 MiB | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | (not in A) | 13.2 MiB | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | (not in A) | 13.2 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | (not in A) | 12.8 MiB | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | (not in A) | 12.8 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | (not in A) | 12.9 MiB | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | (not in A) | 12.8 MiB | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | (not in A) | 13.1 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | (not in A) | 12.9 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | (not in A) | 12.8 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | (not in A) | 13.9 MiB | - | - | new case |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | (not in A) | 16.1 MiB | - | - | new case |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | (not in A) | 13.8 MiB | - | - | new case |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | (not in A) | 14.0 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | (not in A) | 13.3 MiB | - | - | new case |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | (not in A) | 13.5 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | (not in A) | 13.2 MiB | - | - | new case |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | (not in A) | 14.2 MiB | - | - | new case |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | (not in A) | 21.3 MiB | - | - | new case |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | (not in A) | 14.1 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | (not in A) | 14.2 MiB | - | - | new case |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | (not in A) | 60.1 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | (not in A) | 35.3 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | (not in A) | 35.3 MiB | - | - | new case |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | (not in A) | 22.2 MiB | - | - | new case |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | (not in A) | 46.5 MiB | - | - | new case |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | (not in A) | 38.5 MiB | - | - | new case |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | (not in A) | 14.4 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | (not in A) | 194.2 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | (not in A) | 31.1 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | (not in A) | 41.8 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | (not in A) | 12.9 MiB | - | - | new case |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | (not in A) | 14.4 MiB | - | - | new case |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | (not in A) | 204.5 MiB | - | - | new case |

Peak memory (common cases): geomean B/A = 0.720; largest B/A: `interplin/sg/equi/b1/d2/L16/p16384` 19.4 MiB -> 21.9 MiB (1.134x); 11 MEM+, 23 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.3 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.1%, 0.1%, 0.1%
Round durations (s): 264, 266, 264, 265, 264 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 1323s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
