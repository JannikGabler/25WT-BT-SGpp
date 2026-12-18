## Warm (perf.py defaults: 1 warm-up + 3 samples per process, 2 processes per side, 16 t)

| case | total default | total no-trim | ratio | refine / operator default → no-trim | generation default → no-trim | peak RSS default → no-trim |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 250.5 ms | 253.6 ms | 0.988 | 238.0 → 239.6 ms | 14.94 → 15.51 ms | 171.7 → 195.4 MiB |
| quad/sg/cc-uq/b0/d2/L20 | 422.7 ms | 411.9 ms | 1.026 | 372.3 → 356.0 ms | 50.43 → 44.55 ms | 266.6 → 359.5 MiB |
| quad/dsg/equi-exp/b0/d3/L16 | 81.9 ms | 68.3 ms | 1.200 | 79.4 → 67.9 ms | 0.27 → 0.21 ms | 47.0 → 48.2 MiB |
| quad/dsg/equi-exp/b0/d5/L12 | 185.1 ms | 184.0 ms | 1.006 | 184.4 → 183.5 ms | 0.42 → 0.42 ms | 20.9 → 21.4 MiB |
| quad/dsg/equi-exp/b0/d7/L10 | 1084.5 ms | 1080.5 ms | 1.004 | 1082.7 → 1079.1 ms | 1.20 → 1.03 ms | 31.0 → 34.8 MiB |
| quad/dsg/equi-exp/b0/d10/L7 | 5206.3 ms | 5196.3 ms | 1.002 | 5204.5 → 5194.8 ms | 1.09 → 1.07 ms | 28.7 → 34.6 MiB |
| quad/dsg/equi-exp/b1/d15/L7 | 1127.0 ms | 1109.1 ms | 1.016 | 1108.0 → 1102.7 ms | 11.29 → 2.51 ms | 35.0 → 39.9 MiB |
| quad/dsg/equi-exp/b1/d20/L6 | 1083.3 ms | 1044.7 ms | 1.037 | 1050.5 → 1032.8 ms | 20.04 → 5.13 ms | 52.5 → 63.6 MiB |
| quad/dsg/cc-uq/b0/d5/L12 | 227.4 ms | 226.8 ms | 1.002 | 226.5 → 226.2 ms | 0.50 → 0.51 ms | 20.5 → 21.4 MiB |
| quad/dsg/cc-uq/b0/d7/L10 | 1387.3 ms | 1391.0 ms | 0.997 | 1385.3 → 1389.6 ms | 1.19 → 1.06 ms | 31.8 → 35.4 MiB |
| quad/dsg/cc-uq/b0/d10/L7 | 6692.2 ms | 6679.4 ms | 1.002 | 6690.3 → 6678.0 ms | 1.24 → 1.08 ms | 29.5 → 35.5 MiB |
| interplin/dsg/equi/b1/d2/L16/p16384 | 152.3 ms | 151.1 ms | 1.008 | 148.0 → 147.2 ms | 1.00 → 0.91 ms | 21.1 → 22.9 MiB |
| interplin/dsg/equi/b1/d5/L8/p1024 | 120.2 ms | 119.7 ms | 1.004 | 119.5 → 119.1 ms | 0.22 → 0.21 ms | 13.2 → 13.2 MiB |
| interplin/dsg/equi/b1/d8/L5/p256 | 234.9 ms | 235.9 ms | 0.996 | 234.5 → 235.5 ms | 0.21 → 0.21 ms | 12.7 → 13.3 MiB |
| interplin/dsg/equi/b1/d10/L5/p32 | 269.3 ms | 269.3 ms | 1.000 | 268.9 → 268.9 ms | 0.32 → 0.32 ms | 16.6 → 16.3 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 163.6 ms | 142.3 ms | 1.150 | 160.4 → 142.2 ms | 0.05 → 0.04 ms | 34.0 → 36.2 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 96.1 ms | 72.6 ms | 1.324 | 92.8 → 72.5 ms | 0.04 → 0.04 ms | 33.6 → 34.4 MiB |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 80.3 ms | 71.2 ms | 1.128 | 79.0 → 71.1 ms | 0.03 → 0.03 ms | 22.0 → 23.0 MiB |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 252.5 ms | 252.0 ms | 1.002 | 247.2 → 251.9 ms | 0.05 → 0.04 ms | 46.3 → 57.6 MiB |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 332.9 ms | 314.6 ms | 1.058 | 330.9 → 314.5 ms | 0.04 → 0.04 ms | 38.5 → 40.9 MiB |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 69.1 ms | 70.5 ms | 0.980 | 68.9 → 70.5 ms | 0.03 → 0.03 ms | 14.6 → 15.1 MiB |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 171.5 ms | 115.1 ms | 1.489 | 141.9 → 114.3 ms | 0.04 → 0.04 ms | 194.5 → 207.5 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 125.8 ms | 107.6 ms | 1.168 | 123.1 → 107.5 ms | 0.04 → 0.04 ms | 29.6 → 33.9 MiB |
| refine/sg/cc-gauss/b1/d10/L3/product/s1/n1M/c1us-cached | 57.8 ms | 47.7 ms | 1.211 | 52.4 → 47.3 ms | 0.09 → 0.08 ms | 42.1 → 45.3 MiB |
| refine/sg/cc-gauss/b1/d10/root/product/s1/n10k/c100us | 161.7 ms | 162.6 ms | 0.994 | 161.7 → 162.6 ms | 0.03 → 0.03 ms | 13.0 → 13.1 MiB |
| refine/sg/cc-gauss/b1/d20/root/product/s5/n20k/c100us-cached | 108.0 ms | 107.3 ms | 1.007 | 107.9 → 107.2 ms | 0.03 → 0.03 ms | 15.5 → 15.6 MiB |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 179.6 ms | 124.4 ms | 1.444 | 149.9 → 123.5 ms | 0.04 → 0.04 ms | 204.3 → 216.3 MiB |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 237.0 ms | 214.9 ms | 1.103 | 159.2 → 151.9 ms | 0.05 → 0.05 ms | 47.8 → 48.3 MiB |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 212.1 ms | 156.4 ms | 1.356 | 141.8 → 115.5 ms | 0.04 → 0.04 ms | 197.1 → 210.2 MiB |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 194.7 ms | 194.8 ms | 0.999 | 161.6 → 161.8 ms | 0.03 → 0.03 ms | 13.2 → 13.2 MiB |
| **sum** | 20.968 s | 20.576 s | 1.019 | | | |

