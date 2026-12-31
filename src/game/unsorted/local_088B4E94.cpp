// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Empties the global list at 0x08D75F5C (begin at +0, end at +4) from the back, destroys its range and resets the fields after it,
// then frees its storage if there is one.
void reset_global_list(Game &game) {
    GT_FRAME(0x20u);
    const u32 head = &g_pool_state;
    u32 cursor = word(game, head + 4u);
    while (cursor != word(game, head)) {
        func_08BB1534(game);
        cursor -= 4u;
    }
    erase_range_2(game, head, word(game, head), word(game, head + 4u));
    put(game, head + 0xCu, &g_pool_list_sentinel);
    put(game, head + 0x10u, 0u);
    put(game, head + 0x1Cu, 0u);
    put(game, head + 0x20u, 0u);
    put(game, head + 0x24u, 0u);
    put(game, head + 0x14u, 0u);
    func_08BB1304(game, word(game, head), word(game, head + 4u));
    const u32 node = word(game, head);
    if (node != 0u) gt_libc_free(game, node);
}

} // namespace

// Resets the global list.
GT_FUNCTION(0x088B4E94u, reset_global_list_3, Void, (Game &game)) {
    reset_global_list(game);
}

// Resets the global list.
GT_FUNCTION(0x088C3548u, reset_global_list_4, Void, (Game &game)) {
    reset_global_list(game);
}

// Compares the string at self+0x14 with the string that the value's method +0xC gives (length word at -0xC), and stores in `out`
// a bool object: true when self's string is less than the other. `holder` points to the value object.
GT_FUNCTION(0x08A6DB54u, func_08A6DB54, Void, (Game &game, Ptr<Object_08A6DB54> self, u32 out, u32 context, Ptr<Object_08A6DB54_3> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 member = holder->f0;
    if (member == 0u) gt_core_null_object_check(game);
    call_virtual(game, member, 0xCu, {address_of(local_4), member, context, holder});
    const Ptr<Object_08838DA8_1> other = local_4;
    const Ptr<Object_08838DA8_1> own = self->f14;
    const u32 own_length = word(game, own - 0xCu);
    put(game, frame.at(0xCu), own_length);
    const u32 other_length = word(game, other - 0xCu);
    const Ptr<Object_08A6DB54_shorter> shorter = other_length < own_length ? frame.at(0x10u) : frame.at(0xCu);
    put(game, frame.at(0x10u), other_length);
    const u32 answer = gt_libc_memcmp(game, own, other, shorter->f0);
    const u32 order = answer != 0u ? answer : own_length - other_length;
    adhoc_new_bool_object(game, address_of(local_8), ~order >> 31);
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 characters = local_4;
    if (characters - 0xCu == &g_empty_string_sentinel) return;
    const u32 released = exchange_and_add(game, characters - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(released) <= 0) String_free_block(game, characters - 0xCu);
}

} // namespace gt::game
