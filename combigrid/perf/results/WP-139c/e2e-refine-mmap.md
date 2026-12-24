A/B `e2e`: A=`WP-139c-before` B=`WP-139c-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 284.16ms | 278.82ms | 1.023 | [1.005, 1.041] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 48.12us | 48.05us | 1.077 | [0.838, 1.384] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 280.40ms | 274.72ms | 1.023 | [1.005, 1.041] | faster |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 39.10ms | 38.19ms | 1.012 | [0.979, 1.047] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 247.94ms | 246.81ms | 1.003 | [0.982, 1.024] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.37ms | 71.93ms | 1.006 | [0.990, 1.022] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 50.91us | 50.91us | 0.990 | [0.921, 1.065] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 171.63ms | 170.43ms | 1.002 | [0.978, 1.026] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 23.00ms | 22.98ms | 1.001 | [0.993, 1.010] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 532.10ms, B = 525.63ms, saved = 6.47ms (1.012x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap`: A 1.21e-06 -> B 1.21e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 38.4 MiB | 38.2 MiB | 0.996 | 0.5% / 0.2% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 40.0 MiB | 40.0 MiB | 1.001 | 0.5% / 0.7% | ~ |

Peak memory (common cases): geomean B/A = 0.998; largest B/A: `refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap` 40.0 MiB -> 40.0 MiB (1.001x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 11.1 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.1%, 0.3%, 0.1%
Round durations (s): 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 14s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
