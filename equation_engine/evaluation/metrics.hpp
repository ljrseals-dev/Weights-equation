#pragma once
// Placeholder for evaluation metrics (weight error, activation MSE, perplexity wrappers).

namespace equation_engine::evaluation {

struct Metrics {
    double weight_rel_error = 0.0;
    double activation_mse = 0.0;
    double perplexity = 0.0;
    size_t storage_bytes = 0;
    double decode_latency_ms = 0.0;
};

// Calibration vs held-out separation is the caller's responsibility.

}  // namespace equation_engine::evaluation
