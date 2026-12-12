A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/dsg/equi/b1/d20/L6 | call | 18.98ms | 16.48ms | 1.151 | [1.142, 1.161] | faster |

Sum of medians (call, common cases): A = 18.98ms, B = 16.48ms, saved = 2.50ms (1.152x)
Foreign CPU load per round (other processes, share of all CPUs): 0.2%, 0.4%, 0.1%, 0.4%, 1.0%
Round durations (s): 1, 1, 1, 0, 1 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 3s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
