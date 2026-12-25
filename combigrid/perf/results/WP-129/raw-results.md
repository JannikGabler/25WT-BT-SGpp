
# Quadrature gain x 1/new points, d = 6, tolerance 1e-06, budget 200000 requested points

## example (1, 1e-2, 1e-4)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 10801 | tol | 2.4e-08 4.1e-07 3.4e-06 |
| root: stop only | 39409 | tol | 8.2e-12 1.0e-09 7.9e-09 |
| root: ranking only | 22977 | tol | 5.8e-09 5.3e-09 5.7e-08 |
| root: both | 22977 | tol | 5.8e-09 5.3e-09 5.7e-08 |
| level-1 max|f|: both | 20465 | tol | 2.1e-08 8.7e-09 6.1e-08 |
| 64 probes max|f|: both | 13313 | tol | 1.8e-07 1.1e-08 2.6e-07 |
| 64 probes mean|f| (interp: max): both | 24577 | tol | 6.0e-09 6.5e-09 1.3e-08 |
| same by weightedMaxNorm twice, relTolerance | 13969 | tol | 9.0e-08 1.1e-08 2.5e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 17313 | tol | 9.0e-08 2.6e-08 1.1e-07 |
| pilot call, then 1/|Q| | 24193 | tol | 7.6e-09 6.5e-09 1.3e-08 |
| current |Q| (10 calls) | 23873 | tol | 7.6e-09 7.6e-09 1.3e-08 |
| library API, relTolerance | 13585 | tol | 1.8e-07 1.0e-08 2.5e-07 |
| library API, absTolerance | 13585 | tol | 1.8e-07 1.0e-08 2.5e-07 |
| library API, magnitudes of a pilot call | 24193 | tol | 7.6e-09 6.5e-09 1.3e-08 |
| true magnitudes | 24193 | tol | 7.6e-09 6.5e-09 1.3e-08 |

## equal magnitudes

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 16017 | tol | 6.8e-08 1.7e-09 1.2e-07 |
| root: stop only | 24897 | tol | 6.0e-09 6.5e-09 1.3e-08 |
| root: ranking only | 16097 | tol | 4.0e-08 3.2e-08 1.2e-07 |
| root: both | 22977 | tol | 5.8e-09 5.3e-09 5.7e-08 |
| level-1 max|f|: both | 20465 | tol | 2.1e-08 8.7e-09 6.1e-08 |
| 64 probes max|f|: both | 13313 | tol | 1.8e-07 1.1e-08 2.6e-07 |
| 64 probes mean|f| (interp: max): both | 24577 | tol | 6.0e-09 6.5e-09 1.3e-08 |
| same by weightedMaxNorm twice, relTolerance | 13969 | tol | 9.0e-08 1.1e-08 2.5e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 17313 | tol | 9.0e-08 2.6e-08 1.1e-07 |
| pilot call, then 1/|Q| | 22273 | tol | 6.8e-09 5.3e-09 5.7e-08 |
| current |Q| (10 calls) | 23873 | tol | 7.6e-09 7.6e-09 1.3e-08 |
| library API, relTolerance | 13585 | tol | 1.8e-07 1.0e-08 2.5e-07 |
| library API, absTolerance | 13585 | tol | 1.8e-07 1.0e-08 2.5e-07 |
| library API, magnitudes of a pilot call | 22273 | tol | 6.8e-09 5.3e-09 5.7e-08 |
| true magnitudes | 24193 | tol | 7.6e-09 6.5e-09 1.3e-08 |

## spread 9 decades

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 9081 | tol | 2.8e-08 8.0e-06 9.3e-05 4.9e-06 |
| root: stop only | 47953 | budget | 6.2e-12 9.8e-10 1.6e-07 1.6e-08 |
| root: ranking only | 21089 | tol | 6.9e-09 1.9e-08 4.9e-08 6.1e-09 |
| root: both | 21089 | tol | 6.9e-09 1.9e-08 4.9e-08 6.1e-09 |
| level-1 max|f|: both | 18769 | tol | 8.0e-08 1.5e-08 5.3e-08 6.0e-09 |
| 64 probes max|f|: both | 16769 | tol | 1.8e-07 2.4e-08 7.2e-08 6.0e-09 |
| 64 probes mean|f| (interp: max): both | 27761 | tol | 6.0e-09 2.2e-09 6.9e-09 4.3e-10 |
| same by weightedMaxNorm twice, relTolerance | 14657 | tol | 9.0e-08 1.0e-08 1.9e-07 5.1e-09 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 16769 | tol | 1.8e-07 2.4e-08 7.2e-08 6.0e-09 |
| pilot call, then 1/|Q| | 23793 | tol | 6.8e-09 8.0e-09 3.7e-08 9.8e-11 |
| current |Q| (10 calls) | 23793 | tol | 6.8e-09 8.0e-09 3.7e-08 9.8e-11 |
| library API, relTolerance | 13681 | tol | 1.9e-07 1.0e-08 2.0e-07 5.1e-09 |
| library API, absTolerance | 13681 | tol | 1.9e-07 1.0e-08 2.0e-07 5.1e-09 |
| library API, magnitudes of a pilot call | 23793 | tol | 6.8e-09 8.0e-09 3.7e-08 9.8e-11 |
| true magnitudes | 23793 | tol | 6.8e-09 8.0e-09 3.7e-08 9.8e-11 |

## moments u, u^2, u^4 (u ~ 1e-3)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 2705 | tol | 1.1e-07 9.0e-07 2.3e-06 |
| root: stop only | 18273 | tol | 6.6e-13 1.5e-10 1.3e-08 |
| root: ranking only | 3145 | tol | 5.5e-08 5.7e-07 3.7e-06 |
| root: both | 9665 | tol | 4.9e-11 5.0e-09 2.3e-07 |
| level-1 max|f|: both | 9665 | tol | 4.9e-11 5.0e-09 2.3e-07 |
| 64 probes max|f|: both | 8225 | tol | 7.4e-10 1.0e-08 7.8e-07 |
| 64 probes mean|f| (interp: max): both | 11865 | tol | 1.9e-10 4.0e-09 7.3e-08 |
| same by weightedMaxNorm twice, relTolerance | 9665 | tol | 4.9e-11 5.0e-09 2.3e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 9057 | tol | 3.3e-11 9.3e-09 4.5e-07 |
| pilot call, then 1/|Q| | 11865 | tol | 1.9e-10 4.0e-09 7.3e-08 |
| current |Q| (10 calls) | 10753 | tol | 1.9e-10 5.8e-09 1.7e-07 |
| library API, relTolerance | 9121 | tol | 3.3e-11 9.3e-09 4.5e-07 |
| library API, absTolerance | 8289 | tol | 7.4e-10 1.0e-08 7.8e-07 |
| library API, magnitudes of a pilot call | 11865 | tol | 1.9e-10 4.0e-09 7.3e-08 |
| true magnitudes | 11865 | tol | 1.9e-10 4.0e-09 7.3e-08 |

## one output == 0

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 8993 | tol | 2.8e-08 8.3e-06 0.0e+00 |
| root: stop only | 22161 | tol | 9.4e-10 4.6e-08 0.0e+00 |
| root: ranking only | 16017 | tol | 1.6e-08 1.3e-08 0.0e+00 |
| root: both | 16017 | tol | 1.6e-08 1.3e-08 0.0e+00 |
| level-1 max|f|: both | 13777 | tol | 3.1e-08 1.6e-08 0.0e+00 |
| 64 probes max|f|: both | 12753 | tol | 9.0e-08 1.2e-08 0.0e+00 |
| 64 probes mean|f| (interp: max): both | 15377 | tol | 1.7e-08 9.8e-09 0.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 13009 | tol | 9.0e-08 1.6e-08 0.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 12753 | tol | 9.0e-08 1.2e-08 0.0e+00 |
| pilot call, then 1/|Q| | 16625 | tol | 1.4e-08 2.2e-08 0.0e+00 |
| current |Q| (10 calls) | 16625 | tol | 1.4e-08 2.2e-08 0.0e+00 |
| library API, relTolerance | 12673 | tol | 6.8e-08 1.2e-08 0.0e+00 |
| library API, absTolerance | 12673 | tol | 6.8e-08 1.2e-08 0.0e+00 |
| library API, magnitudes of a pilot call | 16625 | tol | 1.4e-08 2.2e-08 0.0e+00 |
| true magnitudes | 16625 | tol | 1.4e-08 2.2e-08 0.0e+00 |

