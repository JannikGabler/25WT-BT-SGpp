A/B `micro`: A=`WP-126-before` B=`WP-126-after`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/mivec/closing_ctor/d20/S7/n300 | call | 242.58us | 215.45us | 1.126 | [1.110, 1.143] | faster |

Sum of medians (call, common cases): A = 242.58us, B = 215.45us, saved = 27.13us (1.126x)
Foreign CPU load per round (other processes, share of all CPUs): 0.7%, 0.4%, 0.2%, 0.4%, 0.0%
Round durations (s): 0, 0, 0, 0, 0 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 2s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
