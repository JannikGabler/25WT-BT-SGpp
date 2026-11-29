## 1 thread
| case | time/call | time/item |
|---|---|---|
| micro/node_storage/lookup_hit/d20L6 | 3.46us | 246.79 ns |
| micro/node_storage/lookup_hit/d2L20 | 2.13us | 101.61 ns |
foreign CPU load during the run: 1.0%

## 16 threads (cold generation vs. today's grid generation of the same unit lines + domain copy)
### WP-91-before
| case | time/call | time/item |
|---|---|---|
| micro/gen/sg/cc/b0/d2/L20 | 63.04ms | 1537575.78 ns |
foreign CPU load during the run: 0.8%
### WP-91-after
| case | time/call | time/item |
|---|---|---|
| micro/gen/sg/cc/b0/d2/L20 | 63.10ms | 1538970.89 ns |
| micro/node_storage/cold/cc/d2L20 | 43.41ms | 10.35 ns |
| micro/node_storage/cold/equi/d2L20 | 3.82ms | 0.91 ns |
foreign CPU load during the run: 0.8%
