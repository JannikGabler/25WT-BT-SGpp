A/B `e2e`: A=`WP-136-before` B=`WP-136-after`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 254.11ms | 252.24ms | 1.007 | [0.903, 1.124] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 238.42ms | 234.86ms | 1.014 | [0.907, 1.132] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 16.05ms | 16.16ms | 0.986 | [0.885, 1.097] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 244.83ms | 246.01ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 244.42ms | 245.62ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 339.36us | 335.03us | 1.013 | [0.887, 1.156] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 496.62ms | 493.68ms | 1.004 | [0.993, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 496.19ms | 493.26ms | 1.004 | [0.993, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 343.41us | 352.56us | 0.996 | [0.928, 1.068] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 908.97ms | 906.47ms | 1.010 | [0.984, 1.038] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | operator | 908.76ms | 906.24ms | 1.010 | [0.984, 1.038] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 177.26us | 178.37us | 1.014 | [0.852, 1.208] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 244.10ms | 244.11ms | 1.000 | [0.995, 1.005] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 242.04ms | 242.04ms | 1.000 | [0.992, 1.008] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.72ms | 1.72ms | 1.000 | [0.827, 1.209] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 493.39ms | 493.20ms | 1.010 | [0.941, 1.085] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 488.49ms | 488.37ms | 1.011 | [0.942, 1.086] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 3.63ms | 3.62ms | 0.907 | [0.634, 1.298] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 210.65ms | 209.28ms | 1.007 | [0.994, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 203.68ms | 203.20ms | 1.006 | [0.997, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 4.48ms | 4.56ms | 1.021 | [0.755, 1.380] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.392s | 2.388s | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.391s | 2.388s | 1.001 | [0.993, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 380.00us | 375.74us | 0.717 | [0.281, 1.827] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 416.18ms | 418.33ms | 1.018 | [0.941, 1.100] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 364.81ms | 362.22ms | 1.024 | [0.936, 1.122] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 54.00ms | 51.49ms | 0.998 | [0.863, 1.153] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.02ms | 71.19ms | 0.998 | [0.982, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 69.95ms | 70.11ms | 0.997 | [0.981, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 1.05ms | 1.05ms | 1.018 | [1.001, 1.034] | faster |
| quad/sg/cc-uq/b0/d5/L10 | total | 314.48ms | 315.00ms | 1.003 | [0.992, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 314.03ms | 314.56ms | 1.003 | [0.992, 1.014] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 388.87us | 380.91us | 0.995 | [0.880, 1.125] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 699.02ms | 693.69ms | 1.005 | [0.994, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 698.57ms | 693.22ms | 1.005 | [0.994, 1.016] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 365.97us | 377.84us | 0.972 | [0.901, 1.048] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.316s | 1.312s | 1.003 | [0.996, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.316s | 1.312s | 1.003 | [0.996, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 194.86us | 193.46us | 1.022 | [0.769, 1.358] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 83.39ms | 83.03ms | 1.007 | [0.997, 1.017] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.26ms | 79.85ms | 1.009 | [1.001, 1.018] | faster |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 647.29us | 636.67us | 0.995 | [0.813, 1.218] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 185.95ms | 185.59ms | 1.006 | [0.987, 1.026] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 185.16ms | 184.77ms | 1.007 | [0.988, 1.026] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 447.26us | 451.10us | 0.997 | [0.773, 1.287] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.084s | 1.081s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.083s | 1.079s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 1.13ms | 1.15ms | 0.992 | [0.845, 1.165] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.201s | 5.205s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.199s | 5.203s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 1.29ms | 1.30ms | 0.945 | [0.712, 1.254] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.131s | 1.128s | 1.002 | [0.998, 1.006] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.112s | 1.109s | 1.001 | [0.997, 1.005] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 11.36ms | 11.41ms | 0.994 | [0.852, 1.160] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.082s | 1.083s | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.048s | 1.049s | 0.999 | [0.995, 1.003] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 20.44ms | 20.25ms | 1.011 | [0.982, 1.042] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 227.38ms | 227.41ms | 0.996 | [0.983, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 226.74ms | 226.77ms | 0.998 | [0.992, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 526.74us | 516.89us | 0.696 | [0.241, 2.014] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.386s | 1.389s | 1.001 | [0.991, 1.011] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.384s | 1.387s | 1.001 | [0.990, 1.011] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 1.17ms | 1.18ms | 0.962 | [0.840, 1.101] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.684s | 6.686s | 1.001 | [0.995, 1.007] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.682s | 6.684s | 1.001 | [0.996, 1.005] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 1.29ms | 1.29ms | 0.935 | [0.612, 1.429] | ~ (noise) |

Sum of medians (total, common cases): A = 25.127s, B = 25.111s, saved = 16.06ms (1.001x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 98.5 MiB | 99.7 MiB | 1.012 | 19.0% / 17.0% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 12.9 MiB | 12.9 MiB | 1.004 | 1.9% / 1.8% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.007 | 1.6% / 1.5% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 12.9 MiB | 12.9 MiB | 1.001 | 1.1% / 0.9% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.9 MiB | 14.0 MiB | 1.003 | 0.8% / 3.0% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 16.2 MiB | 16.1 MiB | 0.993 | 1.3% / 1.0% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 17.1 MiB | 17.2 MiB | 1.005 | 2.2% / 1.0% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.1 MiB | 13.0 MiB | 0.994 | 1.2% / 0.6% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 178.6 MiB | 165.9 MiB | 0.929 | 7.7% / 4.3% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.2 MiB | 15.3 MiB | 1.008 | 2.6% / 6.6% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.0 MiB | 13.1 MiB | 1.005 | 1.2% / 1.5% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.2 MiB | 13.2 MiB | 0.998 | 1.1% / 1.8% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.0 MiB | 13.0 MiB | 1.002 | 2.2% / 0.8% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 46.1 MiB | 45.3 MiB | 0.984 | 1.6% / 3.4% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 20.1 MiB | 19.6 MiB | 0.976 | 3.7% / 2.9% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 28.6 MiB | 28.3 MiB | 0.987 | 6.4% / 3.6% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 26.2 MiB | 26.3 MiB | 1.004 | 5.1% / 4.3% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 34.2 MiB | 34.4 MiB | 1.003 | 0.5% / 1.8% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 52.4 MiB | 52.6 MiB | 1.003 | 0.3% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 19.7 MiB | 20.2 MiB | 1.024 | 5.2% / 3.2% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.1 MiB | 29.0 MiB | 0.997 | 4.6% / 4.2% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 26.4 MiB | 26.4 MiB | 1.002 | 9.9% / 9.8% | ~ |

Peak memory (common cases): geomean B/A = 0.997; largest B/A: `quad/dsg/cc-uq/b0/d5/L12` 19.7 MiB -> 20.2 MiB (1.024x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 11.1 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.3%, 0.2%, 0.2%, 0.2%, 0.2%
Round durations (s): 105, 105, 105, 105, 105 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 525s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
