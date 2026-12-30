// GT_DRAW_LOG=FILE: one line for each picture that the graphics card gets, with how many draws, vertices and indices it has and a hash of each of the
// three, so that two ways of drawing can be compared picture by picture (tools/both_forms.sh). GT_DRAW_WORDS=N: picture N in full too, one draw a line and
// one vertex a line. What a texture holds is in its draw as a signature; its points are not in the record.
#pragma once

#include "ge_gpu_backend.hpp"

#include <cstdint>
#include <cstdio>
#include <span>

namespace gt {

class DrawLog {
public:
    // Neither opens nor closes the file. `full`: the number of the picture that is written in full; -1, none.
    DrawLog(std::FILE *file, long long full) : file_(file), full_(full) {}
    void add(std::uint64_t vblank, std::span<const lcs::GeGpuBatch> draws, std::span<const lcs::GeGpuUploadVertex> vertices, std::span<const std::uint32_t> indices);

private:
    std::FILE *file_;
    long long full_;
    long long pictures_ = 0;
};

// Every field of a draw, and nothing else: its padding is not data and may differ.
std::uint64_t hash_of(const lcs::GeGpuBatch &draw);

} // namespace gt
