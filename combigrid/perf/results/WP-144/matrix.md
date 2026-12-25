# WP-144 prototype: evaluations / worst relative error, stop (t = tolerance, b = budget 200 000 requested points, n = no candidates)

### quadrature gain x 1/new points, d = 6, relTolerance 1e-06, start: root

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t |
| **f = 0 at root** | 1 / 1e+00 t | 48177 / 2e-14 b | 48177 / 2e-14 b | 48177 / 2e-14 b | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 48129 / 2e-11 b | 48129 / 2e-11 b | 48129 / 2e-11 b | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t |
| 2 outputs, one 0 at root | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t |
| f = 1e-16 at root (round-off) | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 4009 / 2e-08 t | 4009 / 2e-08 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t |
| f small at root (off-centre peak) | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 421 / 4e-03 t |
| f == 0 | 1 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t |
| f == 1 | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t |

### quadrature gain x 1/new points, d = 6, absTolerance 1e-06, start: root

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 2641 / 1e-07 t | 2641 / 1e-07 t | 2641 / 1e-07 t | 2641 / 1e-07 t | 2641 / 1e-07 t | 2641 / 1e-07 t | 2641 / 1e-07 t | 2641 / 1e-07 t | 2641 / 1e-07 t |
| **f = 0 at root** | 1 / 1e+00 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t |
| 2 outputs, one 0 at root | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t | 2729 / 1e-05 t |
| f = 1e-16 at root (round-off) | 1 / 1e+00 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 1 / 1e+00 t | 1 / 1e+00 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t | 2641 / 3e-07 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t |
| f small at root (off-centre peak) | 53 / 1e-02 t | 53 / 1e-02 t | 53 / 1e-02 t | 53 / 1e-02 t | 53 / 1e-02 t | 53 / 1e-02 t | 53 / 1e-02 t | 53 / 1e-02 t | 53 / 1e-02 t |
| f == 0 | 1 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t |
| f == 1 | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t |

### quadrature gain x 1/new points, d = 6, absTolerance 10 (larger than the root's contribution), start: root

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 1 / 3e-01 t | 25 / 1e-02 t | 25 / 1e-02 t | 1 / 3e-01 t | 1 / 3e-01 t | 25 / 1e-02 t | 25 / 1e-02 t | 25 / 1e-02 t | 25 / 1e-02 t |
| **f = 0 at root** | 1 / 1e+00 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t |
| 2 outputs, one 0 at root | 1 / 1e+00 t | 25 / 7e-02 t | 25 / 7e-02 t | 1 / 1e+00 t | 1 / 1e+00 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t |
| f = 1e-16 at root (round-off) | 1 / 1e+00 t | 25 / 4e-02 t | 25 / 4e-02 t | 1 / 1e+00 t | 1 / 1e+00 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t | 25 / 4e-02 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t |
| f small at root (off-centre peak) | 1 / 1e+00 t | 25 / 7e-02 t | 25 / 7e-02 t | 1 / 1e+00 t | 1 / 1e+00 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t | 25 / 7e-02 t |
| f == 0 | 1 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t |
| f == 1 | 1 / 0e+00 t | 25 / 7e-16 t | 25 / 7e-16 t | 1 / 0e+00 t | 1 / 0e+00 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t | 25 / 7e-16 t |

### quadrature gain x 1/new points, d = 6, relTolerance 1e-06, start: complete grid of level 2

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t |
| **f = 0 at root** | 48177 / 2e-14 b | 48177 / 2e-14 b | 48177 / 2e-14 b | 48177 / 2e-14 b | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t |
| **2 outputs, both 0 at root** | 48449 / 2e-11 b | 48449 / 2e-11 b | 48449 / 2e-11 b | 48449 / 2e-11 b | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t |
| 2 outputs, one 0 at root | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t |
| f = 1e-16 at root (round-off) | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 48177 / 3e-14 b | 4009 / 2e-08 t | 4009 / 2e-08 t |
| f also 0 at the first neighbours | 289 / 2e-02 t | 289 / 2e-02 t | 1385 / 2e-02 t | 289 / 2e-02 t | 289 / 2e-02 t | 289 / 2e-02 t | 289 / 2e-02 t | 289 / 2e-02 t | 289 / 2e-02 t |
| f small at root (off-centre peak) | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 553 / 1e-03 t |
| f == 0 | 289 / 0e+00 t | 289 / 0e+00 t | 1305 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t |
| f == 1 | 289 / 9e-16 t | 289 / 9e-16 t | 1569 / 6e-15 t | 289 / 9e-16 t | 289 / 9e-16 t | 289 / 9e-16 t | 289 / 9e-16 t | 289 / 9e-16 t | 289 / 9e-16 t |

