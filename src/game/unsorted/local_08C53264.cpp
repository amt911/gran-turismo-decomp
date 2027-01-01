// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void swap_floats(Game &game, u32 first, u32 second) {
    const float value = float_at(game, first);
    put_float(game, first, float_at(game, second));
    put_float(game, second, value);
}

bool fpu_nan_operand(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u); return true; }
    return false;
}

float fadd_o(float a, float b) {
    float r;
    return fpu_nan_operand(a, b, r) ? r : a + b;
}

float fsub_o(float a, float b) {
    float r;
    return fpu_nan_operand(a, b, r) ? r : a - b;
}

float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand(a, b, r) ? r : a * b;
}

} // namespace

// 0x08C53264 (a0 = a 3x3 matrix in nine words, a1 = the three-float answer, a2 = the three-float right-hand side):
// solves the system on a frame copy — pivots by swapping the matrix's columns and the vector's entries (the pivot is the
// largest magnitude found in the step's column), eliminates below it with 0x08B4D650, then substitutes back into the
// answer. v0 = 1 when it solved, 0 when a pivot was exactly zero.
GT_FUNCTION(0x08C53264u, solve_linear_system_3x3, Word, (Game &game, Ptr<float> matrix, u32 answer, Ptr<float> rhs)) {
    GT_FRAME(0x90u);
    const u32 copy = frame.at(0x0Cu);
    const u32 vector = frame.at(0x00u);
    for (u32 i = 0; i < 9u; ++i) put_float(game, copy + 4u * i, matrix[i]);
    for (u32 i = 0; i < 3u; ++i) put_float(game, vector + 4u * i, rhs[i]);
    put(game, frame.at(0x30u), answer);
    u32 next_offset = 4u;
    for (u32 step = 0; step < 3u; ++step) {
        const u32 next = step + 1u;
        float largest = std::fabs(float_at(game, copy + 16u * step));
        if (next < 3u) {
            for (u32 column = next; column != 3u; ++column) {
                const float candidate = std::fabs(float_at(game, copy + 12u * step + next_offset + 4u * (column - next)));
                if (largest < candidate) {
                    largest = candidate;
                    swap_floats(game, copy + 4u * step, copy + 4u * column);
                    swap_floats(game, copy + 4u * (next + 2u), copy + 4u * (3u + column));
                    swap_floats(game, copy + 4u * (next + 5u), copy + 4u * (6u + column));
                    swap_floats(game, vector + 4u * step, vector + 4u * column);
                }
            }
        }
        if (largest == 0.0f) {
            return 0u;
        }
        if (next < 3u) {
            u32 element_offset = next_offset;
            for (u32 row = next; row != 3u; ++row) {
                const float factor = -float_at(game, copy + 12u * step + element_offset) / float_at(game, copy + 16u * step);
                element_offset += 4u;
                put(game, frame.at(0x40u), next_offset);  // the original spills $next_offset here before each jal ...
                // $a3 still holds the last column loop's `copy + 4 * step` when the original calls; the callee reads it.
                add_scaled_matrix3_column(game, copy, row, step, factor);
                next_offset = word(game, frame.at(0x40u));  // ... and reloads it in the loop's last delay slot
                put_float(game, vector + 4u * row, fadd_o(float_at(game, vector + 4u * row), fmul_o(factor, float_at(game, vector + 4u * step))));
            }
        }
        next_offset += 4u;
    }
    const Ptr<float> answer_out = word(game, frame.at(0x30u));
    for (u32 i = 0; i < 3u; ++i) {
        const u32 index = 2u - i;      // t0: 2, 1, 0
        const u32 base = index + 1u;   // a3: 3, 2, 1
        const Ptr<float> dst = address_of(answer_out[index]);
        float value = float_at(game, vector + 4u * index);
        *dst = value;
        if (base < 3u) {
            Ptr<float> from = address_of(answer_out[base]);
            u32 factor_at = frame.at(0x38u - 0x10u * i);
            for (u32 k = base; k != 3u; ++k) {
                value = fsub_o(value, fmul_o(*from, float_at(game, factor_at)));
                ++from;
                factor_at += 0xCu;
                *dst = value;
            }
        }
        *dst = value / float_at(game, frame.at(0x2Cu - 0x10u * i));
    }
    return 1u;
}

} // namespace gt::game
