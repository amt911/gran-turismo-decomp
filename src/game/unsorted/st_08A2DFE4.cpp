// Structured rewrites of functions from 08A2DFE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2DFE4 {

using namespace gt::game::structured;

namespace {

// Stores the holder that was just built in `temporary` into `destination`, then destroys the temporary.
static void assign_and_destroy_797(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_08A2DFE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A2DFE4;

// Passes the object held at 0x08CF6648 to 0x08B094AC.
GT_FUNCTION(0x08A2DFE4u, MPDINetwork_endUpdate, Void, (Game &game)) {
    release_global_objects(game);
}

// Passes the object held at 0x08CF6648 to 0x08B09A10.
GT_FUNCTION(0x08A2E008u, MPDINetwork_clearUserList, Word, (Game &game)) {
    return clear_user_list(game, g_pdi_network);
}

// Passes the object held at 0x08CF6648 to 0x08B09A7C.
GT_FUNCTION(0x08A2E014u, MPDINetwork_refreshUserList, Word, (Game &game)) {
    return clear_flag_if_active(game, g_pdi_network);
}

// Passes the object held at 0x08CF6648 to 0x08B09518.
GT_FUNCTION(0x08A2E020u, func_08A2E020, Word, (Game &game)) {
    return func_08B09518(game);
}

// Calls 0x08A2E02C with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A2E07Cu, mPDINetwork_enlist_at_start, Word, (Game &game)) {
    return mPDINetwork_enlist_class(game, 1u, 0xFFFFu);
}

// Passes the object held at 0x08CF6640 to 0x08A2E8CC.
GT_FUNCTION(0x08A2EDD8u, mPDINetwork_fill_class, Word, (Game &game)) {
    return mPDINetwork_register_members(game, g_m_pdi_network_class);
}

// Calls 0x08A31634 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A31684u, mHttp3_enlist_at_start, Word, (Game &game)) {
    return mHttp3_enlist_class(game, 1u, 0xFFFFu);
}

// Passes the object held at 0x08CF6668 to 0x08A31B54.
GT_FUNCTION(0x08A31CB0u, mHttp3_fill_class, Word, (Game &game)) {
    return mHttp3_register_members(game, g_m_http3_class);
}

// Calls 0x08A31D68 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A31DB8u, mNetworkPlatform_enlist_at_start, Word, (Game &game)) {
    return mNetworkPlatform_enlist_class(game, 1u, 0xFFFFu);
}

// Passes the object held at 0x08CF6684 to 0x08A31FD8.
GT_FUNCTION(0x08A320B8u, mNetworkPlatform_fill_class, Word, (Game &game)) {
    return mNetworkPlatform_register_members(game, g_m_network_platform_class);
}

// Calls 0x08A32404 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A32454u, mXml_enlist_at_start, Word, (Game &game)) {
    return mXml_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game