### quadrature gain x 1/new points, d = 6, relTolerance 1e-06, start: root, the same call twice

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t | 2705 / 1e-07 t → +8 TG, 3113 / 5e-08 t | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t | 2705 / 1e-07 t → +0 TG, 2705 / 1e-07 t |
| **f = 0 at root** | 1 / 1e+00 t → +0 TG, 1 / 1e+00 t | 48177 / 2e-14 b → +104 TG, 78273 / 2e-14 b | 48177 / 2e-14 b → +104 TG, 78273 / 2e-14 b | 48177 / 2e-14 b → +104 TG, 78273 / 2e-14 b | 4009 / 2e-08 t → +0 TG, 4009 / 2e-08 t | 4009 / 2e-08 t → +0 TG, 4009 / 2e-08 t | 4009 / 2e-08 t → +0 TG, 4009 / 2e-08 t | 4009 / 2e-08 t → +0 TG, 4009 / 2e-08 t | 4009 / 2e-08 t → +0 TG, 4009 / 2e-08 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t → +0 TG, 1 / 1e+00 t | 48129 / 2e-11 b → +110 TG, 84769 / 3e-13 b | 48129 / 2e-11 b → +110 TG, 84769 / 3e-13 b | 48129 / 2e-11 b → +110 TG, 84769 / 3e-13 b | 5361 / 3e-06 t → +0 TG, 5361 / 3e-06 t | 5361 / 3e-06 t → +0 TG, 5361 / 3e-06 t | 5361 / 3e-06 t → +0 TG, 5361 / 3e-06 t | 5361 / 3e-06 t → +0 TG, 5361 / 3e-06 t | 5361 / 3e-06 t → +0 TG, 5361 / 3e-06 t |
| 2 outputs, one 0 at root | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t | 2793 / 1e-05 t → +2 TG, 3113 / 1e-05 t | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t | 2793 / 1e-05 t → +0 TG, 2793 / 1e-05 t |
| f = 1e-16 at root (round-off) | 48177 / 3e-14 b → +110 TG, 81729 / 2e-14 b | 48177 / 3e-14 b → +110 TG, 81729 / 2e-14 b | 48177 / 3e-14 b → +110 TG, 81729 / 2e-14 b | 48177 / 3e-14 b → +110 TG, 81729 / 2e-14 b | 48177 / 3e-14 b → +110 TG, 81729 / 2e-14 b | 48177 / 3e-14 b → +110 TG, 81729 / 2e-14 b | 48177 / 3e-14 b → +110 TG, 81729 / 2e-14 b | 4009 / 2e-08 t → +0 TG, 4009 / 2e-08 t | 4009 / 2e-08 t → +0 TG, 4009 / 2e-08 t |
| f also 0 at the first neighbours | 1 / 1e+00 t → +0 TG, 1 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +21 TG, 289 / 2e-02 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t |
| f small at root (off-centre peak) | 31625 / 2e-07 t → +0 TG, 31625 / 2e-07 t | 31625 / 2e-07 t → +0 TG, 31625 / 2e-07 t | 31625 / 2e-07 t → +27 TG, 39905 / 1e-07 t | 31625 / 2e-07 t → +0 TG, 31625 / 2e-07 t | 31625 / 2e-07 t → +0 TG, 31625 / 2e-07 t | 31625 / 2e-07 t → +0 TG, 31625 / 2e-07 t | 31625 / 2e-07 t → +0 TG, 31625 / 2e-07 t | 31625 / 2e-07 t → +0 TG, 31625 / 2e-07 t | 421 / 4e-03 t → +0 TG, 421 / 4e-03 t |
| f == 0 | 1 / 0e+00 t → +0 TG, 1 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +21 TG, 289 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t |
| f == 1 | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t | 25 / 7e-16 t → +21 TG, 289 / 9e-16 t | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t | 25 / 7e-16 t → +0 TG, 25 / 7e-16 t |