## one output only round-off (1e-17)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 8993 | tol | 2.8e-08 8.3e-06 1.5e-17 |
| root: stop only | 47633 | budget | 5.1e-12 9.0e-10 1.3e-17 |
| root: ranking only | 51521 | budget | 5.7e-05 8.8e-05 5.6e-18 |
| root: both | 51521 | budget | 5.7e-05 8.8e-05 5.6e-18 |
| level-1 max|f|: both | 51457 | budget | 5.7e-05 8.8e-05 7.0e-18 |
| 64 probes max|f|: both | 51521 | budget | 5.7e-05 8.8e-05 5.6e-18 |
| 64 probes mean|f| (interp: max): both | 51457 | budget | 5.7e-05 8.8e-05 7.0e-18 |
| same by weightedMaxNorm twice, relTolerance | 51457 | budget | 5.7e-05 8.8e-05 7.0e-18 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 51521 | budget | 5.7e-05 8.8e-05 5.6e-18 |
| pilot call, then 1/|Q| | 51649 | budget | 5.7e-05 8.8e-05 9.3e-18 |
| current |Q| (10 calls) | 51777 | budget | 5.7e-05 8.8e-05 5.2e-18 |
| library API, relTolerance | 51585 | budget | 5.7e-05 8.8e-05 5.6e-18 |
| library API, absTolerance | 51585 | budget | 5.7e-05 8.8e-05 5.6e-18 |
| library API, magnitudes of a pilot call | 51457 | budget | 5.7e-05 8.8e-05 7.0e-18 |
| true magnitudes | 16625 | tol | 1.4e-08 2.2e-08 9.2e-18 |

## small output 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 8993 | tol | 2.8e-08 5.8e-06 |
| root: stop only | 8993 | tol | 2.8e-08 5.8e-06 |
| root: ranking only | 8993 | tol | 2.8e-08 5.8e-06 |
| root: both | 8993 | tol | 2.8e-08 5.8e-06 |
| level-1 max|f|: both | 13777 | tol | 3.1e-08 1.2e-08 |
| 64 probes max|f|: both | 12609 | tol | 6.8e-08 8.1e-09 |
| 64 probes mean|f| (interp: max): both | 16593 | tol | 1.4e-08 1.5e-08 |
| same by weightedMaxNorm twice, relTolerance | 16593 | tol | 1.4e-08 1.5e-08 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 16305 | tol | 1.3e-08 1.5e-08 |
| pilot call, then 1/|Q| | 16273 | tol | 1.3e-08 1.5e-08 |
| current |Q| (10 calls) | 15313 | tol | 1.7e-08 9.1e-09 |
| library API, relTolerance | 18689 | tol | 5.2e-09 1.7e-08 |
| library API, absTolerance | 12673 | tol | 6.8e-08 8.1e-09 |
| library API, magnitudes of a pilot call | 16273 | tol | 1.3e-08 1.5e-08 |
| true magnitudes | 16273 | tol | 1.3e-08 1.5e-08 |

## output 1e-17 at root (round-off)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 16225 | tol | 1.5e-08 2.6e-08 |
| root: stop only | 48561 | budget | 9.3e-11 5.6e-11 |
| root: ranking only | 46001 | budget | 5.2e-07 7.4e-12 |
| root: both | 46001 | budget | 5.2e-07 7.4e-12 |
| level-1 max|f|: both | 14897 | tol | 1.3e-08 6.4e-08 |
| 64 probes max|f|: both | 12489 | tol | 9.1e-08 8.7e-08 |
| 64 probes mean|f| (interp: max): both | 14897 | tol | 1.3e-08 6.4e-08 |
| same by weightedMaxNorm twice, relTolerance | 17585 | tol | 1.5e-09 2.1e-08 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 17969 | tol | 4.6e-09 4.7e-09 |
| pilot call, then 1/|Q| | 15953 | tol | 1.1e-08 2.6e-08 |
| current |Q| (10 calls) | 15505 | tol | 1.3e-08 2.6e-08 |
| library API, relTolerance | 18033 | tol | 4.6e-09 4.7e-09 |
| library API, absTolerance | 12553 | tol | 9.1e-08 8.7e-08 |
| library API, magnitudes of a pilot call | 15953 | tol | 1.1e-08 2.6e-08 |
| true magnitudes | 15953 | tol | 1.1e-08 2.6e-08 |

## integral 0, values 1e-3

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 8993 | tol | 2.8e-08 3.3e-06 |
| root: stop only | 24849 | tol | 5.3e-10 4.6e-09 |
| root: ranking only | 15313 | tol | 1.7e-08 5.1e-09 |
| root: both | 18129 | tol | 2.0e-09 8.1e-09 |
| level-1 max|f|: both | 13777 | tol | 3.1e-08 6.5e-09 |
| 64 probes max|f|: both | 12865 | tol | 6.8e-08 6.2e-09 |
| 64 probes mean|f| (interp: max): both | 16305 | tol | 1.3e-08 8.6e-09 |
| same by weightedMaxNorm twice, relTolerance | 13777 | tol | 3.1e-08 6.5e-09 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 12865 | tol | 6.8e-08 6.2e-09 |
| pilot call, then 1/|Q| | 39585 | tol | 2.5e-09 8.5e-12 |
| current |Q| (10 calls) | 44849 | budget | 2.3e-07 5.6e-12 |
| library API, relTolerance | 12929 | tol | 6.8e-08 6.2e-09 |
| library API, absTolerance | 12929 | tol | 6.8e-08 6.2e-09 |
| library API, magnitudes of a pilot call | 39585 | tol | 2.5e-09 8.5e-12 |
| true magnitudes | 8993 | tol | 2.8e-08 3.3e-06 |

## small output peaked off-centre

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 8001 | tol | 5.9e-08 7.0e-04 |
| root: stop only | 48817 | budget | 2.1e-12 7.7e-07 |
| root: ranking only | 32961 | tol | 1.0e-08 9.4e-08 |
| root: both | 45457 | budget | 4.5e-09 9.6e-08 |
| level-1 max|f|: both | 12905 | tol | 8.8e-09 4.6e-05 |
| 64 probes max|f|: both | 9833 | tol | 1.4e-07 4.2e-05 |
| 64 probes mean|f| (interp: max): both | 19609 | tol | 1.3e-08 1.8e-05 |
| same by weightedMaxNorm twice, relTolerance | 19609 | tol | 1.3e-08 1.8e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 16217 | tol | 9.1e-09 4.6e-05 |
| pilot call, then 1/|Q| | 19529 | tol | 9.2e-09 1.8e-05 |
| current |Q| (10 calls) | 18089 | tol | 6.6e-09 4.6e-05 |
| library API, relTolerance | 16281 | tol | 9.1e-09 4.6e-05 |
| library API, absTolerance | 9897 | tol | 1.4e-07 4.2e-05 |
| library API, magnitudes of a pilot call | 19529 | tol | 9.2e-09 1.8e-05 |
| true magnitudes | 19529 | tol | 9.2e-09 1.8e-05 |

## all outputs 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 1 | tol | 1.0e+00 1.0e+00 |
| root: stop only | 1 | tol | 1.0e+00 1.0e+00 |
| root: ranking only | 1 | tol | 1.0e+00 1.0e+00 |
| root: both | 1 | tol | 1.0e+00 1.0e+00 |
| level-1 max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes mean|f| (interp: max): both | 1 | tol | 1.0e+00 1.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| pilot call, then 1/|Q| | 17841 | tol | 4.3e-08 5.7e-09 |
| current |Q| (10 calls) | 17905 | tol | 4.3e-08 8.0e-09 |
| library API, relTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, absTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, magnitudes of a pilot call | 17841 | tol | 4.3e-08 5.7e-09 |
| true magnitudes | 1 | tol | 1.0e+00 1.0e+00 |

