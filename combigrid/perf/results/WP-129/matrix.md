
### Quadrature gain x 1/new points, d = 6, tolerance 1e-06, budget 200000 requested points

| case | today | root stop | root rank | root both | lvl1 max | probe max | probe mean | norms mean rel | norms max rel | pilot | current | API rel | API abs | API pilot | true |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| example (1, 1e-2, 1e-4) | 10.8k / 3e-06 | 39.4k / 8e-09 | 23.0k / 6e-08 | 23.0k / 6e-08 | 20.5k / 6e-08 | 13.3k / 3e-07 | 24.6k / 1e-08 | 14.0k / 2e-07 | 17.3k / 1e-07 | 24.2k / 1e-08 | 23.9k / 1e-08 | 13.6k / 2e-07 | 13.6k / 2e-07 | 24.2k / 1e-08 | 24.2k / 1e-08 |
| equal magnitudes | 16.0k / 1e-07 | 24.9k / 1e-08 | 16.1k / 1e-07 | 23.0k / 6e-08 | 20.5k / 6e-08 | 13.3k / 3e-07 | 24.6k / 1e-08 | 14.0k / 2e-07 | 17.3k / 1e-07 | 22.3k / 6e-08 | 23.9k / 1e-08 | 13.6k / 2e-07 | 13.6k / 2e-07 | 22.3k / 6e-08 | 24.2k / 1e-08 |
| spread 9 decades | 9.1k / 9e-05 | 48.0kb / 2e-07 | 21.1k / 5e-08 | 21.1k / 5e-08 | 18.8k / 8e-08 | 16.8k / 2e-07 | 27.8k / 7e-09 | 14.7k / 2e-07 | 16.8k / 2e-07 | 23.8k / 4e-08 | 23.8k / 4e-08 | 13.7k / 2e-07 | 13.7k / 2e-07 | 23.8k / 4e-08 | 23.8k / 4e-08 |
| moments u, u^2, u^4 (u ~ 1e-3) | 2.7k / 2e-06 | 18.3k / 1e-08 | 3.1k / 4e-06 | 9.7k / 2e-07 | 9.7k / 2e-07 | 8.2k / 8e-07 | 11.9k / 7e-08 | 9.7k / 2e-07 | 9.1k / 4e-07 | 11.9k / 7e-08 | 10.8k / 2e-07 | 9.1k / 4e-07 | 8.3k / 8e-07 | 11.9k / 7e-08 | 11.9k / 7e-08 |
| one output == 0 | 9.0k / 8e-06 | 22.2k / 5e-08 | 16.0k / 2e-08 | 16.0k / 2e-08 | 13.8k / 3e-08 | 12.8k / 9e-08 | 15.4k / 2e-08 | 13.0k / 9e-08 | 12.8k / 9e-08 | 16.6k / 2e-08 | 16.6k / 2e-08 | 12.7k / 7e-08 | 12.7k / 7e-08 | 16.6k / 2e-08 | 16.6k / 2e-08 |
| one output only round-off (1e-17) | 9.0k / 8e-06 | 47.6kb / 9e-10 | 51.5kb / 9e-05 | 51.5kb / 9e-05 | 51.5kb / 9e-05 | 51.5kb / 9e-05 | 51.5kb / 9e-05 | 51.5kb / 9e-05 | 51.5kb / 9e-05 | 51.6kb / 9e-05 | 51.8kb / 9e-05 | 51.6kb / 9e-05 | 51.6kb / 9e-05 | 51.5kb / 9e-05 | 16.6k / 2e-08 |
| small output 0 at root | 9.0k / 6e-06 | 9.0k / 6e-06 | 9.0k / 6e-06 | 9.0k / 6e-06 | 13.8k / 3e-08 | 12.6k / 7e-08 | 16.6k / 1e-08 | 16.6k / 1e-08 | 16.3k / 1e-08 | 16.3k / 1e-08 | 15.3k / 2e-08 | 18.7k / 2e-08 | 12.7k / 7e-08 | 16.3k / 1e-08 | 16.3k / 1e-08 |
| output 1e-17 at root (round-off) | 16.2k / 3e-08 | 48.6kb / 9e-11 | 46.0kb / 5e-07 | 46.0kb / 5e-07 | 14.9k / 6e-08 | 12.5k / 9e-08 | 14.9k / 6e-08 | 17.6k / 2e-08 | 18.0k / 5e-09 | 16.0k / 3e-08 | 15.5k / 3e-08 | 18.0k / 5e-09 | 12.6k / 9e-08 | 16.0k / 3e-08 | 16.0k / 3e-08 |
| integral 0, values 1e-3 | 9.0k / 3e-06 | 24.8k / 5e-09 | 15.3k / 2e-08 | 18.1k / 8e-09 | 13.8k / 3e-08 | 12.9k / 7e-08 | 16.3k / 1e-08 | 13.8k / 3e-08 | 12.9k / 7e-08 | 39.6k / 3e-09 | 44.8kb / 2e-07 | 12.9k / 7e-08 | 12.9k / 7e-08 | 39.6k / 3e-09 | 9.0k / 3e-06 |
| small output peaked off-centre | 8.0k / 7e-04 | 48.8kb / 8e-07 | 33.0k / 9e-08 | 45.5kb / 1e-07 | 12.9k / 5e-05 | 9.8k / 4e-05 | 19.6k / 2e-05 | 19.6k / 2e-05 | 16.2k / 5e-05 | 19.5k / 2e-05 | 18.1k / 5e-05 | 16.3k / 5e-05 | 9.9k / 4e-05 | 19.5k / 2e-05 | 19.5k / 2e-05 |
| all outputs 0 at root | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 17.8k / 4e-08 | 17.9k / 4e-08 | 0.1k / 1e+00 | 0.1k / 1e+00 | 17.8k / 4e-08 | 0.0k / 1e+00 |

