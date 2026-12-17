A/B `e2e`: A=`WP-128-before` B=`WP-128-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.60ms | 256.43ms | 0.996 | [0.892, 1.111] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 239.63ms | 239.77ms | 1.000 | [0.895, 1.117] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 15.96ms | 15.57ms | 1.017 | [0.914, 1.133] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.26ms | 243.28ms | 1.004 | [0.993, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 243.87ms | 242.93ms | 1.004 | [0.992, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 380.00us | 297.45us | 1.273 | [1.115, 1.453] | faster |
| quad/sg/equi-exp/b0/d7/L7 | total | 492.21ms | 491.26ms | 1.001 | [0.991, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 491.72ms | 490.83ms | 1.001 | [0.991, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 418.97us | 356.75us | 1.186 | [1.104, 1.275] | faster |
| quad/sg/equi-exp/b0/d10/L4 | total | 892.33ms | 892.42ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 892.08ms | 892.21ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 206.31us | 177.12us | 1.168 | [0.981, 1.391] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.11ms | 239.90ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.02ms | 237.82ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.72ms | 1.72ms | 0.999 | [0.826, 1.208] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 487.05ms | 491.11ms | 0.987 | [0.916, 1.063] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 482.17ms | 483.87ms | 0.987 | [0.914, 1.067] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.66ms | 3.63ms | 1.006 | [0.898, 1.127] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 207.58ms | 207.96ms | 0.998 | [0.985, 1.010] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 201.42ms | 201.87ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.57ms | 4.54ms | 0.987 | [0.730, 1.333] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 655.12ms | 654.23ms | 1.003 | [0.951, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 651.70ms | 650.97ms | 1.002 | [0.950, 1.057] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 1.42ms | 1.24ms | 1.222 | [0.980, 1.523] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 324.21ms | 323.35ms | 1.001 | [0.985, 1.018] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 314.14ms | 313.61ms | 1.001 | [0.978, 1.025] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 3.59ms | 3.58ms | 0.950 | [0.798, 1.129] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 20.07ms | 19.90ms | 1.009 | [1.003, 1.016] | faster |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.10ms | 17.04ms | 1.001 | [0.952, 1.053] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 1.34ms | 1.19ms | 1.117 | [1.063, 1.174] | faster |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.07ms | 2.06ms | 0.993 | [0.959, 1.028] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.21ms | 0.977 | [0.903, 1.058] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 414.57us | 398.37us | 1.054 | [0.996, 1.115] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | total | 1.563s | 1.564s | 1.000 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | operator | 1.562s | 1.563s | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | generation | 542.25us | 300.81us | 1.605 | [1.195, 2.155] | faster |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | total | 551.17ms | 550.93ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | operator | 550.28ms | 550.31ms | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | generation | 504.04us | 272.31us | 1.812 | [1.650, 1.990] | faster |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | total | 1.843s | 1.845s | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | operator | 1.842s | 1.845s | 0.999 | [0.995, 1.003] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | generation | 545.53us | 323.43us | 1.455 | [0.997, 2.124] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | total | 496.95ms | 496.63ms | 1.001 | [0.977, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | operator | 493.01ms | 493.01ms | 1.000 | [0.977, 1.025] | ~ (noise) |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.93ms | 1.67ms | 1.162 | [1.139, 1.186] | faster |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | total | 316.03ms | 316.05ms | 1.001 | [0.997, 1.005] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | operator | 311.77ms | 311.95ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | generation | 1.95ms | 1.67ms | 1.318 | [0.927, 1.874] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | total | 336.37ms | 334.18ms | 1.006 | [0.998, 1.015] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | generation | 34.43us | 39.67us | 0.798 | [0.666, 0.955] | SLOWER |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | refine | 333.73ms | 332.14ms | 1.005 | [0.996, 1.013] | ~ (noise) |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | update | 455.36us | 541.68us | 0.853 | [0.806, 0.902] | SLOWER |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | total | 70.18ms | 69.71ms | 1.005 | [0.992, 1.017] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | generation | 22.98us | 28.22us | 0.892 | [0.654, 1.218] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | refine | 69.95ms | 69.48ms | 1.005 | [0.993, 1.017] | ~ (noise) |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | update | 3.01ms | 2.91ms | 1.032 | [1.013, 1.050] | faster |

Sum of medians (total, common cases, group suite): A = 3.820s, B = 3.822s, saved = -2293227.0ns (0.999x)
Sum of medians (total, common cases, group expensive/): A = 4.771s, B = 4.772s, saved = -1775914.0ns (1.000x)
Sum of medians (total, common cases, group refine/): A = 406.55ms, B = 403.89ms, saved = 2.66ms (1.007x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 91.3 MiB | 75.8 MiB | 0.831 | 4.7% / 1.0% | MEM- |
| quad/sg/equi-exp/b0/d5/L10 | 12.6 MiB | 12.1 MiB | 0.961 | 2.3% / 1.2% | MEM- |
| quad/sg/equi-exp/b0/d7/L7 | 12.5 MiB | 12.0 MiB | 0.966 | 4.4% / 3.3% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.6 MiB | 12.0 MiB | 0.948 | 1.8% / 2.2% | MEM- |
| quad/sg/equi-exp/b1/d10/L7 | 12.9 MiB | 13.0 MiB | 1.004 | 2.1% / 1.9% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 15.2 MiB | 15.3 MiB | 1.002 | 2.0% / 0.6% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 16.2 MiB | 16.2 MiB | 0.999 | 1.4% / 1.1% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 12.8 MiB | 12.7 MiB | 0.993 | 0.4% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 14.0 MiB | 14.1 MiB | 1.005 | 0.8% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 12.5 MiB | 12.4 MiB | 0.991 | 1.0% / 1.8% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.3 MiB | 12.3 MiB | 0.993 | 1.1% / 3.3% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us | 12.3 MiB | 12.3 MiB | 0.997 | 2.0% / 0.8% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d15/S6/n300/c100us | 12.3 MiB | 12.2 MiB | 0.993 | 1.2% / 2.2% | ~ |
| expensive/mivec/sg/cc-exp/b1/d15/S6/n300/c100us-ramp | 12.2 MiB | 12.2 MiB | 1.003 | 1.5% / 1.7% | ~ |
| expensive/mivec/sg/cc-exp/b1/d20/S10/n300/c1us | 12.8 MiB | 12.6 MiB | 0.987 | 1.4% / 1.2% | ~ |
| expensive/mivec/dsg/cc-exp/b1/d20/S10/n300/c1us | 13.1 MiB | 13.0 MiB | 0.993 | 1.0% / 1.3% | ~ |
| refine/sg/cc-cont/b0/d2/root/product/s10/n16M/cheap | 37.5 MiB | 37.5 MiB | 0.998 | 0.4% / 0.3% | ~ |
| refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap | 13.3 MiB | 13.5 MiB | 1.010 | 1.6% / 2.2% | ~ |

Peak memory (common cases): geomean B/A = 0.981; largest B/A: `refine/sg/cc-cont/b1/d5/root/product/s10/n16M/cheap` 13.3 MiB -> 13.5 MiB (1.010x); 0 MEM+, 3 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 9.9 MiB, B 10.1 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.1%, 0.2%, 0.1%, 0.2%
Round durations (s): 37, 37, 37, 37, 37 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 183s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
