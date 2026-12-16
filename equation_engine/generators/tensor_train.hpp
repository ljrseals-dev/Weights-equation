#pragma once
// equation_engine/generators/tensor_train.hpp
// Tensor-Train decomposition blueprint (Oseledets-style).

#include <cstddef>
#include <utility>
#include <vector>

namespace equation_engine::generators {

struct TTCore {
    size_t r_left = 0;
    size_t n = 0;
    size_t r_right = 0;
    std::vector<float> data;  // r_left × n × r_right
};

struct TTTrain {
    std::vector<TTCore> cores;
};

struct DecompositionStats {
    double relative_error = 0.0;
    size_t max_rank_used = 0;
    // …
};

class TensorTrainDecomposer {
public:
    struct Config {
        double eps = 1e-6;
        size_t max_rank = 64;
    };

    // Left-to-right truncated SVD; per-step threshold δ = eps * ||G0||_F / sqrt(d-1)
    std::pair<TTTrain, DecompositionStats> decompose(
        const std::vector<float>& data,
        const std::vector<size_t>& mode_sizes,
        const Config& cfg) const;

    // Efficient rounding (Oseledets 2011 Alg. 2 style)
    TTTrain recompress(const TTTrain& train, const Config& cfg) const;

    void reconstruct(const TTTrain& train, float* out) const;
};

}  // namespace equation_engine::generators
