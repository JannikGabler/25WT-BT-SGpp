A/B `micro`: A=`WP-84-after` B=`WP-84-split`, 1 thread(s), 5 rounds (interleaved processes) x 2 sample(s), speedup = median(A)/median(B) (> 1: B faster) as geometric mean of the per-round ratios, 95% t-CI with the spread bounded below by the noise model (baseline/noise_micro.json)

| case | metric | A | B | speedup | 95% CI | verdict |
|---|---|---|---|---|---|---|
| micro/quadrule/cc_weights/n33 | call | 966.4ns | 944.4ns | 1.021 | [1.015, 1.028] | faster |
| micro/quadrule/cc_weights/n1025 | call | 27.89us | 27.81us | 0.999 | [0.981, 1.017] | ~ (noise) |
| micro/quadrule/cc_weights/n32769 | call | 1.39ms | 1.39ms | 1.005 | [0.998, 1.012] | ~ (noise) |
| micro/quadrule/cc_weights/n131073 | call | 6.18ms | 6.15ms | 1.005 | [0.999, 1.010] | ~ (noise) |
| micro/quadrule/cc_weights/n1048577 | call | 69.02ms | 69.06ms | 1.001 | [0.994, 1.008] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n31 | call | 1.03us | 1.00us | 1.028 | [1.021, 1.036] | faster |
| micro/quadrule/inner_weights/cc/n1023 | call | 28.51us | 28.50us | 0.999 | [0.995, 1.004] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n32767 | call | 1.41ms | 1.41ms | 1.000 | [0.996, 1.004] | ~ (noise) |
| micro/quadrule/inner_weights/cc/n131071 | call | 6.27ms | 6.29ms | 0.998 | [0.993, 1.002] | ~ (noise) |

Sum of medians (call, common cases): A = 84.33ms, B = 84.35ms, saved = -20748.0ns (1.000x)
Foreign CPU load per round (other processes, share of all CPUs): 0.8%, 0.9%, 0.5%, 0.2%, 0.4%
Round durations (s): 4, 4, 4, 4, 4 (rounds getting slower = the laptop throttles under sustained load; A and B are affected alike)
Duration: 19s. Environment: {"governor": "performance", "boost": "0", "ac_online": "1"}