### quadrature gain x 1/new points, d = 6, relTolerance 1e-06, maxEvaluations 5 d - 1 (below the root's candidates)

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 1 / 3e-01 b | 1 / 3e-01 b | 1 / 3e-01 b | 1 / 3e-01 b | 1 / 3e-01 b | 1 / 3e-01 b | 1 / 3e-01 b | 1 / 3e-01 b | 1 / 3e-01 b |
| **f = 0 at root** | 1 / 1e+00 t | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b |
| 2 outputs, one 0 at root | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b |
| f = 1e-16 at root (round-off) | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b |
| f also 0 at the first neighbours | 1 / 1e+00 t | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b |
| f small at root (off-centre peak) | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b | 1 / 1e+00 b |
| f == 0 | 1 / 0e+00 t | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b |
| f == 1 | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b | 1 / 0e+00 b |

### quadrature gain x 1/new points, d = 6, relTolerance 1e-06, start: root, DeltasSparseGrid

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t | 2705 / 1e-07 t |
| **f = 0 at root** | 1 / 1e+00 t | 48177 / 1e-14 b | 48177 / 1e-14 b | 48177 / 1e-14 b | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t | 4009 / 2e-08 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 48129 / 2e-11 b | 48129 / 2e-11 b | 48129 / 2e-11 b | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t | 5361 / 3e-06 t |
| 2 outputs, one 0 at root | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t | 2793 / 1e-05 t |
| f = 1e-16 at root (round-off) | 48177 / 1e-14 b | 48177 / 1e-14 b | 48177 / 1e-14 b | 48177 / 1e-14 b | 48177 / 1e-14 b | 48177 / 1e-14 b | 48177 / 1e-14 b | 4009 / 2e-08 t | 4009 / 2e-08 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t |
| f small at root (off-centre peak) | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 31625 / 2e-07 t | 421 / 4e-03 t |
| f == 0 | 1 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t |
| f == 1 | 25 / 2e-16 t | 25 / 2e-16 t | 25 / 2e-16 t | 25 / 2e-16 t | 25 / 2e-16 t | 25 / 2e-16 t | 25 / 2e-16 t | 25 / 2e-16 t | 25 / 2e-16 t |

### quadrature gain x 1/new points, d = 6. Today, by the user: absTolerance = tol x estimateOutputMagnitudes, minTensorGrids = 1; start: root

| case | result |
|---|---|
| f nonzero at root | 2705 / 1e-07 t |
| **f = 0 at root** | 2769 / 3e-07 t |
| **2 outputs, both 0 at root** | 2857 / 1e-05 t |
| 2 outputs, one 0 at root | 2793 / 1e-05 t |
| f = 1e-16 at root (round-off) | 2769 / 3e-07 t |
| f also 0 at the first neighbours | 89 / 1e+00 t |
| f small at root (off-centre peak) | 117 / 1e-02 t |
| f == 0 | 54137 / 0e+00 b |
| f == 1 | 89 / 7e-16 t |

### quadrature gain x 1/new points, d = 6. Only relTolerance 1e-06, no budget, stopped after 5 s; start: root

| case | today | (a), (b), (c) | (a + d1) |
|---|---|---|---|
| f nonzero at root | 2705 evaluations, tolerance | 2705 evaluations, tolerance | 2705 evaluations, tolerance |
| **f = 0 at root** | 1 evaluations, tolerance | 2201569 evaluations, **still running after 5 s** | 4009 evaluations, tolerance |
| **2 outputs, both 0 at root** | 1 evaluations, tolerance | 1918561 evaluations, **still running after 5 s** | 5361 evaluations, tolerance |
| 2 outputs, one 0 at root | 2793 evaluations, tolerance | 2793 evaluations, tolerance | 2793 evaluations, tolerance |
| f = 1e-16 at root (round-off) | 2122657 evaluations, **still running after 5 s** | 2690209 evaluations, **still running after 5 s** | 3467937 evaluations, **still running after 5 s** |
| f also 0 at the first neighbours | 1 evaluations, tolerance | 25 evaluations, tolerance | 25 evaluations, tolerance |
| f small at root (off-centre peak) | 31625 evaluations, tolerance | 31625 evaluations, tolerance | 31625 evaluations, tolerance |
| f == 0 | 1 evaluations, tolerance | 25 evaluations, tolerance | 25 evaluations, tolerance |
| f == 1 | 25 evaluations, tolerance | 25 evaluations, tolerance | 25 evaluations, tolerance |