### Interpolation gain, d = 6, tolerance 1e-03, budget 200000 requested points

| case | today | root stop | root rank | root both | lvl1 max | probe max | probe mean | norms mean rel | norms max rel | pilot | current | API rel | API abs | API pilot | true |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| example (1, 1e-2, 1e-4) | 4.5k / 8e-02 | 45.4k / 4e-05 | 8.0k / 5e-05 | 8.0k / 5e-05 | 8.0k / 6e-05 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 8.5k / 6e-05 | 6.7k / 2e-04 |
| equal magnitudes | 6.7k / 2e-04 | 8.4k / 6e-05 | 7.8k / 6e-05 | 8.0k / 5e-05 | 8.0k / 6e-05 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 6.7k / 2e-04 | 8.5k / 6e-05 | 6.7k / 2e-04 |
| spread 9 decades | 4.1k / 8e-02 | 47.1kb / 3e-03 | 9.9k / 5e-05 | 9.9k / 5e-05 | 8.4k / 2e-04 | 8.3k / 2e-04 | 8.3k / 2e-04 | 8.3k / 2e-04 | 8.3k / 2e-04 | 7.6k / 2e-04 | 8.3k / 2e-04 | 7.8k / 2e-04 | 7.8k / 2e-04 | 11.6k / 4e-05 | 7.7k / 2e-04 |
| moments u, u^2, u^4 (u ~ 1e-3) | 1.0k / 3e-03 | 7.3k / 5e-05 | 0.8k / 4e-03 | 5.0k / 7e-05 | 5.0k / 7e-05 | 3.4k / 3e-04 | 3.4k / 3e-04 | 4.8k / 8e-05 | 4.8k / 8e-05 | 3.4k / 3e-04 | 3.4k / 3e-04 | 4.9k / 8e-05 | 3.4k / 3e-04 | 5.9k / 6e-05 | 3.4k / 3e-04 |
| one output == 0 | 4.1k / 4e-03 | 20.5k / 1e-04 | 5.8k / 2e-04 | 5.8k / 2e-04 | 5.2k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 5.8k / 2e-04 | 4.8k / 2e-04 |
| one output only round-off (1e-17) | 4.1k / 4e-03 | 47.1kb / 3e-06 | 43.3kb / 3e-01 | 43.3kb / 3e-01 | 43.5kb / 4e-02 | 41.4kb / 3e-01 | 41.4kb / 3e-01 | 41.4kb / 3e-01 | 41.4kb / 3e-01 | 62.9kb / 1e-02 | 44.8kb / 1e-02 | 41.5kb / 3e-01 | 41.5kb / 3e-01 | 45.7kb / 1e-02 | 41.4kb / 3e-01 |
| small output 0 at root | 4.1k / 4e-03 | 4.1k / 4e-03 | 4.1k / 4e-03 | 4.1k / 4e-03 | 4.8k / 2e-04 | 4.8k / 2e-04 | 4.8k / 2e-04 | 8.2k / 4e-05 | 8.2k / 4e-05 | 4.8k / 2e-04 | 4.8k / 2e-04 | 8.3k / 4e-05 | 4.8k / 2e-04 | 5.7k / 2e-04 | 4.8k / 2e-04 |
| output 1e-17 at root (round-off) | 8.3k / 5e-05 | 48.3kb / 3e-07 | 46.3kb / 3e-03 | 46.3kb / 3e-03 | 6.4k / 1e-04 | 5.7k / 1e-04 | 5.7k / 1e-04 | 9.8k / 4e-05 | 9.8k / 4e-05 | 5.7k / 1e-04 | 5.7k / 1e-04 | 9.9k / 4e-05 | 5.8k / 1e-04 | 7.9k / 6e-05 | 5.7k / 1e-04 |
| integral 0, values 1e-3 | 4.1k / 6e-03 | 22.6k / 4e-05 | 5.9k / 3e-04 | 5.9k / 3e-04 | 5.8k / 3e-04 | 4.0k / 3e-04 | 4.0k / 3e-04 | 5.2k / 3e-04 | 5.2k / 3e-04 | 3.9k / 3e-04 | 5.1k / 3e-04 | 5.3k / 3e-04 | 5.3k / 3e-04 | 16.9k / 4e-05 | 5.2k / 3e-04 |
| small output peaked off-centre | 4.2k / 8e-02 | 47.6kb / 5e-03 | 46.9kb / 1e-04 | 46.9kb / 1e-04 | 7.2k / 9e-02 | 5.7k / 9e-02 | 5.7k / 9e-02 | 9.5k / 9e-02 | 9.5k / 9e-02 | 6.5k / 9e-02 | 5.9k / 9e-02 | 9.6k / 9e-02 | 5.8k / 9e-02 | 11.3k / 9e-02 | 5.7k / 9e-02 |
| all outputs 0 at root | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 5.2k / 1e-04 | 4.7k / 2e-04 | 0.1k / 1e+00 | 0.1k / 1e+00 | 6.8k / 7e-05 | 0.0k / 1e+00 |

