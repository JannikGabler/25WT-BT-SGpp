# Cold inner-node Clenshaw-Curtis rule (levels below a boundary offset >= 2), before vs. after

`inner_rule_timer.cpp` (compiled once against the current headers; the `NodeFamily` interface is
unchanged), run with `LD_LIBRARY_PATH` of each snapshot, 1 process per size, best of 3 calls of
`getClenshawCurtisNodes()->getQuadRule(n, false)->genWeightsInplace` (n inner nodes, doubling
level l: n = 2^(l+1) - 1). Not a perf.py A/B (one process each); the ratios are far outside noise.

Before: the Clenshaw-Curtis rule of n nodes = one real FFT of length n - 1 = 2 (2^l - 1); kissfft
handles a large prime factor p of 2^l - 1 by an O(p^2) DFT (2^13 - 1, 2^17 - 1, 2^19 - 1 are
Mersenne primes). After: Fejér's second rule from the Clenshaw-Curtis rule of n + 2 nodes, FFT
length n + 1 = 2^(l+1).

| n (level) | before | after | before / after |
|---|---|---|---|
| 2047 (l 10) | 0.432 ms | 0.079 ms | 5.5 |
| 16383 (l 13; 8191 prime) | 433.5 ms | 0.957 ms | 453 |
| 131071 (l 16; 65535 = 3·5·17·257) | 92.3 ms | 8.39 ms | 11.0 |
| 262143 (l 17; 131071 prime) | 150.6 s | 18.3 ms | 8230 |

n = 1048575 (l 19; 524287 prime): the before process of the micro case
`micro/quadrule/inner_weights/cc/n1048575` ran > 59 min without finishing one sample (killed); it
is excluded from the micro A/B.

After-only (the before process did not finish one sample in 59 min): n = 1048575 (l 19): 72.6 ms (best of 3).
