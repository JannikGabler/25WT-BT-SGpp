| group | cases | baseline | rp-6 / WP-95-after (direct A) | rp-7 (direct B) | rp-7 (cum. B) | baseline → rp-7 | direct A → rp-7 | d ≥ 7: baseline → rp-7 | peak RSS geomean baseline → rp-7 | direct A → rp-7 | share of rp-7 suite |
|---|---|---|---|---|---|---|---|---|---|---|---|
| quad/sg | 13 | 22.270 s | 8.157 s | 8.036 s | 8.048 s | 2.767x | 1.015x | 18.49 → 6.71 s (2.76x) | 0.563 | 0.969 | 22.1 % |
| quad/dsg | 9 | 26.680 s | 17.715 s | 18.135 s | 18.132 s | 1.471x | 0.977x | 26.08 → 17.60 s (1.48x) | 0.593 | 1.004 | 49.8 % |
| interp/sg | 8 | 6.591 s | 4.218 s | 4.118 s | 4.122 s | 1.599x | 1.024x | 3.70 → 2.61 s (1.42x) | 0.964 | 1.049 | 11.3 % |
| interp/dsg | 6 | 0.000 s | 0.827 s | 0.828 s | 0.828 s | – | 0.998x | – | – | 1.037 | 2.3 % |
| interplin/sg | 4 | 4.983 s | 3.528 s | 3.469 s | 3.469 s | 1.436x | 1.017x | 4.37 → 3.00 s (1.46x) | 1.045 | 1.060 | 9.5 % |
| interplin/dsg | 4 | 0.000 s | 0.787 s | 0.779 s | 0.784 s | – | 1.011x | – | – | 1.001 | 2.2 % |
| mivec | 4 | 9.239 s | 1.099 s | 1.013 s | 1.017 s | 9.082x | 1.084x | 7.02 → 0.36 s (19.34x) | 0.955 | 1.023 | 2.8 % |
| common | 38 | 69.762 s | 34.716 s | 34.772 s | 34.789 s | 2.005x | 0.998x | 59.67 → 30.28 s (1.97x) | 0.720 | 1.009 | 95.6 % |
| all | 48 | 69.762 s | 36.330 s | 36.379 s | 36.401 s | 1.916x | 0.999x | 59.67 → 30.28 s (1.97x) | 0.720 | 1.012 | 100.0 % |
| expensive | 21 | 0.000 s | 17.751 s | 15.692 s | 15.690 s | – | 1.131x | – | – | 1.039 | – |
| expensive cached | 4 | 0.000 s | 1.044 s | 1.013 s | 1.010 s | – | 1.031x | – | – | 1.039 | – |
| refine | 6 | 0.000 s | 1.124 s | 1.044 s | 1.022 s | – | 1.077x | – | – | 0.972 | – |
| refine expensive | 6 | 0.000 s | 1.674 s | 1.649 s | 1.636 s | – | 1.015x | – | – | 1.004 | – |

quad/dsg b0 15.796 s (43.4 %), b1 2.336 s (6.4 %)

