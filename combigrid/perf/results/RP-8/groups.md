| group | cases | baseline | rp-7 (direct A) | rp-8 (direct B) | rp-8 (cum. B) | baseline → rp-8 | direct A → rp-8 | d ≥ 7: baseline → rp-8 | peak RSS geomean baseline → rp-8 | direct A → rp-8 | share of rp-8 suite |
|---|---|---|---|---|---|---|---|---|---|---|---|
| quad/sg | 13 | 22.287 s | 8.032 s | 8.073 s | 8.061 s | 2.765x | 0.995x | 18.52 → 6.74 s (2.75x) | 0.558 | 0.975 | 22.8 % |
| quad/dsg | 9 | 26.715 s | 18.140 s | 17.050 s | 17.052 s | 1.567x | 1.064x | 26.11 → 16.56 s (1.58x) | 0.535 | 0.900 | 48.2 % |
| interp/sg | 8 | 6.604 s | 4.121 s | 4.071 s | 4.078 s | 1.620x | 1.012x | 3.71 → 2.59 s (1.44x) | 0.963 | 1.001 | 11.5 % |
| interp/dsg | 6 | 0.000 s | 0.828 s | 0.814 s | 0.813 s | – | 1.017x | – | – | 0.999 | 2.3 % |
| interplin/sg | 4 | 4.962 s | 3.477 s | 3.472 s | 3.469 s | 1.430x | 1.002x | 4.35 → 3.00 s (1.45x) | 1.031 | 0.985 | 9.8 % |
| interplin/dsg | 4 | 0.000 s | 0.780 s | 0.779 s | 0.778 s | – | 1.001x | – | – | 0.983 | 2.2 % |
| mivec | 4 | 9.274 s | 1.009 s | 1.091 s | 1.093 s | 8.483x | 0.925x | 7.04 → 0.43 s (16.23x) | 0.951 | 0.988 | 3.1 % |
| common | 38 | 69.842 s | 34.779 s | 33.756 s | 33.752 s | 2.069x | 1.030x | 59.73 → 29.32 s (2.04x) | 0.699 | 0.964 | 95.5 % |
| all | 48 | 69.842 s | 36.387 s | 35.349 s | 35.343 s | 1.976x | 1.029x | 59.73 → 29.32 s (2.04x) | 0.699 | 0.970 | 100.0 % |
| expensive | 21 | 0.000 s | 15.693 s | 15.675 s | 15.677 s | – | 1.001x | – | – | 0.984 | – |
| expensive cached | 4 | 0.000 s | 1.011 s | 1.009 s | 1.009 s | – | 1.002x | – | – | 0.998 | – |
| refine | 7 | 0.000 s | 1.017 s | 0.987 s | 1.228 s | – | 1.031x | – | – | 0.987 | – |
| refine expensive | 8 | 0.000 s | 1.640 s | 0.806 s | 1.207 s | – | 2.035x | – | – | 1.000 | – |

quad/dsg b0 14.842 s (42.0 %), b1 2.210 s (6.3 %)

