// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
u32 assign_from_holder(Game &game, u32 destination, u32 source, u32 accessor) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, destination, 0u);
        low_word_before(game, 1u); return 1u;
    }
    const u32 handle = call_address(game, accessor, {destination, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, handle) != 0u) {
        gt_core_holder_reset(game, destination, word(game, source));
        return 1u;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    Holder_make_empty(game, address_of(local_0));
    u32 moved = 0u;
    if (local_0 != 0u) {
        gt_core_holder_reset(game, destination, local_0);
        moved = 1u;
    }
    gt_core_holder_destroy(game, &local_0);
    return moved;
}

// 0x08A13E70 and 0x08A13F1C (byte-identical bodies; a0 = object): store the vtable 0x08CD0418,
// 0x08ACF184(word(0x08CFFAAC), 0), the byte at +0x41 becomes 1, then 0x08A1371C, 0x08B28C74(+0x10),
// 0x08B1B99C(word(+0x3C)), 0x08A12AE0, 0x08ACEF04(+0x240), 0x08B28BE0(+0x200), 0x08A19DD4(+0x178),
// 0x08A19DD4(+0x140), 0x08B241A0(+0xA0), 0x08C15D30(+0x5C), 0x08B28BE0(+0x10), and continue in the tail call
// 0x089C16C8(a0).
u32 construct_with_shared_registry(Game &game, u32 self) {
    {
        GT_FRAME(0x10u);
        const u32 sub = self + 0x10u;
        put(game, self, methods_08CD0418);
        func_08ACF184(game, g_global_manager, 0u);
        put8(game, self + 0x41u, 1u);
        update_by_state_locked(game, self);
        signal_waiter_locked(game, sub);
        destroy_and_delete_global_thread(game, word(game, self + 0x3Cu));
        free_buffer(game, self);
        Class_08CD6B28_destroy(game, self + 0x240u);
        func_08B28BE0(game);
        Class_08CD0658_destroy(game, self + 0x178u);
        Class_08CD0658_destroy(game, self + 0x140u);
        Class_08CD9600_destroy(game, self + 0xA0u);
        Class_08CD04A0_destroy(game, self + 0x5Cu);
        func_08B28BE0(game);
    }
    return func_089C16C8(game, self);
}

} // namespace

// --- the conditional copy assignments, one per accessor ---
GT_FUNCTION(0x089FE788u, mDBox_take_or_empty, Word, (Game &game, u32 destination, Ptr<Object_089FE788_1> source)) {
    return assign_from_holder(game, destination, source, 0x089FE420u);
}

GT_FUNCTION(0x08A13F1Cu, Class_08CD0418_destroy, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    return construct_with_shared_registry(game, self);
}

} // namespace gt::game
