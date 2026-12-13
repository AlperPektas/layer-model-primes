# Layer Model and Prime Numbers

**Algebraic Generalization of Prime Gaps via Self-Balancing Primorial Filtration**  
*Author:* Alper Pektaş (ORCID: [0009-0002-4669-3474](https://orcid.org/0009-0002-4669-3474))

## Overview
This repository contains the LaTeX manuscript (`paper/reviewedprime.tex`) and the standalone C verification suite (`src/verify_layer_model.c`) for the **Dual-Scale Layer Model of Prime Numbers**.

The framework decomposes prime gap dynamics into two coupled scales:
1. **Micro-Scale Step Quantum ($n = 2$):** Invariant minimum spacing between odd primes.
2. **Macro-Scale Primorial Envelopes ($P_k = \prod_{i=1}^k p_i$):** Expanding residue boundaries ($2, 6, 30, 210, 2310, \dots$) governing layer transitions and structural relaxation.

## Key Results Verified
- **Invariant Parity:** 100% of odd prime gaps ($p \ge 3$) satisfy $g_m = c_m \cdot n$ with $n = 2$.
- **Forbidden Transitions:** Consecutive $(1n, 1n)$ steps never occur for $p > 3$ ($0.00\%$ across $1{,}000{,}000$ primes).
- **Self-Balancing Feedback:** Prime gaps exhibit negative serial autocorrelation ($r_1 = -0.03633$, $r_2 = -0.01427$), confirming density compensation after threshold jumps.
- **Primorial Resonance:** $43.21\%$ of gaps lock onto $3n$ (multiples of $6$) and $3.75\%$ onto $15n$ (multiples of $30$).

## Quick Start (Linux / Arch)

```bash
# Compile and run the 1,000,000-prime certification tool
gcc -O3 -std=c11 src/verify_layer_model.c -o verify_layer_model -lm
./verify_layer_model
