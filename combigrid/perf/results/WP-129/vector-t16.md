A/B dar pipelines: A=combigrid/benchmarks/perf/perf_dimension_adaptive_refinement B=combigrid/benchmarks/perf/perf_dimension_adaptive_refinement, 16 thread(s), 5 rounds x 5 samples, metric refine; foreign CPU load 0.1 %, 10 s

| case | A | B | speedup | 95% CI | verdict | evals A / B |
|---|---|---|---|---|---|---|
| dar/vec/gauss/cheap/plain/d10/m4/n100000 | 2.814 ms | 2.821 ms | 1.002 | [0.991, 1.014] | ~ (noise) | 99836 / 99836 |
| dar/vec/gauss/cheap/plain/d10/m16/n100000 | 7.056 ms | 7.058 ms | 1.000 | [0.974, 1.027] | ~ (noise) | 99486 / 99486 |
| dar/vec/gauss/cheap/cached/d10/m4/n100000 | 5.800 ms | 5.854 ms | 0.996 | [0.973, 1.018] | ~ (noise) | 35913 / 35913 |
| dar/vec/gauss/cheap/cached/d10/m16/n100000 | 8.339 ms | 8.229 ms | 0.995 | [0.946, 1.045] | ~ (noise) | 35913 / 35913 |
| dar/vec/gauss/cheap/plain/d50/m4/n200000 | 13.648 ms | 13.566 ms | 1.006 | [0.987, 1.024] | ~ (noise) | 199722 / 199722 |
| dar/vec/gauss/cheap/plain/d50/m16/n200000 | 30.338 ms | 30.276 ms | 0.999 | [0.992, 1.006] | ~ (noise) | 199112 / 199112 |
| dar/vec/gauss/cheap/cached/d50/m4/n200000 | 28.864 ms | 28.916 ms | 0.992 | [0.965, 1.020] | ~ (noise) | 93393 / 93393 |
| dar/vec/gauss/cheap/cached/d50/m16/n200000 | 39.188 ms | 39.971 ms | 0.982 | [0.959, 1.005] | ~ (noise) | 93393 / 93393 |

sum of medians: A 0.1360 s, B 0.1367 s, A/B 0.995
