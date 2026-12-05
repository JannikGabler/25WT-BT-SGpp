A/B `e2e`: A=`WP-104-before` B=`WP-104-after-v3`, 16 thread(s), 5 rounds (interleaved processes) x 1 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_e2e.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | total | 258.42ms | 253.93ms | 1.019 | [0.913, 1.137] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | operator | 241.67ms | 238.30ms | 1.015 | [0.908, 1.133] | ~ (noise) |
| quad/sg/equi-exp/b0/d2/L20 | generation | 17.76ms | 15.60ms | 1.084 | [0.974, 1.207] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | total | 247.30ms | 245.62ms | 1.008 | [0.967, 1.051] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | operator | 245.74ms | 243.88ms | 1.009 | [0.968, 1.052] | ~ (noise) |
| quad/sg/equi-exp/b0/d5/L10 | generation | 1.57ms | 1.62ms | 0.886 | [0.628, 1.249] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | total | 495.15ms | 492.02ms | 1.005 | [0.994, 1.015] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | operator | 492.24ms | 490.32ms | 1.003 | [0.993, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b0/d7/L7 | generation | 1.50ms | 1.52ms | 1.336 | [0.744, 2.397] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | total | 898.74ms | 893.87ms | 1.008 | [1.001, 1.014] | faster |
| quad/sg/equi-exp/b0/d10/L4 | operator | 895.23ms | 891.35ms | 1.007 | [0.999, 1.016] | ~ (noise) |
| quad/sg/equi-exp/b0/d10/L4 | generation | 2.14ms | 2.18ms | 1.031 | [0.588, 1.808] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | total | 240.74ms | 240.13ms | 1.006 | [0.999, 1.012] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | operator | 238.73ms | 238.09ms | 1.006 | [0.997, 1.014] | ~ (noise) |
| quad/sg/equi-exp/b1/d10/L7 | generation | 1.37ms | 1.38ms | 0.971 | [0.803, 1.174] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | total | 490.41ms | 489.71ms | 1.006 | [0.993, 1.019] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | operator | 482.04ms | 481.24ms | 1.006 | [0.992, 1.020] | ~ (noise) |
| quad/sg/equi-exp/b1/d15/L6 | generation | 6.00ms | 5.97ms | 1.006 | [0.898, 1.126] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | total | 213.86ms | 215.41ms | 0.987 | [0.932, 1.044] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | operator | 203.21ms | 204.39ms | 0.985 | [0.934, 1.039] | ~ (noise) |
| quad/sg/equi-exp/b1/d20/L5 | generation | 7.75ms | 8.04ms | 1.008 | [0.746, 1.363] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | total | 2.403s | 2.399s | 1.001 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | operator | 2.401s | 2.397s | 1.001 | [0.992, 1.009] | ~ (noise) |
| quad/sg/equi-sin/b0/d7/L7 | generation | 1.54ms | 1.55ms | 1.081 | [0.855, 1.368] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | total | 435.19ms | 442.40ms | 1.019 | [0.944, 1.100] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | operator | 382.18ms | 388.06ms | 1.017 | [0.932, 1.110] | ~ (noise) |
| quad/sg/cc-uq/b0/d2/L20 | generation | 51.15ms | 51.20ms | 0.973 | [0.842, 1.125] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | total | 71.71ms | 71.95ms | 1.005 | [0.986, 1.025] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | operator | 70.70ms | 70.95ms | 1.005 | [0.985, 1.025] | ~ (noise) |
| quad/sg/cc-uq/b0/d3/L14 | generation | 973.58us | 977.42us | 1.028 | [0.934, 1.131] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | total | 320.52ms | 319.72ms | 1.004 | [0.998, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | operator | 318.59ms | 318.12ms | 1.003 | [0.997, 1.010] | ~ (noise) |
| quad/sg/cc-uq/b0/d5/L10 | generation | 1.55ms | 1.54ms | 1.168 | [0.748, 1.824] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | total | 687.39ms | 687.07ms | 1.007 | [0.994, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | operator | 685.86ms | 685.39ms | 1.007 | [0.994, 1.020] | ~ (noise) |
| quad/sg/cc-uq/b0/d7/L7 | generation | 1.48ms | 1.51ms | 0.991 | [0.892, 1.102] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | total | 1.300s | 1.301s | 0.999 | [0.988, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | operator | 1.295s | 1.299s | 0.998 | [0.988, 1.009] | ~ (noise) |
| quad/sg/cc-uq/b0/d10/L4 | generation | 2.16ms | 2.27ms | 1.071 | [0.686, 1.671] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | total | 84.01ms | 83.01ms | 1.008 | [0.998, 1.019] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | operator | 80.74ms | 80.08ms | 1.006 | [0.997, 1.016] | ~ (noise) |
| quad/dsg/equi-exp/b0/d3/L16 | generation | 578.63us | 552.58us | 1.037 | [0.847, 1.268] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | total | 197.62ms | 196.97ms | 1.004 | [0.995, 1.014] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | operator | 196.72ms | 196.10ms | 1.004 | [0.995, 1.014] | ~ (noise) |
| quad/dsg/equi-exp/b0/d5/L12 | generation | 522.06us | 509.00us | 1.071 | [0.830, 1.381] | ~ (noise) |
| quad/dsg/equi-exp/b0/d7/L10 | total | 1.150s | 1.138s | 1.007 | [1.001, 1.013] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | operator | 1.149s | 1.136s | 1.007 | [1.001, 1.013] | faster |
| quad/dsg/equi-exp/b0/d7/L10 | generation | 755.96us | 290.33us | 1.216 | [0.427, 3.469] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | total | 5.384s | 5.376s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | operator | 5.382s | 5.375s | 1.000 | [0.996, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b0/d10/L7 | generation | 904.79us | 361.43us | 1.408 | [0.626, 3.168] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | total | 1.166s | 1.170s | 0.996 | [0.984, 1.008] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | operator | 1.151s | 1.154s | 0.994 | [0.985, 1.004] | ~ (noise) |
| quad/dsg/equi-exp/b1/d15/L7 | generation | 6.19ms | 6.25ms | 1.227 | [0.698, 2.159] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | total | 1.154s | 1.146s | 1.001 | [0.982, 1.021] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | operator | 1.123s | 1.114s | 1.001 | [0.981, 1.022] | ~ (noise) |
| quad/dsg/equi-exp/b1/d20/L6 | generation | 13.49ms | 13.42ms | 0.961 | [0.829, 1.113] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | total | 240.10ms | 240.16ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | operator | 238.94ms | 239.20ms | 0.999 | [0.996, 1.003] | ~ (noise) |
| quad/dsg/cc-uq/b0/d5/L12 | generation | 595.18us | 598.75us | 1.001 | [0.932, 1.076] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | total | 1.440s | 1.437s | 1.005 | [0.998, 1.011] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | operator | 1.439s | 1.435s | 1.004 | [0.999, 1.009] | ~ (noise) |
| quad/dsg/cc-uq/b0/d7/L10 | generation | 290.47us | 276.22us | 1.861 | [0.270, 12.845] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | total | 6.827s | 6.835s | 1.000 | [0.994, 1.006] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | operator | 6.826s | 6.834s | 1.000 | [0.995, 1.004] | ~ (noise) |
| quad/dsg/cc-uq/b0/d10/L7 | generation | 336.91us | 338.80us | 1.194 | [0.684, 2.085] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | total | 679.58ms | 656.58ms | 1.020 | [0.967, 1.076] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | operator | 676.46ms | 653.39ms | 1.020 | [0.967, 1.076] | ~ (noise) |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | generation | 2.59ms | 2.60ms | 0.997 | [0.985, 1.008] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | total | 323.21ms | 321.27ms | 1.006 | [0.990, 1.023] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | operator | 315.55ms | 313.64ms | 1.006 | [0.983, 1.030] | ~ (noise) |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | generation | 7.04ms | 7.07ms | 0.999 | [0.987, 1.011] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | total | 19.61ms | 19.69ms | 1.356 | [0.568, 3.241] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | operator | 17.08ms | 17.12ms | 0.997 | [0.948, 1.049] | ~ (noise) |
| mivec/sg/cc-exp/b1/d15/S10/n300 | generation | 2.38ms | 2.38ms | 1.922 | [0.271, 13.606] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | total | 2.11ms | 2.13ms | 0.986 | [0.955, 1.019] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | operator | 1.20ms | 1.20ms | 1.011 | [0.933, 1.094] | ~ (noise) |
| mivec/sg/cc-exp/b1/d20/S7/n300 | generation | 760.92us | 780.26us | 0.947 | [0.888, 1.010] | ~ (noise) |

Sum of medians (total, common cases): A = 26.729s, B = 26.673s, saved = 56.20ms (1.002x)
Result sanity (rel. error vs exact): worst growth in `quad/sg/equi-exp/b0/d2/L20`: A 7.23e-14 -> B 7.23e-14 (the binding check is `refcheck`)

Peak memory (max RSS of each benchmark process, measured outside it by GNU time; median over the rounds; B/A > 1: B needs more; spread = max/min - 1 over the rounds; flag MEM+/MEM- if |B/A - 1| > 3% and the rounds of A and B do not overlap):

| case | A | B | B/A | spread A / B | flag |
|---|---|---|---|---|---|
| quad/sg/equi-exp/b0/d2/L20 | 92.2 MiB | 102.6 MiB | 1.113 | 19.7% / 19.0% | ~ |
| quad/sg/equi-exp/b0/d5/L10 | 13.0 MiB | 12.8 MiB | 0.989 | 2.3% / 2.9% | ~ |
| quad/sg/equi-exp/b0/d7/L7 | 12.9 MiB | 12.9 MiB | 0.996 | 0.5% / 1.5% | ~ |
| quad/sg/equi-exp/b0/d10/L4 | 13.1 MiB | 13.1 MiB | 1.001 | 1.9% / 0.5% | ~ |
| quad/sg/equi-exp/b1/d10/L7 | 13.4 MiB | 13.6 MiB | 1.009 | 1.8% / 1.6% | ~ |
| quad/sg/equi-exp/b1/d15/L6 | 18.5 MiB | 18.5 MiB | 1.001 | 1.1% / 1.3% | ~ |
| quad/sg/equi-exp/b1/d20/L5 | 20.4 MiB | 20.4 MiB | 0.999 | 1.0% / 0.9% | ~ |
| quad/sg/equi-sin/b0/d7/L7 | 13.0 MiB | 13.0 MiB | 1.001 | 0.9% / 2.1% | ~ |
| quad/sg/cc-uq/b0/d2/L20 | 172.4 MiB | 172.5 MiB | 1.001 | 9.5% / 5.2% | ~ |
| quad/sg/cc-uq/b0/d3/L14 | 15.2 MiB | 15.4 MiB | 1.014 | 2.6% / 4.7% | ~ |
| quad/sg/cc-uq/b0/d5/L10 | 13.1 MiB | 13.1 MiB | 1.002 | 2.8% / 2.5% | ~ |
| quad/sg/cc-uq/b0/d7/L7 | 13.0 MiB | 13.1 MiB | 1.002 | 1.9% / 1.6% | ~ |
| quad/sg/cc-uq/b0/d10/L4 | 13.2 MiB | 13.2 MiB | 1.001 | 2.0% / 4.4% | ~ |
| quad/dsg/equi-exp/b0/d3/L16 | 45.1 MiB | 45.3 MiB | 1.004 | 2.4% / 4.2% | ~ |
| quad/dsg/equi-exp/b0/d5/L12 | 19.0 MiB | 18.8 MiB | 0.989 | 2.4% / 2.8% | ~ |
| quad/dsg/equi-exp/b0/d7/L10 | 29.1 MiB | 29.9 MiB | 1.024 | 7.0% / 4.0% | ~ |
| quad/dsg/equi-exp/b0/d10/L7 | 27.9 MiB | 27.1 MiB | 0.971 | 9.9% / 5.3% | ~ |
| quad/dsg/equi-exp/b1/d15/L7 | 54.4 MiB | 54.5 MiB | 1.003 | 0.3% / 0.4% | ~ |
| quad/dsg/equi-exp/b1/d20/L6 | 86.4 MiB | 86.5 MiB | 1.001 | 0.2% / 0.3% | ~ |
| quad/dsg/cc-uq/b0/d5/L12 | 18.7 MiB | 18.7 MiB | 1.000 | 3.5% / 3.2% | ~ |
| quad/dsg/cc-uq/b0/d7/L10 | 29.6 MiB | 29.6 MiB | 0.999 | 11.3% / 3.6% | ~ |
| quad/dsg/cc-uq/b0/d10/L7 | 28.5 MiB | 28.9 MiB | 1.011 | 5.0% / 3.3% | ~ |
| mivec/sg/cc-exp/b1/d5/S16/n1000 | 13.5 MiB | 13.6 MiB | 1.010 | 1.6% / 1.2% | ~ |
| mivec/sg/cc-exp/b1/d10/S12/n1000 | 15.3 MiB | 15.2 MiB | 0.993 | 2.1% / 1.0% | ~ |
| mivec/sg/cc-exp/b1/d15/S10/n300 | 13.4 MiB | 13.5 MiB | 1.010 | 2.2% / 0.6% | ~ |
| mivec/sg/cc-exp/b1/d20/S7/n300 | 12.8 MiB | 12.8 MiB | 0.997 | 1.2% / 2.3% | ~ |

Peak memory (common cases): geomean B/A = 1.005; largest B/A: `quad/sg/equi-exp/b0/d2/L20` 92.2 MiB -> 102.6 MiB (1.113x); 0 MEM+, 0 MEM-
Process floor (`perf_e2e --list`, libraries only; case peaks read as floor + case memory): A 10.4 MiB, B 10.7 MiB
Foreign CPU load per round (other processes, share of all CPUs): 0.5%, 0.5%, 0.5%, 0.5%, 0.5%
Round durations (s): 112, 112, 112, 112, 112 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 560s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
