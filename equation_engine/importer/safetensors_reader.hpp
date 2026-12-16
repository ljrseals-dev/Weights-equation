#pragma once
// equation_engine/importer/safetensors_reader.hpp
// Blueprint — reference: syoyo/safetensors-cpp (header-only).

#include <cstdint>
#include <string>
#include <vector>

namespace equation_engine::importer {

struct SafetensorTensorInfo {
    std::string name;
    std::string dtype;           // "F32", "F16", "BF16", …
    std::vector<int64_t> shape;
    size_t data_start = 0;
    size_t data_end = 0;
};

class SafetensorLoader {
public:
    // Read header JSON length + JSON header
    // Parse tensor name → {dtype, shape, data_offsets}
    // Optionally read quantization_config from companion config.json
    // Prefer mmap zero-copy where available

    explicit SafetensorLoader(const std::string& path);
    const std::vector<SafetensorTensorInfo>& tensors() const;
    // std::vector<float> load_f32(const std::string& name) const;
};

// NOTE: Never load untrusted .pth/.pt via pickle. Convert to Safetensors or GGUF first.

}  // namespace equation_engine::importer
