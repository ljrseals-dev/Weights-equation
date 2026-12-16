# Experimental Results

**Status:** No experimental runs have been executed in the environment that produced this archive.

This file is a template for machine-readable and human-readable records once real experiments are performed.

## Required Record Fields (per experiment)

- `experiment_id`
- `source_commit` (Equation-Solver-v2 + this feature branch)
- `model_name` / `model_hash` / original parameter count / dtype
- `equation_family` + hyperparameters (rank, degree, sparsity target, quant bits, …)
- `calibration_dataset` + provenance + size
- `heldout_dataset` + provenance
- `hardware` (CPU/GPU, RAM, VRAM)
- `commands` used to run
- `weight_reconstruction_error` (per-layer and global)
- `activation_mse` (per-layer)
- `perplexity_original` / `perplexity_reconstructed` / delta
- `storage_bytes_original` / `storage_bytes_encoded` / ratio
- `storage_breakdown` (coeffs, U/V, residual nnz+indices, scales, metadata)
- `decode_latency_ms`
- `inference_throughput` (if measured)
- `peak_ram` / `peak_vram`
- `notes` / `failure_mode` (if any)

## Current Evidence Base (from literature, not local runs)

- Low-rank + sparse (3BASiL-TM style): >30% reduction in WikiText-2 perplexity gap under (2:4 Sparse + 64 LR) relative to prior methods.
- Quantization references: SSQT 4-bit ~3.89 ± 0.03 (vs Llama-2-13B FP16 3.71 ± 0.04); 3-bit ~4.03 ± 0.04.
- Tensor-Train: neural-net compression precedent exists; LLM-scale numbers not present in the evidence reviewed for this design.
- Polynomial / Fourier fitting of weight tensors: no supporting LLM compression results found; expected high reconstruction error.

## Expected Outcome Hypothesis

Hybrid \( W = B + UV^T + S \) will show compression, but most of the gain will be attributable to the low-rank + sparse terms. The pure equation-generated \( B \) component is hypothesized to contribute little. Failures of poly/trig/Fourier families should be documented explicitly.
