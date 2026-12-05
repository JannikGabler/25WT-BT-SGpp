# WP-116 storage-order A/B (order_proto, 16 t, 5 rounds x (1 warm-up + 3 samples), snapshot WP-116-base)

ratio = time(order) / time(given), geometric mean of per-round ratios (> 1: slower than today's order); CI 95 % t over rounds.

| case | order | operator median | ratio | 95% CI | assign median | permute | result bits = given |
|---|---|---|---|---|---|---|---|
| interp/dsg/cc/b0/d2/L12/p64 | given | 51.304 ms | 1.000 | [1.000, 1.000] | 0.128 ms | 0.003 ms | yes |
| interp/dsg/cc/b0/d2/L12/p64 | lf | 51.040 ms | 0.988 | [0.791, 1.234] | 0.132 ms | 0.003 ms | NO |
| interp/dsg/cc/b0/d2/L12/p64 | lfc | 51.085 ms | 0.943 | [0.826, 1.077] | 0.130 ms | 0.003 ms | NO |
| interp/dsg/cc/b0/d2/L12/p64 | colex | 51.124 ms | 0.941 | [0.820, 1.080] | 0.129 ms | 0.003 ms | NO |
| interp/dsg/cc/b0/d2/L12/p64 | rand | 51.021 ms | 1.002 | [0.802, 1.253] | 0.129 ms | 0.003 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | given | 172.258 ms | 1.000 | [1.000, 1.000] | 0.046 ms | 0.011 ms | yes |
| interp/dsg/cc/b0/d5/L6/p64 | lf | 173.206 ms | 1.004 | [1.000, 1.009] | 0.046 ms | 0.010 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | lfc | 172.003 ms | 1.001 | [0.991, 1.011] | 0.047 ms | 0.010 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | colex | 172.453 ms | 1.002 | [0.992, 1.012] | 0.046 ms | 0.010 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | rand | 172.256 ms | 1.002 | [0.992, 1.011] | 0.046 ms | 0.011 ms | NO |
| interp/sg/cc/b0/d2/L12/p64 | given | 82.694 ms | 1.000 | [1.000, 1.000] | 0.290 ms | 0.003 ms | yes |
| interp/sg/cc/b0/d2/L12/p64 | lf | 82.669 ms | 0.999 | [0.991, 1.006] | 0.309 ms | 0.003 ms | yes |
| interp/sg/cc/b0/d2/L12/p64 | lfc | 83.045 ms | 1.004 | [0.994, 1.014] | 0.292 ms | 0.003 ms | yes |
| interp/sg/cc/b0/d2/L12/p64 | colex | 82.996 ms | 1.002 | [0.997, 1.008] | 0.291 ms | 0.003 ms | yes |
| interp/sg/cc/b0/d2/L12/p64 | rand | 82.654 ms | 0.999 | [0.991, 1.007] | 0.289 ms | 0.003 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | given | 1113.309 ms | 1.000 | [1.000, 1.000] | 0.048 ms | 0.010 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | lf | 1116.730 ms | 1.002 | [0.998, 1.006] | 0.046 ms | 0.011 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | lfc | 1115.077 ms | 1.000 | [0.995, 1.006] | 0.048 ms | 0.010 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | colex | 1115.318 ms | 1.001 | [0.994, 1.007] | 0.048 ms | 0.010 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | rand | 1115.129 ms | 1.001 | [0.994, 1.007] | 0.047 ms | 0.014 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | given | 120.908 ms | 1.000 | [1.000, 1.000] | 0.086 ms | 0.019 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | lf | 121.951 ms | 1.018 | [0.979, 1.057] | 0.078 ms | 0.020 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | lfc | 120.836 ms | 0.997 | [0.978, 1.016] | 0.080 ms | 0.020 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | colex | 121.444 ms | 1.002 | [0.976, 1.028] | 0.084 ms | 0.021 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | rand | 121.266 ms | 0.998 | [0.985, 1.011] | 0.081 ms | 0.022 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | given | 1789.454 ms | 1.000 | [1.000, 1.000] | 0.250 ms | 0.056 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | lf | 1796.401 ms | 1.007 | [0.990, 1.024] | 0.235 ms | 0.068 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | lfc | 1788.933 ms | 1.011 | [0.969, 1.055] | 0.235 ms | 0.073 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | colex | 1788.983 ms | 1.008 | [0.973, 1.044] | 0.245 ms | 0.077 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | rand | 1814.263 ms | 1.011 ** | [1.006, 1.016] | 0.242 ms | 0.156 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | given | 98.999 ms | 1.000 | [1.000, 1.000] | 1.643 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | lf | 101.129 ms | 1.026 ** | [1.012, 1.039] | 1.111 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | lfc | 100.639 ms | 1.017 | [0.997, 1.038] | 1.216 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | colex | 99.293 ms | 1.006 | [0.991, 1.022] | 1.237 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | rand | 100.046 ms | 1.013 ** | [1.001, 1.026] | 1.243 ms | 0.003 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | given | 12.441 ms | 1.000 | [1.000, 1.000] | 0.171 ms | 0.120 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | lf | 12.441 ms | 0.999 | [0.997, 1.002] | 0.159 ms | 0.133 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | lfc | 12.463 ms | 1.001 | [0.997, 1.006] | 0.156 ms | 0.130 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | colex | 12.439 ms | 0.999 | [0.995, 1.002] | 0.171 ms | 0.121 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | rand | 12.476 ms | 1.002 | [0.999, 1.005] | 0.169 ms | 0.173 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | given | 319.359 ms | 1.000 | [1.000, 1.000] | 0.094 ms | 0.058 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | lf | 319.102 ms | 1.001 | [0.995, 1.007] | 0.084 ms | 0.064 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | lfc | 319.151 ms | 0.999 | [0.997, 1.000] | 0.084 ms | 0.060 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | colex | 319.074 ms | 1.002 | [0.991, 1.014] | 0.093 ms | 0.058 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | rand | 319.295 ms | 1.000 | [0.999, 1.001] | 0.095 ms | 0.077 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | given | 17.134 ms | 1.000 | [1.000, 1.000] | 0.034 ms | 0.014 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | lf | 17.132 ms | 0.998 | [0.991, 1.004] | 0.035 ms | 0.019 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | lfc | 17.094 ms | 0.999 | [0.991, 1.008] | 0.036 ms | 0.016 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | colex | 17.091 ms | 0.997 | [0.989, 1.004] | 0.036 ms | 0.016 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | rand | 17.059 ms | 0.995 | [0.989, 1.001] | 0.034 ms | 0.018 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | given | 79.447 ms | 1.000 | [1.000, 1.000] | 0.101 ms | 0.013 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | lf | 79.295 ms | 1.004 | [0.977, 1.031] | 0.109 ms | 0.015 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | lfc | 79.628 ms | 1.003 | [0.995, 1.012] | 0.108 ms | 0.014 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | colex | 79.563 ms | 1.001 | [0.992, 1.010] | 0.094 ms | 0.014 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | rand | 79.579 ms | 1.001 | [0.994, 1.009] | 0.109 ms | 0.021 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | given | 1135.747 ms | 1.000 | [1.000, 1.000] | 0.202 ms | 0.286 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | lf | 1133.808 ms | 0.997 | [0.993, 1.002] | 0.179 ms | 0.284 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | lfc | 1136.902 ms | 1.001 | [0.994, 1.009] | 0.655 ms | 0.475 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | colex | 1137.609 ms | 1.002 | [0.994, 1.010] | 0.226 ms | 0.473 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | rand | 1138.474 ms | 1.001 | [0.997, 1.006] | 0.812 ms | 0.970 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | given | 1145.726 ms | 1.000 | [1.000, 1.000] | 2.760 ms | 4.256 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | lf | 1144.759 ms | 0.999 | [0.991, 1.006] | 2.755 ms | 4.268 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | lfc | 1163.659 ms | 1.014 ** | [1.007, 1.021] | 9.148 ms | 12.720 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | colex | 1163.986 ms | 1.014 ** | [1.008, 1.020] | 3.358 ms | 12.645 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | rand | 1170.796 ms | 1.020 ** | [1.014, 1.027] | 9.209 ms | 18.413 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | given | 1106.333 ms | 1.000 | [1.000, 1.000] | 4.772 ms | 7.388 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | lf | 1109.816 ms | 1.003 ** | [1.002, 1.005] | 4.731 ms | 7.446 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | lfc | 1146.065 ms | 1.036 ** | [1.035, 1.037] | 4.271 ms | 22.298 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | colex | 1144.571 ms | 1.035 ** | [1.033, 1.037] | 4.400 ms | 22.247 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | rand | 1161.149 ms | 1.050 ** | [1.049, 1.051] | 4.548 ms | 25.383 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | given | 1264.896 ms | 1.000 | [1.000, 1.000] | 0.050 ms | 0.023 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | lf | 1265.586 ms | 1.003 | [0.995, 1.011] | 0.056 ms | 0.029 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | lfc | 1254.540 ms | 0.995 | [0.986, 1.004] | 0.048 ms | 0.025 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | colex | 1254.198 ms | 0.995 | [0.984, 1.006] | 0.048 ms | 0.023 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | rand | 1253.817 ms | 0.991 ** | [0.990, 0.993] | 0.054 ms | 0.051 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | given | 355.588 ms | 1.000 | [1.000, 1.000] | 45.039 ms | 0.003 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | lf | 369.589 ms | 1.030 | [0.954, 1.111] | 43.663 ms | 0.003 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | lfc | 361.673 ms | 1.013 | [0.953, 1.077] | 43.867 ms | 0.003 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | colex | 370.137 ms | 1.027 | [0.972, 1.084] | 45.012 ms | 0.003 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | rand | 358.654 ms | 1.009 | [0.931, 1.094] | 48.590 ms | 0.004 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | given | 242.884 ms | 1.000 | [1.000, 1.000] | 0.135 ms | 0.037 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | lf | 242.646 ms | 0.999 | [0.997, 1.000] | 0.093 ms | 0.036 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | lfc | 243.002 ms | 1.001 | [0.999, 1.002] | 0.120 ms | 0.043 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | colex | 242.939 ms | 1.001 | [1.000, 1.001] | 0.122 ms | 0.042 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | rand | 243.006 ms | 1.000 | [0.999, 1.002] | 0.123 ms | 0.052 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | given | 480.804 ms | 1.000 | [1.000, 1.000] | 3.105 ms | 3.816 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | lf | 480.820 ms | 1.000 | [0.999, 1.001] | 3.119 ms | 3.814 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | lfc | 481.783 ms | 1.002 ** | [1.001, 1.004] | 3.315 ms | 4.140 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | colex | 481.454 ms | 1.001 ** | [1.000, 1.002] | 3.314 ms | 4.156 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | rand | 481.845 ms | 1.002 ** | [1.001, 1.004] | 2.984 ms | 9.220 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | given | 205.470 ms | 1.000 | [1.000, 1.000] | 4.044 ms | 4.905 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | lf | 205.462 ms | 1.000 | [0.999, 1.002] | 4.085 ms | 4.885 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | lfc | 206.309 ms | 1.004 ** | [1.002, 1.006] | 4.242 ms | 5.307 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | colex | 206.399 ms | 1.004 ** | [1.001, 1.006] | 4.211 ms | 5.399 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | rand | 205.999 ms | 1.004 ** | [1.001, 1.007] | 3.854 ms | 10.045 ms | yes |
