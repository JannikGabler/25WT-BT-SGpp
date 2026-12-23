A/B `micro`: A=`WP-139b2-before` B=`WP-139b2-after3`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quad/operator/cc/b0/d2/L16 | call | 111.51ms | 112.60ms | 0.990 | [0.986, 0.993] | SLOWER |
| micro/quad/operator/equi/b0/d2/L16 | call | 99.74ms | 100.73ms | 0.966 | [0.900, 1.036] | ~ (noise) |
| micro/quad/operator/cc/b1/d10/L5 | call | 44.09ms | 44.09ms | 0.999 | [0.992, 1.006] | ~ (noise) |
| micro/quad/operator/equi/b1/d20/L4 | call | 106.89ms | 106.48ms | 1.005 | [1.001, 1.009] | faster |
| micro/quad/operator/cc/b2/d2/L16 | call | 94.79ms | 95.78ms | 0.990 | [0.986, 0.994] | SLOWER |
| micro/quad/operator/cc/b3/d5/L6 | call | 1.61ms | 1.62ms | 0.993 | [0.985, 1.002] | ~ (noise) |
| micro/quad/operator/equi/b3/d5/L6 | call | 1.60ms | 1.60ms | 1.007 | [0.986, 1.029] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d2/L16 | call | 156.19ms | 157.38ms | 0.995 | [0.988, 1.001] | ~ (noise) |
| micro/quad/operator/cheb1/b0/d3/L8 | call | 3.39ms | 3.41ms | 0.996 | [0.993, 1.000] | ~ (noise) |
| micro/quad/operator/cc/b0/d3/L8 | call | 3.29ms | 3.31ms | 0.991 | [0.986, 0.996] | SLOWER |
| micro/quad/operator/cheb1/b1/d5/L6 | call | 4.76ms | 4.71ms | 1.009 | [1.005, 1.012] | faster |
| micro/quad/operator/cc/b1/d5/L6 | call | 4.73ms | 4.74ms | 0.995 | [0.989, 1.001] | ~ (noise) |
| micro/interp/sg/cc/b0/d8/L2 | call | 126.84ms | 126.67ms | 1.003 | [0.998, 1.007] | ~ (noise) |
| micro/interp/sg/cc/b0/d5/L5 | call | 61.32ms | 62.33ms | 0.990 | [0.977, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L8 | call | 12.31ms | 12.28ms | 1.002 | [0.998, 1.006] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L12 | call | 12.88ms | 12.88ms | 1.001 | [0.997, 1.004] | ~ (noise) |
| micro/interp/sg/equi/b0/d3/L5 | call | 822.08us | 822.49us | 0.999 | [0.996, 1.003] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d5/L4 | call | 18.11ms | 18.20ms | 0.996 | [0.986, 1.006] | ~ (noise) |
| micro/interp/sg/cc/b0/d1/L6 | call | 4.39us | 4.42us | 0.994 | [0.987, 1.002] | ~ (noise) |
| micro/interp/sg/cc/b0/d2/L4 | call | 26.37us | 26.32us | 1.002 | [0.998, 1.005] | ~ (noise) |
| micro/interp/sg/cc/b0/d3/L3 | call | 112.46us | 112.32us | 1.022 | [0.963, 1.085] | ~ (noise) |
| micro/interp/sg/equi/b0/d1/L0 | call | 1.66us | 1.68us | 0.983 | [0.947, 1.019] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L1 | call | 3.35us | 3.40us | 0.981 | [0.969, 0.992] | SLOWER |
| micro/interp/sg/equi/b0/d3/L2 | call | 37.19us | 37.20us | 1.001 | [0.997, 1.005] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d1/L0 | call | 1.65us | 1.67us | 0.979 | [0.971, 0.988] | SLOWER |
| micro/interp/sg/cheb1/b0/d2/L1 | call | 3.37us | 3.44us | 0.982 | [0.967, 0.998] | SLOWER |
| micro/interp/sg/cheb1/b0/d3/L2 | call | 37.09us | 37.23us | 0.995 | [0.991, 0.999] | SLOWER |
| micro/interp/sg/cc/b0/d1/L0 | call | 1.67us | 1.64us | 1.017 | [1.003, 1.032] | faster |
| micro/interp/sg/cc/b0/d2/L1 | call | 3.34us | 3.44us | 0.973 | [0.957, 0.990] | SLOWER |
| micro/interp/sg/cc/b0/d3/L2 | call | 37.29us | 37.20us | 1.003 | [0.999, 1.007] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L3 | call | 12.51us | 12.51us | 0.999 | [0.994, 1.005] | ~ (noise) |
| micro/interp/sg/equi/b0/d2/L7 | call | 272.34us | 272.85us | 0.999 | [0.995, 1.003] | ~ (noise) |
| micro/interp/sg/cheb1/b0/d3/L6 | call | 2.07ms | 2.08ms | 0.995 | [0.982, 1.009] | ~ (noise) |
| micro/interp/dsg/equi/b0/d1/L0 | call | 3.86us | 3.95us | 0.982 | [0.971, 0.993] | SLOWER |
| micro/interp/dsg/equi/b0/d2/L1 | call | 5.61us | 5.69us | 0.983 | [0.975, 0.992] | SLOWER |
| micro/interp/dsg/equi/b0/d3/L2 | call | 21.42us | 21.69us | 0.984 | [0.975, 0.993] | SLOWER |
| micro/interp/dsg/equi/b0/d2/L7 | call | 133.33us | 133.58us | 0.998 | [0.993, 1.002] | ~ (noise) |
| micro/interp/sg_cold/equi/b0/d1/L0 | call | 3.16us | 3.60us | 0.884 | [0.870, 0.897] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d1/L0 | call | 3.13us | 3.54us | 0.891 | [0.875, 0.908] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d1/L0 | call | 8.14us | 8.51us | 0.955 | [0.949, 0.962] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L1 | call | 5.21us | 5.62us | 0.928 | [0.917, 0.939] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d2/L1 | call | 5.13us | 5.59us | 0.919 | [0.912, 0.926] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d2/L1 | call | 9.97us | 10.41us | 0.950 | [0.933, 0.967] | SLOWER |
| micro/interp/sg_cold/equi/b0/d3/L2 | call | 40.06us | 40.36us | 0.992 | [0.988, 0.997] | SLOWER |
| micro/interp/sg_fresh_table/equi/b0/d3/L2 | call | 39.84us | 40.16us | 0.990 | [0.985, 0.995] | SLOWER |
| micro/interp/dsg_fresh_index/equi/b0/d3/L2 | call | 27.78us | 28.55us | 0.972 | [0.967, 0.977] | SLOWER |
| micro/interp/sg_cold/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 0.996 | [0.986, 1.007] | ~ (noise) |
| micro/interp/sg_fresh_table/equi/b0/d2/L7 | call | 1.04ms | 1.04ms | 1.004 | [0.998, 1.009] | ~ (noise) |
| micro/interp/dsg_fresh_index/equi/b0/d2/L7 | call | 913.49us | 914.78us | 0.998 | [0.994, 1.002] | ~ (noise) |
| micro/interp/sg_cold/cheb1/b0/d2/L1 | call | 4.36us | 4.73us | 0.922 | [0.917, 0.926] | SLOWER |
| micro/interp/sg_fresh_table/cheb1/b0/d2/L1 | call | 4.28us | 4.66us | 0.920 | [0.911, 0.929] | SLOWER |
| micro/interp/dsg/cc/b0/d8/L2 | call | 34.88ms | 34.85ms | 1.001 | [0.992, 1.009] | ~ (noise) |
| micro/interp/dsg/cc/b0/d5/L5 | call | 10.81ms | 10.83ms | 0.997 | [0.992, 1.002] | ~ (noise) |
| micro/interp/dsg/cc/b0/d3/L8 | call | 3.06ms | 3.06ms | 1.001 | [0.995, 1.007] | ~ (noise) |
| micro/interp/dsg/cc/b0/d2/L12 | call | 5.16ms | 5.17ms | 0.998 | [0.993, 1.002] | ~ (noise) |
| micro/interp/dsg/equi/b0/d3/L5 | call | 257.87us | 257.07us | 1.003 | [0.999, 1.006] | ~ (noise) |

Sum of medians (call, common cases): A = 924.99ms, B = 929.75ms, saved = -4753398.7ns (0.995x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.4%, 0.2%, 0.2%, 0.1%
Round durations (s): 28, 28, 28, 28, 28 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 141s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1", "omp_wait_policy": "default"}
