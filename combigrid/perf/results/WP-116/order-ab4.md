# WP-116 storage-order A/B (order_proto, 16 t, 5 rounds x (1 warm-up + 3 samples), snapshot WP-116-base)

ratio = time(order) / time(given), geometric mean of per-round ratios (> 1: slower than today's order); CI 95 % t over rounds.

| case | order | operator median | ratio | 95% CI | assign median | permute | order (sort, serial) | result bits = given |
|---|---|---|---|---|---|---|---|---|
| interp/dsg/cc/b0/d5/L6/p64 | given | 172.100 ms | 1.000 | [1.000, 1.000] | 0.046 ms | 0.008 ms | 0.003 ms | yes |
| interp/dsg/cc/b0/d5/L6/p64 | exfs | 172.454 ms | 1.002 | [0.998, 1.005] | 0.046 ms | 0.008 ms | 0.154 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | exfl | 172.697 ms | 1.008 | [0.994, 1.022] | 0.047 ms | 0.009 ms | 0.151 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | lex | 172.435 ms | 1.006 | [0.990, 1.022] | 0.046 ms | 0.009 ms | 0.043 ms | NO |
| interplin/dsg/equi/b1/d5/L8/p1024 | given | 120.916 ms | 1.000 | [1.000, 1.000] | 0.086 ms | 0.018 ms | 0.004 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | exfs | 120.995 ms | 1.000 | [0.998, 1.003] | 0.079 ms | 0.020 ms | 0.431 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | exfl | 121.537 ms | 1.007 | [0.996, 1.018] | 0.075 ms | 0.018 ms | 0.492 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | lex | 121.813 ms | 1.052 | [0.919, 1.206] | 0.080 ms | 0.019 ms | 0.123 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | given | 1788.221 ms | 1.000 | [1.000, 1.000] | 0.255 ms | 0.054 ms | 0.007 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | exfs | 1794.760 ms | 1.006 | [0.999, 1.014] | 0.231 ms | 0.056 ms | 1.248 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | exfl | 1787.157 ms | 0.999 | [0.998, 1.001] | 0.234 ms | 0.056 ms | 1.254 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | lex | 1782.416 ms | 0.998 | [0.993, 1.003] | 0.246 ms | 0.055 ms | 0.313 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | given | 100.838 ms | 1.000 | [1.000, 1.000] | 1.300 ms | 0.003 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | exfs | 101.853 ms | 1.004 | [0.982, 1.026] | 1.206 ms | 0.003 ms | 0.011 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | exfl | 101.126 ms | 1.000 | [0.974, 1.027] | 1.207 ms | 0.002 ms | 0.011 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | lex | 101.324 ms | 1.002 | [0.971, 1.033] | 1.429 ms | 0.003 ms | 0.007 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | given | 154.861 ms | 1.000 | [1.000, 1.000] | 0.217 ms | 0.288 ms | 0.011 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | exfs | 154.886 ms | 0.999 | [0.996, 1.002] | 0.169 ms | 0.450 ms | 8.562 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | exfl | 154.723 ms | 0.998 | [0.994, 1.002] | 0.153 ms | 0.445 ms | 8.498 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | lex | 154.767 ms | 0.998 | [0.994, 1.002] | 0.213 ms | 0.458 ms | 4.049 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | given | 12.452 ms | 1.000 | [1.000, 1.000] | 0.173 ms | 0.118 ms | 0.006 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | exfs | 12.433 ms | 0.999 | [0.996, 1.002] | 0.157 ms | 0.157 ms | 2.128 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | exfl | 12.406 ms | 0.997 | [0.992, 1.002] | 0.156 ms | 0.157 ms | 2.167 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | lex | 12.413 ms | 0.997 | [0.992, 1.002] | 0.175 ms | 0.154 ms | 0.944 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | given | 17.289 ms | 1.000 | [1.000, 1.000] | 0.543 ms | 0.175 ms | 0.005 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | exfs | 17.296 ms | 1.000 | [0.996, 1.004] | 0.509 ms | 0.244 ms | 2.919 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | exfl | 17.231 ms | 0.996 ** | [0.993, 0.999] | 0.509 ms | 0.251 ms | 2.988 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | lex | 17.246 ms | 0.997 | [0.994, 1.001] | 0.532 ms | 0.238 ms | 1.405 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | given | 80.429 ms | 1.000 | [1.000, 1.000] | 0.110 ms | 0.013 ms | 0.007 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | exfs | 80.157 ms | 1.000 | [0.994, 1.006] | 0.100 ms | 0.012 ms | 0.352 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | exfl | 80.772 ms | 1.003 | [0.998, 1.009] | 0.094 ms | 0.014 ms | 0.296 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | lex | 80.510 ms | 1.000 | [0.996, 1.003] | 0.105 ms | 0.013 ms | 0.091 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | given | 1138.153 ms | 1.000 | [1.000, 1.000] | 0.189 ms | 0.281 ms | 0.018 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | exfs | 1135.983 ms | 0.997 | [0.992, 1.002] | 0.181 ms | 0.240 ms | 11.940 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | exfl | 1139.028 ms | 1.000 | [0.994, 1.005] | 0.481 ms | 0.272 ms | 8.510 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | lex | 1138.859 ms | 0.999 | [0.994, 1.004] | 0.706 ms | 0.271 ms | 2.028 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | given | 1144.878 ms | 1.000 | [1.000, 1.000] | 2.523 ms | 4.242 ms | 0.131 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | exfs | 1144.841 ms | 1.000 | [0.997, 1.002] | 3.265 ms | 4.111 ms | 59.185 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | exfl | 1142.005 ms | 0.998 ** | [0.996, 0.999] | 3.690 ms | 4.115 ms | 75.637 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | lex | 1142.527 ms | 0.998 ** | [0.996, 1.000] | 3.178 ms | 4.107 ms | 20.119 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | given | 1097.503 ms | 1.000 | [1.000, 1.000] | 4.613 ms | 7.663 ms | 0.214 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | exfs | 1094.873 ms | 0.998 ** | [0.997, 1.000] | 4.277 ms | 7.293 ms | 89.266 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | exfl | 1090.605 ms | 0.994 ** | [0.991, 0.997] | 4.238 ms | 7.306 ms | 206.660 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | lex | 1089.541 ms | 0.994 ** | [0.991, 0.997] | 4.249 ms | 7.537 ms | 32.682 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | given | 237.899 ms | 1.000 | [1.000, 1.000] | 0.529 ms | 0.329 ms | 0.012 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | exfs | 237.681 ms | 0.999 | [0.998, 1.000] | 0.514 ms | 0.308 ms | 10.436 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | exfl | 237.924 ms | 1.000 | [0.999, 1.001] | 0.520 ms | 0.293 ms | 10.543 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | lex | 237.945 ms | 1.000 | [0.999, 1.001] | 0.535 ms | 0.332 ms | 2.250 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | given | 480.568 ms | 1.000 | [1.000, 1.000] | 3.092 ms | 3.813 ms | 0.036 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | exfs | 481.020 ms | 1.001 ** | [1.000, 1.001] | 3.270 ms | 3.409 ms | 18.894 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | exfl | 480.842 ms | 1.001 | [1.000, 1.001] | 3.345 ms | 3.422 ms | 41.580 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | lex | 480.472 ms | 1.000 | [0.999, 1.001] | 2.951 ms | 3.701 ms | 7.302 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | given | 202.523 ms | 1.000 | [1.000, 1.000] | 4.043 ms | 4.904 ms | 0.034 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | exfs | 203.440 ms | 1.004 | [0.993, 1.016] | 4.190 ms | 4.506 ms | 21.379 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | exfl | 203.285 ms | 1.001 | [0.993, 1.009] | 4.263 ms | 4.520 ms | 43.245 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | lex | 203.070 ms | 1.002 | [0.998, 1.005] | 3.918 ms | 4.626 ms | 8.704 ms | yes |
