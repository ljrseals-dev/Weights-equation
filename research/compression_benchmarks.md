# Compression Benchmarks — Protocol

## Storage Accounting (Mandatory)

```
Total Storage = Σ(equation coefficients)
              + Σ(low-rank factors U, V)
              + Σ(sparse residual nonzeros + indices)
              + Σ(quantization scales / zero-points)
              + metadata (shapes, layer mapping, config, hashes)
```

Any reported ratio that omits residual storage is invalid.

## Metrics

| Metric | Description | Notes |
|--------|-------------|-------|
| Weight reconstruction error | \|W − Ŵ\| (Frobenius / relative) | Per-layer + global |
| Activation MSE | Layerwise output difference on calibration set | Must use held-out for final claims |
| Attention / logit divergence | Optional finer diagnostics | |
| Perplexity | WikiText-2 or equivalent held-out | Compare to original FP16/FP32 baseline |
| Storage ratio | encoded_bytes / original_bytes | After full accounting |
| Decode latency | Time for `decode()` → runnable weights | |
| Inference throughput | Tokens/s of reconstructed model | |
| Peak memory | RAM / VRAM during encode / decode / inference | |

## Reference Numbers (literature)

- Llama 2-13B FP16 WikiText-2: ~3.71 ± 0.04
- SSQT 4-bit: ~3.89 ± 0.03 (~4.8% relative)
- SSQT 3-bit: ~4.03 ± 0.04 (~8.6% relative)

## Calibration vs Held-Out

- Calibration: small set used only for optimization / candidate selection (e.g. 128 × 512 tokens).
- Held-out: WikiText-2 validation (or equivalent) used only for reporting.

Never optimize and report on the same examples alone.

## Acceptance for a Claimed Result

1. Real pretrained model imported and tensor inventory verified.
2. ≥5 equation families evaluated (including expected failures).
3. Hybrid representations tested.
4. Reconstruction performed from the encoded form.
5. Storage includes all residuals and metadata.
6. LM performance measured against original on held-out data.
7. Actual command outputs recorded.
8. Failures and limitations documented.
