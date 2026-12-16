#pragma once
// equation_engine/importer/gguf_reader.hpp
// Blueprint only — requires real GGUF files and full implementation against Equation-Solver-v2.

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace equation_engine::importer {

struct GgufTensorInfo {
    std::string name;
    std::vector<uint64_t> dims;  // reverse to row-major on read (innermost-first in file)
    uint32_t ggml_type = 0;
    uint64_t offset = 0;         // relative to tensor data section
};

struct MetaValue {
    // Typed KV values from GGUF metadata table
    enum class Type { U32, I32, F32, BOOL, STRING, ARRAY, /* … */ } type;
    // storage omitted in blueprint
};

class GgufReader {
public:
    // Parse header: magic "GGUF", version, tensor_count, kv_count
    // Parse metadata KV table (typed values)
    // Parse tensor descriptors
    // Compute tensor_data_offset (alignment-padded)
    // Dequantize on demand: Q8_0, Q4_0, Q2_K, Q3_K, Q4_K → F32

    explicit GgufReader(const std::string& path);
    std::vector<GgufTensorInfo> tensors() const;
    std::map<std::string, MetaValue> metadata() const;
    size_t tensor_data_offset() const;

    // Returns dequantized F32 data for the named tensor (caller owns)
    // std::vector<float> load_tensor_f32(const std::string& name) const;
};

}  // namespace equation_engine::importer
