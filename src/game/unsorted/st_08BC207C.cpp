// Structured rewrites of functions from 08BC207C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shared part of the checked casts below: `handle` points at an object pointer, `guard` and `wanted` are the one-time flag
// and the type record of the class asked for. Gives the object + 4 when its type (virtual +8) is that record, else 0.
static u32 cast_handle_144(Game &game, u32 handle, u32 guard, u32 wanted) {
    GT_FRAME(0x20u);
    if (handle == 0u) {
        return 0u;
    }
    const u32 object = word(game, handle);
    u32 type;
    if (object != 0u) {
        type = call_virtual(game, object, 8u, {object}).v0;
    } else {
        // The type record of an empty handle, built on first use.
        const u32 none_guard = &g_08D75290;
        type = &g_08D75878;
        if (s8_at(game, none_guard) == 0 && static_cast<u32>(cxa_guard_acquire(game, none_guard)) != 0u) {
            put(game, type + 4u, 0u);
            put(game, type + 8u, 0u);
            put(game, type, 0u);
            cxa_guard_release(game, none_guard);
        }
    }
    if (s8_at(game, guard) == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        put(game, wanted + 8u, 0u);
        put(game, wanted + 4u, 0u);
        put(game, wanted, 0u);
        cxa_guard_release(game, guard);
    }
    return type == wanted ? word(game, handle) + 4u : 0u;
}

// Tears down the holder at this + 0xC (its buffer at +0x118 and shared block at +0x114), then removes it from the record
// at this + 0x10 under the record's lock at +0x6C and passes the record on to 0x08BBEA18. a0 = this.
GT_FUNCTION(0x08BC207Cu, Class_08CC5258_destroy_held_object, Void, (Game &game, Ptr<Object_08BC207C> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089059D4> holder = self->fC;
    const u32 flag = holder->fC8[4u].f8;
    if (flag != 0u) release_members_and_buffers(game, holder, 0u);
    release_handle_range(game, holder->handle_start, holder->handle_end, frame.at(0u));
    const u32 buffer = holder->handle_start;
    if (buffer != 0u) gt_libc_free(game, buffer);
    release_block(game, holder->fC8[4u].fC);
    const Ptr<Object_08BBD3B4> record = self->target_record;
    const Ptr<Object_08ACD404_1> lock = address_of(record->lock);
    const Ptr<Object_08B2C2E0> list = address_of(record->allocator);
    RecursiveLock_acquire(game, lock);
    free_block_3(game, list, holder);
    const u32 probe = get_largest_free_block_size(game, list);
    if (probe == record->capacity) move_pending_nodes_to_list(game, lock);
    RecursiveLock_release(game, lock);
    prune_unused_entries(game, self->target_record + 0x98u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763D0, else 0.
GT_FUNCTION(0x08BCA5F8u, func_08BCA5F8, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D76358, &g_08D763D0);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763DC, else 0.
GT_FUNCTION(0x08BCA758u, func_08BCA758, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D76350, &g_08D763DC);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763E8, else 0.
GT_FUNCTION(0x08BCA8B8u, func_08BCA8B8, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D76348, &g_08D763E8);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763F4, else 0.
GT_FUNCTION(0x08BCAA18u, func_08BCAA18, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D76340, &g_08D763F4);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76400, else 0.
GT_FUNCTION(0x08BCAB78u, func_08BCAB78, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D76338, &g_08D76400);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D7640C, else 0.
GT_FUNCTION(0x08BCACD8u, func_08BCACD8, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D762D0, &g_08D7640C);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76418, else 0.
GT_FUNCTION(0x08BCAE38u, func_08BCAE38, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D762C8, &g_08D76418);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76424, else 0.
GT_FUNCTION(0x08BCAF98u, func_08BCAF98, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D762B8, &g_08D76424);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76430, else 0.
GT_FUNCTION(0x08BCB0F8u, cast_handle_to_class_08cc4560, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D762B0, &g_08D76430);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D7643C, else 0.
GT_FUNCTION(0x08BCB258u, cast_handle_to_class_08cc4428, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, &g_08D762C0, &g_08D7643C);
}

} // namespace gt::game
