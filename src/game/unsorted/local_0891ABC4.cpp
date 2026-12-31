// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x0891ABC4u, Class_08CC5C48_update_steering, Void, (Game &game, Ptr<Object_0891A6BC> self, Ptr<Object_08865F04_2> other)) {
    GT_FRAME(0x70u);
    Ptr<Object_0891A698> holder = self->child;
    float first = func_0891A698(game, holder);
    float second = func_0891A874(game, holder);
    float third = func_0891A864(game, holder);
    const u32 kind = self->kind;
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
        holder = self->child;
        const u32 marker = holder->marker;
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
        if (word(game, frame.at(0x14u)) != 0u) first = truncate_float_2(game, first);
        if (word(game, frame.at(0x10u)) != 0u) second = truncate_float_2(game, second);
        if (flip != 0u) {
            holder->marker = marker ^ 1u;
            holder = self->child;
        }
        third = add_to(third, psp_mul(scale2, float_of(0x3C8EFA35u)));  // degrees to radians
        self->f200 = first;
    } else if (kind != 2u) {
        const float converted = wrap_by_selected_period(game, pointer_cast<Object_088C9544_1>(other->race_session.channel.tail), self->f200);
        self->f200 = converted;
        const float range = get_course_length(game, other);
        const float distance = std::fabs(converted - first);
        if (psp_mul(range, 0.5f) < distance) {
            const float stored = self->f200;
            const bool low = stored < psp_mul(get_course_length(game, other), 0.5f);
            // The range is asked for a third time and that answer is the one applied.
            const float turn = get_course_length(game, other);
            if (low) {
                first = std::isnan(first) ? add_to(first, turn) : first - turn;
            } else {
                first = add_to(first, turn);
            }
        }
        const float base = self->f200;
        const float pull = psp_mul(base - first, self->pull_factor);
        first = add_to(pull, first);
        holder = self->child;
    }
    set_pair_keeping_previous(game, holder, first, second);
    func_0891A87C(game, self->child, third);
    const u32 final_kind = self->kind;
    if (final_kind == 3u) {
        func_0891A884(game, self->child, 0.0f, float_of(0x3DE147AEu), 0.0f);
    } else if (final_kind == 4u) {
        func_0891A884(game, self->child, float_of(0xBA095D0Bu), float_of(0x3E570A3Du), float_of(0x39302928u));
    } else {
        func_0891A884(game, self->child, 0.0f, 0.0f, 0.0f);
    }
    self->child->f8 = other;
    apply_argument_along_chain(game, pointer_cast<Object_0892632C>(self->child), self + 0x10u);
    put_float(game, frame.at(0xCu), 1.0f);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    transform_vector4_by_matrix(game, self + 0x1E4u, self + 0x10u, frame.at(0u));
}

} // namespace gt::game