### interpolation gain, d = 6, relTolerance 1e-03, start: root

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t |
| **f = 0 at root** | 1 / 1e+00 t | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 47761 / 1e-08 b | 47761 / 1e-08 b | 47761 / 1e-08 b | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| 2 outputs, one 0 at root | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| f = 1e-16 at root (round-off) | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 969 / 1e-04 t | 969 / 1e-04 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t |
| f small at root (off-centre peak) | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 53 / 4e-01 t |
| f == 0 | 1 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t |
| f == 1 | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t |

### interpolation gain, d = 6, absTolerance 1e-03, start: root

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t |
| **f = 0 at root** | 1 / 1e+00 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| 2 outputs, one 0 at root | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| f = 1e-16 at root (round-off) | 1 / 1e+00 t | 969 / 1e-04 t | 969 / 1e-04 t | 1 / 1e+00 t | 1 / 1e+00 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t |
| f small at root (off-centre peak) | 1 / 1e+00 t | 53 / 4e-01 t | 53 / 4e-01 t | 1 / 1e+00 t | 1 / 1e+00 t | 53 / 4e-01 t | 53 / 4e-01 t | 53 / 4e-01 t | 53 / 4e-01 t |
| f == 0 | 1 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t |
| f == 1 | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t | 25 / 8e-16 t |

### interpolation gain, d = 6, relTolerance 1e-03, start: complete grid of level 2

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t |
| **f = 0 at root** | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t |
| **2 outputs, both 0 at root** | 47761 / 1e-08 b | 47761 / 1e-08 b | 47761 / 1e-08 b | 47761 / 1e-08 b | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| 2 outputs, one 0 at root | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| f = 1e-16 at root (round-off) | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 969 / 1e-04 t | 969 / 1e-04 t |
| f also 0 at the first neighbours | 289 / 6e-02 t | 289 / 6e-02 t | 1385 / 6e-02 t | 289 / 6e-02 t | 289 / 6e-02 t | 289 / 6e-02 t | 289 / 6e-02 t | 289 / 6e-02 t | 289 / 6e-02 t |
| f small at root (off-centre peak) | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 553 / 5e-02 t |
| f == 0 | 289 / 0e+00 t | 289 / 0e+00 t | 1305 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t | 289 / 0e+00 t |
| f == 1 | 289 / 1e-15 t | 289 / 1e-15 t | 337 / 1e-15 t | 289 / 1e-15 t | 289 / 1e-15 t | 289 / 1e-15 t | 289 / 1e-15 t | 289 / 1e-15 t | 289 / 1e-15 t |