### Quadrature gain x 1/new points, d = 30, tolerance 1e-06, budget 200000 requested points

| case | today | root stop | root rank | root both | lvl1 max | probe max | probe mean | norms mean rel | norms max rel | pilot | current | API rel | API abs | API pilot | true |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| example (1, 1e-2, 1e-4) | 82.5kb / 4e-05 | 82.5kb / 4e-05 | 87.4kb / 2e-06 | 87.4kb / 2e-06 | 88.2kb / 2e-06 | 86.8kb / 1e-06 | 86.9kb / 1e-06 | 86.9kb / 1e-06 | 86.8kb / 1e-06 | 87.0kb / 1e-06 | 87.0kb / 1e-06 | 86.8kb / 1e-06 | 86.8kb / 1e-06 | 87.0kb / 1e-06 | 87.0kb / 1e-06 |
| equal magnitudes | 86.8kb / 1e-06 | 86.8kb / 1e-06 | 87.4kb / 2e-06 | 87.4kb / 2e-06 | 88.2kb / 2e-06 | 86.8kb / 1e-06 | 86.9kb / 1e-06 | 86.9kb / 1e-06 | 86.8kb / 1e-06 | 87.0kb / 1e-06 | 87.0kb / 1e-06 | 86.8kb / 1e-06 | 86.8kb / 1e-06 | 87.0kb / 1e-06 | 87.0kb / 1e-06 |
| spread 9 decades | 83.4kb / 1e-04 | 83.4kb / 1e-04 | 86.8kb / 6e-07 | 86.8kb / 6e-07 | 86.7kb / 7e-07 | 86.7kb / 4e-07 | 86.6kb / 7e-07 | 86.6kb / 7e-07 | 86.7kb / 4e-07 | 86.8kb / 8e-07 | 86.8kb / 8e-07 | 86.9kb / 5e-07 | 86.9kb / 5e-07 | 86.8kb / 8e-07 | 86.8kb / 8e-07 |
| moments u, u^2, u^4 (u ~ 1e-3) | 29.9k / 5e-07 | 90.6kb / 1e-06 | 32.5k / 2e-06 | 84.9kb / 3e-07 | 84.9kb / 3e-07 | 84.9kb / 3e-07 | 84.9kb / 3e-07 | 84.9kb / 3e-07 | 84.9kb / 3e-07 | 84.9kb / 3e-07 | 84.9kb / 3e-07 | 85.0kb / 3e-07 | 85.0kb / 3e-07 | 84.9kb / 3e-07 | 84.9kb / 3e-07 |
| one output == 0 | 83.4kb / 7e-06 | 83.4kb / 7e-06 | 84.0kb / 5e-07 | 84.0kb / 5e-07 | 85.4kb / 6e-07 | 86.1kb / 7e-07 | 85.6kb / 7e-07 | 85.6kb / 7e-07 | 86.1kb / 7e-07 | 86.0kb / 7e-07 | 86.1kb / 7e-07 | 86.3kb / 7e-07 | 86.3kb / 7e-07 | 85.9kb / 7e-07 | 85.9kb / 7e-07 |
| one output only round-off (1e-17) | 83.4kb / 7e-06 | 83.4kb / 7e-06 | 71.5kb / 4e-04 | 71.5kb / 4e-04 | 71.5kb / 4e-04 | 71.5kb / 4e-04 | 71.5kb / 4e-04 | 71.5kb / 4e-04 | 71.5kb / 4e-04 | 71.7kb / 4e-04 | 71.8kb / 4e-04 | 71.6kb / 4e-04 | 71.6kb / 4e-04 | 71.5kb / 4e-04 | 85.9kb / 7e-07 |
| small output 0 at root | 83.4kb / 5e-06 | 83.4kb / 5e-06 | 83.4kb / 5e-06 | 83.4kb / 5e-06 | 85.4kb / 4e-07 | 86.1kb / 5e-07 | 85.3kb / 4e-07 | 85.3kb / 4e-07 | 86.1kb / 5e-07 | 85.6kb / 4e-07 | 85.3kb / 4e-07 | 86.2kb / 5e-07 | 86.2kb / 5e-07 | 85.3kb / 4e-07 | 85.3kb / 4e-07 |
| output 1e-17 at root (round-off) | 90.3kb / 7e-07 | 90.3kb / 7e-07 | 86.2kb / 4e-03 | 86.2kb / 4e-03 | 90.6kb / 6e-07 | 90.8kb / 6e-07 | 90.3kb / 7e-07 | 90.3kb / 7e-07 | 90.8kb / 6e-07 | 91.1kb / 4e-07 | 91.1kb / 4e-07 | 90.8kb / 6e-07 | 90.8kb / 6e-07 | 90.3kb / 4e-07 | 90.3kb / 4e-07 |
| integral 0, values 1e-3 | 83.4kb / 3e-06 | 83.4kb / 3e-06 | 85.2kb / 3e-07 | 85.2kb / 3e-07 | 85.9kb / 4e-07 | 86.3kb / 4e-07 | 86.1kb / 5e-07 | 86.1kb / 5e-07 | 86.3kb / 4e-07 | 86.4kb / 5e-06 | 84.4kb / 7e-05 | 86.2kb / 3e-07 | 86.2kb / 3e-07 | 86.4kb / 5e-06 | 83.4kb / 3e-06 |
| small output peaked off-centre | 83.5kb / 7e-04 | 83.5kb / 7e-04 | 76.6kb / 8e-06 | 76.6kb / 8e-06 | 79.6kb / 2e-05 | 66.8k / 6e-06 | 79.8kb / 1e-05 | 79.8kb / 1e-05 | 80.1kb / 2e-05 | 80.0kb / 1e-05 | 80.0kb / 1e-05 | 79.8kb / 2e-05 | 68.6k / 7e-06 | 79.7kb / 1e-05 | 79.7kb / 1e-05 |
| all outputs 0 at root | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 86.6kb / 9e-07 | 86.5kb / 8e-07 | 0.1k / 1e+00 | 0.1k / 1e+00 | 86.2kb / 9e-07 | 0.0k / 1e+00 |

