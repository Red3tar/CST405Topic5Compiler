# Benchmark results

Each number is the mean of 3 runs, followed by (min–max, ±half-spread as % of mean).

## 1. Compilation time per phase (ms, optimized build)

| Phase | arith | nested_loop | recursion |
|---|---|---|---|
| Lex+parse | 10.240 (10.003–10.425, ±2%) | 0.044 (0.038–0.054, ±18%) | 0.032 (0.031–0.034, ±5%) |
| AST | 0.000 (0.000–0.001, ±150%) | 0.000 (0.000–0.000, ±0%) | 0.000 (0.000–0.000, ±0%) |
| Semantic | 2.116 (2.015–2.174, ±4%) | 0.008 (0.007–0.009, ±13%) | 0.006 (0.005–0.007, ±17%) |
| TAC | 27.609 (25.631–29.132, ±6%) | 0.107 (0.059–0.145, ±40%) | 0.108 (0.050–0.161, ±51%) |
| Optimize | 41.550 (38.184–46.977, ±11%) | 0.033 (0.026–0.038, ±18%) | 0.025 (0.020–0.030, ±20%) |
| Codegen | 28.145 (27.678–28.658, ±2%) | 0.039 (0.032–0.044, ±15%) | 0.029 (0.028–0.032, ±7%) |
| TOTAL | 109.664 (104.094–116.010, ±5%) | 0.232 (0.164–0.291, ±27%) | 0.202 (0.140–0.261, ±30%) |

## 2. Compile-time scaling (arithmetic benchmark)

| Size | Statements | Lex+parse | AST | Semantic | TAC | Optimize | Codegen | TOTAL |
|---|---|---|---|---|---|---|---|---|
| 1x | 16000 | 10.58 | 0.00 | 3.02 | 28.34 | 44.67 | 30.21 | 116.83 |
| 5x | 80000 | 53.16 | 0.00 | 10.98 | 147.55 | 248.32 | 146.26 | 606.28 |
| 10x | 160000 | 105.68 | 0.00 | 23.24 | 269.44 | 508.03 | 295.31 | 1201.71 |

Growth factor from 1x to 10x per phase (10.0 = linear):

| Phase | Lex+parse | AST | Semantic | TAC | Optimize | Codegen | TOTAL |
|---|---|---|---|---|---|---|---|
| 10x / 1x | 10.0 | n/a | 7.7 | 9.5 | 11.4 | 9.8 | 10.3 |

## 3. Code size

| Benchmark | TAC before opt | TAC after opt | MIPS static (-O0) | MIPS static (optimized) |
|---|---|---|---|---|
| arith | 88022 | 88022 | 112070 | 112070 |
| nested_loop | 47 | 47 | 97 | 96 |
| recursion | 23 | 23 | 56 | 56 |

## 4. Work done — instructions executed in SPIM

| Benchmark | -O0 | optimized | reduction | program output |
|---|---|---|---|---|
| arith | 112092 (spread 0) | 112092 (spread 0) | 0.0% | "6 5 6 4" |
| nested_loop | 393881 (spread 0) | 379481 (spread 0) | 3.7% | "7140 50979600" |
| recursion | 503502 (spread 0) | 503502 (spread 0) | 0.0% | "6765" |
