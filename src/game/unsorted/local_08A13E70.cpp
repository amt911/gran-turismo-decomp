// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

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

GT_FUNCTION(0x08A13E70u, construct_with_shared_registry_2, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    return construct_with_shared_registry(game, self);
}

} // namespace gt::game
