// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// `total + term` as the original adds: of two NaNs the result is that of `total`, whatever order the compiler gives the operands.
float add_to(float total, float term) { return std::isnan(total) ? float_of(bits_of(total) | 0x00400000u) : total + term; }

} // namespace

// The steering update of `self`, driving `other`: moves the three values of the float holder at self+0x1F8. Kinds 1, 3 and 4 at
// self+0x1FC follow the controller of `self`; kind 2 leaves the values; any other kind relaxes toward the value at self+0x200.
GT_FUNCTION(0x0891ABC4u, func_0891ABC4, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x70u);
    u32 holder = word(game, self + 0x1F8u);
    float first = func_0891A698(game, holder);
    float second = func_0891A874(game, holder);
    float third = func_0891A864(game, holder);
    const u32 kind = word(game, self + 0x1FCu);
    if (kind == 1u || kind == 3u || kind == 4u) {
        const u32 controller = func_089260F4(game, self);
        const float scale0 = call_virtual(game, controller, 0x30u, {controller, 0u}).f0;
        const float scale1 = call_virtual(game, controller, 0x30u, {controller, 4u}).f0;
        const float scale2 = call_virtual(game, controller, 0x30u, {controller, 8u}).f0;
        put(game, frame.at(0x14u), call_virtual(game, controller, 0x28u, {controller, 0x19u}).v0);
        put(game, frame.at(0x10u), call_virtual(game, controller, 0x28u, {controller, 0x1Au}).v0);
        const u32 add_first = call_virtual(game, controller, 0x28u, {controller, 1u}).v0;
        const u32 sub_first = call_virtual(game, controller, 0x28u, {controller, 2u}).v0;
        const u32 sub_second = call_virtual(game, controller, 0x28u, {controller, 3u}).v0;
        const u32 add_second = call_virtual(game, controller, 0x28u, {controller, 4u}).v0;
        const u32 flip = call_virtual(game, controller, 0x28u, {controller, 8u}).v0;
        holder = word(game, self + 0x1F8u);
        const u32 marker = u8_at(game, holder + 0x29u);
        if (marker == 0u) {
            first = add_to(first, psp_mul(scale1, float_of(0xC0000000u)));  // -2.0
            second = add_to(second, psp_mul(scale0, float_of(0x3F333333u))); // 0.7
        } else {
            first = add_to(first, psp_mul(scale1, float_of(0xBE4CCCCDu)));  // -0.2
            second = add_to(second, psp_mul(scale0, float_of(0x3E4CCCCDu))); // 0.2
        }
        if (add_first != 0u) {
            first += 1.0f;
        } else if (sub_first != 0u) {
            first -= 1.0f;
        }
        if (add_second != 0u) {
            second += 1.0f;
        } else if (sub_second != 0u) {
            second -= 1.0f;
        }
        if (word(game, frame.at(0x14u)) != 0u) first = func_08B66684(game, first);
        if (word(game, frame.at(0x10u)) != 0u) second = func_08B66684(game, second);
        if (flip != 0u) {
            put8(game, holder + 0x29u, marker ^ 1u);
            holder = word(game, self + 0x1F8u);
        }
        third = add_to(third, psp_mul(scale2, float_of(0x3C8EFA35u)));  // degrees to radians
        put_float(game, self + 0x200u, first);
    } else if (kind != 2u) {
        const float converted = func_088D2BC8(game, word(game, other + 0x61Cu), float_at(game, self + 0x200u));
        put_float(game, self + 0x200u, converted);
        const float range = func_088DA460(game, other);
        const float distance = std::fabs(converted - first);
        if (psp_mul(range, 0.5f) < distance) {
            const float stored = float_at(game, self + 0x200u);
            const bool low = stored < psp_mul(func_088DA460(game, other), 0.5f);
            // The range is asked for a third time and that answer is the one applied.
            const float turn = func_088DA460(game, other);
            if (low) {
                first = std::isnan(first) ? add_to(first, turn) : first - turn;
            } else {
                first = add_to(first, turn);
            }
        }
        const float base = float_at(game, self + 0x200u);
        const float pull = psp_mul(base - first, float_at(game, self + 0x204u));
        first = add_to(pull, first);
        holder = word(game, self + 0x1F8u);
    }
    func_0891A6A0(game, holder, first, second);
    func_0891A87C(game, word(game, self + 0x1F8u), third);
    const u32 final_kind = word(game, self + 0x1FCu);
    if (final_kind == 3u) {
        func_0891A884(game, word(game, self + 0x1F8u), 0.0f, float_of(0x3DE147AEu), 0.0f);
    } else if (final_kind == 4u) {
        func_0891A884(game, word(game, self + 0x1F8u), float_of(0xBA095D0Bu), float_of(0x3E570A3Du), float_of(0x39302928u));
    } else {
        func_0891A884(game, word(game, self + 0x1F8u), 0.0f, 0.0f, 0.0f);
    }
    put(game, word(game, self + 0x1F8u) + 8u, other);
    func_0892632C(game, word(game, self + 0x1F8u), self + 0x10u);
    put_float(game, frame.at(0xCu), 1.0f);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    func_08B4A774(game, self + 0x1E4u, self + 0x10u, frame.at(0u));
}

} // namespace gt::game