# Interpolation gain, d = 6, tolerance 1e-03, budget 200000 requested points

## example (1, 1e-2, 1e-4)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 4505 | tol | 3.0e-05 1.0e-03 7.6e-02 |
| root: stop only | 45441 | tol | 1.5e-08 3.6e-07 4.1e-05 |
| root: ranking only | 8017 | tol | 3.8e-05 4.6e-05 5.0e-05 |
| root: both | 8017 | tol | 3.8e-05 4.6e-05 5.0e-05 |
| level-1 max|f|: both | 8033 | tol | 6.2e-05 3.6e-05 5.0e-05 |
| 64 probes max|f|: both | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| 64 probes mean|f| (interp: max): both | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| same by weightedMaxNorm twice, relTolerance | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| pilot call, then 1/|Q| | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| current |Q| (10 calls) | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| library API, relTolerance | 6721 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| library API, absTolerance | 6721 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| library API, magnitudes of a pilot call | 8545 | tol | 5.7e-05 3.6e-05 5.0e-05 |
| true magnitudes | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |

## equal magnitudes

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| root: stop only | 8417 | tol | 6.2e-05 3.6e-05 5.0e-05 |
| root: ranking only | 7761 | tol | 5.7e-05 4.6e-05 5.0e-05 |
| root: both | 8017 | tol | 3.8e-05 4.6e-05 5.0e-05 |
| level-1 max|f|: both | 8033 | tol | 6.2e-05 3.6e-05 5.0e-05 |
| 64 probes max|f|: both | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| 64 probes mean|f| (interp: max): both | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| same by weightedMaxNorm twice, relTolerance | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| pilot call, then 1/|Q| | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| current |Q| (10 calls) | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| library API, relTolerance | 6721 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| library API, absTolerance | 6721 | tol | 1.7e-04 3.6e-05 4.7e-05 |
| library API, magnitudes of a pilot call | 8545 | tol | 5.7e-05 3.6e-05 5.0e-05 |
| true magnitudes | 6657 | tol | 1.7e-04 3.6e-05 4.7e-05 |

## spread 9 decades

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 4105 | tol | 2.9e-05 3.6e-03 7.6e-02 1.6e-02 |
| root: stop only | 47145 | budget | 1.2e-08 2.7e-06 2.5e-03 3.1e-04 |
| root: ranking only | 9905 | tol | 3.7e-05 2.0e-05 4.9e-05 1.9e-05 |
| root: both | 9905 | tol | 3.7e-05 2.0e-05 4.9e-05 1.9e-05 |
| level-1 max|f|: both | 8369 | tol | 1.7e-04 2.9e-05 4.8e-05 1.9e-05 |
| 64 probes max|f|: both | 8337 | tol | 1.7e-04 2.9e-05 4.8e-05 1.9e-05 |
| 64 probes mean|f| (interp: max): both | 8337 | tol | 1.7e-04 2.9e-05 4.8e-05 1.9e-05 |
| same by weightedMaxNorm twice, relTolerance | 8337 | tol | 1.7e-04 2.9e-05 4.8e-05 1.9e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 8337 | tol | 1.7e-04 2.9e-05 4.8e-05 1.9e-05 |
| pilot call, then 1/|Q| | 7569 | tol | 1.6e-04 5.4e-05 5.0e-05 1.9e-05 |
| current |Q| (10 calls) | 8337 | tol | 1.7e-04 2.9e-05 4.8e-05 1.9e-05 |
| library API, relTolerance | 7761 | tol | 1.6e-04 2.9e-05 5.0e-05 1.9e-05 |
| library API, absTolerance | 7761 | tol | 1.6e-04 2.9e-05 5.0e-05 1.9e-05 |
| library API, magnitudes of a pilot call | 11633 | tol | 3.8e-05 1.1e-05 3.8e-05 2.2e-06 |
| true magnitudes | 7697 | tol | 1.6e-04 2.9e-05 5.0e-05 1.9e-05 |

## moments u, u^2, u^4 (u ~ 1e-3)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 969 | tol | 1.1e-04 4.7e-04 3.2e-03 |
| root: stop only | 7257 | tol | 4.2e-07 2.8e-06 4.7e-05 |
| root: ranking only | 777 | tol | 3.4e-04 1.1e-03 4.1e-03 |
| root: both | 5009 | tol | 3.9e-06 1.4e-05 7.1e-05 |
| level-1 max|f|: both | 5009 | tol | 3.9e-06 1.4e-05 7.1e-05 |
| 64 probes max|f|: both | 3377 | tol | 1.1e-05 4.4e-05 3.2e-04 |
| 64 probes mean|f| (interp: max): both | 3377 | tol | 1.1e-05 4.4e-05 3.2e-04 |
| same by weightedMaxNorm twice, relTolerance | 4817 | tol | 3.9e-06 1.4e-05 8.0e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 4817 | tol | 3.9e-06 1.4e-05 8.0e-05 |
| pilot call, then 1/|Q| | 3377 | tol | 1.1e-05 4.4e-05 3.2e-04 |
| current |Q| (10 calls) | 3377 | tol | 1.1e-05 4.4e-05 3.2e-04 |
| library API, relTolerance | 4881 | tol | 3.9e-06 1.4e-05 8.0e-05 |
| library API, absTolerance | 3441 | tol | 1.1e-05 4.4e-05 3.2e-04 |
| library API, magnitudes of a pilot call | 5905 | tol | 2.4e-06 1.5e-05 6.1e-05 |
| true magnitudes | 3377 | tol | 1.1e-05 4.4e-05 3.2e-04 |

## one output == 0

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 4105 | tol | 2.9e-05 3.6e-03 0.0e+00 |
| root: stop only | 20529 | tol | 3.9e-07 1.5e-04 0.0e+00 |
| root: ranking only | 5793 | tol | 4.0e-05 1.6e-04 0.0e+00 |
| root: both | 5793 | tol | 4.0e-05 1.6e-04 0.0e+00 |
| level-1 max|f|: both | 5233 | tol | 1.5e-04 1.6e-04 0.0e+00 |
| 64 probes max|f|: both | 4753 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| 64 probes mean|f| (interp: max): both | 4753 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 4753 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 4753 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| pilot call, then 1/|Q| | 4753 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| current |Q| (10 calls) | 4753 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| library API, relTolerance | 4817 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| library API, absTolerance | 4817 | tol | 1.7e-04 1.6e-04 0.0e+00 |
| library API, magnitudes of a pilot call | 5809 | tol | 5.9e-05 1.6e-04 0.0e+00 |
| true magnitudes | 4753 | tol | 1.7e-04 1.6e-04 0.0e+00 |

## one output only round-off (1e-17)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 4105 | tol | 2.9e-05 3.6e-03 1.6e-16 |
| root: stop only | 47113 | budget | 7.0e-09 2.7e-06 2.2e-16 |
| root: ranking only | 43293 | budget | 6.4e-02 3.3e-01 1.2e-16 |
| root: both | 43293 | budget | 6.4e-02 3.3e-01 1.2e-16 |
| level-1 max|f|: both | 43497 | budget | 4.0e-02 4.5e-02 1.1e-16 |
| 64 probes max|f|: both | 41389 | budget | 2.8e-01 4.8e-02 1.1e-16 |
| 64 probes mean|f| (interp: max): both | 41389 | budget | 2.8e-01 4.8e-02 1.1e-16 |
| same by weightedMaxNorm twice, relTolerance | 41389 | budget | 2.8e-01 4.8e-02 1.1e-16 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 41389 | budget | 2.8e-01 4.8e-02 1.1e-16 |
| pilot call, then 1/|Q| | 62889 | budget | 1.6e-03 1.4e-02 1.3e-16 |
| current |Q| (10 calls) | 44841 | budget | 1.6e-03 1.4e-02 1.3e-16 |
| library API, relTolerance | 41453 | budget | 2.8e-01 4.8e-02 1.1e-16 |
| library API, absTolerance | 41453 | budget | 2.8e-01 4.8e-02 1.1e-16 |
| library API, magnitudes of a pilot call | 45737 | budget | 6.7e-04 1.4e-02 1.3e-16 |
| true magnitudes | 41389 | budget | 2.8e-01 4.8e-02 1.1e-16 |

