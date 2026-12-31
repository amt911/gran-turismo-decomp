// Functions that share the helpers of this file.
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void report_if_null(Game &game, u32 pointer) {
    if (pointer == 0u) gt_core_null_object_check(game);
}

void halfword_outputs(Game &game, u32 object, u32 offset, u32 out0, u32 out1, u32 out2, u32 out3) {
    const u32 outputs[4] = {out0, out1, out2, out3};
    for (u32 i = 0u; i < 4u; ++i) {
        if (outputs[i] == 0u) continue;
        put(game, outputs[i], static_cast<u32>(s16_at(game, object + offset + 2u * i)));
    }
}

} // namespace

// Copies the four signed halfwords at object + 0x120 to the outputs that are not null.
GT_FUNCTION(0x0899A9E4u, get_four_halfwords, Void, (Game &game, Ptr<Object_089699D8> object, u32 out0, u32 out1, u32 out2, u32 out3)) {
    halfword_outputs(game, object, 0x120u, out0, out1, out2, out3);
}

// Changes the byte at self + 0x8C to flag (low 8 bits) and moves the value of mInterpolator_set_time to match; returns the byte if unchanged.
GT_FUNCTION(0x089D9DA4u, mInterpolator_set_reversed, Word, (Game &game, Ptr<Object_089D83F4> self, u32 flag)) {
    const u32 wanted = flag & 0xFFu;
    GT_FRAME(0x20u);
    const u32 current = self->delay_flag;
    if (current == wanted) return current;
    const float a = mInterpolator_get_start_delay(game, self);
    const float b = mInterpolator_get_end_delay(game, self);
    float value = self->total_time;
    const float sum = a + b;
    float other = self->current_time;
    self->delay_flag = wanted;
    other = other - a;
    value = value - sum;
    value = value - other;
    frame.close();
    // When both terms are NaN the result is that of b, as in `add.s f12, f0, f12`; a plain `b + value` lets the compiler swap them.
    return mInterpolator_set_time(game, self, std::isnan(b) ? b + b : b + value);
}

// Copies the four signed halfwords at object + 0x118 to the outputs that are not null.
GT_FUNCTION(0x08A0D048u, get_rectangle, Void, (Game &game, u32 object, u32 out0, u32 out1, u32 out2, u32 out3)) {
    halfword_outputs(game, object, 0x118u, out0, out1, out2, out3);
}

// Constructor of the object at self: sets its table and members; ends in reserve_thread_scope_vector on the member at +0x24.
GT_FUNCTION(0x08A62B98u, hThread_construct_2, Word, (Game &game, Ptr<hThread> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hThread;
    const Ptr<Object_08C22DDC> member = address_of(self->f24);
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->current_thread = get_current_thread_object(game);
    member->end = 0u;
    member->capacity = 0u;
    self->f24.begin = 0u;
    self->f30 = 0u;
    self->f34 = 0u;
    self->f38 = 0u;
    self->group = create_with_groups(game, 0u, 0u, 0u, 1u);
    self->f40 = 0u;
    self->f44 = 0u;
    self->f48 = 0u;
    Holder_make_empty(game, self + 0x4Cu);
    self->f50 = 0u;
    gt_core_holder_copy_2(game, self + 0x54u, &g_empty_holder);
    put8(game, self + 0x58u, g_stack_depth_flag);
    frame.close();
    return reserve_thread_scope_vector(game, member, 0xAu);
}

// Returns the count at self->0x30->0x30->0x18 and stores it plus one there, reporting null links on the way.
GT_FUNCTION(0x08A8C384u, take_next_counter_value, Word, (Game &game, Ptr<Object_08A192D4_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A8C384_first> first = self->first_node;
    report_if_null(game, first);
    const Ptr<Object_08A8C384_first> second = first->next;
    report_if_null(game, second);
    const Ptr<Object_08A8C384_first> owner = self->first_node;
    const u32 count = second->count;
    report_if_null(game, owner);
    const Ptr<Object_08A8C384_first> inner = owner->next;
    report_if_null(game, inner);
    inner->count = count + 1u;
    return count;
}

} // namespace gt::game
