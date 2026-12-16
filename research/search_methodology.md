# Search Methodology — Staged Combinatorial Discovery

## Constraint: Brute Genius Design

Brute Genius performs exhaustive Cartesian product enumeration (no sampling, no pruning). Hard limits observed:

- 64 nodes
- \(10^9\) combinations
- `plan()` refuses estimates exceeding `max_cost_usd`
- `kill()` stops all nodes

Directly enumerating full grids of (family × degree × rank × quant × sparsity × layers) will exceed practical limits and conflict with staged requirements.

## Required Staged Search (Equation-Solver Side)

### Stage 1 — Coarse (per-layer, weight-error only)

- Fix equation family; sweep degree / rank / basic sparsity.
- Metric: weight reconstruction error (fast, no forward pass).
- Eliminate combinations exceeding error threshold.
- Output: top-K candidates per layer.

### Stage 2 — Refinement (activation fidelity)

- On surviving combinations, evaluate layerwise activation MSE.
- Calibration set: e.g. 128 sequences × 512 tokens.
- Eliminate high activation-error candidates.

### Stage 3 — Pareto (storage vs. fidelity)

- Compute strict storage (coefficients + factors + residual nonzeros + indices + scales + metadata).
- Measure perplexity delta on held-out data where feasible.
- Extract Pareto frontier of (storage, perplexity / activation error).

### Stage 4 — Final reproducible evaluation via Brute Genius

- Encode a small discrete candidate space (< 100 combinations).
- Call `brute_genius_plan` → launch → record `plan_id`, cost, ranked results.
- This is the only stage that should invoke the full Brute Genius enumeration machinery.

## Objective Function

\[
J = \alpha D_{\text{weight}} + \beta D_{\text{activation}} + \gamma D_{\text{language}} + \delta \text{Storage} + \epsilon \text{Compute}
\]

Never optimize and report performance on the same examples alone. Maintain separate calibration and held-out sets.

## Search Dimensions (illustrative)

- Equation family (~5 primary + hybrids)
- Polynomial degree / TT ranks / Tucker ranks
- Matrix rank {8, 16, 32, 64, …}
- Quantization precision {4-bit, 8-bit, …}
- Target sparsity {0.5, 0.7, 0.9, …}
- Layer-specific vs. shared bases
- Residual representation type

Full Cartesian product even for a modest grid can reach thousands of combinations; hence the staged elimination is mandatory.
