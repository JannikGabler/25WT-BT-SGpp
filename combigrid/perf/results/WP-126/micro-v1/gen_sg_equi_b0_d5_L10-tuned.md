A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/gen/sg/equi/b0/d5/L10 | call | 191.68us | 199.69us | 0.964 | [0.941, 0.988] | SLOWER |

Sum of medians (call, common cases): A = 191.68us, B = 199.69us, saved = -8012.6ns (0.960x)
Foreign CPU load per round (other processes, share of all CPUs): 0.1%, 0.0%, 0.2%, 0.5%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
