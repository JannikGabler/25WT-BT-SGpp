A/B dar pipelines: A=combigrid/perf/.work/WP-108/before/perf_dimension_adaptive_refinement B=combigrid/perf/.work/WP-108/after/perf_dimension_adaptive_refinement, 16 thread(s), 5 rounds x 5 samples, metric refine; foreign CPU load 0.0 %, 177 s

| case | A | B | speedup | 95% CI | verdict | evals A / B |
|---|---|---|---|---|---|---|
| dar/gain/gauss/cheap/plain/d10/n100000 | 2.083 ms | 2.091 ms | 0.985 | [0.957, 1.014] | ~ (noise) | 99430 / 99430 |
| dar/product/gauss/cheap/plain/d10/n100000 | 2.002 ms | 2.039 ms | 0.983 | [0.968, 0.999] | SLOWER | 98886 / 98886 |
| dar/gain/gauss/cheap/cached/d10/n100000 | 5.460 ms | 5.408 ms | 1.001 | [0.993, 1.009] | ~ (noise) | 35033 / 35033 |
| dar/product/gauss/cheap/cached/d10/n100000 | 5.438 ms | 5.461 ms | 1.007 | [0.996, 1.017] | ~ (noise) | 36489 / 36489 |
| dar/gain/gauss/c1us/plain/d10/n100000 | 18.014 ms | 18.013 ms | 0.999 | [0.992, 1.006] | ~ (noise) | 99430 / 99430 |
| dar/product/gauss/c1us/plain/d10/n100000 | 14.092 ms | 14.129 ms | 0.998 | [0.994, 1.002] | ~ (noise) | 98886 / 98886 |
| dar/gain/gauss/c1us/cached/d10/n100000 | 10.805 ms | 10.691 ms | 1.008 | [0.992, 1.024] | ~ (noise) | 35033 / 35033 |
| dar/product/gauss/c1us/cached/d10/n100000 | 10.771 ms | 10.773 ms | 0.998 | [0.990, 1.006] | ~ (noise) | 36489 / 36489 |
| dar/gain/osc/cheap/plain/d10/n100000 | 2.878 ms | 2.854 ms | 0.996 | [0.985, 1.007] | ~ (noise) | 98767 / 98767 |
| dar/product/osc/cheap/plain/d10/n100000 | 2.886 ms | 2.886 ms | 0.976 | [0.932, 1.022] | ~ (noise) | 99822 / 99822 |
| dar/gain/osc/cheap/cached/d10/n100000 | 6.601 ms | 6.550 ms | 1.003 | [0.994, 1.012] | ~ (noise) | 36857 / 36857 |
| dar/product/osc/cheap/cached/d10/n100000 | 6.637 ms | 6.684 ms | 0.994 | [0.976, 1.012] | ~ (noise) | 37185 / 37185 |
| dar/gain/osc/c1us/plain/d10/n100000 | 21.865 ms | 21.870 ms | 1.001 | [0.997, 1.005] | ~ (noise) | 98767 / 98767 |
| dar/product/osc/c1us/plain/d10/n100000 | 21.390 ms | 21.387 ms | 1.000 | [0.996, 1.003] | ~ (noise) | 99822 / 99822 |
| dar/gain/osc/c1us/cached/d10/n100000 | 13.044 ms | 13.047 ms | 0.996 | [0.982, 1.010] | ~ (noise) | 36857 / 36857 |
| dar/product/osc/c1us/cached/d10/n100000 | 13.378 ms | 13.459 ms | 0.995 | [0.989, 1.001] | ~ (noise) | 37185 / 37185 |
| dar/gain/ppeak/cheap/plain/d10/n100000 | 2.048 ms | 2.042 ms | 1.002 | [0.968, 1.038] | ~ (noise) | 99467 / 99467 |
| dar/product/ppeak/cheap/plain/d10/n100000 | 2.215 ms | 2.196 ms | 1.005 | [0.991, 1.020] | ~ (noise) | 99478 / 99478 |
| dar/gain/ppeak/cheap/cached/d10/n100000 | 5.566 ms | 5.581 ms | 1.000 | [0.989, 1.011] | ~ (noise) | 32769 / 32769 |
| dar/product/ppeak/cheap/cached/d10/n100000 | 5.789 ms | 5.813 ms | 1.002 | [0.983, 1.021] | ~ (noise) | 33961 / 33961 |
| dar/gain/ppeak/c1us/plain/d10/n100000 | 17.867 ms | 17.827 ms | 1.003 | [0.995, 1.010] | ~ (noise) | 99467 / 99467 |
| dar/product/ppeak/c1us/plain/d10/n100000 | 17.686 ms | 17.651 ms | 1.002 | [0.998, 1.007] | ~ (noise) | 99478 / 99478 |
| dar/gain/ppeak/c1us/cached/d10/n100000 | 10.168 ms | 10.267 ms | 0.989 | [0.981, 0.998] | SLOWER | 32769 / 32769 |
| dar/product/ppeak/c1us/cached/d10/n100000 | 10.739 ms | 10.824 ms | 0.997 | [0.985, 1.009] | ~ (noise) | 33961 / 33961 |
| dar/gain/gauss/cheap/plain/d50/n200000 | 9.096 ms | 9.084 ms | 0.996 | [0.985, 1.007] | ~ (noise) | 199035 / 199035 |
| dar/product/gauss/cheap/plain/d50/n200000 | 9.596 ms | 9.690 ms | 0.992 | [0.982, 1.001] | ~ (noise) | 199697 / 199697 |
| dar/gain/gauss/cheap/cached/d50/n200000 | 19.916 ms | 20.257 ms | 0.988 | [0.976, 1.000] | SLOWER | 86233 / 86233 |
| dar/product/gauss/cheap/cached/d50/n200000 | 21.639 ms | 21.605 ms | 0.995 | [0.968, 1.023] | ~ (noise) | 93393 / 93393 |
| dar/gain/gauss/c1us/plain/d50/n200000 | 26.625 ms | 26.857 ms | 0.992 | [0.985, 0.999] | SLOWER | 199035 / 199035 |
| dar/product/gauss/c1us/plain/d50/n200000 | 26.606 ms | 26.669 ms | 0.999 | [0.993, 1.006] | ~ (noise) | 199697 / 199697 |
| dar/gain/gauss/c1us/cached/d50/n200000 | 26.243 ms | 26.401 ms | 0.993 | [0.978, 1.008] | ~ (noise) | 86233 / 86233 |
| dar/product/gauss/c1us/cached/d50/n200000 | 28.286 ms | 28.454 ms | 0.988 | [0.975, 1.000] | ~ (noise) | 93393 / 93393 |
| dar/gain/osc/cheap/plain/d50/n200000 | 10.226 ms | 10.335 ms | 0.985 | [0.970, 1.000] | SLOWER | 197821 / 197821 |
| dar/product/osc/cheap/plain/d50/n200000 | 10.162 ms | 10.245 ms | 0.995 | [0.984, 1.005] | ~ (noise) | 199791 / 199791 |
| dar/gain/osc/cheap/cached/d50/n200000 | 21.664 ms | 21.936 ms | 0.984 | [0.966, 1.003] | ~ (noise) | 91321 / 91321 |
| dar/product/osc/cheap/cached/d50/n200000 | 22.194 ms | 22.422 ms | 0.992 | [0.970, 1.015] | ~ (noise) | 95161 / 95161 |
| dar/gain/osc/c1us/plain/d50/n200000 | 29.651 ms | 29.733 ms | 0.994 | [0.986, 1.003] | ~ (noise) | 197821 / 197821 |
| dar/product/osc/c1us/plain/d50/n200000 | 27.618 ms | 27.613 ms | 1.000 | [0.993, 1.007] | ~ (noise) | 199791 / 199791 |
| dar/gain/osc/c1us/cached/d50/n200000 | 30.098 ms | 30.458 ms | 0.989 | [0.972, 1.007] | ~ (noise) | 91321 / 91321 |
| dar/product/osc/c1us/cached/d50/n200000 | 29.971 ms | 30.182 ms | 0.994 | [0.984, 1.004] | ~ (noise) | 95161 / 95161 |
| dar/gain/ppeak/cheap/plain/d50/n200000 | 12.561 ms | 12.660 ms | 0.989 | [0.982, 0.996] | SLOWER | 199805 / 199805 |
| dar/product/ppeak/cheap/plain/d50/n200000 | 12.849 ms | 12.923 ms | 0.993 | [0.985, 1.000] | ~ (noise) | 199817 / 199817 |
| dar/gain/ppeak/cheap/cached/d50/n200000 | 20.736 ms | 20.682 ms | 0.994 | [0.984, 1.004] | ~ (noise) | 78049 / 78049 |
| dar/product/ppeak/cheap/cached/d50/n200000 | 22.429 ms | 22.370 ms | 0.992 | [0.972, 1.012] | ~ (noise) | 85705 / 85705 |
| dar/gain/ppeak/c1us/plain/d50/n200000 | 33.348 ms | 33.369 ms | 0.999 | [0.992, 1.006] | ~ (noise) | 199805 / 199805 |
| dar/product/ppeak/c1us/plain/d50/n200000 | 29.976 ms | 29.961 ms | 0.998 | [0.989, 1.007] | ~ (noise) | 199817 / 199817 |
| dar/gain/ppeak/c1us/cached/d50/n200000 | 27.399 ms | 27.523 ms | 0.996 | [0.973, 1.020] | ~ (noise) | 78049 / 78049 |
| dar/product/ppeak/c1us/cached/d50/n200000 | 29.760 ms | 29.491 ms | 1.005 | [0.992, 1.018] | ~ (noise) | 85705 / 85705 |
| dar/gain/gauss/cheap/plain/d100/n200000 | 20.417 ms | 20.444 ms | 1.001 | [0.975, 1.028] | ~ (noise) | 199168 / 199168 |
| dar/product/gauss/cheap/plain/d100/n200000 | 22.884 ms | 22.528 ms | 1.011 | [0.996, 1.027] | ~ (noise) | 199856 / 199856 |
| dar/gain/gauss/cheap/cached/d100/n200000 | 32.218 ms | 32.500 ms | 0.994 | [0.988, 1.001] | ~ (noise) | 102245 / 102245 |
| dar/product/gauss/cheap/cached/d100/n200000 | 39.879 ms | 40.110 ms | 1.086 | [0.895, 1.318] | ~ (noise) | 112841 / 112841 |
| dar/gain/gauss/c1us/plain/d100/n200000 | 36.950 ms | 37.262 ms | 0.992 | [0.979, 1.006] | ~ (noise) | 199168 / 199168 |
| dar/product/gauss/c1us/plain/d100/n200000 | 40.170 ms | 40.744 ms | 0.989 | [0.980, 0.997] | SLOWER | 199856 / 199856 |
| dar/gain/gauss/c1us/cached/d100/n200000 | 38.073 ms | 38.709 ms | 0.987 | [0.982, 0.991] | SLOWER | 102245 / 102245 |
| dar/product/gauss/c1us/cached/d100/n200000 | 46.082 ms | 47.315 ms | 0.965 | [0.932, 0.999] | SLOWER | 112841 / 112841 |
| dar/gain/osc/cheap/plain/d100/n200000 | 23.440 ms | 23.816 ms | 0.983 | [0.978, 0.988] | SLOWER | 198350 / 198350 |
| dar/product/osc/cheap/plain/d100/n200000 | 24.382 ms | 23.749 ms | 1.025 | [1.013, 1.038] | faster | 199756 / 199756 |
| dar/gain/osc/cheap/cached/d100/n200000 | 38.821 ms | 38.717 ms | 0.999 | [0.971, 1.027] | ~ (noise) | 110877 / 110877 |
| dar/product/osc/cheap/cached/d100/n200000 | 39.796 ms | 39.298 ms | 1.005 | [0.953, 1.060] | ~ (noise) | 113145 / 113145 |
| dar/gain/osc/c1us/plain/d100/n200000 | 43.462 ms | 43.212 ms | 1.007 | [1.001, 1.012] | faster | 198350 / 198350 |
| dar/product/osc/c1us/plain/d100/n200000 | 41.668 ms | 40.732 ms | 1.024 | [1.017, 1.032] | faster | 199756 / 199756 |
| dar/gain/osc/c1us/cached/d100/n200000 | 46.952 ms | 46.918 ms | 0.998 | [0.974, 1.023] | ~ (noise) | 110877 / 110877 |
| dar/product/osc/c1us/cached/d100/n200000 | 47.237 ms | 47.418 ms | 0.998 | [0.977, 1.020] | ~ (noise) | 113145 / 113145 |
| dar/gain/ppeak/cheap/plain/d100/n200000 | 24.405 ms | 24.735 ms | 0.988 | [0.981, 0.996] | SLOWER | 198638 / 198638 |
| dar/product/ppeak/cheap/plain/d100/n200000 | 30.320 ms | 30.607 ms | 0.987 | [0.978, 0.995] | SLOWER | 199438 / 199438 |
| dar/gain/ppeak/cheap/cached/d100/n200000 | 33.908 ms | 33.929 ms | 1.001 | [0.974, 1.028] | ~ (noise) | 84225 / 84225 |
| dar/product/ppeak/cheap/cached/d100/n200000 | 39.468 ms | 39.176 ms | 1.004 | [0.987, 1.022] | ~ (noise) | 104485 / 104485 |
| dar/gain/ppeak/c1us/plain/d100/n200000 | 44.464 ms | 44.727 ms | 0.995 | [0.989, 1.000] | ~ (noise) | 198638 / 198638 |
| dar/product/ppeak/c1us/plain/d100/n200000 | 46.625 ms | 47.431 ms | 0.984 | [0.977, 0.991] | SLOWER | 199438 / 199438 |
| dar/gain/ppeak/c1us/cached/d100/n200000 | 40.783 ms | 40.864 ms | 0.988 | [0.970, 1.006] | ~ (noise) | 84225 / 84225 |
| dar/product/ppeak/c1us/cached/d100/n200000 | 47.286 ms | 47.204 ms | 0.998 | [0.979, 1.018] | ~ (noise) | 104485 / 104485 |
| dar/product/gauss/c100us/plain/d10/n10000 | 531.661 ms | 531.372 ms | 1.000 | [0.997, 1.004] | ~ (noise) | 9938 / 9938 |
| dar/product/gauss/c100us/cached/d10/n10000 | 340.091 ms | 340.075 ms | 1.000 | [0.996, 1.003] | ~ (noise) | 4609 / 4609 |
| dar/product/gauss/c1us/cached/d10/L3/n100000 | 9.983 ms | 10.019 ms | 0.997 | [0.989, 1.005] | ~ (noise) | 43635 / 43468 |
| dar/product/gauss/c1us/cached/d50/L2/n100000 | 19.138 ms | 19.388 ms | 0.991 | [0.972, 1.011] | ~ (noise) | 63858 / 63885 |

sum of medians: A 2.5586 s, B 2.5635 s, A/B 0.998
