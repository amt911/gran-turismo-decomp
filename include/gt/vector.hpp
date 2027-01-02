// Four numbers together, and a matrix of four columns: plain values, which functions may take as parameters. What is done with them: gt/vector_math.hpp.
#pragma once

#include <array>

namespace gt::math {

struct Vector {
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
};

struct Matrix {  // four columns, as the game keeps it in memory
    std::array<Vector, 4> column{};
};

} // namespace gt::math