## small output 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 4105 | tol | 2.9e-05 3.7e-03 |
| root: stop only | 4105 | tol | 2.9e-05 3.7e-03 |
| root: ranking only | 4105 | tol | 2.9e-05 3.7e-03 |
| root: both | 4105 | tol | 2.9e-05 3.7e-03 |
| level-1 max|f|: both | 4769 | tol | 1.7e-04 1.7e-04 |
| 64 probes max|f|: both | 4753 | tol | 1.7e-04 1.6e-04 |
| 64 probes mean|f| (interp: max): both | 4753 | tol | 1.7e-04 1.6e-04 |
| same by weightedMaxNorm twice, relTolerance | 8241 | tol | 4.1e-05 3.6e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 8241 | tol | 4.1e-05 3.6e-05 |
| pilot call, then 1/|Q| | 4753 | tol | 1.7e-04 1.6e-04 |
| current |Q| (10 calls) | 4753 | tol | 1.7e-04 1.6e-04 |
| library API, relTolerance | 8305 | tol | 4.1e-05 3.6e-05 |
| library API, absTolerance | 4817 | tol | 1.7e-04 1.6e-04 |
| library API, magnitudes of a pilot call | 5681 | tol | 5.9e-05 1.6e-04 |
| true magnitudes | 4753 | tol | 1.7e-04 1.6e-04 |

## output 1e-17 at root (round-off)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 8289 | tol | 4.1e-05 4.6e-05 |
| root: stop only | 48321 | budget | 9.0e-08 2.8e-07 |
| root: ranking only | 46329 | budget | 2.8e-03 9.3e-09 |
| root: both | 46329 | budget | 2.8e-03 9.3e-09 |
| level-1 max|f|: both | 6353 | tol | 5.6e-05 9.8e-05 |
| 64 probes max|f|: both | 5745 | tol | 8.5e-05 9.8e-05 |
| 64 probes mean|f| (interp: max): both | 5745 | tol | 8.5e-05 9.8e-05 |
| same by weightedMaxNorm twice, relTolerance | 9825 | tol | 3.8e-05 3.7e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 9825 | tol | 3.8e-05 3.7e-05 |
| pilot call, then 1/|Q| | 5745 | tol | 8.5e-05 9.8e-05 |
| current |Q| (10 calls) | 5745 | tol | 8.5e-05 9.8e-05 |
| library API, relTolerance | 9889 | tol | 3.8e-05 3.7e-05 |
| library API, absTolerance | 5809 | tol | 8.5e-05 9.8e-05 |
| library API, magnitudes of a pilot call | 7905 | tol | 3.5e-05 6.5e-05 |
| true magnitudes | 5745 | tol | 8.5e-05 9.8e-05 |

## integral 0, values 1e-3

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 4105 | tol | 2.9e-05 6.1e-03 |
| root: stop only | 22609 | tol | 3.9e-07 4.0e-05 |
| root: ranking only | 5937 | tol | 4.0e-05 2.7e-04 |
| root: both | 5937 | tol | 4.0e-05 2.7e-04 |
| level-1 max|f|: both | 5809 | tol | 5.9e-05 2.7e-04 |
| 64 probes max|f|: both | 4049 | tol | 1.6e-04 2.7e-04 |
| 64 probes mean|f| (interp: max): both | 4049 | tol | 1.6e-04 2.7e-04 |
| same by weightedMaxNorm twice, relTolerance | 5201 | tol | 8.8e-05 2.7e-04 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 5201 | tol | 8.8e-05 2.7e-04 |
| pilot call, then 1/|Q| | 3921 | tol | 1.6e-04 2.7e-04 |
| current |Q| (10 calls) | 5073 | tol | 8.8e-05 2.7e-04 |
| library API, relTolerance | 5265 | tol | 8.8e-05 2.7e-04 |
| library API, absTolerance | 5265 | tol | 8.8e-05 2.7e-04 |
| library API, magnitudes of a pilot call | 16921 | tol | 3.9e-05 4.3e-07 |
| true magnitudes | 5201 | tol | 8.8e-05 2.7e-04 |

## small output peaked off-centre

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 4169 | tol | 2.8e-05 8.3e-02 |
| root: stop only | 47633 | budget | 7.4e-08 5.3e-03 |
| root: ranking only | 46921 | budget | 6.8e-05 1.4e-04 |
| root: both | 46921 | budget | 6.8e-05 1.4e-04 |
| level-1 max|f|: both | 7209 | tol | 1.7e-04 9.1e-02 |
| 64 probes max|f|: both | 5705 | tol | 1.1e-04 9.2e-02 |
| 64 probes mean|f| (interp: max): both | 5705 | tol | 1.1e-04 9.2e-02 |
| same by weightedMaxNorm twice, relTolerance | 9513 | tol | 3.4e-05 9.1e-02 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 9513 | tol | 3.4e-05 9.1e-02 |
| pilot call, then 1/|Q| | 6473 | tol | 1.2e-04 9.2e-02 |
| current |Q| (10 calls) | 5865 | tol | 1.2e-04 9.2e-02 |
| library API, relTolerance | 9577 | tol | 3.4e-05 9.1e-02 |
| library API, absTolerance | 5769 | tol | 1.1e-04 9.2e-02 |
| library API, magnitudes of a pilot call | 11305 | tol | 5.3e-05 9.1e-02 |
| true magnitudes | 5705 | tol | 1.1e-04 9.2e-02 |

## all outputs 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 1 | tol | 1.0e+00 1.0e+00 |
| root: stop only | 1 | tol | 1.0e+00 1.0e+00 |
| root: ranking only | 1 | tol | 1.0e+00 1.0e+00 |
| root: both | 1 | tol | 1.0e+00 1.0e+00 |
| level-1 max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes mean|f| (interp: max): both | 1 | tol | 1.0e+00 1.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| pilot call, then 1/|Q| | 5233 | tol | 9.7e-05 3.7e-05 |
| current |Q| (10 calls) | 4657 | tol | 2.0e-04 5.2e-05 |
| library API, relTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, absTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, magnitudes of a pilot call | 6769 | tol | 7.2e-05 2.6e-05 |
| true magnitudes | 1 | tol | 1.0e+00 1.0e+00 |

# Quadrature gain x 1/new points, d = 30, tolerance 1e-06, budget 200000 requested points

## example (1, 1e-2, 1e-4)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 82545 | budget | 1.1e-07 1.8e-06 4.4e-05 |
| root: stop only | 82545 | budget | 1.1e-07 1.8e-06 4.4e-05 |
| root: ranking only | 87433 | budget | 3.5e-07 1.9e-06 6.5e-07 |
| root: both | 87433 | budget | 3.5e-07 1.9e-06 6.5e-07 |
| level-1 max|f|: both | 88249 | budget | 4.2e-07 1.5e-06 5.5e-07 |
| 64 probes max|f|: both | 86761 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| 64 probes mean|f| (interp: max): both | 86905 | budget | 3.7e-07 1.1e-06 7.1e-07 |
| same by weightedMaxNorm twice, relTolerance | 86905 | budget | 3.7e-07 1.1e-06 7.1e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 86761 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| pilot call, then 1/|Q| | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| current |Q| (10 calls) | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| library API, relTolerance | 86825 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| library API, absTolerance | 86825 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| library API, magnitudes of a pilot call | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| true magnitudes | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |

## equal magnitudes

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 86761 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| root: stop only | 86761 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| root: ranking only | 87433 | budget | 3.5e-07 1.9e-06 6.5e-07 |
| root: both | 87433 | budget | 3.5e-07 1.9e-06 6.5e-07 |
| level-1 max|f|: both | 88249 | budget | 4.2e-07 1.5e-06 5.5e-07 |
| 64 probes max|f|: both | 86761 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| 64 probes mean|f| (interp: max): both | 86905 | budget | 3.7e-07 1.1e-06 7.1e-07 |
| same by weightedMaxNorm twice, relTolerance | 86905 | budget | 3.7e-07 1.1e-06 7.1e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 86761 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| pilot call, then 1/|Q| | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| current |Q| (10 calls) | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| library API, relTolerance | 86825 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| library API, absTolerance | 86825 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| library API, magnitudes of a pilot call | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |
| true magnitudes | 87001 | budget | 3.7e-07 1.1e-06 6.0e-07 |

