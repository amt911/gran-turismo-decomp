// Structured rewrites of functions from 08A29724 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A29724 {

using namespace gt::game::structured;

} // namespace st_08A29724
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A29724;

// Tail call with a0 = 0 and a1 = 0xFFFF (the script destructor for the low-priority slot).
GT_FUNCTION(0x08A29724u, func_08A29724, Word, (Game &game)) {
    return dispatch_script_static_objects(game, 0u, 0xFFFFu);
}

// Registers the script class `self`: makes a string at frame+0, builds a 0x38-byte block for it, hands it to
// 0x08A76AB4(self, frame+4) and frees the string; then for each of nine (name, handler) pairs checks self[0] and
// calls 0x08B86FB0(self[0], name, handler). Returns self in v0.
GT_FUNCTION(0x08A2982Cu, register_nine_script_class_methods, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text_08CABA2C);
    const Ptr<hModule> block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, block, &local_0.symbol);
    put(game, frame.at(4u), block);
    Holder_copy(game, self, frame.at(4u));
    Symbol_release(game, &local_0.symbol);
    struct Pair {
        u32 name;
        u32 handler;
    };
    static constexpr Pair kPairs[9] = {
        {text_08CABA4C, 0x08A29A4Cu}, {text_08CABA64, 0x08A29A94u}, {text_08CABA6C, 0x08A29AD8u},
        {text_08CABA74, 0x08A29730u}, {text_08CABA8C, 0x08A29FD8u}, {text_08CABAA4, 0x08A29C9Cu},
        {text_08CABAB4, 0x08A29BECu}, {text_08CABAC4, 0x08A29780u}, {text_08CABAE0, 0x08A29B1Cu},
    };
    for (const Pair &pair : kPairs) {
        const Ptr<Object_08A8220C> target = *self;
        if (target == 0u) gt_core_null_object_check(game);
        register_named_method(game, pointer_cast<Object_08808D54>(target), pair.name, pair.handler);
    }
}

// Tail call with a0 = 1 and a1 = 0xFFFF (the script initializer for the low-priority slot).
GT_FUNCTION(0x08A2A20Cu, mGameObjectManager_enlist_at_start, Word, (Game &game)) {
    return mGameObjectManager_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call 0x08A2A50C with the global object at 0x08CF6580; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2A5ECu, mGameObjectManager_fill_class, Word, (Game &game)) {
    const u32 object = g_m_game_object_manager_class;
    return mGameObjectManager_register_members(game, object);
}

// Loops on 0x08ACBA58(object) until it is non-zero, calling 0x08B2E2B8(1000) then 0x08B1A844() each round; when
// 0x08B1A844 returns non-zero, tail-calls 0x08ACBBF4(object). Returns when 0x08ACBA58 is non-zero.
GT_FUNCTION(0x08A2AA84u, wait_for_netconf_end, Word, (Game &game, Ptr<Object_08A2AA84> object)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    for (;;) {
        if ((result = are_both_flags_clear(game, object)) != 0u) return result;
        sleep_microseconds(game, 0x3E8u);
        if (query_exit_game_flag(game) != 0u) break;
    }
    frame.close();
    return shutdown_netconf(game, object);
}

// Tail call with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A2D1ACu, mPDINetworkUserId_enlist_at_start, Word, (Game &game)) {
    return mPDINetworkUserId_enlist_class(game, 1u, 0xFFFFu);
}

// Combines `value` with `self` through 0x08B0979C, builds a handle at frame+0 (0x08A2D338, checked with
// 0x08CAC2A8), reads its object (0x08A2D1B8), merges (0x08B0A034), stores a bool object into frame+4
// (0x08A97A6C), resets `self` to it if different, then destroys both; returns the last destroy's v0.
GT_FUNCTION(0x08A2D434u, MPDINetworkUserId_isMe, Word, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, handle, 0u);
    GT_LOCAL(u32, record, 4u);
    const u32 resolved = func_08B0979C(game);
    mPDINetworkUserId_holder_from_2(game, &handle, value);
    const Ptr<Object_08A2D1B8> holder = handle;
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08838DA8_1> inner = func_08A2D1B8(game, holder);
    const u32 built = is_local_user_id(game, resolved, inner);
    adhoc_new_bool_object(game, address_of(record), built);
    if (self != address_of(record)) gt_core_holder_reset(game, self, record);
    gt_core_holder_destroy(game, &record);
    return gt_core_holder_destroy(game, &handle);
}

// Tail call 0x08A2D610 with the global object at 0x08CF6624; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2D758u, mPDINetworkUserId_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> object = g_m_pdi_network_user_id_class;
    return mPDINetworkUserId_register_members(game, object);
}

// Tail call 0x08B0939C with the global object at 0x08CF6648; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2DFCCu, MPDINetwork_finalize, Void, (Game &game)) {
    func_08B0939C(game);
}

// Tail call 0x08B09448 with the global object at 0x08CF6648; v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A2DFD8u, MPDINetwork_startUpdate, Word, (Game &game)) {
    const u32 object = g_pdi_network;
    return create_and_start_thread_2(game, object);
}

} // namespace gt::game

