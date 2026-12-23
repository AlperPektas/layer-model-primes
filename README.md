
**Algebraic Generalization of Prime Gaps via Self-Balancing Primorial Filtration**  
*Author:* Alper Pektaş (ORCID: [0009-0002-4669-3474](https://orcid.org/0009-0002-4669-3474))


This repository contains the LaTeX manuscript (`paper/reviewedprime.tex`) and the standalone C verification suite (`src/verify_layer_model.c`) for the **Dual-Scale Layer Model of Prime Numbers**.

The framework decomposes prime gap dynamics into two coupled scales:
 Invariant minimum spacing between odd primes.
Expanding residue boundaries ($2, 6, 30, 210, 2310, \dots$) governing layer transitions and structural relaxation.


Quick Start Linux

```bash
# Compile and run the 1,000,000-prime certification tool
gcc -O3 -std=c11 src/verify_layer_model.c -o verify_layer_model -lm
./verify_layer_model