## spread 9 decades

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 83449 | budget | 1.1e-07 6.6e-06 1.0e-04 5.1e-06 |
| root: stop only | 83449 | budget | 1.1e-07 6.6e-06 1.0e-04 5.1e-06 |
| root: ranking only | 86809 | budget | 6.2e-07 2.4e-07 4.4e-07 9.0e-09 |
| root: both | 86809 | budget | 6.2e-07 2.4e-07 4.4e-07 9.0e-09 |
| level-1 max|f|: both | 86681 | budget | 2.7e-07 6.8e-08 6.9e-07 5.4e-09 |
| 64 probes max|f|: both | 86681 | budget | 4.2e-07 1.7e-08 3.8e-07 5.5e-08 |
| 64 probes mean|f| (interp: max): both | 86553 | budget | 2.5e-07 3.8e-08 6.6e-07 5.6e-08 |
| same by weightedMaxNorm twice, relTolerance | 86553 | budget | 2.5e-07 3.8e-08 6.6e-07 5.6e-08 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 86681 | budget | 4.2e-07 1.7e-08 3.8e-07 5.5e-08 |
| pilot call, then 1/|Q| | 86841 | budget | 7.8e-07 1.3e-07 4.4e-07 2.4e-08 |
| current |Q| (10 calls) | 86841 | budget | 7.8e-07 1.3e-07 4.4e-07 2.4e-08 |
| library API, relTolerance | 86889 | budget | 5.0e-07 1.7e-08 5.0e-07 5.5e-08 |
| library API, absTolerance | 86889 | budget | 5.0e-07 1.7e-08 5.0e-07 5.5e-08 |
| library API, magnitudes of a pilot call | 86841 | budget | 7.8e-07 1.3e-07 4.4e-07 2.4e-08 |
| true magnitudes | 86841 | budget | 7.8e-07 1.3e-07 4.4e-07 2.4e-08 |

## moments u, u^2, u^4 (u ~ 1e-3)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 29945 | tol | 2.1e-09 2.7e-07 4.9e-07 |
| root: stop only | 90561 | budget | 5.1e-09 2.5e-08 1.4e-06 |
| root: ranking only | 32537 | tol | 3.4e-08 6.5e-08 1.9e-06 |
| root: both | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| level-1 max|f|: both | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| 64 probes max|f|: both | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| 64 probes mean|f| (interp: max): both | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| same by weightedMaxNorm twice, relTolerance | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| pilot call, then 1/|Q| | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| current |Q| (10 calls) | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| library API, relTolerance | 84993 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| library API, absTolerance | 84993 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| library API, magnitudes of a pilot call | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |
| true magnitudes | 84929 | budget | 2.3e-10 2.6e-08 2.6e-07 |

## one output == 0

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 83449 | budget | 1.1e-07 6.6e-06 0.0e+00 |
| root: stop only | 83449 | budget | 1.1e-07 6.6e-06 0.0e+00 |
| root: ranking only | 84001 | budget | 2.5e-07 5.4e-07 0.0e+00 |
| root: both | 84001 | budget | 2.5e-07 5.4e-07 0.0e+00 |
| level-1 max|f|: both | 85393 | budget | 3.0e-07 6.2e-07 0.0e+00 |
| 64 probes max|f|: both | 86129 | budget | 3.8e-07 6.8e-07 0.0e+00 |
| 64 probes mean|f| (interp: max): both | 85601 | budget | 4.0e-07 6.7e-07 0.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 85601 | budget | 4.0e-07 6.7e-07 0.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 86129 | budget | 3.8e-07 6.8e-07 0.0e+00 |
| pilot call, then 1/|Q| | 86049 | budget | 3.8e-07 7.0e-07 0.0e+00 |
| current |Q| (10 calls) | 86113 | budget | 4.0e-07 7.0e-07 0.0e+00 |
| library API, relTolerance | 86257 | budget | 4.0e-07 6.8e-07 0.0e+00 |
| library API, absTolerance | 86257 | budget | 4.0e-07 6.8e-07 0.0e+00 |
| library API, magnitudes of a pilot call | 85921 | budget | 3.8e-07 6.8e-07 0.0e+00 |
| true magnitudes | 85921 | budget | 3.8e-07 6.8e-07 0.0e+00 |

## one output only round-off (1e-17)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 83449 | budget | 1.1e-07 6.6e-06 9.8e-17 |
| root: stop only | 83449 | budget | 1.1e-07 6.6e-06 9.8e-17 |
| root: ranking only | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| root: both | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| level-1 max|f|: both | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| 64 probes max|f|: both | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| 64 probes mean|f| (interp: max): both | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| same by weightedMaxNorm twice, relTolerance | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| pilot call, then 1/|Q| | 71673 | budget | 3.6e-06 4.5e-04 4.0e-17 |
| current |Q| (10 calls) | 71833 | budget | 3.6e-06 4.5e-04 3.7e-17 |
| library API, relTolerance | 71609 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| library API, absTolerance | 71609 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| library API, magnitudes of a pilot call | 71545 | budget | 3.6e-06 4.5e-04 4.1e-17 |
| true magnitudes | 85921 | budget | 3.8e-07 6.8e-07 4.7e-17 |

## small output 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 83449 | budget | 1.1e-07 4.7e-06 |
| root: stop only | 83449 | budget | 1.1e-07 4.7e-06 |
| root: ranking only | 83449 | budget | 1.1e-07 4.7e-06 |
| root: both | 83449 | budget | 1.1e-07 4.7e-06 |
| level-1 max|f|: both | 85393 | budget | 3.0e-07 4.4e-07 |
| 64 probes max|f|: both | 86129 | budget | 3.8e-07 4.8e-07 |
| 64 probes mean|f| (interp: max): both | 85329 | budget | 2.9e-07 4.4e-07 |
| same by weightedMaxNorm twice, relTolerance | 85329 | budget | 2.9e-07 4.4e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 86129 | budget | 3.8e-07 4.8e-07 |
| pilot call, then 1/|Q| | 85585 | budget | 2.9e-07 4.2e-07 |
| current |Q| (10 calls) | 85265 | budget | 2.7e-07 4.2e-07 |
| library API, relTolerance | 86193 | budget | 3.8e-07 4.8e-07 |
| library API, absTolerance | 86193 | budget | 3.8e-07 4.8e-07 |
| library API, magnitudes of a pilot call | 85265 | budget | 2.7e-07 4.2e-07 |
| true magnitudes | 85265 | budget | 2.7e-07 4.2e-07 |

## output 1e-17 at root (round-off)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 90345 | budget | 4.2e-07 6.7e-07 |
| root: stop only | 90345 | budget | 4.2e-07 6.7e-07 |
| root: ranking only | 86177 | budget | 4.0e-03 8.4e-08 |
| root: both | 86177 | budget | 4.0e-03 8.4e-08 |
| level-1 max|f|: both | 90553 | budget | 4.5e-07 5.5e-07 |
| 64 probes max|f|: both | 90777 | budget | 4.0e-07 5.7e-07 |
| 64 probes mean|f| (interp: max): both | 90345 | budget | 4.2e-07 6.7e-07 |
| same by weightedMaxNorm twice, relTolerance | 90345 | budget | 4.2e-07 6.7e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 90777 | budget | 4.0e-07 5.7e-07 |
| pilot call, then 1/|Q| | 91097 | budget | 3.2e-07 4.5e-07 |
| current |Q| (10 calls) | 91097 | budget | 3.2e-07 4.5e-07 |
| library API, relTolerance | 90841 | budget | 4.0e-07 5.7e-07 |
| library API, absTolerance | 90841 | budget | 4.0e-07 5.7e-07 |
| library API, magnitudes of a pilot call | 90265 | budget | 3.2e-07 4.4e-07 |
| true magnitudes | 90265 | budget | 3.2e-07 4.4e-07 |

