// Functions that share the helpers of this file.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU's quiet NaN for a NaN operand (the first one wins).
inline bool quieted_operand(float a, float b, float &out) {
    if (std::isnan(a)) { out = float_of(bits_of(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = float_of(bits_of(b) | 0x00400000u); return true; }
    return false;
}
inline float original_add(float a, float b) {
    float result;
    return quieted_operand(a, b, result) ? result : a + b;
}
inline float original_mul(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return float_of(0x7FC00000u);
    float result;
    return quieted_operand(a, b, result) ? result : a * b;
}

} // namespace

// Whether the point vertices[origin] is inside the tetrahedron of the other four vertices (12 bytes each), from the signs of
// the triple products of the edges, with a tolerance computed once from the first three.
GT_FUNCTION(0x08AFBFECu, func_08AFBFEC, Word, (Game &game, u32 vertices, u32 origin, u32 first, u32 second, u32 third, u32 fourth)) {
    constexpr u32 guard = 0x08D47308u;
    constexpr u32 tolerance = 0x08D47310u;
    Frame frame(game, 0x60u);
    const u32 base = vertices + origin * 12u;
    const float x0 = float_at(game, base);
    const float y0 = float_at(game, base + 4u);
    const float z0 = float_at(game, base + 8u);
    const u32 corners[4] = {first, second, third, fourth};
    for (u32 edge = 0u; edge < 4u; ++edge) {
        const u32 vertex = vertices + corners[edge] * 12u;
        const u32 slot = frame.at(edge * 0xCu);
        put_float(game, slot, float_at(game, vertex) - x0);
        put_float(game, slot + 4u, float_at(game, vertex + 4u) - y0);
        put_float(game, slot + 8u, float_at(game, vertex + 8u) - z0);
    }
    const u32 edge1 = frame.at(0x00u);
    const u32 edge2 = frame.at(0x0Cu);
    const u32 edge3 = frame.at(0x18u);
    const u32 edge4 = frame.at(0x24u);
    const float side1 = func_08AFBF8C(game, edge1, edge2, edge4);
    const float side2 = func_08AFBF8C(game, edge2, edge3, edge4);
    const float side3 = func_08AFBF8C(game, edge3, edge1, edge4);
    if (u8_at(game, guard) == 0u && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        const float squares = original_add(original_add(original_mul(side1, side1), original_mul(side2, side2)), original_mul(side3, side3));
        put_float(game, tolerance, original_mul(std::sqrt(squares), float_of(0xB8D1B717u)));
        func_08B64494(game, guard);
    }
    const float limit = float_at(game, tolerance);
    const float negative = -limit;
    if (!(negative < side1) && !(negative < side2) && side3 <= negative) return 1u;
    if (side1 < limit || side2 < limit) return 0u;
    return limit <= side3 ? 1u : 0u;
}

} // namespace gt::game
