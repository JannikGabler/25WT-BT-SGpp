Cases of `interp-refine-cases.patch`, built from copies of the protected files against WP-110-after.

End-to-end, 16 threads, 12 processes per case (one case per process, 1 warm-up + 1 sample, as perf.py):

- refine/sg/cc-gauss/b1/d100/root/interp/s10/n2M/cheap
  - total: median 165.6 ms, max/min - 1 = 2.0 %
  - refine: median 140.5 ms, max/min - 1 = 2.3 %
  - indicator: median 61.3 ms, max/min - 1 = 4.8 %
  - engine: median 63.5 ms, max/min - 1 = 1.0 %
  - update: median 15.4 ms, max/min - 1 = 4.1 %
  - operator: median 22.0 ms, max/min - 1 = 0.6 %
  - result 0.77499642, exact 0.77499648, counters {'nMI': 10185, 'nTG': 9555, 'requested': 1992680, 'rounds': 102}
- refine/sg/cc-gauss/b1/d50/root/interp/s10/n1M/c1us-cached
  - total: median 181.4 ms, max/min - 1 = 4.4 %
  - refine: median 133.4 ms, max/min - 1 = 3.4 %
  - indicator: median 108.6 ms, max/min - 1 = 3.0 %
  - engine: median 18.6 ms, max/min - 1 = 6.2 %
  - update: median 6.2 ms, max/min - 1 = 5.7 %
  - operator: median 21.7 ms, max/min - 1 = 9.0 %
  - result 0.77506670, exact 0.77506687, counters {'nMI': 4064, 'nTG': 3738, 'requested': 990075, 'rounds': 72}

Reference (`raw/reference_interp_cases.jsonl`): both new records bitwise equal at 1 and 16 threads; the 195 existing records unchanged.