## integral 0, values 1e-3

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 83449 | budget | 1.1e-07 2.6e-06 |
| root: stop only | 83449 | budget | 1.1e-07 2.6e-06 |
| root: ranking only | 85185 | budget | 2.9e-07 2.9e-07 |
| root: both | 85185 | budget | 2.9e-07 2.9e-07 |
| level-1 max|f|: both | 85921 | budget | 3.6e-07 2.7e-07 |
| 64 probes max|f|: both | 86321 | budget | 4.4e-07 2.5e-07 |
| 64 probes mean|f| (interp: max): both | 86129 | budget | 4.6e-07 2.5e-07 |
| same by weightedMaxNorm twice, relTolerance | 86129 | budget | 4.6e-07 2.5e-07 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 86321 | budget | 4.4e-07 2.5e-07 |
| pilot call, then 1/|Q| | 86433 | budget | 4.5e-06 1.8e-07 |
| current |Q| (10 calls) | 84377 | budget | 6.6e-05 1.3e-07 |
| library API, relTolerance | 86193 | budget | 3.5e-07 2.4e-07 |
| library API, absTolerance | 86193 | budget | 3.5e-07 2.4e-07 |
| library API, magnitudes of a pilot call | 86433 | budget | 4.5e-06 1.8e-07 |
| true magnitudes | 83449 | budget | 1.1e-07 2.6e-06 |

## small output peaked off-centre

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 83473 | budget | 1.2e-07 7.2e-04 |
| root: stop only | 83473 | budget | 1.2e-07 7.2e-04 |
| root: ranking only | 76585 | budget | 1.5e-06 7.8e-06 |
| root: both | 76585 | budget | 1.5e-06 7.8e-06 |
| level-1 max|f|: both | 79625 | budget | 1.7e-07 1.9e-05 |
| 64 probes max|f|: both | 66761 | tol | 2.0e-07 6.0e-06 |
| 64 probes mean|f| (interp: max): both | 79753 | budget | 1.7e-07 1.4e-05 |
| same by weightedMaxNorm twice, relTolerance | 79753 | budget | 1.7e-07 1.4e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 80073 | budget | 1.7e-07 1.9e-05 |
| pilot call, then 1/|Q| | 80009 | budget | 1.6e-07 1.4e-05 |
| current |Q| (10 calls) | 80009 | budget | 1.6e-07 1.4e-05 |
| library API, relTolerance | 79753 | budget | 1.7e-07 1.9e-05 |
| library API, absTolerance | 68569 | tol | 1.6e-07 6.8e-06 |
| library API, magnitudes of a pilot call | 79673 | budget | 1.6e-07 1.4e-05 |
| true magnitudes | 79673 | budget | 1.6e-07 1.4e-05 |

## all outputs 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 1 | tol | 1.0e+00 1.0e+00 |
| root: stop only | 1 | tol | 1.0e+00 1.0e+00 |
| root: ranking only | 1 | tol | 1.0e+00 1.0e+00 |
| root: both | 1 | tol | 1.0e+00 1.0e+00 |
| level-1 max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes mean|f| (interp: max): both | 1 | tol | 1.0e+00 1.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| pilot call, then 1/|Q| | 86561 | budget | 4.8e-07 9.2e-07 |
| current |Q| (10 calls) | 86545 | budget | 5.1e-07 8.2e-07 |
| library API, relTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, absTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, magnitudes of a pilot call | 86241 | budget | 5.2e-07 9.1e-07 |
| true magnitudes | 1 | tol | 1.0e+00 1.0e+00 |

# Interpolation gain, d = 30, tolerance 1e-03, budget 200000 requested points

## example (1, 1e-2, 1e-4)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 23749 | tol | 2.8e-05 4.0e-04 7.7e-03 |
| root: stop only | 68489 | budget | 7.3e-06 3.2e-05 1.7e-03 |
| root: ranking only | 54045 | tol | 3.7e-05 2.5e-05 3.9e-05 |
| root: both | 54045 | tol | 3.7e-05 2.5e-05 3.9e-05 |
| level-1 max|f|: both | 39957 | tol | 8.4e-05 4.3e-05 3.8e-05 |
| 64 probes max|f|: both | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| 64 probes mean|f| (interp: max): both | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| same by weightedMaxNorm twice, relTolerance | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| pilot call, then 1/|Q| | 29913 | tol | 2.4e-04 3.5e-05 5.0e-05 |
| current |Q| (10 calls) | 25489 | tol | 2.4e-04 5.3e-05 6.6e-05 |
| library API, relTolerance | 25809 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| library API, absTolerance | 25809 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| library API, magnitudes of a pilot call | 54289 | tol | 5.2e-05 2.0e-05 3.2e-05 |
| true magnitudes | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |

## equal magnitudes

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| root: stop only | 72721 | tol | 4.8e-05 8.0e-06 2.3e-05 |
| root: ranking only | 36137 | tol | 5.3e-05 4.8e-05 5.0e-05 |
| root: both | 54045 | tol | 3.7e-05 2.5e-05 3.9e-05 |
| level-1 max|f|: both | 39957 | tol | 8.4e-05 4.3e-05 3.8e-05 |
| 64 probes max|f|: both | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| 64 probes mean|f| (interp: max): both | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| same by weightedMaxNorm twice, relTolerance | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| pilot call, then 1/|Q| | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| current |Q| (10 calls) | 25489 | tol | 2.4e-04 5.3e-05 6.6e-05 |
| library API, relTolerance | 25809 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| library API, absTolerance | 25809 | tol | 2.4e-04 5.2e-05 6.6e-05 |
| library API, magnitudes of a pilot call | 54289 | tol | 5.2e-05 2.0e-05 3.2e-05 |
| true magnitudes | 25745 | tol | 2.4e-04 5.2e-05 6.6e-05 |

## spread 9 decades

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 19961 | tol | 3.8e-05 6.4e-04 7.0e-02 1.6e-02 |
| root: stop only | 68113 | budget | 9.1e-06 1.2e-04 7.0e-02 4.8e-04 |
| root: ranking only | 59693 | tol | 4.9e-05 1.1e-05 3.9e-05 6.6e-06 |
| root: both | 59693 | tol | 4.9e-05 1.1e-05 3.9e-05 6.6e-06 |
| level-1 max|f|: both | 45077 | tol | 8.4e-05 1.8e-05 3.8e-05 2.1e-05 |
| 64 probes max|f|: both | 30113 | tol | 2.4e-04 5.4e-05 6.7e-05 3.6e-05 |
| 64 probes mean|f| (interp: max): both | 30113 | tol | 2.4e-04 5.4e-05 6.7e-05 3.6e-05 |
| same by weightedMaxNorm twice, relTolerance | 30113 | tol | 2.4e-04 5.4e-05 6.7e-05 3.6e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 30113 | tol | 2.4e-04 5.4e-05 6.7e-05 3.6e-05 |
| pilot call, then 1/|Q| | 35241 | tol | 2.4e-04 3.5e-05 5.0e-05 2.8e-05 |
| current |Q| (10 calls) | 28509 | tol | 2.4e-04 7.5e-05 6.7e-05 5.1e-05 |
| library API, relTolerance | 30513 | tol | 2.4e-04 5.3e-05 6.6e-05 3.6e-05 |
| library API, absTolerance | 30513 | tol | 2.4e-04 5.3e-05 6.6e-05 3.6e-05 |
| library API, magnitudes of a pilot call | 60541 | tol | 5.2e-05 8.0e-06 3.0e-05 4.9e-06 |
| true magnitudes | 30257 | tol | 2.4e-04 5.5e-05 6.7e-05 3.6e-05 |

