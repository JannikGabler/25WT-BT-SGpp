A/B `e2e`: A=`WP-136-before` B=`WP-136-extract`, 16 thread(s), 10 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | total | 162.11ms | 164.64ms | 0.982 | [0.977, 0.987] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | generation | 46.55us | 45.01us | 1.063 | [0.985, 1.148] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | refine | 158.66ms | 160.76ms | 0.984 | [0.980, 0.989] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | update | 21.45ms | 21.50ms | 0.990 | [0.973, 1.007] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | total | 93.49ms | 95.16ms | 0.980 | [0.974, 0.986] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | generation | 43.93us | 40.72us | 1.082 | [1.058, 1.107] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | refine | 90.00ms | 91.46ms | 0.982 | [0.976, 0.988] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | update | 4.64ms | 4.66ms | 0.962 | [0.881, 1.051] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | total | 252.07ms | 262.97ms | 0.960 | [0.955, 0.965] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | generation | 48.23us | 46.44us | 1.024 | [0.983, 1.066] | ~ (noise) |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | refine | 246.43ms | 255.85ms | 0.964 | [0.959, 0.969] | SLOWER |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | update | 35.94ms | 36.12ms | 0.997 | [0.992, 1.003] | ~ (noise) |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | total | 123.74ms | 126.33ms | 0.982 | [0.978, 0.985] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | generation | 43.79us | 40.93us | 1.062 | [1.024, 1.101] | faster |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | refine | 120.94ms | 123.01ms | 0.984 | [0.981, 0.986] | SLOWER |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | update | 3.15ms | 3.15ms | 0.988 | [0.971, 1.006] | ~ (noise) |

Sum of medians (total, common cases, group refine/): A = 507.67ms, B = 522.77ms, saved = -15099664.0ns (0.971x)
Sum of medians (total, common cases, group refine/ expensive): A = 123.74ms, B = 126.33ms, saved = -2580061.0ns (0.980x)
Result sanity (rel. error vs exact): worst growth in `refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap`: A 8.94e-06 -> B 8.94e-06 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| refine/sg/cc-gauss/b1/d100/root/product/s10/n2M/cheap | 33.8 MiB | 35.7 MiB | 1.053 | 1.0% / 0.5% | MEM+ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n2M/cheap | 33.6 MiB | 35.3 MiB | 1.053 | 0.8% / 0.6% | MEM+ |
| refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap | 46.2 MiB | 55.7 MiB | 1.206 | 0.6% / 0.2% | MEM+ |
| refine/sg/cc-gauss/b1/d100/root/product/s1/n1M/c1us | 29.5 MiB | 31.2 MiB | 1.059 | 1.1% / 0.6% | MEM+ |

Peak memory (common cases): geomean B/A = 1.091; largest B/A: `refine/sg/cc-gauss/bnone/d100/root/product/s10/n1M/cheap` 46.2 MiB -> 55.7 MiB (1.206x); 4 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.5 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.2%, 0.2%, 0.1%, 0.2%, 0.2%, 0.1%, 0.2%, 0.2%, 0.2%
Round durations (s): 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 38s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
