# WP-116 storage-order A/B (order_proto, 16 t, 5 rounds x (1 warm-up + 3 samples), snapshot WP-116-base)

ratio = time(order) / time(given), geometric mean of per-round ratios (> 1: slower than today's order); CI 95 % t over rounds.

| case | order | operator median | ratio | 95% CI | assign median | permute | order (sort, serial) | result bits = given |
|---|---|---|---|---|---|---|---|---|
| interp/dsg/cc/b0/d2/L12/p64 | given | 51.160 ms | 1.000 | [1.000, 1.000] | 0.129 ms | 0.003 ms | 0.002 ms | yes |
| interp/dsg/cc/b0/d2/L12/p64 | lfs | 51.868 ms | 0.997 | [0.866, 1.148] | 0.130 ms | 0.003 ms | 0.018 ms | NO |
| interp/dsg/cc/b0/d2/L12/p64 | exfs | 51.223 ms | 1.101 | [0.760, 1.594] | 0.130 ms | 0.003 ms | 0.018 ms | NO |
| interp/dsg/cc/b0/d2/L12/p64 | exs | 51.132 ms | 0.966 | [0.864, 1.081] | 0.129 ms | 0.003 ms | 0.019 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | given | 172.065 ms | 1.000 | [1.000, 1.000] | 0.045 ms | 0.010 ms | 0.003 ms | yes |
| interp/dsg/cc/b0/d5/L6/p64 | lfs | 174.296 ms | 1.009 | [0.998, 1.020] | 0.047 ms | 0.010 ms | 0.124 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | exfs | 173.096 ms | 1.009 | [0.997, 1.022] | 0.047 ms | 0.011 ms | 0.126 ms | NO |
| interp/dsg/cc/b0/d5/L6/p64 | exs | 172.671 ms | 1.004 | [1.000, 1.009] | 0.047 ms | 0.010 ms | 0.131 ms | NO |
| interp/sg/cc/b0/d2/L12/p64 | given | 83.020 ms | 1.000 | [1.000, 1.000] | 0.292 ms | 0.003 ms | 0.002 ms | yes |
| interp/sg/cc/b0/d2/L12/p64 | lfs | 82.662 ms | 0.923 | [0.749, 1.136] | 0.293 ms | 0.002 ms | 0.008 ms | yes |
| interp/sg/cc/b0/d2/L12/p64 | exfs | 82.785 ms | 0.926 | [0.746, 1.148] | 0.291 ms | 0.003 ms | 0.007 ms | yes |
| interp/sg/cc/b0/d2/L12/p64 | exs | 82.507 ms | 0.922 | [0.742, 1.144] | 0.295 ms | 0.003 ms | 0.009 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | given | 1113.967 ms | 1.000 | [1.000, 1.000] | 0.048 ms | 0.010 ms | 0.003 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | lfs | 1116.450 ms | 1.001 | [0.997, 1.005] | 0.045 ms | 0.008 ms | 0.118 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | exfs | 1115.200 ms | 1.002 | [0.995, 1.008] | 0.048 ms | 0.010 ms | 0.116 ms | yes |
| interp/sg/cc/b0/d5/L6/p64 | exs | 1112.230 ms | 1.001 | [0.997, 1.004] | 0.047 ms | 0.009 ms | 0.122 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | given | 120.694 ms | 1.000 | [1.000, 1.000] | 0.086 ms | 0.020 ms | 0.006 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | lfs | 121.546 ms | 0.998 | [0.974, 1.022] | 0.078 ms | 0.018 ms | 0.335 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | exfs | 121.762 ms | 0.997 | [0.977, 1.018] | 0.081 ms | 0.020 ms | 0.345 ms | yes |
| interplin/dsg/equi/b1/d5/L8/p1024 | exs | 121.261 ms | 1.004 | [0.964, 1.047] | 0.077 ms | 0.020 ms | 0.412 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | given | 1791.223 ms | 1.000 | [1.000, 1.000] | 0.243 ms | 0.055 ms | 0.007 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | lfs | 1794.854 ms | 1.003 ** | [1.001, 1.006] | 0.234 ms | 0.057 ms | 0.978 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | exfs | 1795.720 ms | 1.003 ** | [1.002, 1.003] | 0.235 ms | 0.057 ms | 0.993 ms | yes |
| interplin/sg/equi/b1/d10/L5/p32 | exs | 1800.072 ms | 1.005 ** | [1.004, 1.006] | 0.231 ms | 0.056 ms | 1.066 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | given | 100.515 ms | 1.000 | [1.000, 1.000] | 1.632 ms | 0.003 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | lfs | 103.443 ms | 1.016 | [0.987, 1.047] | 1.384 ms | 0.003 ms | 0.010 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | exfs | 100.909 ms | 1.003 | [0.990, 1.016] | 1.345 ms | 0.003 ms | 0.009 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | exs | 101.710 ms | 1.011 ** | [1.003, 1.019] | 1.407 ms | 0.003 ms | 0.010 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | given | 157.113 ms | 1.000 | [1.000, 1.000] | 0.213 ms | 0.293 ms | 0.011 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | lfs | 156.938 ms | 0.998 | [0.996, 1.000] | 0.162 ms | 0.422 ms | 7.144 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | exfs | 157.038 ms | 1.000 | [0.998, 1.001] | 0.155 ms | 0.424 ms | 7.160 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | exs | 157.181 ms | 1.001 | [0.997, 1.006] | 0.153 ms | 0.423 ms | 7.054 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | given | 12.429 ms | 1.000 | [1.000, 1.000] | 0.175 ms | 0.120 ms | 0.006 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | lfs | 12.436 ms | 0.995 | [0.975, 1.015] | 0.156 ms | 0.150 ms | 1.768 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | exfs | 12.418 ms | 0.996 | [0.976, 1.016] | 0.158 ms | 0.152 ms | 1.785 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | exs | 12.527 ms | 1.002 | [0.986, 1.019] | 0.158 ms | 0.151 ms | 1.778 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | given | 17.485 ms | 1.000 | [1.000, 1.000] | 0.551 ms | 0.173 ms | 0.007 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | lfs | 17.433 ms | 0.998 ** | [0.996, 0.999] | 0.513 ms | 0.240 ms | 2.477 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | exfs | 17.454 ms | 0.998 ** | [0.996, 1.000] | 0.521 ms | 0.236 ms | 2.482 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | exs | 17.602 ms | 1.007 ** | [1.006, 1.008] | 0.529 ms | 0.242 ms | 2.461 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | given | 319.240 ms | 1.000 | [1.000, 1.000] | 0.095 ms | 0.058 ms | 0.005 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | lfs | 319.063 ms | 1.005 | [0.990, 1.020] | 0.084 ms | 0.063 ms | 1.041 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | exfs | 319.279 ms | 1.004 | [0.990, 1.018] | 0.085 ms | 0.063 ms | 1.036 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | exs | 319.360 ms | 1.000 | [0.994, 1.006] | 0.085 ms | 0.064 ms | 0.927 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | given | 17.059 ms | 1.000 | [1.000, 1.000] | 0.035 ms | 0.014 ms | 0.003 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | lfs | 17.063 ms | 1.002 | [0.997, 1.006] | 0.036 ms | 0.016 ms | 0.153 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | exfs | 17.056 ms | 1.000 | [0.998, 1.002] | 0.036 ms | 0.015 ms | 0.155 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | exs | 17.073 ms | 1.004 | [0.995, 1.014] | 0.035 ms | 0.014 ms | 0.146 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | given | 79.531 ms | 1.000 | [1.000, 1.000] | 0.112 ms | 0.015 ms | 0.006 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | lfs | 79.270 ms | 0.998 | [0.992, 1.003] | 0.205 ms | 0.015 ms | 0.241 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | exfs | 79.388 ms | 1.000 | [0.997, 1.003] | 0.102 ms | 0.015 ms | 0.252 ms | yes |
| quad/dsg/equi-exp/b0/d3/L16 | exs | 79.275 ms | 0.997 | [0.990, 1.004] | 0.108 ms | 0.014 ms | 0.220 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | given | 1135.856 ms | 1.000 | [1.000, 1.000] | 0.186 ms | 0.301 ms | 0.018 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | lfs | 1135.168 ms | 0.999 | [0.998, 1.001] | 0.156 ms | 0.284 ms | 8.143 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | exfs | 1135.119 ms | 0.998 | [0.994, 1.002] | 0.161 ms | 0.285 ms | 8.218 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | exs | 1133.271 ms | 0.997 | [0.992, 1.001] | 0.178 ms | 0.301 ms | 7.109 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | given | 1144.142 ms | 1.000 | [1.000, 1.000] | 2.678 ms | 4.217 ms | 0.128 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | lfs | 1144.918 ms | 1.001 | [0.999, 1.003] | 3.235 ms | 4.009 ms | 50.259 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | exfs | 1144.040 ms | 1.000 | [0.999, 1.001] | 3.212 ms | 4.062 ms | 50.609 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | exs | 1154.724 ms | 1.010 ** | [1.008, 1.011] | 3.401 ms | 5.309 ms | 80.003 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | given | 1107.110 ms | 1.000 | [1.000, 1.000] | 4.668 ms | 7.385 ms | 0.280 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | lfs | 1106.625 ms | 0.999 | [0.995, 1.002] | 4.406 ms | 6.964 ms | 78.707 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | exfs | 1105.912 ms | 1.001 | [0.992, 1.010] | 4.249 ms | 6.883 ms | 78.558 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | exs | 1127.799 ms | 1.018 ** | [1.015, 1.022] | 4.462 ms | 9.793 ms | 132.990 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | given | 1265.302 ms | 1.000 | [1.000, 1.000] | 0.050 ms | 0.022 ms | 0.004 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | lfs | 1265.535 ms | 1.001 | [1.000, 1.002] | 0.048 ms | 0.022 ms | 0.314 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | exfs | 1266.272 ms | 1.008 | [0.987, 1.030] | 0.049 ms | 0.022 ms | 0.321 ms | yes |
| quad/sg/cc-uq/b0/d10/L4 | exs | 1265.375 ms | 1.008 | [0.985, 1.031] | 0.049 ms | 0.022 ms | 0.329 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | given | 367.217 ms | 1.000 | [1.000, 1.000] | 44.947 ms | 0.003 ms | 0.005 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | lfs | 370.638 ms | 1.009 | [0.903, 1.128] | 45.034 ms | 0.003 ms | 0.018 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | exfs | 368.368 ms | 1.022 | [0.958, 1.090] | 39.679 ms | 0.003 ms | 0.016 ms | yes |
| quad/sg/cc-uq/b0/d2/L20 | exs | 370.328 ms | 1.024 | [0.952, 1.102] | 45.038 ms | 0.003 ms | 0.015 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | given | 242.771 ms | 1.000 | [1.000, 1.000] | 0.127 ms | 0.040 ms | 0.006 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | lfs | 242.832 ms | 1.001 | [0.999, 1.002] | 0.083 ms | 0.041 ms | 0.707 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | exfs | 242.727 ms | 1.001 | [0.997, 1.005] | 0.079 ms | 0.040 ms | 0.882 ms | yes |
| quad/sg/equi-exp/b0/d5/L10 | exs | 242.692 ms | 1.000 | [0.998, 1.001] | 0.084 ms | 0.041 ms | 0.804 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | given | 242.137 ms | 1.000 | [1.000, 1.000] | 0.537 ms | 0.335 ms | 0.013 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | lfs | 241.953 ms | 0.999 | [0.997, 1.001] | 0.527 ms | 0.336 ms | 7.928 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | exfs | 241.962 ms | 0.999 | [0.996, 1.001] | 0.522 ms | 0.337 ms | 7.976 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | exs | 242.190 ms | 1.000 | [0.999, 1.001] | 0.525 ms | 0.371 ms | 7.973 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | given | 480.567 ms | 1.000 | [1.000, 1.000] | 3.092 ms | 3.806 ms | 0.037 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | lfs | 480.456 ms | 0.993 | [0.975, 1.011] | 3.313 ms | 3.397 ms | 16.525 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | exfs | 480.490 ms | 0.993 | [0.976, 1.011] | 3.363 ms | 3.404 ms | 16.468 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | exs | 480.251 ms | 0.994 | [0.978, 1.009] | 3.418 ms | 3.487 ms | 24.339 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | given | 205.813 ms | 1.000 | [1.000, 1.000] | 4.056 ms | 4.915 ms | 0.035 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | lfs | 205.969 ms | 1.000 | [0.997, 1.003] | 4.240 ms | 4.438 ms | 18.908 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | exfs | 205.639 ms | 1.000 | [0.998, 1.001] | 4.272 ms | 4.446 ms | 18.987 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | exs | 205.503 ms | 1.009 | [0.981, 1.038] | 4.273 ms | 4.514 ms | 27.980 ms | yes |