### Interpolation gain, d = 30, tolerance 1e-03, budget 200000 requested points

| case | today | root stop | root rank | root both | lvl1 max | probe max | probe mean | norms mean rel | norms max rel | pilot | current | API rel | API abs | API pilot | true |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| example (1, 1e-2, 1e-4) | 23.7k / 8e-03 | 68.5kb / 2e-03 | 54.0k / 4e-05 | 54.0k / 4e-05 | 40.0k / 8e-05 | 25.7k / 2e-04 | 25.7k / 2e-04 | 25.7k / 2e-04 | 25.7k / 2e-04 | 29.9k / 2e-04 | 25.5k / 2e-04 | 25.8k / 2e-04 | 25.8k / 2e-04 | 54.3k / 5e-05 | 25.7k / 2e-04 |
| equal magnitudes | 25.7k / 2e-04 | 72.7k / 5e-05 | 36.1k / 5e-05 | 54.0k / 4e-05 | 40.0k / 8e-05 | 25.7k / 2e-04 | 25.7k / 2e-04 | 25.7k / 2e-04 | 25.7k / 2e-04 | 25.7k / 2e-04 | 25.5k / 2e-04 | 25.8k / 2e-04 | 25.8k / 2e-04 | 54.3k / 5e-05 | 25.7k / 2e-04 |
| spread 9 decades | 20.0k / 7e-02 | 68.1kb / 7e-02 | 59.7k / 5e-05 | 59.7k / 5e-05 | 45.1k / 8e-05 | 30.1k / 2e-04 | 30.1k / 2e-04 | 30.1k / 2e-04 | 30.1k / 2e-04 | 35.2k / 2e-04 | 28.5k / 2e-04 | 30.5k / 2e-04 | 30.5k / 2e-04 | 60.5k / 5e-05 | 30.3k / 2e-04 |
| moments u, u^2, u^4 (u ~ 1e-3) | 3.2k / 3e-03 | 54.8k / 4e-05 | 3.5k / 8e-04 | 27.7k / 5e-05 | 27.7k / 5e-05 | 13.3k / 2e-04 | 13.3k / 2e-04 | 17.4k / 4e-05 | 17.4k / 4e-05 | 13.3k / 2e-04 | 14.0k / 6e-05 | 17.5k / 4e-05 | 13.3k / 2e-04 | 31.4k / 4e-05 | 13.3k / 2e-04 |
| one output == 0 | 20.0k / 6e-04 | 68.1kb / 1e-04 | 30.6k / 5e-05 | 30.6k / 5e-05 | 20.8k / 7e-05 | 15.4k / 2e-04 | 15.4k / 2e-04 | 15.4k / 2e-04 | 15.4k / 2e-04 | 15.4k / 2e-04 | 15.7k / 2e-04 | 15.5k / 2e-04 | 15.5k / 2e-04 | 33.4k / 5e-05 | 15.4k / 2e-04 |
| one output only round-off (1e-17) | 20.0k / 6e-04 | 68.1kb / 1e-04 | 43.2kb / 3e-01 | 43.2kb / 3e-01 | 48.0kb / 3e-01 | 48.0kb / 3e-01 | 48.0kb / 3e-01 | 48.0kb / 3e-01 | 48.0kb / 3e-01 | 46.6kb / 5e-02 | 50.2kb / 5e-02 | 48.1kb / 3e-01 | 48.1kb / 3e-01 | 46.9kb / 5e-02 | 48.0kb / 3e-01 |
| small output 0 at root | 20.0k / 6e-04 | 20.0k / 6e-04 | 20.0k / 6e-04 | 20.0k / 6e-04 | 20.9k / 7e-05 | 15.4k / 2e-04 | 15.4k / 2e-04 | 43.9k / 5e-05 | 43.9k / 5e-05 | 15.4k / 2e-04 | 16.0k / 2e-04 | 44.0k / 5e-05 | 15.5k / 2e-04 | 31.1k / 5e-05 | 15.4k / 2e-04 |
| output 1e-17 at root (round-off) | 46.2k / 5e-05 | 76.0kb / 2e-05 | 70.9kb / 4e-02 | 70.9kb / 4e-02 | 29.1k / 9e-05 | 23.1k / 2e-04 | 23.1k / 2e-04 | 56.0k / 5e-05 | 56.0k / 5e-05 | 22.7k / 2e-04 | 23.1k / 2e-04 | 57.8k / 4e-05 | 22.8k / 2e-04 | 51.3k / 5e-05 | 23.1k / 2e-04 |
| integral 0, values 1e-3 | 20.0k / 1e-03 | 68.1kb / 2e-04 | 34.2k / 7e-05 | 34.2k / 7e-05 | 24.6k / 8e-05 | 21.0k / 2e-04 | 21.0k / 2e-04 | 21.0k / 2e-04 | 21.0k / 2e-04 | 21.0k / 2e-04 | 21.6k / 2e-04 | 21.4k / 2e-04 | 21.4k / 2e-04 | 73.8kb / 2e-04 | 21.1k / 2e-04 |
| small output peaked off-centre | 20.4k / 1e-02 | 68.4kb / 1e-02 | 58.8kb / 8e-04 | 58.8kb / 8e-04 | 12.4k / 1e-01 | 8.8k / 1e-01 | 8.8k / 1e-01 | 26.6k / 1e-02 | 26.6k / 1e-02 | 7.5k / 1e-01 | 8.4k / 1e-01 | 25.5k / 1e-02 | 8.5k / 1e-01 | 23.0k / 1e-02 | 8.8k / 1e-01 |
| all outputs 0 at root | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 0.0k / 1e+00 | 21.7k / 6e-05 | 23.6k / 6e-05 | 0.1k / 1e+00 | 0.1k / 1e+00 | 43.8k / 3e-05 | 0.0k / 1e+00 |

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
