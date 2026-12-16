#pragma once
// equation_engine/reconstruction/reconstructor.hpp

#include <string>
#include <vector>

namespace equation_engine::reconstruction {

// Opaque placeholders — real types would come from the host Equation-Solver-v2 model layer.
struct ModelWeights { /* tensor map, config, tokenizer metadata */ };
struct EncodedModel { /* coefficients, factors, residual, metadata, hashes */ };
struct RepresentationConfig { /* family, ranks, sparsity targets, … */ };

class ModelReconstructor {
public:
    // Encode: original weights → compact representation
    EncodedModel encode(const ModelWeights& original, const RepresentationConfig& cfg);

    // Decode: compact representation → reconstructed weights
    ModelWeights decode(const EncodedModel& encoded);

    // Exact / lossless baseline
    EncodedModel encode_exact(const ModelWeights& original);

    // Validation helpers
    // double weight_error(const ModelWeights& a, const ModelWeights& b);
    // size_t storage_bytes(const EncodedModel& e);  // must include residual + metadata
};

}  // namespace equation_engine::reconstruction
