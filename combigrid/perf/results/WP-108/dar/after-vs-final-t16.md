A/B dar pipelines: A=combigrid/perf/.work/WP-108/after/perf_dimension_adaptive_refinement B=combigrid/perf/.work/WP-108/final/perf_dimension_adaptive_refinement, 16 thread(s), 5 rounds x 5 samples, metric refine; foreign CPU load 0.3 %, 29 s

| case | A | B | speedup | 95% CI | verdict | evals A / B |
|---|---|---|---|---|---|---|
| dar/gain/gauss/cheap/plain/d100/n200000 | 22.697 ms | 22.732 ms | 0.974 | [0.927, 1.024] | ~ (noise) | 199168 / 199168 |
| dar/product/gauss/cheap/plain/d100/n200000 | 26.338 ms | 25.431 ms | 1.025 | [0.997, 1.054] | ~ (noise) | 199856 / 199856 |
| dar/gain/gauss/c1us/plain/d100/n200000 | 39.422 ms | 39.365 ms | 1.045 | [0.924, 1.182] | ~ (noise) | 199168 / 199168 |
| dar/product/gauss/c1us/plain/d100/n200000 | 43.039 ms | 43.036 ms | 0.998 | [0.993, 1.003] | ~ (noise) | 199856 / 199856 |
| dar/gain/osc/cheap/plain/d100/n200000 | 26.481 ms | 26.549 ms | 0.997 | [0.993, 1.001] | ~ (noise) | 198350 / 198350 |
| dar/product/osc/cheap/plain/d100/n200000 | 26.765 ms | 26.775 ms | 0.999 | [0.988, 1.010] | ~ (noise) | 199756 / 199756 |
| dar/gain/osc/c1us/plain/d100/n200000 | 45.224 ms | 45.154 ms | 1.001 | [0.997, 1.006] | ~ (noise) | 198350 / 198350 |
| dar/product/osc/c1us/plain/d100/n200000 | 43.046 ms | 42.936 ms | 1.007 | [0.994, 1.020] | ~ (noise) | 199756 / 199756 |
| dar/gain/ppeak/cheap/plain/d100/n200000 | 26.834 ms | 26.701 ms | 1.002 | [0.996, 1.008] | ~ (noise) | 198638 / 198638 |
| dar/product/ppeak/cheap/plain/d100/n200000 | 33.492 ms | 33.439 ms | 1.002 | [0.998, 1.005] | ~ (noise) | 199438 / 199438 |
| dar/gain/ppeak/c1us/plain/d100/n200000 | 46.368 ms | 46.379 ms | 0.999 | [0.996, 1.003] | ~ (noise) | 198638 / 198638 |
| dar/product/ppeak/c1us/plain/d100/n200000 | 49.658 ms | 49.696 ms | 1.000 | [0.995, 1.005] | ~ (noise) | 199438 / 199438 |

sum of medians: A 0.4294 s, B 0.4282 s, A/B 1.003
