// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// A constructor-shaped teardown: the vtable word goes to this, two 4-byte records are filled by calls and then torn down, the list
// head at this+0x74 is released unless it is the empty sentinel, and the members are destroyed in order. The last call is the result.
// 08A8ED98 and 08A8EC08 are the same code at two addresses.
void teardown_chain(Game &game, u32 self) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, rec_a, 8u);
    GT_LOCAL(u32, rec_b, 4u);

    put(game, self, methods_of_hCompiler);
    func_08AAE204(game, &rec_a, &g_empty_holder);
    const u32 left_rec_a = rec_a;  // a1, loaded in the beq delay slot
    if (self + 0x20u != address_of(rec_a)) gt_core_holder_reset(game, self + 0x20u, left_rec_a);
    gt_core_holder_destroy(game, &rec_a);  // a1 still holds it when the call above was skipped

    func_08AAE204(game, &rec_b, &g_empty_holder);
    const u32 left_rec_b = rec_b;  // a1, loaded in the beq delay slot
    if (self + 0x24u != address_of(rec_b)) gt_core_holder_reset(game, self + 0x24u, left_rec_b);
    gt_core_holder_destroy(game, &rec_b);  // a1 still holds it when the call above was skipped

    const u32 list = word(game, self + 0x74u);
    const u32 node = list - 0xCu;
    if (node != &g_empty_string_sentinel) {
        const u32 r = exchange_and_add(game, list - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(r) <= 0) String_free_block(game, node);
    }

    clear_circular_list_2(game, self + 0x6Cu);
    clear_circular_list_3(game, self + 0x64u);
    clear_circular_list_3(game, self + 0x5Cu);
    clear_circular_list_4(game, self + 0x54u);

    const u32 first = word(game, self + 0x44u);
    func_08C2AA30(game, first, word(game, self + 0x48u));
    const u32 first_after = word(game, self + 0x44u);
    const u32 last = word(game, self + 0x4Cu);
    if (first_after != 0u) {
        const u32 bytes = static_cast<u32>(static_cast<s32>(last - first_after) >> 2) << 2;  // a0 is re-read after the call
        free_memory(game, first_after);
    }
    clear_entry_list(game, self + 0x3Cu);
    clear_entry_list(game, self + 0x34u);
    gt_core_holder_destroy(game, self + 0x30u);
    free_circular_holder_list(game, self + 0x28u);
    gt_core_holder_destroy(game, self + 0x24u);
    gt_core_holder_destroy(game, self + 0x20u);

    const u32 head = word(game, self + 0x14u);
    const u32 head_end = word(game, self + 0x18u);
    destroy_holders_2(game, head, head_end, frame.at(0x0u));
    const u32 head_first = word(game, self + 0x14u);
    if (head_first != 0u) {
        const u32 bytes = static_cast<u32>(static_cast<s32>(word(game, self + 0x1Cu) - head_first) >> 2) << 2;
        free_memory(game, head_first);
    }
    SlotObject_destroy(game, self);
    free_memory(game, self);
}

} // namespace

GT_FUNCTION(0x08A8ED98u, hCompiler_destroy_and_free, Void, (Game &game, Ptr<Object_08A8BFFC> self)) {
    teardown_chain(game, self);
}

} // namespace gt::game
