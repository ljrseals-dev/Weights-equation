# Equation-Solver-v2 — Equation-Based LLM Weight Discovery

**Branch concept:** `feature/equation-llm-weight-discovery`  
**Research engine:** Brute Genius (`ljrseals-dev/redesigned-fiesta`)  
**Primary repository target:** `ljrseals-dev/Equation-Solver-v2`

## Mission

Develop a combinatorial mathematical discovery system capable of searching for equations, recursive functions, tensor decompositions, latent representations, and parameterized mathematical structures that can efficiently represent pretrained LLM weights.

**Final research question:**  
Can a sufficiently compact mathematical representation generate the weights of a functioning LLM without storing the entire original parameter set?

This repository skeleton implements the design blueprints, research documentation, and C++23 subsystem interfaces derived from the feasibility analysis. It does **not** claim working reconstruction of any LLM; that requires the real Equation-Solver-v2 codebase, model weights, and experimental runs.

## Status (Feasibility Summary)

| Subsystem | Status | Notes |
|-----------|--------|-------|
| A — Model Weight Importer | Feasible | GGUF + Safetensors readers; avoid unsafe PyTorch pickle |
| B — Equation Generator | Partially feasible | Low-rank+sparse and Tensor-Train have precedent; poly/trig/Fourier expected to fail as primary methods |
| C — Brute Genius Adapter | Feasible with redesign | Staged search outside Brute Genius; final evaluation only via plan() |
| Reconstruction & Evaluation | Feasible (blueprint) | Strict storage accounting required |
| Full acceptance criteria | Blocked | No access to original repo, no model files, no runtime for tests |

See `research/` for detailed assessments and the original conclusion.

## Directory Layout

```
research/
  equation_families.md
  search_methodology.md
  experimental_results.md
  compression_benchmarks.md
  CONCLUSION.md
equation_engine/
  importer/          # GGUF / Safetensors
  generators/        # RPCA, TT, Tucker, hybrid, poly baselines
  search/            # staged search
  reconstruction/
  evaluation/
  brute_genius_adapter/
tests/
benchmarks/
```

## Core Hybrid Representation Under Investigation

\[
W_l = B_l + U_l V_l^T + S_l
\]

or

\[
W_l = G_l(\theta, z) + U_l V_l^T + Q_l(R_l)
\]

Where \(B_l\) / \(G_l\) is the equation-generated component (experimental), \(U V^T\) low-rank correction, and \(S\) / \(Q(R)\) sparse or quantized residual.

**Important:** Empirical support exists for low-rank + sparse (e.g. 3BASiL-TM style). Pure polynomial / Fourier generation of arbitrary high-entropy weights has no supporting precedent and is treated as ablation baseline expected to fail.

## Next Real Steps (Outside This Skeleton)

1. Obtain access to `ljrseals-dev/Equation-Solver-v2`.
2. `git checkout -b feature/equation-llm-weight-discovery`
3. Inspect existing SymPy / TI-84 / solver interfaces and preserve them.
4. Implement the importer against real GGUF/Safetensors files.
5. Run on a small permissively-licensed model (e.g. GPT-2 124M).
6. Record actual storage ratios, reconstruction error, activation MSE, and WikiText-2 perplexity.
7. Document failures honestly.

## License / Notice

This is a research design and documentation archive only. It is not a drop-in replacement for Equation-Solver-v2. Do not claim any model has been reconstructed until inference succeeds on real weights.
