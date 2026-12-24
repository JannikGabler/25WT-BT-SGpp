A/B `e2e`: A=`WP-139c-before` B=`WP-139c-after2`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.65ms | 73.92ms | 1.123 | [1.094, 1.152] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.78ms | 73.18ms | 1.097 | [1.086, 1.109] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 631.57us | 672.99us | 0.562 | [0.244, 1.291] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.85ms | 186.03ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 185.15ms | 185.48ms | 1.001 | [0.994, 1.007] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 452.92us | 476.73us | 0.935 | [0.725, 1.206] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 225.12ms | 224.62ms | 1.000 | [0.990, 1.010] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 224.25ms | 223.95ms | 0.999 | [0.989, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 524.02us | 533.58us | 0.979 | [0.911, 1.052] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | total | 50.76ms | 50.68ms | 0.994 | [0.919, 1.075] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | operator | 50.43ms | 50.33ms | 0.994 | [0.919, 1.075] | ~ (noise) |
| interp/dsg/cc/b0/d2/L12/p64 | generation | 200.44us | 194.44us | 0.996 | [0.897, 1.105] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | total | 42.37ms | 42.39ms | 1.002 | [0.993, 1.012] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | operator | 42.17ms | 42.21ms | 1.002 | [0.992, 1.011] | ~ (noise) |
| interp/dsg/cc/b0/d3/L9/p64 | generation | 130.39us | 131.23us | 0.990 | [0.949, 1.032] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | total | 175.91ms | 176.55ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | operator | 175.72ms | 176.35ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| interp/dsg/cc/b0/d5/L6/p64 | generation | 139.40us | 137.66us | 1.040 | [0.974, 1.111] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | total | 3.15ms | 2.86ms | 0.853 | [0.582, 1.250] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | operator | 3.04ms | 2.75ms | 0.849 | [0.574, 1.255] | ~ (noise) |
| interp/dsg/equi/b0/d3/L5/p64 | generation | 60.97us | 61.04us | 1.036 | [0.897, 1.198] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | total | 237.01ms | 237.37ms | 0.997 | [0.976, 1.019] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | operator | 72.15ms | 72.02ms | 0.999 | [0.984, 1.015] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | generation | 52.45us | 53.64us | 1.076 | [0.885, 1.310] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | refine | 159.05ms | 159.53ms | 0.998 | [0.985, 1.012] | ~ (noise) |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | update | 21.51ms | 21.49ms | 0.995 | [0.974, 1.016] | ~ (noise) |

Sum of medians (total, common cases, group suite): A = 766.80ms, B = 757.03ms, saved = 9.77ms (1.013x)
Sum of medians (total, common cases, group refine/): A = 237.01ms, B = 237.37ms, saved = -358981.0ns (0.998x)
Result sanity (rel. error vs exact): worst growth in `quad/dsg/equi-exp/b0/d3/L16`: A 1.14e-12 -> B 1.14e-12 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/dsg/equi-exp/b0/d3/L16 | 46.4 MiB | 40.3 MiB | 0.868 | 2.3% / 1.6% | MEM- |
| quad/dsg/equi-exp/b0/d5/L12 | 19.7 MiB | 19.0 MiB | 0.963 | 2.5% / 3.4% | MEM- |
| quad/dsg/cc-uq/b0/d5/L12 | 19.8 MiB | 19.1 MiB | 0.963 | 3.0% / 2.2% | MEM- |
| interp/dsg/cc/b0/d2/L12/p64 | 16.2 MiB | 16.0 MiB | 0.989 | 3.9% / 2.4% | ~ |
| interp/dsg/cc/b0/d3/L9/p64 | 13.1 MiB | 13.1 MiB | 1.004 | 2.5% / 1.4% | ~ |
| interp/dsg/cc/b0/d5/L6/p64 | 13.0 MiB | 13.0 MiB | 1.002 | 0.8% / 0.9% | ~ |
| interp/dsg/equi/b0/d3/L5/p64 | 12.8 MiB | 13.0 MiB | 1.011 | 0.9% / 1.3% | ~ |
| refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap | 46.6 MiB | 48.7 MiB | 1.045 | 0.3% / 0.3% | MEM+ |

Peak memory (common cases): geomean B/A = 0.979; largest B/A: `refine/dsg/cc-gauss/b1/d100/root/product/s10/n2M/then-quad-osc/cheap` 46.6 MiB -> 48.7 MiB (1.045x); 1 MEM+, 3 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.7 MiB, B 10.8 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 1.0%, 0.2%, 0.2%
Round durations (s): 6, 6, 6, 6, 6 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 30s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
