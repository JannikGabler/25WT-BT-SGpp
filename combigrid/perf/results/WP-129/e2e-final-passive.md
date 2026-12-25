A/B `e2e`: A=`WP-129-before` B=`WP-129-final`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | total | 169.15ms | 171.06ms | 0.988 | [0.966, 1.010] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | generation | 35.09us | 36.00us | 0.984 | [0.911, 1.063] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | refine | 139.91ms | 141.71ms | 0.987 | [0.960, 1.016] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.92ms | 9.02ms | 0.918 | [0.817, 1.033] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | total | 179.25ms | 180.25ms | 0.997 | [0.975, 1.020] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | generation | 36.88us | 37.85us | 0.940 | [0.835, 1.057] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | refine | 149.25ms | 149.93ms | 1.003 | [0.979, 1.026] | ~ (noise) |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | update | 8.87ms | 8.92ms | 1.007 | [0.951, 1.066] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | total | 181.39ms | 178.92ms | 0.974 | [0.898, 1.058] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | operator | 21.58ms | 21.83ms | 0.936 | [0.833, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | generation | 37.92us | 38.17us | 0.958 | [0.841, 1.091] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | refine | 135.62ms | 132.70ms | 0.973 | [0.890, 1.064] | ~ (noise) |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | update | 6.73ms | 6.59ms | 0.933 | [0.695, 1.253] | ~ (noise) |

Sum of medians (total, common cases, group refine/ expensive): A = 529.79ms, B = 530.24ms, saved = -441638.0ns (0.999x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached`: A 1.48e-05 -> B 1.48e-05 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d50/root/product/s10/n1M/c1us-cached | 194.4 MiB | 194.2 MiB | 0.999 | 0.1% / 0.3% | ~ |
| refine/sg/cc-gauss-m4/b1/d50/root/product/s10/n1M/c1us-cached | 204.3 MiB | 204.3 MiB | 1.000 | 0.4% / 0.4% | ~ |
| refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached | 165.5 MiB | 165.6 MiB | 1.001 | 0.7% / 0.8% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached` 165.5 MiB -> 165.6 MiB (1.001x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.8 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.0%, 0.1%, 0.1%, 0.0%, 0.0%, 0.0%, 0.0%, 0.2%
Round durations (s): 3, 3, 3, 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 24s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "passive"}
