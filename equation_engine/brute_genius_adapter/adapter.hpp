#pragma once
// equation_engine/brute_genius_adapter/adapter.hpp
// Isolated adapter — does not modify Brute Genius itself.
// Staged search lives here; Brute Genius is used only for final reproducible evaluation.

#include <string>
#include <vector>

namespace equation_engine::brute_genius_adapter {

struct Candidate {
    std::string family;
    // hyperparameters: rank, degree, sparsity, quant_bits, …
    double weight_error = 0.0;
    double activation_error = 0.0;
    size_t storage_bytes = 0;
    // …
};

class BruteGeniusAdapter {
public:
    // Stages 1–3: local staged search (no Brute Genius)
    std::vector<Candidate> coarse_search(/* LayerWeights */);
    std::vector<Candidate> refine(const std::vector<Candidate>&);
    std::vector<Candidate> pareto_frontier(const std::vector<Candidate>&);

    // Stage 4: encode small candidate space (<100) and call Brute Genius plan()
    // Respect max_cost_usd ceiling. Record plan_id and ranked results.
    // std::string launch_final_evaluation(const std::vector<Candidate>& final_set);
};

}  // namespace equation_engine::brute_genius_adapter
