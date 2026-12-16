# Equation Families for LLM Weight Representation

## Primary Candidates (with empirical or implementation support)

### 1. Low-Rank + Sparse (RPCA / ROSL / 3BASiL-style)

Representation:

\[
W \approx L + S, \quad L = UV^T
\]

- **C++ reference:** cosmicpca ROSL, ADMM-based approaches.
- **Evidence:** 3BASiL-TM reduces WikiText-2 perplexity gap by >30% under (2:4 Sparse + 64 LR).
- **Storage:** U, V factors + sparse residual non-zeros + indices + scales.
- **Role:** Core of hybrid representation. Joint optimization of sparse and low-rank is critical.

### 2. Tensor-Train (TT)

- **C++ reference:** Implementations supporting `decompose` / `reconstruct` / `round` (Oseledets-style left-to-right truncated SVD).
- **Evidence:** Neural-network compression precedent (e.g. DATT-style results on smaller nets). LLM-scale results not verified in current evidence base.
- **Config:** rank limits, epsilon for rounding.
- **Role:** Strong candidate for structured tensors; primary family alongside low-rank+sparse.

### 3. Tucker / Hierarchical Tucker

- **C++ reference:** ThemisDB HT decomposer (HOSVD + HOOI), SymProp Tucker.
- **Evidence:** General tensor compression tools exist; direct LLM weight results lacking.
- **Role:** Secondary structured decomposition family.

## Exploratory / Ablation Families (expected high reconstruction error)

### 4. Polynomial

\[
W(n) = \sum_{k=0}^{d} a_k n^k
\]

- Standard numerical fitting.
- **No LLM weight compression precedent.** Weights are high-entropy, not smooth functions of index.
- Treat as baseline expected to fail on activation / perplexity metrics.

### 5. Trigonometric / Fourier / Harmonic

\[
W(n) = a_0 + \sum_k a_k \sin(\omega_k n + \phi_k)
\]

or complex Fourier form.

- Same limitation as polynomial: no supporting precedent for arbitrary weight tensors.
- Ablation only.

### 6. Recursive / Latent Generative

\[
W_{n+1} = f(W_n, \theta), \quad W = G(z, \theta)
\]

- Conceptual interest for shared structure across layers.
- No direct LLM weight generation evidence in current search results.
- Requires residual \( R \) almost always.

## Hybrid Core (Recommended Experimental Target)

\[
W_l = B_l + U_l V_l^T + S_l
\]

or

\[
W_l = G_l(\theta, z) + U_l V_l^T + Q_l(R_l)
\]

- \( B_l \) / \( G_l \): equation-generated component (the experimental innovation).
- \( U V^T \): low-rank correction.
- \( S \) / \( Q(R) \): sparse or quantized residual (necessary for fidelity).

**Judgment:** Compression gains are expected to come predominantly from the low-rank + sparse terms. The pure "equation" component is likely to contribute little unless strong shared structure is discovered.

## Selection Rules

A candidate must demonstrate:

- Reproducible weight reconstruction
- Stable numerical behavior
- Acceptable activation fidelity
- Acceptable language-model performance (perplexity / generation)
- Real storage savings **after** all coefficients, metadata, and residuals
- Practical inference / decode cost

Reject any method that produces attractive nominal compression ratios but destroys model functionality.