| case | direct A | rp-7 | direct A → rp-7 (ratio of medians) | gen rp-7 | op / refine rp-7 | peak RSS baseline → direct A → rp-7 |
|---|---|---|---|---|---|---|
| quad/dsg/cc-uq/b0/d10/L7 | 6.874 | 7.053 | 0.975x | 1.19 ms | 7.051 | 37.6 → 30.3 → 28.2 MiB |
| quad/dsg/equi-exp/b0/d10/L7 | 5.403 | 5.536 | 0.976x | 1.19 ms | 5.534 | 37.1 → 30.2 → 28.4 MiB |
| quad/sg/equi-sin/b0/d7/L7 | 2.396 | 2.384 | 1.005x | 0.44 ms | 2.384 | 14.5 → 12.9 → 13.3 MiB |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 2.479 | 1.845 | 1.344x | 0.52 ms | 1.844 | 12.5 → 13.1 MiB |
| interplin/sg/equi/b1/d10/L5/p32 | 1.855 | 1.803 | 1.031x | 0.41 ms | 1.802 | 13.8 → 12.7 → 13.2 MiB |
| interp/sg/cc/b0/d10/L2/p8 | 1.600 | 1.628 | 0.985x | 0.09 ms | 1.628 | 24.1 → 12.3 → 12.8 MiB |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 2.159 | 1.564 | 1.381x | 0.55 ms | 1.563 | 12.5 → 13.2 MiB |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us | 1.536 | 1.532 | 1.002x | 0.20 ms | 1.532 | 12.9 → 13.5 MiB |
| quad/dsg/cc-uq/b0/d7/L10 | 1.448 | 1.490 | 0.972x | 1.12 ms | 1.488 | 37.5 → 28.7 → 29.4 MiB |
| quad/sg/cc-uq/b0/d10/L4 | 1.310 | 1.312 | 0.996x | 0.21 ms | 1.312 | 12.9 → 13.0 → 13.5 MiB |
| interplin/sg/equi/b1/d8/L5/p256 | 1.203 | 1.194 | 1.004x | 0.27 ms | 1.194 | 12.8 → 12.7 → 13.4 MiB |
| quad/dsg/equi-exp/b1/d15/L7 | 1.162 | 1.190 | 0.978x | 5.51 ms | 1.176 | 232.2 → 51.7 → 50.7 MiB |
| quad/dsg/equi-exp/b0/d7/L10 | 1.150 | 1.180 | 0.969x | 1.41 ms | 1.178 | 37.9 → 29.4 → 29.3 MiB |
| expensive/quad/sg/cc-exp/b1/d15/L5/c1us | 1.152 | 1.155 | 0.997x | 1.12 ms | 1.154 | 13.7 → 13.9 MiB |
| quad/dsg/equi-exp/b1/d20/L6 | 1.134 | 1.147 | 0.987x | 13.17 ms | 1.120 | 331.2 → 82.9 → 81.1 MiB |
| interp/sg/cc/b0/d5/L6/p64 | 1.134 | 1.121 | 1.012x | 0.16 ms | 1.121 | 12.1 → 12.2 → 12.8 MiB |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-ramp | 1.293 | 1.104 | 1.171x | 0.08 ms | 1.103 | 12.1 → 12.8 MiB |
| expensive/interplin/sg/equi-exp/b1/d10/L4/p16/c1us | 1.067 | 1.064 | 1.001x | 0.18 ms | 1.064 | 12.7 → 13.2 MiB |
| expensive/quad/sg/cc-exp/b1/d20/L3/c100us | 1.037 | 1.035 | 1.002x | 0.44 ms | 1.034 | 13.1 → 13.6 MiB |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us | 1.072 | 1.026 | 1.045x | 0.09 ms | 1.026 | 12.1 → 12.8 MiB |
| interp/sg/cc/b0/d7/L4/p16 | 1.006 | 0.984 | 1.024x | 0.14 ms | 0.984 | 13.1 → 12.2 → 12.9 MiB |
| quad/sg/equi-exp/b0/d10/L4 | 0.905 | 0.894 | 1.014x | 0.20 ms | 0.894 | 12.9 → 12.9 → 13.3 MiB |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us | 0.822 | 0.819 | 1.003x | 0.08 ms | 0.819 | 12.1 → 12.9 MiB |
| quad/sg/cc-uq/b0/d7/L7 | 0.691 | 0.693 | 0.992x | 0.43 ms | 0.693 | 14.9 → 12.9 → 13.4 MiB |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 0.689 | 0.654 | 1.053x | 1.33 ms | 0.651 | 16.1 → 13.4 → 13.8 MiB |
| expensive/quad/sg/cc-exp/b1/d10/L4/c100us-cached | 0.578 | 0.621 | 0.930x | 0.20 ms | 0.620 | 20.7 → 21.3 MiB |
| expensive/quad/dsg/cc-exp/b1/d10/L4/c100us | 0.571 | 0.570 | 1.003x | 0.17 ms | 0.569 | 13.2 → 13.7 MiB |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 0.881 | 0.551 | 1.600x | 0.49 ms | 0.550 | 12.7 → 13.2 MiB |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 0.548 | 0.548 | 1.000x | 0.03 ms | 0.548 | 14.2 → 14.4 MiB |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 0.530 | 0.531 | 1.000x | 0.02 ms | 0.531 | 12.8 → 12.9 MiB |
| expensive/quad/dsg/cc-exp/b1/d20/L3/c100us | 0.521 | 0.520 | 1.002x | 0.36 ms | 0.519 | 13.3 → 13.8 MiB |
| expensive/interp/dsg/cc-exp/b1/d10/L3/p8/c100us | 0.503 | 0.503 | 1.000x | 0.08 ms | 0.503 | 12.5 → 12.8 MiB |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 0.668 | 0.497 | 1.345x | 1.90 ms | 0.493 | 13.2 → 13.8 MiB |
| quad/sg/equi-exp/b0/d7/L7 | 0.497 | 0.492 | 1.009x | 0.42 ms | 0.491 | 14.4 → 12.7 → 13.2 MiB |
| quad/sg/equi-exp/b1/d15/L6 | 0.490 | 0.486 | 1.009x | 3.56 ms | 0.481 | 53.4 → 18.4 → 16.1 MiB |
| quad/sg/cc-uq/b0/d2/L20 | 0.437 | 0.446 | 1.013x | 50.69 ms | 0.395 | 824.1 → 190.2 → 178.5 MiB |
| interp/dsg/cc/b0/d10/L2/p8 | 0.398 | 0.397 | 1.007x | 0.08 ms | 0.397 | 12.4 → 12.9 MiB |
| interplin/sg/equi/b1/d5/L8/p1024 | 0.359 | 0.366 | 0.980x | 0.28 ms | 0.365 | 13.0 → 12.8 → 13.5 MiB |
| expensive/quad/dsg/cc-exp/b1/d15/L5/c1us | 0.350 | 0.351 | 0.996x | 0.65 ms | 0.350 | 15.9 → 16.1 MiB |
| expensive/interplin/dsg/equi-exp/b1/d5/L5/p16/c100us | 0.345 | 0.345 | 0.998x | 0.07 ms | 0.345 | 12.4 → 12.8 MiB |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 0.338 | 0.335 | 0.997x | 0.03 ms | 0.332 | 38.4 → 38.5 MiB |
| expensive/interp/sg/cc-exp/b1/d7/L3/p8/c100us-ramp | 0.398 | 0.332 | 1.199x | 0.05 ms | 0.332 | 12.1 → 12.9 MiB |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 0.380 | 0.323 | 1.178x | 3.54 ms | 0.313 | 17.7 → 15.0 → 14.9 MiB |
| quad/sg/cc-uq/b0/d5/L10 | 0.321 | 0.320 | 1.002x | 0.48 ms | 0.320 | 17.4 → 12.9 → 13.4 MiB |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 0.334 | 0.316 | 1.056x | 1.87 ms | 0.312 | 13.5 → 14.0 MiB |
| interplin/dsg/equi/b1/d10/L5/p32 | 0.272 | 0.271 | 1.008x | 0.40 ms | 0.271 | 16.0 → 16.5 MiB |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 0.312 | 0.261 | 1.164x | 0.04 ms | 0.255 | 55.8 → 46.5 MiB |
| quad/sg/equi-exp/b0/d2/L20 | 0.331 | 0.255 | 1.311x | 15.44 ms | 0.239 | 363.8 → 126.9 → 91.7 MiB |
| expensive/interp/sg/cc-exp/b1/d10/L4/p16/c1us | 0.258 | 0.254 | 1.010x | 0.19 ms | 0.253 | 12.6 → 13.3 MiB |
| quad/dsg/cc-uq/b0/d5/L12 | 0.247 | 0.247 | 1.002x | 0.68 ms | 0.246 | 24.3 → 18.4 → 19.5 MiB |
| quad/sg/equi-exp/b0/d5/L10 | 0.247 | 0.244 | 1.012x | 0.38 ms | 0.244 | 15.4 → 12.7 → 13.4 MiB |
| quad/sg/equi-exp/b1/d10/L7 | 0.241 | 0.240 | 1.006x | 1.71 ms | 0.238 | 25.8 → 13.4 → 13.9 MiB |
| interplin/dsg/equi/b1/d8/L5/p256 | 0.238 | 0.236 | 1.009x | 0.25 ms | 0.235 | 12.4 → 13.4 MiB |
| quad/sg/equi-exp/b1/d20/L5 | 0.213 | 0.208 | 1.026x | 4.47 ms | 0.202 | 57.9 → 20.2 → 17.2 MiB |
| expensive/interplin/dsg/equi-exp/b1/d10/L4/p16/c1us | 0.208 | 0.207 | 1.002x | 0.16 ms | 0.207 | 14.2 → 14.2 MiB |
| quad/dsg/equi-exp/b0/d5/L12 | 0.203 | 0.205 | 0.992x | 0.53 ms | 0.204 | 24.4 → 18.2 → 19.9 MiB |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 0.207 | 0.189 | 1.079x | 0.04 ms | 0.159 | 204.2 → 204.5 MiB |
| interp/dsg/cc/b0/d5/L6/p64 | 0.175 | 0.179 | 0.979x | 0.14 ms | 0.179 | 12.5 → 12.9 MiB |
| expensive/interplin/sg/equi-exp/b1/d5/L5/p16/c100us-cached | 0.244 | 0.177 | 1.373x | 0.07 ms | 0.177 | 13.3 → 14.2 MiB |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 0.191 | 0.176 | 1.055x | 0.04 ms | 0.147 | 194.5 → 194.2 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 0.201 | 0.173 | 1.143x | 0.04 ms | 0.170 | 35.3 → 35.3 MiB |
| interp/sg/cc/b0/d3/L9/p64 | 0.186 | 0.168 | 1.118x | 0.15 ms | 0.168 | 12.1 → 12.3 → 12.9 MiB |
| interplin/dsg/equi/b1/d2/L16/p16384 | 0.156 | 0.153 | 1.027x | 1.25 ms | 0.149 | 21.3 → 19.4 MiB |
| interp/dsg/cc/b0/d7/L4/p16 | 0.152 | 0.151 | 1.000x | 0.12 ms | 0.151 | 12.5 → 13.0 MiB |
| expensive/interplin/sg/equi-exp/b1/d8/L4/p32/c1us-cached | 0.152 | 0.139 | 1.071x | 0.12 ms | 0.131 | 59.3 → 60.1 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 0.137 | 0.132 | 0.998x | 0.04 ms | 0.129 | 31.2 → 31.1 MiB |
| interplin/dsg/equi/b1/d5/L8/p1024 | 0.121 | 0.124 | 1.000x | 0.23 ms | 0.123 | 13.3 → 13.5 MiB |
| interp/sg/cheb1/b0/d5/L4/p64 | 0.117 | 0.108 | 1.069x | 0.08 ms | 0.108 | 11.9 → 12.3 → 12.8 MiB |
| interplin/sg/equi/b1/d2/L16/p16384 | 0.111 | 0.107 | 1.054x | 2.21 ms | 0.100 | 19.4 → 20.4 → 21.9 MiB |
| expensive/interp/dsg/cc-exp/b1/d10/L4/p16/c1us | 0.099 | 0.099 | 1.004x | 0.17 ms | 0.098 | 13.0 → 13.5 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 0.102 | 0.098 | 1.008x | 0.04 ms | 0.094 | 35.3 → 35.3 MiB |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 0.099 | 0.086 | 1.124x | 0.03 ms | 0.084 | 22.2 → 22.2 MiB |
| quad/dsg/equi-exp/b0/d3/L16 | 0.093 | 0.085 | 1.096x | 0.62 ms | 0.082 | 61.8 → 43.6 → 45.8 MiB |
| interp/sg/cc/b0/d2/L12/p64 | 0.128 | 0.083 | 1.530x | 0.26 ms | 0.083 | 14.9 → 14.6 → 15.0 MiB |
| quad/sg/cc-uq/b0/d3/L14 | 0.076 | 0.072 | 1.049x | 1.03 ms | 0.071 | 37.8 → 15.2 → 15.0 MiB |
| expensive/interp/sg/cc-exp/b1/d10/L3/p8/c100us-cached | 0.070 | 0.072 | 0.974x | 0.07 ms | 0.072 | 13.4 → 14.1 MiB |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 0.073 | 0.069 | 1.002x | 0.02 ms | 0.069 | 14.4 → 14.4 MiB |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 0.060 | 0.060 | 1.006x | 0.09 ms | 0.054 | 41.9 → 41.8 MiB |
| interp/dsg/cc/b0/d2/L12/p64 | 0.052 | 0.052 | 1.011x | 0.26 ms | 0.051 | 15.3 → 16.0 MiB |
| interp/dsg/cc/b0/d3/L9/p64 | 0.043 | 0.043 | 0.977x | 0.13 ms | 0.043 | 12.8 → 13.1 MiB |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 0.026 | 0.028 | 1.296x | 9.07 ms | 0.017 | 12.6 → 13.2 → 13.5 MiB |
| interp/sg/cheb1/b0/d3/L6/p64 | 0.034 | 0.022 | 1.540x | 0.07 ms | 0.022 | 11.9 → 12.1 → 12.8 MiB |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 0.003 | 0.012 | 0.189x | 9.24 ms | 0.001 | 12.3 → 12.6 → 13.3 MiB |
| interp/sg/equi/b0/d3/L5/p64 | 0.012 | 0.007 | 1.592x | 0.06 ms | 0.007 | 11.8 → 12.2 → 12.8 MiB |
| interp/dsg/equi/b0/d3/L5/p64 | 0.007 | 0.007 | 0.981x | 0.06 ms | 0.007 | 12.4 → 12.9 MiB |