### interpolation gain, d = 6, relTolerance 1e-03, start: root, the same call twice

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t | 969 / 8e-05 t → +1 TG, 1033 / 3e-05 t | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t | 969 / 8e-05 t → +0 TG, 969 / 8e-05 t |
| **f = 0 at root** | 1 / 1e+00 t → +0 TG, 1 / 1e+00 t | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 969 / 1e-04 t → +0 TG, 969 / 1e-04 t | 969 / 1e-04 t → +0 TG, 969 / 1e-04 t | 969 / 1e-04 t → +1 TG, 1033 / 5e-05 t | 969 / 1e-04 t → +0 TG, 969 / 1e-04 t | 969 / 1e-04 t → +0 TG, 969 / 1e-04 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t → +0 TG, 1 / 1e+00 t | 47761 / 1e-08 b → +118 TG, 85745 / 7e-10 b | 47761 / 1e-08 b → +118 TG, 85745 / 7e-10 b | 47761 / 1e-08 b → +118 TG, 85745 / 7e-10 b | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +1 TG, 1089 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t |
| 2 outputs, one 0 at root | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +1 TG, 1089 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t | 1025 / 3e-03 t → +0 TG, 1025 / 3e-03 t |
| f = 1e-16 at root (round-off) | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 45265 / 5e-12 b → +89 TG, 79617 / 6e-13 b | 969 / 1e-04 t → +0 TG, 969 / 1e-04 t | 969 / 1e-04 t → +0 TG, 969 / 1e-04 t |
| f also 0 at the first neighbours | 1 / 1e+00 t → +0 TG, 1 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +21 TG, 289 / 6e-02 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t | 25 / 1e+00 t → +0 TG, 25 / 1e+00 t |
| f small at root (off-centre peak) | 45353 / 1e-05 t → +0 TG, 45353 / 1e-05 t | 45353 / 1e-05 t → +0 TG, 45353 / 1e-05 t | 45353 / 1e-05 t → +9 TG, 49705 / 2e-05 t | 45353 / 1e-05 t → +0 TG, 45353 / 1e-05 t | 45353 / 1e-05 t → +0 TG, 45353 / 1e-05 t | 45353 / 1e-05 t → +0 TG, 45353 / 1e-05 t | 45353 / 1e-05 t → +0 TG, 45353 / 1e-05 t | 45353 / 1e-05 t → +0 TG, 45353 / 1e-05 t | 53 / 4e-01 t → +0 TG, 53 / 4e-01 t |
| f == 0 | 1 / 0e+00 t → +0 TG, 1 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +21 TG, 289 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t | 25 / 0e+00 t → +0 TG, 25 / 0e+00 t |
| f == 1 | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t | 25 / 8e-16 t → +21 TG, 289 / 1e-15 t | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t | 25 / 8e-16 t → +0 TG, 25 / 8e-16 t |

### interpolation gain, d = 6, relTolerance 1e-03, start: root, DeltasSparseGrid

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t | 969 / 8e-05 t |
| **f = 0 at root** | 1 / 1e+00 t | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t | 969 / 1e-04 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 47761 / 1e-08 b | 47761 / 1e-08 b | 47761 / 1e-08 b | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| 2 outputs, one 0 at root | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t | 1025 / 3e-03 t |
| f = 1e-16 at root (round-off) | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 45265 / 5e-12 b | 969 / 1e-04 t | 969 / 1e-04 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t | 25 / 1e+00 t |
| f small at root (off-centre peak) | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 45353 / 1e-05 t | 53 / 4e-01 t |
| f == 0 | 1 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t | 25 / 0e+00 t |
| f == 1 | 25 / 9e-16 t | 25 / 9e-16 t | 25 / 9e-16 t | 25 / 9e-16 t | 25 / 9e-16 t | 25 / 9e-16 t | 25 / 9e-16 t | 25 / 9e-16 t | 25 / 9e-16 t |

### interpolation gain, d = 6. Today, by the user: absTolerance = tol x estimateOutputMagnitudes, minTensorGrids = 1; start: root

| case | result |
|---|---|
| f nonzero at root | 1033 / 8e-05 t |
| **f = 0 at root** | 1033 / 1e-04 t |
| **2 outputs, both 0 at root** | 1089 / 3e-03 t |
| 2 outputs, one 0 at root | 1089 / 3e-03 t |
| f = 1e-16 at root (round-off) | 1033 / 1e-04 t |
| f also 0 at the first neighbours | 89 / 1e+00 t |
| f small at root (off-centre peak) | 117 / 4e-01 t |
| f == 0 | 54137 / 0e+00 b |
| f == 1 | 89 / 8e-16 t |