| case | direct A | rp-8 | direct A → rp-8 (ratio of medians) | gen rp-8 | op / refine rp-8 | peak RSS baseline → direct A → rp-8 |
|---|---|---|---|---|---|---|
| quad/dsg/cc-uq/b0/d10/L7 | 7.059 | 6.685 | 1.057x | 1.85 ms | 6.683 | 37.2 → 28.6 → 26.5 MiB |
| quad/dsg/equi-exp/b0/d10/L7 | 5.535 | 5.195 | 1.064x | 1.26 ms | 5.194 | 36.8 → 27.9 → 26.4 MiB |
| quad/sg/equi-sin/b0/d7/L7 | 2.382 | 2.388 | 0.995x | 0.37 ms | 2.388 | 14.5 → 13.4 → 13.1 MiB |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 1.845 | 1.848 | 1.000x | 0.31 ms | 1.847 | 13.1 → 13.2 MiB |
| interplin/sg/equi/b1/d10/L5/p32 | 1.801 | 1.807 | 0.997x | 0.34 ms | 1.806 | 13.1 → 13.3 → 13.1 MiB |
| interp/sg/cc/b0/d10/L2/p8 | 1.626 | 1.614 | 1.006x | 0.09 ms | 1.614 | 24.8 → 12.7 → 12.8 MiB |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 1.565 | 1.563 | 1.001x | 0.31 ms | 1.562 | 13.1 → 13.2 MiB |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 1.533 | 1.531 | 1.002x | 0.17 ms | 1.530 | 13.4 → 12.9 MiB |
| quad/dsg/cc-uq/b0/d7/L10 | 1.489 | 1.385 | 1.076x | 1.13 ms | 1.383 | 37.4 → 29.7 → 28.6 MiB |
| quad/sg/cc-uq/b0/d10/L4 | 1.308 | 1.310 | 1.000x | 0.19 ms | 1.309 | 13.0 → 13.4 → 12.9 MiB |
| interplin/sg/equi/b1/d8/L5/p256 | 1.198 | 1.194 | 1.005x | 0.23 ms | 1.194 | 12.8 → 13.4 → 12.9 MiB |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 1.156 | 1.157 | 0.998x | 1.10 ms | 1.155 | 14.0 → 13.9 MiB |
| quad/dsg/equi-exp/b1/d15/L7 | 1.188 | 1.128 | 1.053x | 11.12 ms | 1.109 | 232.4 → 50.6 → 34.3 MiB |
| interp/sg/cc/b0/d5/L6/p64 | 1.121 | 1.106 | 1.018x | 0.17 ms | 1.105 | 12.0 → 12.8 → 12.9 MiB |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 1.104 | 1.105 | 1.000x | 0.08 ms | 1.105 | 12.8 → 12.8 MiB |
| quad/dsg/equi-exp/b1/d20/L6 | 1.151 | 1.081 | 1.064x | 20.12 ms | 1.048 | 330.8 → 81.1 → 52.5 MiB |
| quad/dsg/equi-exp/b0/d7/L10 | 1.179 | 1.081 | 1.091x | 1.15 ms | 1.079 | 37.5 → 28.7 → 28.9 MiB |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 1.064 | 1.063 | 1.001x | 0.17 ms | 1.063 | 13.2 → 12.9 MiB |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 1.035 | 1.033 | 1.002x | 0.39 ms | 1.032 | 13.4 → 13.1 MiB |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 1.027 | 1.027 | 1.000x | 0.10 ms | 1.027 | 12.7 → 12.8 MiB |
| interp/sg/cc/b0/d7/L4/p16 | 0.984 | 0.972 | 1.017x | 0.14 ms | 0.972 | 12.8 → 12.8 → 12.8 MiB |
| quad/sg/equi-exp/b0/d10/L4 | 0.894 | 0.906 | 0.986x | 0.17 ms | 0.906 | 12.7 → 13.3 → 12.9 MiB |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 0.820 | 0.820 | 1.000x | 0.08 ms | 0.819 | 12.8 → 12.8 MiB |
| quad/sg/cc-uq/b0/d7/L7 | 0.692 | 0.694 | 0.999x | 0.38 ms | 0.694 | 14.8 → 13.3 → 13.0 MiB |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 0.654 | 0.660 | 0.989x | 1.22 ms | 0.656 | 16.1 → 13.9 → 13.3 MiB |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 0.621 | 0.620 | 1.004x | 0.17 ms | 0.619 | 21.2 → 21.3 MiB |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 0.570 | 0.568 | 1.004x | 0.15 ms | 0.568 | 13.6 → 13.1 MiB |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 0.551 | 0.551 | 1.001x | 0.27 ms | 0.550 | 13.1 → 13.1 MiB |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 0.520 | 0.518 | 1.004x | 0.34 ms | 0.517 | 13.8 → 13.1 MiB |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 0.503 | 0.503 | 1.000x | 0.08 ms | 0.503 | 12.8 → 12.8 MiB |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 0.497 | 0.497 | 0.998x | 1.67 ms | 0.494 | 13.8 → 13.8 MiB |
| quad/sg/equi-exp/b0/d7/L7 | 0.494 | 0.494 | 0.998x | 0.35 ms | 0.494 | 14.4 → 13.2 → 13.0 MiB |
| quad/sg/equi-exp/b1/d15/L6 | 0.488 | 0.493 | 0.985x | 3.59 ms | 0.488 | 53.4 → 16.1 → 16.2 MiB |
| quad/sg/cc-uq/b0/d2/L20 | 0.435 | 0.435 | 0.985x | 55.90 ms | 0.376 | 831.3 → 174.6 → 170.5 MiB |
| interp/dsg/cc/b0/d10/L2/p8 | 0.396 | 0.392 | 1.010x | 0.08 ms | 0.392 | 12.8 → 12.9 MiB |
| interplin/sg/equi/b1/d5/L8/p1024 | 0.373 | 0.362 | 1.016x | 0.24 ms | 0.361 | 12.9 → 13.5 → 13.1 MiB |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 0.351 | 0.349 | 1.008x | 1.04 ms | 0.347 | 16.0 → 14.5 MiB |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 0.346 | 0.345 | 1.001x | 0.07 ms | 0.345 | 12.8 → 12.8 MiB |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 0.335 | 0.335 | 1.002x | 0.04 ms | 0.333 | 38.2 → 38.6 MiB |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 0.332 | 0.332 | 1.000x | 0.06 ms | 0.332 | 12.8 → 12.8 MiB |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 0.323 | 0.329 | 0.980x | 3.67 ms | 0.319 | 17.5 → 14.9 → 14.9 MiB |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 0.316 | 0.316 | 1.002x | 1.70 ms | 0.312 | 14.0 → 13.9 MiB |
| quad/sg/cc-uq/b0/d5/L10 | 0.319 | 0.316 | 1.013x | 0.37 ms | 0.315 | 17.3 → 13.3 → 13.1 MiB |
| interplin/dsg/equi/b1/d10/L5/p32 | 0.270 | 0.270 | 0.998x | 0.33 ms | 0.269 | 16.4 → 16.5 MiB |
| quad/sg/equi-exp/b0/d2/L20 | 0.256 | 0.255 | 1.007x | 15.78 ms | 0.238 | 363.6 → 106.0 → 100.4 MiB |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 0.260 | 0.252 | 1.029x | 0.05 ms | 0.247 | 46.5 → 46.3 MiB |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 0.253 | 0.252 | 1.004x | 0.17 ms | 0.251 | 13.2 → 13.0 MiB |
| quad/sg/equi-exp/b0/d5/L10 | 0.244 | 0.244 | 0.996x | 0.34 ms | 0.244 | 15.3 → 13.3 → 13.0 MiB |
| quad/sg/equi-exp/b1/d10/L7 | 0.240 | 0.244 | 0.984x | 1.71 ms | 0.242 | 26.0 → 13.9 → 13.9 MiB |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | – | 0.238 | – | 0.05 ms | 0.159 | 46.9 MiB |
| interplin/dsg/equi/b1/d8/L5/p256 | 0.237 | 0.236 | 0.999x | 0.22 ms | 0.236 | 13.3 → 12.7 MiB |
| quad/dsg/cc-uq/b0/d5/L12 | 0.247 | 0.227 | 1.087x | 0.53 ms | 0.226 | 24.3 → 19.7 → 20.3 MiB |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | – | 0.211 | – | 0.04 ms | 0.141 | 196.8 MiB |
| quad/sg/equi-exp/b1/d20/L5 | 0.207 | 0.210 | 0.991x | 4.52 ms | 0.203 | 59.5 → 17.2 → 17.2 MiB |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 0.208 | 0.206 | 1.011x | 0.15 ms | 0.206 | 14.3 → 13.9 MiB |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | – | 0.195 | – | 0.03 ms | 0.162 | 13.2 MiB |
| quad/dsg/equi-exp/b0/d5/L12 | 0.205 | 0.186 | 1.104x | 0.44 ms | 0.185 | 24.3 → 19.7 → 20.0 MiB |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 0.190 | 0.180 | 1.041x | 0.04 ms | 0.150 | 204.4 → 204.0 MiB |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 0.177 | 0.177 | 1.000x | 0.07 ms | 0.177 | 14.0 → 14.1 MiB |
| interp/dsg/cc/b0/d5/L6/p64 | 0.179 | 0.174 | 1.027x | 0.14 ms | 0.174 | 12.9 → 13.0 MiB |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 0.180 | 0.170 | 1.046x | 0.04 ms | 0.141 | 193.9 → 193.9 MiB |
| interp/sg/cc/b0/d3/L9/p64 | 0.169 | 0.167 | 1.012x | 0.15 ms | 0.167 | 12.0 → 12.9 → 12.8 MiB |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 0.531 | 0.162 | 3.280x | 0.03 ms | 0.162 | 12.9 → 13.2 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 0.171 | 0.161 | 1.072x | 0.05 ms | 0.157 | 35.3 → 33.8 MiB |
| interplin/dsg/equi/b1/d2/L16/p16384 | 0.152 | 0.153 | 0.993x | 1.21 ms | 0.148 | 18.7 → 18.9 MiB |
| interp/dsg/cc/b0/d7/L4/p16 | 0.151 | 0.149 | 1.018x | 0.12 ms | 0.148 | 12.9 → 12.9 MiB |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 0.140 | 0.140 | 1.001x | 0.12 ms | 0.131 | 60.0 → 60.2 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 0.132 | 0.124 | 1.066x | 0.04 ms | 0.121 | 31.3 → 29.5 MiB |
| interplin/dsg/equi/b1/d5/L8/p1024 | 0.122 | 0.120 | 1.021x | 0.21 ms | 0.119 | 13.7 → 13.2 MiB |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 0.548 | 0.108 | 5.097x | 0.03 ms | 0.107 | 14.4 → 15.2 MiB |
| interp/sg/cheb1/b0/d5/L4/p64 | 0.108 | 0.106 | 1.018x | 0.08 ms | 0.106 | 12.0 → 12.7 → 12.8 MiB |
| interplin/sg/equi/b1/d2/L16/p16384 | 0.106 | 0.106 | 0.990x | 2.37 ms | 0.099 | 19.5 → 21.7 → 21.5 MiB |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 0.020 | 0.101 | 0.206x | 77.76 ms | 0.017 | 12.8 → 13.4 → 13.4 MiB |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 0.099 | 0.097 | 1.021x | 0.15 ms | 0.096 | 13.5 → 13.0 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 0.097 | 0.093 | 1.051x | 0.04 ms | 0.090 | 35.4 → 33.6 MiB |
| quad/dsg/equi-exp/b0/d3/L16 | 0.086 | 0.083 | 1.034x | 0.65 ms | 0.080 | 62.0 → 45.5 → 45.6 MiB |
| interp/sg/cc/b0/d2/L12/p64 | 0.083 | 0.083 | 1.004x | 0.26 ms | 0.083 | 14.9 → 14.9 → 14.7 MiB |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 0.085 | 0.080 | 1.077x | 0.04 ms | 0.079 | 22.0 → 22.1 MiB |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 0.072 | 0.072 | 0.998x | 0.07 ms | 0.072 | 14.2 → 14.0 MiB |
| quad/sg/cc-uq/b0/d3/L14 | 0.072 | 0.072 | 1.005x | 1.04 ms | 0.071 | 37.8 → 15.4 → 15.4 MiB |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 0.069 | 0.069 | 0.996x | 0.03 ms | 0.069 | 14.4 → 14.5 MiB |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 0.059 | 0.058 | 1.024x | 0.09 ms | 0.052 | 41.7 → 41.9 MiB |
| interp/dsg/cc/b0/d2/L12/p64 | 0.052 | 0.050 | 1.028x | 0.19 ms | 0.050 | 16.2 → 15.7 MiB |
| interp/dsg/cc/b0/d3/L9/p64 | 0.043 | 0.042 | 1.024x | 0.13 ms | 0.042 | 13.1 → 13.0 MiB |
| interp/sg/cheb1/b0/d3/L6/p64 | 0.022 | 0.022 | 0.998x | 0.07 ms | 0.022 | 11.9 → 12.8 → 12.9 MiB |
| interp/sg/equi/b0/d3/L5/p64 | 0.007 | 0.008 | 0.997x | 0.07 ms | 0.007 | 11.9 → 12.9 → 12.9 MiB |
| interp/dsg/equi/b0/d3/L5/p64 | 0.007 | 0.007 | 1.002x | 0.06 ms | 0.007 | 12.8 → 12.6 MiB |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 0.011 | 0.004 | 5.435x | 0.47 ms | 0.001 | 12.1 → 13.4 → 13.4 MiB |