## Cold (0 warm-ups, 1 sample, 3 processes per side, 16 t)

| case | total default | total no-trim | ratio | refine / operator default → no-trim | generation default → no-trim | peak RSS default → no-trim |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 151.3 ms | 155.6 ms | 0.972 | 136.3 → 134.1 ms | 22.44 → 21.41 ms | 29.6 → 38.2 MiB |
| quad/dsg/equi-exp/b1/d20/L6 | 1165.6 ms | 1149.1 ms | 1.014 | 1073.4 → 1076.8 ms | 77.53 → 65.66 ms | 52.5 → 52.9 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 298.4 ms | 290.1 ms | 1.029 | 296.2 → 289.9 ms | 0.13 → 0.13 ms | 27.8 → 33.9 MiB |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 233.2 ms | 222.1 ms | 1.050 | 231.0 → 221.9 ms | 0.12 → 0.12 ms | 28.1 → 34.1 MiB |
| refine/sg/cc-osc/b1/d50/root/gain/s10/n2M/cheap | 216.8 ms | 213.2 ms | 1.017 | 216.1 → 213.0 ms | 0.09 → 0.11 ms | 18.8 → 22.8 MiB |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 313.4 ms | 284.7 ms | 1.101 | 281.3 → 283.8 ms | 3.11 → 0.08 ms | 194.0 → 194.5 MiB |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 356.5 ms | 325.3 ms | 1.096 | 284.8 → 283.0 ms | 0.09 → 0.10 ms | 196.6 → 197.1 MiB |
| **sum** | 2.735 s | 2.640 s | 1.036 | | | |
