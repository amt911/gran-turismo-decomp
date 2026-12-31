// Structured rewrites of functions from 08A142B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A142B8 {

using namespace gt::game::structured;

} // namespace st_08A142B8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A142B8;

// Tail call to 0x08B7C830 with a0 = a0 + 0x10D, object = *object and a2 = 0x80.
GT_FUNCTION(0x08A142B8u, func_08A142B8, Void, (Game &game, Ptr<Object_08A142B8> base, Ptr<Object_08A142B8_1> object)) {
    const Ptr<u8> entry = object->f0;
    libc_strncpy(game, address_of(base->name_buffer), entry, 0x80u);
}

// When count > 0, asks the holder's object (null reported through 0x08A5BB7C with class 0x08CA9A08) for virtual slot 0x3C and
// keeps the flag 1 if it is non-zero; builds a value with 0x08A14610, passes it and the flag to 0x08A14374, then destroys it.
GT_FUNCTION(0x08A14650u, MMenuGameObjectManager_pauseRender, Word, (Game &game, u32, u32 value_arg, u32 count, Ptr<Object_08A14650_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 flag = 1u;
    if (signed_of(count) > 0) {
        const u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        flag = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u ? 1u : 0u;
    }
    mMenuGameObjectManager_holder_from(game, address_of(local_0), value_arg);
    const Ptr<Object_08A14374> value = local_0;
    if (value == 0u) gt_core_null_object_check(game);
    update_value_unless_cleared(game, value, flag);
    return gt_core_holder_destroy(game, &local_0);
}

// Tail call to 0x08A14980 with a0 = *0x08CF6230; v0 = 0x08CF0000 on entry (the tail callee's return).
GT_FUNCTION(0x08A14B08u, mMenuGameObjectManager_fill_class, Word, (Game &game)) {
    return mMenuGameObjectManager_register_members(game, g_m_menu_game_object_manager_class);
}

// Dispatches on the mode at +0 of self: 0 calls 0x08A15800(self, a1, a2, 0), 1 or 2 calls 0x08A15BA8(self, a1, a2, 1); any
// other mode returns 0 (a3 = the mode < 3 test, 0 or 1).
GT_FUNCTION(0x08A15D54u, compare_entries_by_mode, Word, (Game &game, Ptr<Object_08A15534> self, Ptr<Object_08A15800_1> arg1, Ptr<Object_08A15800_1> arg2)) {
    const s32 mode = signed_of(bits(self->rotation.x));
    if (mode != 0 && (mode < 0 || mode >= 3)) {
        return 0u;
    }
    GT_FRAME(0x10u);
    if (mode == 0) return is_ordered_before(game, self, arg1, arg2, 0u);
    else return is_entry_before(game, self, arg1, arg2);
}

// Tail call to 0x08A174CC with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08A1759Cu, func_08A1759C, Void, (Game &game)) {
    init_or_destroy_globals(game, 0u, 0xFFFFu);
}

// Tail call to 0x08A174CC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A175A8u, func_08A175A8, Void, (Game &game)) {
    init_or_destroy_globals(game, 1u, 0xFFFFu);
}

// Under the lock 0x08CF6250: when the registered key 0x08CF6248 equals key, the object 0x08CF6240 (if non-null) gets virtual
// slot 0xC with 1; otherwise the list from 0x08A17698 is walked for the first node whose +0xC equals key and 0x08C18DDC(list,
// node) is called for it. The lock is released by a tail call to 0x08B3457C.
GT_FUNCTION(0x08A17A28u, cancel_entry_by_key, Void, (Game &game, u32 key)) {
    constexpr u32 lock = &g_pending_request_mutex;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (g_pending_listener == key) {
            const u32 object = g_pending_singleton;
            if (object != 0u) call_virtual(game, object, 0xCu, {object, 1u});
        } else {
            const Ptr<u32> list = get_static_ring(game);
            if (*list != list) {
                const Ptr<Object_08A17A28_second> second = get_static_ring(game);
                Ptr<Object_08C18DDC_1> node = second->node;
                const u32 head = get_static_ring(game);
                while (node != head) {
                    if (node->key == key) {
                        const u32 holder = get_static_ring(game);
                        destroy_and_free_node_2(game, holder, node);
                        break;
                    }
                    node = node->next;
                }
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game

