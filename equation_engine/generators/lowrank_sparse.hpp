#pragma once
// equation_engine/generators/lowrank_sparse.hpp
// RPCA / ROSL / 3BASiL-style low-rank + sparse decomposition blueprint.

#include <cstddef>
#include <vector>

namespace equation_engine::generators {

struct LowRankSparseRep {
    std::vector<float> U;   // m × r (column-major or explicit layout documented in impl)
    std::vector<float> V;   // n × r
    std::vector<float> S;   // sparse residual values (COO or CSR — document storage)
    std::vector<uint32_t> S_row;  // optional indices depending on format
    std::vector<uint32_t> S_col;
    size_t rank = 0;
    double sparsity_ratio = 0.0;  // fraction of non-zeros in residual
    size_t m = 0, n = 0;
};

// Reference approaches: cosmicpca ROSL, ADMM-based RPCA, LoSparse (SVD then prune residual).
LowRankSparseRep decompose_rpca(
    const float* W, size_t m, size_t n,
    size_t rank, double lambda);

// Reconstruct approximate matrix from representation.
void reconstruct(const LowRankSparseRep& rep, float* out /* m*n */);

}  // namespace equation_engine::generators
