A/B `micro`: A=`WP-120-before` B=`WP-120-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/downwards_closure/d10/S10/n300 | call | 72.18us | 70.78us | 1.019 | [0.987, 1.053] | ~ (noise) |

Sum of medians (call, common cases): A = 72.18us, B = 70.78us, saved = 1.40us (1.020x)
Foreign CPU load per round (other processes, share of all CPUs): 0.9%, 0.3%, 0.3%, 0.0%, 0.3%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
