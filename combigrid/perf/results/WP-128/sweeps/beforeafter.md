OPENBLAS_NUM_THREADS=1, medians of 3 alternating process pairs x 21 reps (tools/run_beforeafter.sh). dwc row dropped: the driver instantiates the header template with the current constant on both sides (invalid). Default-BLAS run: beforeafter-defaultblas.{txt,md} (4-t rows bimodal: OpenBLAS busy-wait window).

| case | MIs / TGs | threads | before | after | speedup |
|---|---|---|---|---|---|
| csg d6 L8 | 3003 | 4 | 50.8 us | 35.6 us | 1.43 |
| csg d6 L8 | 3003 | 16 | 64.3 us | 41.9 us | 1.53 |
| sg d10 L5 | 3003 | 4 | 266.2 us | 216.5 us | 1.23 |
| sg d10 L5 | 3003 | 16 | 294.0 us | 216.6 us | 1.36 |
| sg d15 L4 | 3876 | 4 | 381.1 us | 292.1 us | 1.30 |
| sg d15 L4 | 3876 | 16 | 401.2 us | 282.4 us | 1.42 |
| sg d10 L6 | 8008 | 4 | 684.3 us | 513.8 us | 1.33 |
| sg d10 L6 | 8008 | 16 | 648.6 us | 433.3 us | 1.50 |
| dsg d10 L6 | 8008 | 4 | 674.8 us | 506.7 us | 1.33 |
| dsg d10 L6 | 8008 | 16 | 646.7 us | 426.3 us | 1.52 |
| sg d2 L12 | 91 | 4 | 364.3 us | 205.0 us | 1.78 |
| sg d2 L12 | 91 | 16 | 363.7 us | 214.8 us | 1.69 |
| sg d1 L12 | 13 | 4 | 354.8 us | 196.0 us | 1.81 |
| sg d1 L12 | 13 | 16 | 353.0 us | 210.4 us | 1.68 |
| sg d2 L6 | 28 | 4 | 24.8 us | 26.7 us | 0.93 |
| sg d2 L6 | 28 | 16 | 25.2 us | 24.9 us | 1.01 |
| mivec d15 S6 n300 | 738 | 4 | 697.4 us | 475.1 us | 1.47 |
| mivec d15 S6 n300 | 738 | 16 | 692.3 us | 374.1 us | 1.85 |
| mivec d10 S6 n100 | 356 | 4 | 218.5 us | 181.9 us | 1.20 |
| mivec d10 S6 n100 | 356 | 16 | 204.5 us | 169.6 us | 1.21 |
| interp d1 L2 | 3 | 4 | 7.2 us | 11.1 us | 0.65 |
| interp d1 L2 | 3 | 16 | 7.1 us | 13.3 us | 0.53 |
| interp d2 L3 | 10 | 4 | 12.9 us | 13.7 us | 0.94 |
| interp d2 L3 | 10 | 16 | 12.9 us | 13.5 us | 0.96 |
| interp d2 L3 c1us | 10 | 4 | 127.3 us | 41.4 us | 3.07 |
| interp d2 L3 c1us | 10 | 16 | 127.3 us | 35.3 us | 3.61 |
| interp d2 L3 c100us | 10 | 4 | 11.31 ms | 3.02 ms | 3.75 |
| interp d2 L3 c100us | 10 | 16 | 11.33 ms | 2.42 ms | 4.68 |
