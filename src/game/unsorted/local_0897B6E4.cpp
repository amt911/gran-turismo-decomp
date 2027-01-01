// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool last_bit_set(Game &game, u32 bitset, s32 count) {
    const s32 index = count - 1;
    const u32 correction = static_cast<u32>(index >> 31) >> 27;  // 31 when negative, else 0
    const s32 adjusted = index < 0 ? count + 0x1E : index;
    u32 address = bitset + static_cast<u32>(adjusted >> 5) * 4u;
    s32 bit = static_cast<s32>(((static_cast<u32>(index) + correction) & 0x1Fu) - correction);
    if (bit < 0) {
        bit += 0x20;
        address -= 4u;
    }
    return (word(game, address) & (1u << static_cast<u32>(bit))) != 0u;
}

} // namespace

GT_FUNCTION(0x0897B6E4u, process_queued_event_entries, Word, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, ref, 0u);
    Holder_copy(game, &ref, &g_empty_holder);
    while (pop_and_merge_entries(game, self, pointer_cast<Object_0897B5C0_1>(&ref)) != 0u) {
        const Ptr<Object_0897B6E4_node> node = ref;
        if (node == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0897B6E4_table> table = node->f0;
        call_pointer(game, table->f108, {node});
        if (!last_bit_set(game, self->signal_waiter.node.f8.count, static_cast<s32>(self->signal_waiter.node.f8.interrupt_state))) break;
    }
    const Ptr<Object_08809BB0_1> owner = func_08977260(game, pointer_cast<Object_08977260>(self));
    clear_idle_transition_object(game, owner);
    clear_list_locked(game, owner);
    self->pending_flag = 0u;
    return gt_core_holder_destroy(game, &ref);
}

} // namespace gt::game
