// Structured rewrites of functions from 08B2C2E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2C2E0 {

using namespace gt::game::structured;

} // namespace st_08B2C2E0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2C2E0;

// Inserts the node a1 into the list owned by a0: a0's next (+4) becomes a1, a1's links are set, and the old next's back
// pointer is rewritten only when it is below the limit at a0+8. Returns whether that back pointer was rewritten.
GT_FUNCTION(0x08B2C458u, merge_into_first_block, Void, (Game &game, Ptr<Object_08B2C2E0> self, Ptr<Object_08B2C42C_1> node)) {
    const Ptr<Object_08B2C42C_1> next = node->next;
    const Ptr<Object_08B2C42C_1> old_next = self->first_free_block;
    self->fC = old_next;
    old_next->previous = 0u;
    old_next->next = next;
    const bool rewritten = next < self->f8;
    if (rewritten) next->previous = old_next;
}

// Links a1 in front of a2's next: a2+4 becomes a1+4, and a2 is written into a1's old next when it is below the limit at a0+8.
// Returns whether that write happened.
GT_FUNCTION(0x08B2C484u, absorb_next_block, Void, (Game &game, Ptr<Object_08B2C2E0> self, Ptr<Object_08B2C42C_1> node, Ptr<Object_08B2C484_2> prev)) {
    const Ptr<Object_08B2C42C_1> old_next = prev->f4;
    node->next = old_next;
    const bool rewritten = old_next < self->f8;
    if (rewritten) old_next->previous = node;
}

// Size-class index of the size a1: bits = 32 - clz(a1 - 1), index = bits - 5 clamped to 0xF, or 0 when a1 == 0 or bits < 5.
GT_FUNCTION(0x08B2C4A4u, get_size_class_index, Word, (Game &, Ptr<Object_08B2C2E0>, u32 size)) {
    const u32 bits = 32u - static_cast<u32>(std::countl_zero(size - 1u));
    u32 index = 0u;
    if (size != 0u && bits >= 5u) {
        const u32 scaled = bits - 5u;
        index = scaled < 0x10u ? scaled : 0xFu;
    }
    return index;
}

// Whether any of bits 16, 17 and 19 of the global word at 0x08D68D5C is set.
GT_FUNCTION(0x08B2DE00u, func_08B2DE00, Word, (Game &game)) {
    const u32 result = (g_power_event_mask & 0xB0000u) != 0u ? 1u : 0u;
    return result;
}

// Calls 0x08B2E05C(a0) and stores its 64-bit result at 0x08D68D68 / 0x08D68D6C; returns the low word.
GT_FUNCTION(0x08B2DE6Cu, store_wide_result, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u64 result = func_08B2E05C(game);
    g_wide_result_low = static_cast<u32>(result);
    g_wide_result_high = static_cast<u32>(result >> 32);
    return static_cast<u32>(result);
}

// Clamps centered_value + 0x3F (signed): 0x10 below 0x10, 0x6F at or above 0x71, else the value itself.
GT_FUNCTION(0x08B2E2C0u, clamp_priority_level, Word, (Game &, u32 centered_value)) {
    const s32 value = static_cast<s32>(centered_value + 0x3Fu);
    const u32 clamped = value < 0x10 ? 0x10u : value < 0x71 ? static_cast<u32>(value) : 0x6Fu;
    return clamped;
}

// Calls 0x08B346BC(0x08D690C4) and returns 0x1046A.
GT_FUNCTION(0x08B2E964u, wake_waiters_and_get_code, Word, (Game &game)) {
    GT_FRAME(0x10u);
    wake_pending_waiters(game, pointer_cast<Object_08B346BC>(&g_global_waiter_lock));
    return 0x1046Au;
}

// Tail call to 0x08B2EA38 with (1, 0xFFFF).
GT_FUNCTION(0x08B2EA7Cu, func_08B2EA7C, Void, (Game &game)) {
    run_static_init_destroy(game, 1u, 0xFFFFu);
}

} // namespace gt::game

