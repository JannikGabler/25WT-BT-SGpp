A/B `micro`: A=`WP-121-before` B=`WP-121-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/mivec_dsg/cc/b1/d20/S10/n300 | call | 4.24ms | 3.61ms | 1.174 | [1.163, 1.186] | faster |

Sum of medians (call, common cases): A = 4.24ms, B = 3.61ms, saved = 628.20us (1.174x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 0.2%, 0.2%, 0.4%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
