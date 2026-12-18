A/B `e2e`: A=`WP-109-staged` B=`WP-109-staged`, 16 thread(s), 8 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 239.78ms | 239.10ms | 0.998 | [0.988, 1.008] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.82ms | 72.71ms | 1.001 | [0.990, 1.012] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 53.25us | 53.01us | 1.004 | [0.882, 1.144] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 160.69ms | 160.48ms | 0.997 | [0.986, 1.008] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | indicator | 43.74ms | 43.72ms | 0.988 | [0.965, 1.011] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | engine | 95.35ms | 94.98ms | 1.001 | [0.987, 1.016] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.48ms | 21.49ms | 0.997 | [0.990, 1.003] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | setup | 10.20us | 10.02us | 1.121 | [0.841, 1.495] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | total | 213.32ms | 210.55ms | 1.013 | [0.997, 1.028] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | operator | 41.86ms | 41.84ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | generation | 40.72us | 37.89us | 1.118 | [0.953, 1.313] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | refine | 142.24ms | 141.17ms | 1.011 | [0.990, 1.032] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | indicator | 103.53ms | 102.75ms | 1.012 | [0.985, 1.039] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | engine | 30.21ms | 29.94ms | 1.008 | [0.990, 1.025] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | update | 8.84ms | 8.76ms | 1.009 | [0.988, 1.031] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | setup | 9.04us | 7.58us | 1.124 | [1.014, 1.245] | faster |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | total | 194.73ms | 194.74ms | 1.002 | [0.997, 1.007] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | operator | 32.88ms | 32.95ms | 0.995 | [0.985, 1.005] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | generation | 28.56us | 28.63us | 1.013 | [0.968, 1.059] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | refine | 161.74ms | 161.70ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | indicator | 161.14ms | 161.09ms | 1.003 | [0.998, 1.009] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | engine | 482.46us | 495.17us | 1.004 | [0.928, 1.086] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | update | 116.63us | 120.23us | 0.995 | [0.937, 1.057] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | setup | 6.29us | 6.29us | 1.014 | [0.865, 1.189] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 239.78ms, B = 239.10ms, saved = 680.60us (1.003x)
Sum of medians (total, common cases, group refine/ expensive): A = 408.05ms, B = 405.29ms, saved = 2.76ms (1.007x)
Result sanity (rel. error vs exact): worst growth in `refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 46.8 MiB | 46.8 MiB | 1.000 | 0.6% / 0.6% | ~ |
| refine/dsg/cc-gauss/b1/d50/root/product/s10/n1M/then-quad-osc/c1us-cached | 196.8 MiB | 196.8 MiB | 1.000 | 0.3% / 0.3% | ~ |
| refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us | 13.2 MiB | 13.2 MiB | 1.001 | 1.8% / 2.0% | ~ |

Peak memory (common cases): geomean B/A = 1.000; largest B/A: `refine/dsg/cc-gauss/b1/d10/root/product/s1/n10k/then-quad-osc/c100us` 13.2 MiB -> 13.2 MiB (1.001x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.5 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.1%, 0.3%, 0.1%, 0.2%, 0.1%, 0.2%, 0.1%
Round durations (s): 3, 3, 4, 3, 3, 3, 3, 3 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 28s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
