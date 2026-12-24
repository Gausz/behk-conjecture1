# Conjecture 1 of Barrett–Evans–Hall–Kempton: computations and partial results

Author: **Juan Oliver** (with AI assistance for code and write-up), December 2026.

Conjecture 1 of [Barrett, Evans, Hall and Kempton, arXiv:2201.04225](https://arxiv.org/abs/2201.04225) gives a lower bound for the algebraic connectivity λ₂ of a graph in terms of its number of far vertices. This repository contains:

- an exhaustive computer verification for **all connected graphs on n ≤ 11 vertices**, and for all those on 12 vertices with at most 24 edges (no counterexample);
- the complete list of **equality cases** for n = 8–11 (and n = 12 with ≤ 24 edges), which all belong to one family (balanced double brooms);
- a proof of the conjecture when the graph has **exactly one vertex of eccentricity ≤ 2**;
- a reformulation of the open cases as an extremal problem of Fallat–Kirkland type.

See [NOTES.md](NOTES.md) for the mathematics.

## The conjecture

Let G be a graph on n ≥ 2 vertices, D(G) the set of vertices of eccentricity at least 3, and k = |D(G)|/2. Then

```
λ₂(G) ≥ f_n(k) = ( (n−k+1) − √((n−k+1)² − 4(n−2k)) ) / 2
```

The authors prove it for diameter ≤ 2, diameter ≥ 5, trees, cycles and the families G(r,i,j). It is formalized (statement only) in [google-deepmind/formal-conjectures, PR #10081](https://github.com/google-deepmind/formal-conjectures/pull/10081).

## Results of the exhaustive search

| n | connected graphs | diameter 3–4 | equality cases | violations |
|---|---|---|---|---|
| 8 | 11,117 | 6,824 | 27 | 0 |
| 9 | 261,080 | 167,549 | 56 | 0 |
| 10 | 11,716,571 | 7,558,634 | 275 | 0 |
| 11 | 1,006,700,565 | 636,104,972 | 1,252 | 0 |
| 12 (only graphs with ≤ 24 edges) | 2,898,318,345 | 2,842,943,497 | 957 | 0 |

Equality means λ₂ − bound < 10⁻⁹ (in practice the equality cases come out at about 10⁻¹⁵, i.e. rounding). A violation would be λ₂ − bound < −10⁻⁷. Graphs of diameter ≤ 2 or ≥ 5 are skipped because those cases are proved. The n = 11 run took 7 minutes on 2 cores; the partial n = 12 run (≤ 24 edges) took 29 minutes.

`results/equality_cases/nN.g6` lists every equality case in graph6 format. All 2,567 of them (n = 8–12) are balanced double brooms (see NOTES.md).

## Reproducing

```bash
sudo apt install nauty            # provides geng (sometimes named nauty-geng)
cd src
gcc -O2 -march=native -o bhek bhek.c -lm
geng -c 7 -q | ./bhek -a          # sanity check: 853 graphs checked, 0 violations
./run_bhek.sh 10                  # seconds
./run_bhek.sh 11 32               # minutes
```

`bhek` reads graph6 from stdin, computes eccentricities by BFS on bitmasks, and decides λ₂ > bound + δ by computing the inertia of L − (bound + δ)I (an LDLᵀ elimination). Only graphs that fail this quick test are diagonalized (Jacobi) to get λ₂ exactly. It prints those near-equality graphs, plus a summary on stderr.

## License

MIT. See [LICENSE](LICENSE).
