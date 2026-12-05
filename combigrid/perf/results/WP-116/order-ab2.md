# WP-116 storage-order A/B (order_proto, 16 t, 5 rounds x (1 warm-up + 3 samples), snapshot WP-116-base)

ratio = time(order) / time(given), geometric mean of per-round ratios (> 1: slower than today's order); CI 95 % t over rounds.

| case | order | operator median | ratio | 95% CI | assign median | permute | result bits = given |
|---|---|---|---|---|---|---|---|
| interplin/sg/equi/b1/d2/L16/p16384 | given | 100.557 ms | 1.000 | [1.000, 1.000] | 1.197 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | sumlex | 100.692 ms | 1.356 | [0.579, 3.179] | 1.385 ms | 0.002 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | sumcolex | 100.957 ms | 1.209 | [0.714, 2.045] | 1.156 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | colex | 101.696 ms | 1.155 | [0.787, 1.695] | 1.365 ms | 0.003 ms | yes |
| interplin/sg/equi/b1/d2/L16/p16384 | lf | 101.513 ms | 1.187 | [0.783, 1.801] | 1.709 ms | 0.003 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | given | 157.220 ms | 1.000 | [1.000, 1.000] | 0.214 ms | 0.308 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | sumlex | 157.191 ms | 1.000 | [0.988, 1.013] | 0.185 ms | 0.451 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | sumcolex | 157.657 ms | 1.000 | [0.992, 1.008] | 0.198 ms | 0.358 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | colex | 156.719 ms | 0.995 | [0.987, 1.004] | 0.216 ms | 0.303 ms | yes |
| mivec/dsg/cc-exp/b1/d10/S12/n1000 | lf | 157.108 ms | 0.997 | [0.988, 1.005] | 0.172 ms | 0.328 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | given | 12.435 ms | 1.000 | [1.000, 1.000] | 0.175 ms | 0.126 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | sumlex | 12.418 ms | 1.001 | [0.990, 1.013] | 0.168 ms | 0.157 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | sumcolex | 12.428 ms | 0.999 | [0.996, 1.002] | 0.168 ms | 0.139 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | colex | 12.422 ms | 0.999 | [0.996, 1.002] | 0.176 ms | 0.124 ms | yes |
| mivec/dsg/cc-exp/b1/d15/S10/n300 | lf | 12.407 ms | 1.001 | [0.990, 1.012] | 0.177 ms | 0.139 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | given | 17.456 ms | 1.000 | [1.000, 1.000] | 0.548 ms | 0.179 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | sumlex | 17.464 ms | 1.001 | [0.997, 1.004] | 0.528 ms | 0.238 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | sumcolex | 17.481 ms | 1.001 | [0.998, 1.004] | 0.540 ms | 0.217 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | colex | 17.511 ms | 1.006 | [0.995, 1.017] | 0.536 ms | 0.179 ms | yes |
| mivec/dsg/cc-exp/b1/d20/S10/n300 | lf | 17.481 ms | 1.000 | [0.999, 1.002] | 0.529 ms | 0.192 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | given | 319.058 ms | 1.000 | [1.000, 1.000] | 0.093 ms | 0.059 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | sumlex | 319.188 ms | 1.001 | [0.999, 1.002] | 0.089 ms | 0.067 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | sumcolex | 319.199 ms | 1.001 | [1.000, 1.001] | 0.089 ms | 0.064 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | colex | 319.105 ms | 1.000 | [0.999, 1.001] | 0.094 ms | 0.060 ms | yes |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | lf | 319.454 ms | 1.001 | [1.000, 1.003] | 0.084 ms | 0.067 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | given | 17.092 ms | 1.000 | [1.000, 1.000] | 0.036 ms | 0.016 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | sumlex | 17.063 ms | 0.999 | [0.995, 1.002] | 0.036 ms | 0.017 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | sumcolex | 17.059 ms | 0.998 | [0.995, 1.002] | 0.037 ms | 0.017 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | colex | 17.138 ms | 1.005 | [0.994, 1.016] | 0.036 ms | 0.016 ms | yes |
| mivec/sg/cc-exp/b1/d15/S10/n300 | lf | 17.064 ms | 0.997 | [0.994, 1.000] | 0.036 ms | 0.019 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | given | 1134.673 ms | 1.000 | [1.000, 1.000] | 0.204 ms | 0.309 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | sumlex | 1134.978 ms | 1.001 | [0.998, 1.004] | 0.201 ms | 0.287 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | sumcolex | 1137.241 ms | 1.002 ** | [1.001, 1.003] | 0.583 ms | 0.363 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | colex | 1137.468 ms | 1.003 | [0.999, 1.008] | 0.219 ms | 0.472 ms | yes |
| quad/dsg/equi-exp/b0/d7/L10 | lf | 1135.118 ms | 1.000 | [0.999, 1.002] | 0.178 ms | 0.314 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | given | 1144.703 ms | 1.000 | [1.000, 1.000] | 2.659 ms | 4.228 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | sumlex | 1144.818 ms | 0.999 | [0.998, 1.001] | 3.283 ms | 4.034 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | sumcolex | 1166.643 ms | 1.018 ** | [1.017, 1.020] | 3.333 ms | 12.277 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | colex | 1164.836 ms | 1.016 ** | [1.014, 1.018] | 3.350 ms | 12.920 ms | yes |
| quad/dsg/equi-exp/b1/d15/L7 | lf | 1146.410 ms | 1.001 | [0.999, 1.003] | 2.508 ms | 4.261 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | given | 1108.035 ms | 1.000 | [1.000, 1.000] | 4.666 ms | 7.376 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | sumlex | 1106.936 ms | 1.000 | [0.997, 1.002] | 4.352 ms | 7.179 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | sumcolex | 1153.584 ms | 1.041 ** | [1.040, 1.042] | 4.372 ms | 21.845 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | colex | 1145.005 ms | 1.033 ** | [1.032, 1.034] | 4.330 ms | 22.365 ms | yes |
| quad/dsg/equi-exp/b1/d20/L6 | lf | 1110.368 ms | 1.003 | [1.000, 1.005] | 4.730 ms | 7.447 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | given | 241.909 ms | 1.000 | [1.000, 1.000] | 0.534 ms | 0.335 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | sumlex | 242.213 ms | 1.001 | [1.000, 1.003] | 0.528 ms | 0.333 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | sumcolex | 242.722 ms | 1.004 ** | [1.002, 1.006] | 0.545 ms | 0.495 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | colex | 242.614 ms | 1.003 ** | [1.002, 1.004] | 0.537 ms | 0.563 ms | yes |
| quad/sg/equi-exp/b1/d10/L7 | lf | 241.890 ms | 1.000 | [0.998, 1.002] | 0.580 ms | 0.352 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | given | 480.805 ms | 1.000 | [1.000, 1.000] | 3.095 ms | 3.803 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | sumlex | 480.899 ms | 1.002 | [0.996, 1.009] | 2.986 ms | 3.657 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | sumcolex | 481.421 ms | 1.001 ** | [1.000, 1.002] | 3.296 ms | 4.130 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | colex | 481.389 ms | 1.001 ** | [1.001, 1.002] | 3.291 ms | 4.215 ms | yes |
| quad/sg/equi-exp/b1/d15/L6 | lf | 480.752 ms | 1.000 | [0.999, 1.001] | 3.131 ms | 3.825 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | given | 205.894 ms | 1.000 | [1.000, 1.000] | 4.055 ms | 4.909 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | sumlex | 206.071 ms | 1.005 | [0.995, 1.015] | 4.150 ms | 4.572 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | sumcolex | 206.167 ms | 1.002 | [0.998, 1.006] | 4.218 ms | 5.331 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | colex | 206.074 ms | 1.003 | [0.999, 1.007] | 4.192 ms | 5.272 ms | yes |
| quad/sg/equi-exp/b1/d20/L5 | lf | 206.125 ms | 1.001 | [0.997, 1.005] | 4.061 ms | 4.943 ms | yes |
