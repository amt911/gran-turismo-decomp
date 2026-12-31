// Structured rewrites of functions from 08A24DAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A24DAC {

using namespace gt::game::structured;

namespace {

// Wraps `value` in a new boolean object held in the temporary holder `slot`, assigns it to the holder `target` and
// destroys the temporary.
static void assign_bool_582(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 value) {
    call(rt, ctx, guest::new_bool_object, {slot, value});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

} // namespace

} // namespace st_08A24DAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A24DAC;

// Stores the base vtable in the object, releases the singleton at 0x08CF6648 when it exists and its flag byte at
// 0x08CF664C is set, and goes on in 0x08A780B0(object).
static u32 destroy_with_singleton_582(Game &game, u32 object) {
    {
        GT_FRAME(0x20u);
        put(game, object, methods_of_mPDINetwork);
        const u32 singleton = g_pdi_network;
        if (singleton != 0u) {
            const u32 flag = g_pdi_network_is_constructed;
            if (flag != 0u) {
                release_member_and_clear_current(game, singleton);
                operator_delete(game, singleton);
                g_pdi_network = 0u;
                g_pdi_network_is_constructed = 0u;
            }
        }
    }
    return SlotObject_destroy(game, object);
}

// Constructor of the object: builds the members at +0, +0x10 and +0x34, sets the defaults, puts the result of
// 0x08ABB9E8(0) at +0x58 and points both list members back at the object.
GT_FUNCTION(0x08A24DACu, construct_engine_sound_member_returning_listener, Word, (Game &game, Ptr<Object_08A24D04> object)) {
    GT_FRAME(0x10u);
    func_08AB9270(game, object);
    Class_08CD5F28_construct(game, address_of(object->first_link));
    Class_08CD5F28_construct(game, address_of(object->second_link));
    object->second_method_table = &g_empty_string_table;
    object->f88 = 1.0f;
    object->f58 = 0u;
    object->f5C = 0u;
    object->f60 = 0u;
    object->method_table = &g_empty_string_table;
    object->f6C = 0u;
    object->f70 = 0u;
    object->f74 = 1.0f;
    object->f78 = 0u;
    object->f7C = 1.0f;
    object->f80 = 1.0f;
    object->f84 = 0u;
    const u32 member = query_listeners_by_name(game, 0u);
    object->f58 = member;
    object->first_link.f10 = object;
    object->second_link.f10 = object;
    return member;
}

// Constructor: runs the base 0x08B28DCC(object) and clears the fields from +0x28 to +0x34.
GT_FUNCTION(0x08A26D30u, func_08A26D30, Word, (Game &game, Ptr<Object_08A26D30> object)) {
    GT_FRAME(0x10u);
    const u32 result = LightMutex_create(game, address_of(object->mutex));
    object->mutex.channel.tail = 0u;
    object->mutex.channel.waiters = 0u;
    put8(game, object + 0x2Cu, 0u);
    put8(game, object + 0x2Du, 0u);
    object->mutex.channel.head = 0u;
    return result;
}

// Runs the callback at object+0x30 (if any), then under the object's lock records its answer at +0x2D, arms the
// time at +0x34 when the answer is nonzero and marks +0x2C.
GT_FUNCTION(0x08A2703Cu, run_callback_and_record_result, Word, (Game &game, Ptr<Object_08A2703C> object)) {
    {
        GT_FRAME(0x10u);
        const u32 callback = object->callback;
        u32 answer = 0u;
        if (callback != 0u) answer = call_pointer(game, callback, {object}).v0;
        gt_libc_page_heap_heap_lock(game, object);
        object->callback_answer = answer;
        if (answer != 0u) object->f34 = 0x000F4240u;
        object->callback_called = 1u;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

// One-time setup of the static entry at 0x08CF65B0, guarded by the byte at 0x08CF65A8; returns the entry.
GT_FUNCTION(0x08A2C248u, get_static_entry_2, Word, (Game &game)) {
    const Ptr<s8> guard = table_static_entry_2_is_ready;
    const u32 entry = &g_08CF65B0;
    GT_FRAME(0x10u);
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        func_08AA3034(game, entry);
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        libc_atexit(game, 0x08A2C240u);
    }
    return entry;
}

// Copies the static data at 0x08CF6ED8 into `out` with 0x08A76AB4, then goes on in 0x08A2D22C(out, source).
GT_FUNCTION(0x08A2D338u, mPDINetworkUserId_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, out, &g_empty_holder);
    }
    mPDINetworkUserId_take_or_empty(game, out, source);
}

// Constructor of the object (vtable 0x08CBE590) that also creates the singleton at 0x08CF6648 the first time.
GT_FUNCTION(0x08A2DE64u, mPDINetwork_construct_2, Word, (Game &game, Ptr<mPDINetwork> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_mPDINetwork;
    const u32 existing = g_pdi_network;
    if (existing == 0u) {
        const Ptr<Object_08B0ACDC> singleton = static_cast<u32>(operator_new(game, 8u));
        create_and_register_manager(game, singleton);
        g_pdi_network = singleton;
        g_pdi_network_is_constructed = 1u;
        return 0x08CF0000u;
    }
    return existing;
}

// Destructor of the object: drops the singleton if it was created, then 0x08A780B0(object).
GT_FUNCTION(0x08A2E748u, destroy_object_and_singleton, Word, (Game &game, Ptr<mPDINetwork> object)) {
    return destroy_with_singleton_582(game, object);
}

// Destructor of the object, the same code as 0x08A2E748: drops the singleton, then 0x08A780B0(object).
GT_FUNCTION(0x08A2E7C4u, mPDINetwork_destroy, Word, (Game &game, Ptr<mPDINetwork> object)) {
    return destroy_with_singleton_582(game, object);
}

} // namespace gt::game