## moments u, u^2, u^4 (u ~ 1e-3)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 3213 | tol | 1.0e-04 3.3e-04 2.6e-03 |
| root: stop only | 54825 | tol | 1.8e-07 3.6e-06 4.0e-05 |
| root: ranking only | 3493 | tol | 1.6e-04 2.8e-04 8.0e-04 |
| root: both | 27681 | tol | 2.7e-06 7.0e-06 4.7e-05 |
| level-1 max|f|: both | 27681 | tol | 2.7e-06 7.0e-06 4.7e-05 |
| 64 probes max|f|: both | 13285 | tol | 2.3e-05 3.7e-05 1.7e-04 |
| 64 probes mean|f| (interp: max): both | 13285 | tol | 2.3e-05 3.7e-05 1.7e-04 |
| same by weightedMaxNorm twice, relTolerance | 17429 | tol | 1.1e-05 1.9e-05 4.3e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 17429 | tol | 1.1e-05 1.9e-05 4.3e-05 |
| pilot call, then 1/|Q| | 13285 | tol | 2.3e-05 3.7e-05 1.7e-04 |
| current |Q| (10 calls) | 14025 | tol | 2.2e-05 3.7e-05 6.4e-05 |
| library API, relTolerance | 17493 | tol | 1.1e-05 1.9e-05 4.3e-05 |
| library API, absTolerance | 13349 | tol | 2.3e-05 3.7e-05 1.7e-04 |
| library API, magnitudes of a pilot call | 31385 | tol | 1.9e-06 5.9e-06 3.7e-05 |
| true magnitudes | 13285 | tol | 2.3e-05 3.7e-05 1.7e-04 |

## one output == 0

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 19961 | tol | 3.8e-05 6.4e-04 0.0e+00 |
| root: stop only | 68113 | budget | 9.1e-06 1.2e-04 0.0e+00 |
| root: ranking only | 30605 | tol | 3.6e-05 4.7e-05 0.0e+00 |
| root: both | 30605 | tol | 3.6e-05 4.7e-05 0.0e+00 |
| level-1 max|f|: both | 20801 | tol | 6.6e-05 4.7e-05 0.0e+00 |
| 64 probes max|f|: both | 15421 | tol | 2.4e-04 6.8e-05 0.0e+00 |
| 64 probes mean|f| (interp: max): both | 15421 | tol | 2.4e-04 6.8e-05 0.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 15421 | tol | 2.4e-04 6.8e-05 0.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 15421 | tol | 2.4e-04 6.8e-05 0.0e+00 |
| pilot call, then 1/|Q| | 15421 | tol | 2.4e-04 6.8e-05 0.0e+00 |
| current |Q| (10 calls) | 15741 | tol | 2.4e-04 5.8e-05 0.0e+00 |
| library API, relTolerance | 15485 | tol | 2.4e-04 6.8e-05 0.0e+00 |
| library API, absTolerance | 15485 | tol | 2.4e-04 6.8e-05 0.0e+00 |
| library API, magnitudes of a pilot call | 33421 | tol | 5.2e-05 2.9e-05 0.0e+00 |
| true magnitudes | 15421 | tol | 2.4e-04 6.8e-05 0.0e+00 |

## one output only round-off (1e-17)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 19961 | tol | 3.8e-05 6.4e-04 2.9e-16 |
| root: stop only | 68113 | budget | 9.1e-06 1.2e-04 5.2e-16 |
| root: ranking only | 43177 | budget | 2.7e-01 5.2e-02 1.4e-16 |
| root: both | 43177 | budget | 2.7e-01 5.2e-02 1.4e-16 |
| level-1 max|f|: both | 48029 | budget | 2.7e-01 7.0e-02 2.5e-16 |
| 64 probes max|f|: both | 48029 | budget | 2.7e-01 7.0e-02 2.5e-16 |
| 64 probes mean|f| (interp: max): both | 48029 | budget | 2.7e-01 7.0e-02 2.5e-16 |
| same by weightedMaxNorm twice, relTolerance | 48029 | budget | 2.7e-01 7.0e-02 2.5e-16 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 48029 | budget | 2.7e-01 7.0e-02 2.5e-16 |
| pilot call, then 1/|Q| | 46601 | budget | 9.9e-03 5.4e-02 1.4e-16 |
| current |Q| (10 calls) | 50229 | budget | 1.0e-02 5.4e-02 1.9e-16 |
| library API, relTolerance | 48093 | budget | 2.7e-01 7.0e-02 2.5e-16 |
| library API, absTolerance | 48093 | budget | 2.7e-01 7.0e-02 2.5e-16 |
| library API, magnitudes of a pilot call | 46917 | budget | 3.6e-03 4.6e-02 2.2e-16 |
| true magnitudes | 48029 | budget | 2.7e-01 7.0e-02 2.5e-16 |

## small output 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 19961 | tol | 3.8e-05 6.5e-04 |
| root: stop only | 19961 | tol | 3.8e-05 6.5e-04 |
| root: ranking only | 19961 | tol | 3.8e-05 6.5e-04 |
| root: both | 19961 | tol | 3.8e-05 6.5e-04 |
| level-1 max|f|: both | 20881 | tol | 6.6e-05 4.7e-05 |
| 64 probes max|f|: both | 15421 | tol | 2.4e-04 6.9e-05 |
| 64 probes mean|f| (interp: max): both | 15421 | tol | 2.4e-04 6.9e-05 |
| same by weightedMaxNorm twice, relTolerance | 43905 | tol | 4.8e-05 1.8e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 43905 | tol | 4.8e-05 1.8e-05 |
| pilot call, then 1/|Q| | 15421 | tol | 2.4e-04 6.9e-05 |
| current |Q| (10 calls) | 15997 | tol | 2.4e-04 5.8e-05 |
| library API, relTolerance | 43969 | tol | 4.8e-05 1.8e-05 |
| library API, absTolerance | 15485 | tol | 2.4e-04 6.9e-05 |
| library API, magnitudes of a pilot call | 31125 | tol | 4.7e-05 3.6e-05 |
| true magnitudes | 15421 | tol | 2.4e-04 6.9e-05 |

## output 1e-17 at root (round-off)

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 46161 | tol | 4.8e-05 4.5e-05 |
| root: stop only | 75953 | budget | 2.1e-05 1.7e-05 |
| root: ranking only | 70937 | budget | 3.7e-02 3.1e-06 |
| root: both | 70937 | budget | 3.7e-02 3.1e-06 |
| level-1 max|f|: both | 29093 | tol | 9.0e-05 7.5e-05 |
| 64 probes max|f|: both | 23109 | tol | 2.4e-04 7.6e-05 |
| 64 probes mean|f| (interp: max): both | 23109 | tol | 2.4e-04 7.6e-05 |
| same by weightedMaxNorm twice, relTolerance | 56009 | tol | 4.8e-05 2.8e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 56009 | tol | 4.8e-05 2.8e-05 |
| pilot call, then 1/|Q| | 22689 | tol | 2.4e-04 7.3e-05 |
| current |Q| (10 calls) | 23109 | tol | 2.4e-04 7.6e-05 |
| library API, relTolerance | 57785 | tol | 3.8e-05 2.8e-05 |
| library API, absTolerance | 22753 | tol | 2.4e-04 7.3e-05 |
| library API, magnitudes of a pilot call | 51337 | tol | 4.6e-05 3.0e-05 |
| true magnitudes | 23109 | tol | 2.4e-04 7.6e-05 |

## integral 0, values 1e-3

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 19961 | tol | 3.8e-05 1.1e-03 |
| root: stop only | 68113 | budget | 9.1e-06 2.0e-04 |
| root: ranking only | 34181 | tol | 4.3e-05 7.0e-05 |
| root: both | 34181 | tol | 4.3e-05 7.0e-05 |
| level-1 max|f|: both | 24557 | tol | 7.7e-05 4.8e-05 |
| 64 probes max|f|: both | 21037 | tol | 2.4e-04 5.1e-05 |
| 64 probes mean|f| (interp: max): both | 21037 | tol | 2.4e-04 5.1e-05 |
| same by weightedMaxNorm twice, relTolerance | 21037 | tol | 2.4e-04 5.1e-05 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 21037 | tol | 2.4e-04 5.1e-05 |
| pilot call, then 1/|Q| | 21037 | tol | 2.4e-04 5.1e-05 |
| current |Q| (10 calls) | 21613 | tol | 2.4e-04 5.2e-05 |
| library API, relTolerance | 21357 | tol | 2.4e-04 5.1e-05 |
| library API, absTolerance | 21357 | tol | 2.4e-04 5.1e-05 |
| library API, magnitudes of a pilot call | 73801 | budget | 2.4e-04 2.3e-06 |
| true magnitudes | 21101 | tol | 2.4e-04 5.0e-05 |

