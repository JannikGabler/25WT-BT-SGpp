A/B dar pipelines: A=combigrid/perf/.work/WP-108/before/perf_dimension_adaptive_refinement B=combigrid/perf/.work/WP-108/after/perf_dimension_adaptive_refinement, 16 thread(s), 5 rounds x 5 samples, metric refine; foreign CPU load 0.1 %, 182 s

| case | A | B | speedup | 95% CI | verdict | evals A / B |
|---|---|---|---|---|---|---|
| dar/gain/gauss/cheap/plain/d10/n100000 | 1.824 ms | 1.773 ms | 1.008 | [0.961, 1.058] | ~ (noise) | 99430 / 99430 |
| dar/product/gauss/cheap/plain/d10/n100000 | 1.656 ms | 1.665 ms | 0.982 | [0.935, 1.031] | ~ (noise) | 98886 / 98886 |
| dar/gain/gauss/cheap/cached/d10/n100000 | 5.371 ms | 5.332 ms | 0.992 | [0.974, 1.009] | ~ (noise) | 35033 / 35033 |
| dar/product/gauss/cheap/cached/d10/n100000 | 5.328 ms | 5.291 ms | 0.998 | [0.979, 1.017] | ~ (noise) | 36489 / 36489 |
| dar/gain/gauss/c1us/plain/d10/n100000 | 18.268 ms | 18.231 ms | 1.000 | [0.996, 1.004] | ~ (noise) | 99430 / 99430 |
| dar/product/gauss/c1us/plain/d10/n100000 | 13.836 ms | 13.921 ms | 0.991 | [0.968, 1.015] | ~ (noise) | 98886 / 98886 |
| dar/gain/gauss/c1us/cached/d10/n100000 | 10.812 ms | 10.839 ms | 0.997 | [0.985, 1.009] | ~ (noise) | 35033 / 35033 |
| dar/product/gauss/c1us/cached/d10/n100000 | 10.549 ms | 10.671 ms | 0.993 | [0.985, 1.001] | ~ (noise) | 36489 / 36489 |
| dar/gain/osc/cheap/plain/d10/n100000 | 2.397 ms | 2.416 ms | 0.977 | [0.926, 1.031] | ~ (noise) | 98767 / 98767 |
| dar/product/osc/cheap/plain/d10/n100000 | 2.300 ms | 2.327 ms | 1.002 | [0.951, 1.056] | ~ (noise) | 99822 / 99822 |
| dar/gain/osc/cheap/cached/d10/n100000 | 6.378 ms | 6.360 ms | 0.997 | [0.968, 1.026] | ~ (noise) | 36857 / 36857 |
| dar/product/osc/cheap/cached/d10/n100000 | 6.276 ms | 6.326 ms | 0.983 | [0.967, 0.999] | SLOWER | 37185 / 37185 |
| dar/gain/osc/c1us/plain/d10/n100000 | 21.529 ms | 21.661 ms | 0.995 | [0.991, 0.998] | SLOWER | 98767 / 98767 |
| dar/product/osc/c1us/plain/d10/n100000 | 21.094 ms | 21.137 ms | 0.997 | [0.993, 1.002] | ~ (noise) | 99822 / 99822 |
| dar/gain/osc/c1us/cached/d10/n100000 | 12.777 ms | 12.899 ms | 0.986 | [0.958, 1.015] | ~ (noise) | 36857 / 36857 |
| dar/product/osc/c1us/cached/d10/n100000 | 13.208 ms | 13.308 ms | 0.995 | [0.983, 1.007] | ~ (noise) | 37185 / 37185 |
| dar/gain/ppeak/cheap/plain/d10/n100000 | 1.922 ms | 1.839 ms | 1.023 | [1.002, 1.045] | faster | 99467 / 99467 |
| dar/product/ppeak/cheap/plain/d10/n100000 | 1.925 ms | 1.928 ms | 0.997 | [0.980, 1.013] | ~ (noise) | 99478 / 99478 |
| dar/gain/ppeak/cheap/cached/d10/n100000 | 5.362 ms | 5.401 ms | 0.990 | [0.967, 1.013] | ~ (noise) | 32769 / 32769 |
| dar/product/ppeak/cheap/cached/d10/n100000 | 5.590 ms | 5.646 ms | 0.991 | [0.969, 1.014] | ~ (noise) | 33961 / 33961 |
| dar/gain/ppeak/c1us/plain/d10/n100000 | 18.554 ms | 18.616 ms | 0.999 | [0.992, 1.005] | ~ (noise) | 99467 / 99467 |
| dar/product/ppeak/c1us/plain/d10/n100000 | 18.455 ms | 18.332 ms | 1.004 | [0.999, 1.010] | ~ (noise) | 99478 / 99478 |
| dar/gain/ppeak/c1us/cached/d10/n100000 | 10.164 ms | 10.154 ms | 0.999 | [0.987, 1.010] | ~ (noise) | 32769 / 32769 |
| dar/product/ppeak/c1us/cached/d10/n100000 | 10.537 ms | 10.588 ms | 0.995 | [0.985, 1.006] | ~ (noise) | 33961 / 33961 |
| dar/gain/gauss/cheap/plain/d50/n200000 | 9.269 ms | 9.435 ms | 0.979 | [0.968, 0.990] | SLOWER | 199035 / 199035 |
| dar/product/gauss/cheap/plain/d50/n200000 | 9.739 ms | 9.970 ms | 0.983 | [0.970, 0.996] | SLOWER | 199697 / 199697 |
| dar/gain/gauss/cheap/cached/d50/n200000 | 20.345 ms | 20.472 ms | 0.987 | [0.968, 1.007] | ~ (noise) | 86233 / 86233 |
| dar/product/gauss/cheap/cached/d50/n200000 | 21.938 ms | 22.178 ms | 0.989 | [0.973, 1.005] | ~ (noise) | 93393 / 93393 |
| dar/gain/gauss/c1us/plain/d50/n200000 | 26.891 ms | 27.194 ms | 0.988 | [0.984, 0.992] | SLOWER | 199035 / 199035 |
| dar/product/gauss/c1us/plain/d50/n200000 | 26.926 ms | 27.169 ms | 0.989 | [0.980, 0.998] | SLOWER | 199697 / 199697 |
| dar/gain/gauss/c1us/cached/d50/n200000 | 26.466 ms | 27.030 ms | 0.992 | [0.963, 1.022] | ~ (noise) | 86233 / 86233 |
| dar/product/gauss/c1us/cached/d50/n200000 | 28.539 ms | 29.102 ms | 0.982 | [0.970, 0.994] | SLOWER | 93393 / 93393 |
| dar/gain/osc/cheap/plain/d50/n200000 | 10.308 ms | 10.577 ms | 0.976 | [0.964, 0.987] | SLOWER | 197821 / 197821 |
| dar/product/osc/cheap/plain/d50/n200000 | 10.277 ms | 10.281 ms | 0.986 | [0.973, 0.999] | SLOWER | 199791 / 199791 |
| dar/gain/osc/cheap/cached/d50/n200000 | 22.122 ms | 22.215 ms | 0.988 | [0.970, 1.006] | ~ (noise) | 91321 / 91321 |
| dar/product/osc/cheap/cached/d50/n200000 | 22.577 ms | 22.946 ms | 0.979 | [0.962, 0.997] | SLOWER | 95161 / 95161 |
| dar/gain/osc/c1us/plain/d50/n200000 | 29.641 ms | 30.065 ms | 0.988 | [0.982, 0.994] | SLOWER | 197821 / 197821 |
| dar/product/osc/c1us/plain/d50/n200000 | 27.704 ms | 27.781 ms | 0.994 | [0.984, 1.004] | ~ (noise) | 199791 / 199791 |
| dar/gain/osc/c1us/cached/d50/n200000 | 29.962 ms | 30.414 ms | 0.988 | [0.979, 0.996] | SLOWER | 91321 / 91321 |
| dar/product/osc/c1us/cached/d50/n200000 | 29.729 ms | 30.292 ms | 0.998 | [0.946, 1.052] | ~ (noise) | 95161 / 95161 |
| dar/gain/ppeak/cheap/plain/d50/n200000 | 13.627 ms | 13.913 ms | 0.980 | [0.971, 0.990] | SLOWER | 199805 / 199805 |
| dar/product/ppeak/cheap/plain/d50/n200000 | 13.324 ms | 13.681 ms | 0.981 | [0.962, 1.000] | SLOWER | 199817 / 199817 |
| dar/gain/ppeak/cheap/cached/d50/n200000 | 21.107 ms | 21.342 ms | 0.986 | [0.970, 1.003] | ~ (noise) | 78049 / 78049 |
| dar/product/ppeak/cheap/cached/d50/n200000 | 22.654 ms | 23.019 ms | 0.977 | [0.943, 1.012] | ~ (noise) | 85705 / 85705 |
| dar/gain/ppeak/c1us/plain/d50/n200000 | 34.812 ms | 35.057 ms | 0.992 | [0.984, 1.000] | SLOWER | 199805 / 199805 |
| dar/product/ppeak/c1us/plain/d50/n200000 | 30.861 ms | 31.039 ms | 0.994 | [0.990, 0.998] | SLOWER | 199817 / 199817 |
| dar/gain/ppeak/c1us/cached/d50/n200000 | 27.631 ms | 27.719 ms | 0.997 | [0.990, 1.004] | ~ (noise) | 78049 / 78049 |
| dar/product/ppeak/c1us/cached/d50/n200000 | 29.489 ms | 29.600 ms | 0.992 | [0.983, 1.002] | ~ (noise) | 85705 / 85705 |
| dar/gain/gauss/cheap/plain/d100/n200000 | 22.248 ms | 22.692 ms | 0.983 | [0.961, 1.004] | ~ (noise) | 199168 / 199168 |
| dar/product/gauss/cheap/plain/d100/n200000 | 25.026 ms | 25.432 ms | 0.981 | [0.967, 0.994] | SLOWER | 199856 / 199856 |
| dar/gain/gauss/cheap/cached/d100/n200000 | 34.533 ms | 35.643 ms | 0.979 | [0.935, 1.025] | ~ (noise) | 102245 / 102245 |
| dar/product/gauss/cheap/cached/d100/n200000 | 41.496 ms | 42.985 ms | 0.964 | [0.930, 1.000] | ~ (noise) | 112841 / 112841 |
| dar/gain/gauss/c1us/plain/d100/n200000 | 38.591 ms | 39.217 ms | 0.987 | [0.979, 0.996] | SLOWER | 199168 / 199168 |
| dar/product/gauss/c1us/plain/d100/n200000 | 42.003 ms | 43.074 ms | 0.974 | [0.971, 0.978] | SLOWER | 199856 / 199856 |
| dar/gain/gauss/c1us/cached/d100/n200000 | 40.990 ms | 41.689 ms | 0.987 | [0.970, 1.006] | ~ (noise) | 102245 / 102245 |
| dar/product/gauss/c1us/cached/d100/n200000 | 48.604 ms | 49.864 ms | 0.984 | [0.953, 1.017] | ~ (noise) | 112841 / 112841 |
| dar/gain/osc/cheap/plain/d100/n200000 | 25.644 ms | 26.510 ms | 0.966 | [0.961, 0.970] | SLOWER | 198350 / 198350 |
| dar/product/osc/cheap/plain/d100/n200000 | 26.778 ms | 26.856 ms | 0.995 | [0.986, 1.004] | ~ (noise) | 199756 / 199756 |
| dar/gain/osc/cheap/cached/d100/n200000 | 41.113 ms | 41.549 ms | 0.979 | [0.952, 1.007] | ~ (noise) | 110877 / 110877 |
| dar/product/osc/cheap/cached/d100/n200000 | 42.362 ms | 43.750 ms | 0.971 | [0.943, 1.000] | ~ (noise) | 113145 / 113145 |
| dar/gain/osc/c1us/plain/d100/n200000 | 44.910 ms | 45.265 ms | 0.993 | [0.988, 0.997] | SLOWER | 198350 / 198350 |
| dar/product/osc/c1us/plain/d100/n200000 | 43.427 ms | 42.968 ms | 1.011 | [1.004, 1.017] | faster | 199756 / 199756 |
| dar/gain/osc/c1us/cached/d100/n200000 | 49.887 ms | 50.152 ms | 0.984 | [0.965, 1.003] | ~ (noise) | 110877 / 110877 |
| dar/product/osc/c1us/cached/d100/n200000 | 50.126 ms | 51.192 ms | 0.970 | [0.942, 0.999] | SLOWER | 113145 / 113145 |
| dar/gain/ppeak/cheap/plain/d100/n200000 | 26.361 ms | 26.855 ms | 0.982 | [0.975, 0.988] | SLOWER | 198638 / 198638 |
| dar/product/ppeak/cheap/plain/d100/n200000 | 32.340 ms | 33.548 ms | 0.966 | [0.958, 0.974] | SLOWER | 199438 / 199438 |
| dar/gain/ppeak/cheap/cached/d100/n200000 | 34.469 ms | 34.532 ms | 0.999 | [0.968, 1.032] | ~ (noise) | 84225 / 84225 |
| dar/product/ppeak/cheap/cached/d100/n200000 | 41.258 ms | 41.287 ms | 0.990 | [0.963, 1.018] | ~ (noise) | 104485 / 104485 |
| dar/gain/ppeak/c1us/plain/d100/n200000 | 46.023 ms | 46.502 ms | 0.990 | [0.985, 0.995] | SLOWER | 198638 / 198638 |
| dar/product/ppeak/c1us/plain/d100/n200000 | 48.653 ms | 49.642 ms | 0.978 | [0.966, 0.990] | SLOWER | 199438 / 199438 |
| dar/gain/ppeak/c1us/cached/d100/n200000 | 41.565 ms | 41.579 ms | 0.999 | [0.970, 1.029] | ~ (noise) | 84225 / 84225 |
| dar/product/ppeak/c1us/cached/d100/n200000 | 49.430 ms | 49.966 ms | 0.984 | [0.959, 1.010] | ~ (noise) | 104485 / 104485 |
| dar/product/gauss/c100us/plain/d10/n10000 | 530.475 ms | 530.469 ms | 1.000 | [0.996, 1.004] | ~ (noise) | 9938 / 9938 |
| dar/product/gauss/c100us/cached/d10/n10000 | 339.414 ms | 339.403 ms | 1.000 | [0.996, 1.004] | ~ (noise) | 4609 / 4609 |
| dar/product/gauss/c1us/cached/d10/L3/n100000 | 9.877 ms | 9.957 ms | 0.987 | [0.977, 0.998] | SLOWER | 43430 / 43432 |
| dar/product/gauss/c1us/cached/d50/L2/n100000 | 19.480 ms | 19.928 ms | 0.981 | [0.964, 0.998] | SLOWER | 63901 / 63899 |

sum of medians: A 2.6091 s, B 2.6317 s, A/B 0.991