### quadrature gain x 1/new points, d = 30, relTolerance 1e-06, start: root

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 29945 / 2e-09 t | 29945 / 2e-09 t | 29945 / 2e-09 t | 29945 / 2e-09 t | 29945 / 2e-09 t | 29945 / 2e-09 t | 29945 / 2e-09 t | 29945 / 2e-09 t | 29945 / 2e-09 t |
| **f = 0 at root** | 1 / 1e+00 t | 90561 / 1e-08 b | 90561 / 1e-08 b | 90561 / 1e-08 b | 54001 / 3e-08 t | 54001 / 3e-08 t | 58065 / 2e-08 t | 54001 / 3e-08 t | 54001 / 3e-08 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 89921 / 2e-06 b | 89921 / 2e-06 b | 89921 / 2e-06 b | 53825 / 3e-06 t | 53825 / 3e-06 t | 62193 / 3e-06 t | 53825 / 3e-06 t | 53825 / 3e-06 t |
| 2 outputs, one 0 at root | 30769 / 2e-06 t | 30769 / 2e-06 t | 30769 / 2e-06 t | 30769 / 2e-06 t | 30769 / 2e-06 t | 30769 / 2e-06 t | 30769 / 2e-06 t | 30769 / 2e-06 t | 30769 / 2e-06 t |
| f = 1e-16 at root (round-off) | 90561 / 1e-08 b | 90561 / 1e-08 b | 90561 / 1e-08 b | 90561 / 1e-08 b | 90561 / 1e-08 b | 90561 / 1e-08 b | 90561 / 1e-08 b | 54001 / 3e-08 t | 54001 / 3e-08 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t |
| f small at root (off-centre peak) | 68305 / 1e-05 b | 68305 / 1e-05 b | 68305 / 1e-05 b | 68305 / 1e-05 b | 68305 / 1e-05 b | 68305 / 1e-05 b | 68305 / 1e-05 b | 68305 / 1e-05 b | 797 / 4e-03 t |
| f == 0 | 1 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t |
| f == 1 | 121 / 3e-15 t | 121 / 3e-15 t | 121 / 3e-15 t | 121 / 3e-15 t | 121 / 3e-15 t | 121 / 3e-15 t | 121 / 3e-15 t | 121 / 3e-15 t | 121 / 3e-15 t |

### interpolation gain, d = 30, relTolerance 1e-03, start: root

| case | today | (a) root refined | (b) minTensorGrids = 1 | (c) if root = 0 | (c + d1) first estimate if root = 0 | (a + d1) | (a + d2) largest neighbour if root = 0 | (a + d3) d1 also if round-off | (a + d4) max(root, first estimate) |
|---|---|---|---|---|---|---|---|---|---|
| f nonzero at root | 3213 / 5e-05 t | 3213 / 5e-05 t | 3213 / 5e-05 t | 3213 / 5e-05 t | 3213 / 5e-05 t | 3213 / 5e-05 t | 3213 / 5e-05 t | 3213 / 5e-05 t | 3213 / 5e-05 t |
| **f = 0 at root** | 1 / 1e+00 t | 77769 / 5e-08 b | 77769 / 5e-08 b | 77769 / 5e-08 b | 3213 / 7e-05 t | 3213 / 7e-05 t | 3993 / 5e-05 t | 3213 / 7e-05 t | 3213 / 7e-05 t |
| **2 outputs, both 0 at root** | 1 / 1e+00 t | 77377 / 1e-05 b | 77377 / 1e-05 b | 77377 / 1e-05 b | 3285 / 2e-03 t | 3285 / 2e-03 t | 4081 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t |
| 2 outputs, one 0 at root | 3285 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t | 3285 / 2e-03 t |
| f = 1e-16 at root (round-off) | 77769 / 5e-08 b | 77769 / 5e-08 b | 77769 / 5e-08 b | 77769 / 5e-08 b | 77769 / 5e-08 b | 77769 / 5e-08 b | 77769 / 5e-08 b | 3213 / 7e-05 t | 3213 / 7e-05 t |
| f also 0 at the first neighbours | 1 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t | 121 / 1e+00 t |
| f small at root (off-centre peak) | 51737 / 6e-04 b | 51737 / 6e-04 b | 51737 / 6e-04 b | 51737 / 6e-04 b | 51737 / 6e-04 b | 51737 / 6e-04 b | 51737 / 6e-04 b | 51737 / 6e-04 b | 149 / 5e-01 t |
| f == 0 | 1 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t | 121 / 0e+00 t |
| f == 1 | 121 / 2e-15 t | 121 / 2e-15 t | 121 / 2e-15 t | 121 / 2e-15 t | 121 / 2e-15 t | 121 / 2e-15 t | 121 / 2e-15 t | 121 / 2e-15 t | 121 / 2e-15 t |