## small output peaked off-centre

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 20377 | tol | 4.2e-05 1.0e-02 |
| root: stop only | 68449 | budget | 7.6e-06 1.2e-02 |
| root: ranking only | 58821 | budget | 3.9e-04 8.4e-04 |
| root: both | 58821 | budget | 3.9e-04 8.4e-04 |
| level-1 max|f|: both | 12361 | tol | 9.4e-05 9.6e-02 |
| 64 probes max|f|: both | 8785 | tol | 2.1e-04 9.6e-02 |
| 64 probes mean|f| (interp: max): both | 8785 | tol | 2.1e-04 9.6e-02 |
| same by weightedMaxNorm twice, relTolerance | 26617 | tol | 4.3e-05 1.0e-02 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 26617 | tol | 4.3e-05 1.0e-02 |
| pilot call, then 1/|Q| | 7529 | tol | 2.4e-04 9.6e-02 |
| current |Q| (10 calls) | 8413 | tol | 2.1e-04 9.6e-02 |
| library API, relTolerance | 25461 | tol | 3.4e-05 1.4e-02 |
| library API, absTolerance | 8477 | tol | 2.1e-04 9.6e-02 |
| library API, magnitudes of a pilot call | 23005 | tol | 3.3e-05 1.4e-02 |
| true magnitudes | 8785 | tol | 2.1e-04 9.6e-02 |

## all outputs 0 at root

| variant | evaluations | stop | relative error per output |
|---|---|---|---|
| today (max / max) | 1 | tol | 1.0e+00 1.0e+00 |
| root: stop only | 1 | tol | 1.0e+00 1.0e+00 |
| root: ranking only | 1 | tol | 1.0e+00 1.0e+00 |
| root: both | 1 | tol | 1.0e+00 1.0e+00 |
| level-1 max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f|: both | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes mean|f| (interp: max): both | 1 | tol | 1.0e+00 1.0e+00 |
| same by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| 64 probes max|f| by weightedMaxNorm twice, relTolerance | 1 | tol | 1.0e+00 1.0e+00 |
| pilot call, then 1/|Q| | 21721 | tol | 6.3e-05 3.4e-05 |
| current |Q| (10 calls) | 23613 | tol | 6.0e-05 2.7e-05 |
| library API, relTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, absTolerance | 65 | tol | 1.0e+00 1.0e+00 |
| library API, magnitudes of a pilot call | 43753 | tol | 3.2e-05 2.3e-05 |
| true magnitudes | 1 | tol | 1.0e+00 1.0e+00 |

# Probe quality, d = 6: estimate / reference, smallest ... largest over 20 seeds

| case | statistic | 16 points | 64 points | 256 points |
|---|---|---|---|---|
| example (1, 1e-2, 1e-4) | mean | 0.42 ... 1.6 | 0.78 ... 1.3 | 0.89 ... 1.1 |
| example (1, 1e-2, 1e-4) | max | 0.66 ... 0.99 | 0.84 ... 0.99 | 0.95 ... 0.99 |
| equal magnitudes | mean | 0.42 ... 1.6 | 0.78 ... 1.3 | 0.89 ... 1.1 |
| equal magnitudes | max | 0.66 ... 0.99 | 0.84 ... 0.99 | 0.95 ... 0.99 |
| spread 9 decades | mean | 0.42 ... 1.6 | 0.78 ... 1.3 | 0.89 ... 1.1 |
| spread 9 decades | max | 0.66 ... 0.99 | 0.84 ... 1 | 0.95 ... 1 |
| moments u, u^2, u^4 (u ~ 1e-3) | mean | 0.56 ... 1.7 | 0.86 ... 1.2 | 0.89 ... 1.1 |
| moments u, u^2, u^4 (u ~ 1e-3) | max | 0.65 ... 1 | 0.87 ... 1 | 0.89 ... 1 |
| one output == 0 | mean | 0.54 ... 1.6 | 0.78 ... 1.3 | 0.89 ... 1.1 |
| one output == 0 | max | 0.66 ... 0.99 | 0.88 ... 0.99 | 0.95 ... 0.99 |
| one output only round-off (1e-17) | mean | 0.54 ... 1.6 | 0.78 ... 1.3 | 0.89 ... 1.1 |
| one output only round-off (1e-17) | max | 0.66 ... 1 | 0.88 ... 1 | 0.95 ... 1 |
| small output 0 at root | mean | 0.54 ... 1.6 | 0.8 ... 1.2 | 0.89 ... 1.1 |
| small output 0 at root | max | 0.66 ... 1 | 0.88 ... 1 | 0.95 ... 1 |
| output 1e-17 at root (round-off) | mean | 0.54 ... 1.6 | 0.8 ... 1.2 | 0.89 ... 1.1 |
| output 1e-17 at root (round-off) | max | 0.66 ... 1 | 0.88 ... 1 | 0.95 ... 1 |
| integral 0, values 1e-3 | mean | 0.54 ... 1.6 | 0.8 ... 1.2 | 0.89 ... 1.1 |
| integral 0, values 1e-3 | max | 0.66 ... 0.99 | 0.84 ... 0.99 | 0.94 ... 0.99 |
| small output peaked off-centre | mean | 0.081 ... 2.5 | 0.49 ... 1.5 | 0.71 ... 1.3 |
| small output peaked off-centre | max | 0.053 ... 0.96 | 0.46 ... 0.99 | 0.69 ... 0.99 |
| all outputs 0 at root | mean | 0.74 ... 1.3 | 0.81 ... 1.2 | 0.92 ... 1.1 |
| all outputs 0 at root | max | 0.91 ... 1 | 0.99 ... 1 | 1 ... 1 |

# Probe quality, d = 30: estimate / reference, smallest ... largest over 20 seeds

| case | statistic | 16 points | 64 points | 256 points |
|---|---|---|---|---|
| example (1, 1e-2, 1e-4) | mean | 0.42 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| example (1, 1e-2, 1e-4) | max | 0.55 ... 0.98 | 0.9 ... 0.99 | 0.95 ... 1 |
| equal magnitudes | mean | 0.42 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| equal magnitudes | max | 0.55 ... 0.98 | 0.9 ... 0.99 | 0.95 ... 1 |
| spread 9 decades | mean | 0.42 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| spread 9 decades | max | 0.55 ... 0.99 | 0.9 ... 1 | 0.95 ... 1 |
| moments u, u^2, u^4 (u ~ 1e-3) | mean | 0.5 ... 1.8 | 0.69 ... 1.2 | 0.86 ... 1.1 |
| moments u, u^2, u^4 (u ~ 1e-3) | max | 0.47 ... 0.99 | 0.86 ... 1 | 0.95 ... 1 |
| one output == 0 | mean | 0.62 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| one output == 0 | max | 0.76 ... 0.98 | 0.92 ... 0.99 | 0.95 ... 0.99 |
| one output only round-off (1e-17) | mean | 0.62 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| one output only round-off (1e-17) | max | 0.76 ... 1 | 0.92 ... 1 | 0.95 ... 1 |
| small output 0 at root | mean | 0.62 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| small output 0 at root | max | 0.76 ... 1 | 0.92 ... 1 | 0.95 ... 1 |
| output 1e-17 at root (round-off) | mean | 0.62 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| output 1e-17 at root (round-off) | max | 0.76 ... 1 | 0.92 ... 1 | 0.95 ... 1 |
| integral 0, values 1e-3 | mean | 0.62 ... 1.8 | 0.72 ... 1.2 | 0.88 ... 1.1 |
| integral 0, values 1e-3 | max | 0.66 ... 0.96 | 0.89 ... 0.99 | 0.92 ... 0.99 |
| small output peaked off-centre | mean | 0.21 ... 2.4 | 0.6 ... 1.3 | 0.65 ... 1.2 |
| small output peaked off-centre | max | 0.1 ... 0.96 | 0.55 ... 0.99 | 0.76 ... 0.99 |
| all outputs 0 at root | mean | 0.79 ... 1.2 | 0.88 ... 1.1 | 0.92 ... 1 |
| all outputs 0 at root | max | 0.89 ... 1 | 0.99 ... 1 | 1 ... 1 |
