# Notes on Conjecture 1 of Barrett–Evans–Hall–Kempton

Juan Oliver, December 2026.

Notation: n = number of vertices, D = vertices of eccentricity ≥ 3, k = |D|/2, and c = n − |D| = number of vertices of eccentricity ≤ 2. The bound f_n(k) is the smaller root of

```
x² − (n−k+1)·x + (n−2k) = 0,   i.e.   x² − ((n+c)/2 + 1)·x + c = 0.
```

## 1. Reductions

If the radius is ≥ 3, every vertex lies in D, so k = n/2 and f_n(n/2) = 0 ≤ λ₂. This covers every graph of diameter ≥ 5 and every disconnected graph. What remains open is **diameter 3**, and **diameter 4 with radius 2**. In both cases c ≥ 1, and every center (eccentricity 2) of a diameter-4 graph is at distance exactly 2 from both ends of any pair at distance 4.

## 2. Equality cases: balanced double brooms

Every equality case found for n = 8–12 (15,261 graphs) has this structure:

1. two adjacent vertices a, b;
2. D is split into two halves of size k, one half having a as its only neighbour outside D, the other b; arbitrary edges inside each half, none between the halves;
3. the remaining n − 2 − 2k vertices are adjacent to both a and b, with arbitrary edges among them.

All of them have diameter 3 and a cut vertex. Using the antisymmetric vector (a → x, b → −x, common vertices → 0, leaves → ±x/(1−λ)), the equation at a is (2+k+r−λ)(1−λ) = k with r = n−2−2k, i.e. exactly x² − (n−k+1)x + (n−2k) = 0. **The conjectured bound is the λ₂ of this family.**

Closest non-equality graphs: the same broom with unbalanced halves (j+1, j). Their gap tends to 0 but stays positive: 0.0036 (n = 10), 0.00053 (n = 20), 0.00008 (n = 40).

**Conjectured characterization.** λ₂(G) = f_n(k) if and only if G is a balanced double broom. (Verified for n ≤ 12: every equality case found is a balanced double broom, and conversely the number of non-isomorphic balanced double brooms, counted exactly by Pólya enumeration, is 27, 56, 275, 1,252 and 13,651 for n = 8–12, equal to the number of equality cases found.)

## 3. Theorem: the case c = 1

**Theorem.** If G is connected, has diameter ≥ 3 and exactly one vertex of eccentricity ≤ 2, then λ₂(G) > f_n(k).

With c = 1 the bound is g((n+3)/2), where g(t) = (t − √(t²−4))/2 is the smaller root of x² − tx + 1 and is decreasing in t.

*Proof.* G has radius 2. By [Fallat–Kirkland 1998, Theorem 3.6](https://emis.dsd.sztaki.hu/journals/ELA/ela-articles/articles/vol3_p48-74.pdf), among all graphs on n vertices with radius 2 the minimum algebraic connectivity is attained by T* = T(⌊(n−3)/2⌋, ⌈(n−3)/2⌉, 3): the path a–v–b with the remaining n − 3 vertices attached as leaves to a and b, as evenly as possible.

- *n = 2m+3* (m leaves on each side). The 2m+3 eigenvectors of L(T*) are: 2(m−1) differences of two leaves on the same side (eigenvalue 1); 2 antisymmetric ones, roots of λ² − (m+2)λ + 1; and 3 symmetric ones, 0 and the roots of λ² − (m+4)λ + (2m+3), whose smaller root (m+4 − √(m²+4))/2 exceeds 1. Hence λ₂(T*) = g(m+2) < 1, and g(m+2) > g(m+3) = bound.
- *n = 2m+4* (m+1 and m leaves). Adding a pendant vertex does not increase λ₂: extend the Fiedler vector by copying the value of the new leaf's neighbour, which leaves the Rayleigh quotient no larger. So λ₂(T*) ≥ λ₂(T(m+1, m+1, 3)) = g(m+3) > g(m+3.5) = bound. ∎

## 4. Diameter 4 with c ≥ 2

For n ≤ 10 every diameter-4 graph satisfies λ₂ ≥ 1.15 × bound, and none comes within 0.03 of the bound. The tightest ones are always the family **K₂,c plus leaves**: two non-adjacent vertices a, b, the c centers adjacent to both, and the other n − 2 − c vertices split evenly as leaves of a and b. For n = 10 this family gives exactly the exhaustive minima (ratios 1.187, 1.193, 1.181 for c = 2, 3, 5).

With the antisymmetric vector and t = (n+c)/2, λ₂ of the balanced family is the smaller root of λ² − tλ + c, while the bound is the smaller root of λ² − (t+1)λ + c. So the family is strictly above the bound, with a margin ~2/n. For c = 1 it is T*.

## 5. Reformulation and open problem

The balanced double broom with c vertices of eccentricity ≤ 2 exists when c ≥ 2 and n − c is even, and its λ₂ equals the bound. So, in that range, the conjecture is equivalent to:

> Among connected graphs on n vertices with exactly c vertices of eccentricity ≤ 2 (and radius 2), λ₂ is minimized by the balanced double broom.

This is a Fallat–Kirkland-type extremal problem with one extra parameter. For c = 1 the minimizer is T* (Fallat–Kirkland's theorem) and the conjecture holds strictly (section 3). For c ≥ 2 it is open. The natural approach is their proof technique (Fiedler vectors and Perron branches).

## References

- J. Barrett, M. Evans, H. T. Hall, M. Kempton, *arXiv:2201.04225*.
- S. Fallat, S. Kirkland, *Extremizing algebraic connectivity subject to graph theoretic constraints*, Electron. J. Linear Algebra 3 (1998) 48–74.
- *arXiv:2407.02535* (bounds on λ₂ via eccentricity; does not settle Conjecture 1).
- *arXiv:2612.17055* (proof of Conjecture 4 of the same paper).
