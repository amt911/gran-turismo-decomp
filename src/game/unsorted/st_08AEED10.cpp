// Structured rewrites of functions from 08AEED10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEED10 {

using namespace gt::game::structured;

} // namespace st_08AEED10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AEED10;

// (this, count, value): 0x08AEEEF4(this, count, value), then the seven-argument command 0x08AEED10(this, 1, count, value, 0, 0, 0)
// and 0x08AEEFD4(this, 1). v0 = the last call's result.
GT_FUNCTION(0x08AEEE50u, replace_queued_request, Void, (Game &game, u32 self, Ptr<u8> count, u32 value)) {
    GT_FRAME(0x10u);
    cancel_requests_by_key(game, self);
    push_queue_request(game, self, 1u, count, value, 0u, 0u, 0u);
    check_or_wait_request(game, self, 1u);
}

// 0x08AEED10 with 2 as its second argument: the command variant with the selector 2.
GT_FUNCTION(0x08AEEEB8u, push_type_two_request, Void, (Game &game, u32 self, Ptr<u8> third, u32 fourth, u32 fifth, Ptr<Object_0880D054_2> sixth, u32 length)) {
    GT_FRAME(0x10u);
    push_queue_request(game, self, 2u, third, fourth, fifth, sixth, length);
}

// (self, source): reads two fixed-point (12-bit) lookups of source fields +4/+8 and +0xC, multiplies them by the table row at
// 0x08CE09D0 indexed by source+0x24/+0x1C, optionally averages the two through 0x08AD9860, and writes the results to the
// rows of 0x08D41AD0 for self+0x18 == 1 or 2 (with 0x08AEDB60 for 2); returns 2 for any other selector.
GT_FUNCTION(0x08AEF1D0u, apply_panned_volumes, Void, (Game &game, Ptr<Object_08AEF1D0> self, Ptr<Object_08AEDBF8_1> source)) {
    constexpr u32 kState = &g_08D41AD0;
    GT_FRAME(0x20u);
    const s32 base = static_cast<s32>((source->fC >> 1) & 0xFFFu);
    const s32 lookup1 = static_cast<s32>(interpolate_sine_table(game, static_cast<u32>(base + 0x600)));
    const s32 scale_a = (static_cast<s32>(source->f4) * lookup1) >> 12;
    const s32 lookup2 = static_cast<s32>(interpolate_sine_table(game, static_cast<u32>(base + 0x200)));
    const s32 product_b = static_cast<s32>(source->f8) * lookup2;
    const s32 scale_b = product_b >> 12;
    const Ptr<Object_08AEF1D0_entry> entry = data_panned_volume_table + 8u * (2u * source->member + source->f1C);
    const s32 raw_a = static_cast<s32>(entry->value_a) * scale_b;
    const s32 raw_b = static_cast<s32>(entry->value_b) * scale_a;
    s32 value_b = raw_b >> 12;
    s32 value_a = raw_a >> 12;
    if (func_08AD9860(game) == 0u) {
        value_b = (value_b + value_a) >> 1;
        value_a = value_b;
    }
    const s32 selector = static_cast<s32>(self->selector);
    const u32 index = self->handle;
    if (selector == 1) {
        const Ptr<Object_08AEF1D0_row> row = kState + 8u * index;
        const s32 field14 = static_cast<s32>(source->f14);
        const s32 field18 = static_cast<s32>(source->f18);
        row->f1A4 = static_cast<u32>(value_b * field14 >> 12);
        row->f1A6 = static_cast<u32>(value_a * field14 >> 12);
        row->f1A8 = static_cast<u32>(value_b * field18 >> 12);
        row->f1AA = static_cast<u32>(value_a * field18 >> 12);
        const Ptr<Object_08AEF1D0_state> state = word(game, kState + 0x4B0u) + 0x6Cu * index;
        u32 flags = state->f4 | 0x40u;
        state->f4 = flags;
        state->first_scaled_b = static_cast<u32>(value_b * field14 >> 12);
        flags = state->f4 | 0x80u;
        state->f4 = flags;
        state->first_scaled_a = static_cast<u32>(value_a * field14 >> 12);
        flags = state->f4 | 0x100u;
        state->f4 = flags;
        state->second_scaled_b = static_cast<u32>(value_b * field18 >> 12);
        state->second_scaled_a = static_cast<u32>(value_a * field18 >> 12);
        flags = state->f4 | 0x200u;
        state->f4 = flags;
        return;
    }
    if (selector == 2) {
        const Ptr<Object_08AEF1D0_row_v2> row = kState + 8u * index;
        const s32 field14 = static_cast<s32>(source->f14);
        row->f2A4 = static_cast<u32>(value_b * field14 >> 12);
        row->f2A6 = static_cast<u32>(value_a * field14 >> 12);
        set_record_xy(game, index, static_cast<u32>(value_b * field14 >> 12), static_cast<u32>(value_a * field14 >> 12));
        return;
    }
}

// (index): runs the entry index (56 bytes) of the table at 0x08D41B6C through 0x08AEF484 in state 1 or 0x08AEF714 in state 2;
// other states just return (v0 = state, or 2 / 1 from the tests).
GT_FUNCTION(0x08AEF874u, dispatch_channel_event, Void, (Game &game, u32 index, u32 event, Ptr<Object_08AEDBF8_1> scope, u32 second)) {
    const Ptr<Object_08AEF1D0> entry = g_channel_entry_array + 56u * index;
    const u32 state = entry->selector;
    GT_FRAME(0x10u);
    if (state == 1u) {
        set_channel_parameter(game, entry, event, scope, second);
        return;
    }
    if (state == 2u) {
        handle_channel_event(game, entry, event, scope);
        return;
    }
}

// (this, shared, x, flag, flag2): copies the shared pointer at shared (retaining its block), passes the copy on the stack to
// 0x08AF188C(this, &copy, x, 0, flag, flag2) and releases the copy afterwards.
GT_FUNCTION(0x08AF1B78u, append_shared_pool_record, Void, (Game &game, Ptr<Object_08AF11A0> self, Ptr<Object_08AF1B78_1> source, u32 x, u32 flag_word, u32 flag2_word)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 flag2 = flag2_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08AF1B78_control> control = source->control;
    put(game, frame.at(0u), source->f0);
    put(game, frame.at(4u), control);
    if (control != 0u) control->f4 += 1u;
    append_pool_record(game, self, frame.at(0u), x, 0u, flag, flag2);
    release_block(game, word(game, frame.at(4u)));
}

} // namespace gt::game

