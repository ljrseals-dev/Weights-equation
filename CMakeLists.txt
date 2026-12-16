cmake_minimum_required(VERSION 3.20)
project(equation_llm_weight_discovery LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Skeleton only. Real integration requires the host Equation-Solver-v2 build system.
add_library(equation_engine INTERFACE)
target_include_directories(equation_engine INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# Future: add_subdirectory for real sources, link safetensors-cpp / TT libs, etc.
