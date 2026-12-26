// Structured rewrites of functions from 08A2DFE4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Fills the string holder `destination` from the object 0x08B099C8 finds for the one at 0x08CF6648, or with
// what 0x08A76AAC builds when there is none.
void func_08A2F3FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x08CF0000u);
    const u32 owner = call(rt, ctx, 0x08B099C8u, {word(rt, 0x08CF6648u)});
    if (owner != 0u) {
        call(rt, ctx, 0x08A31D60u, {owner, 0x08CF6ED8u});
        call(rt, ctx, 0x08A32174u, {frame.at(4u)});
        assign_and_destroy_797(rt, ctx, destination, frame.at(4u));
    } else {
        call(rt, ctx, 0x08A76AACu, {frame.at(0u), 0x08CF6ED8u});
        assign_and_destroy_797(rt, ctx, destination, frame.at(0u));
    }
}

} // namespace st_08A2DFE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A2DFE4;

// Passes the object held at 0x08CF6648 to 0x08B094AC.
GT_FUNCTION(0x08A2DFE4u, MPDINetwork_endUpdate, Void, (Game &game)) {
    func_08B094AC(game);
}

// Passes the object held at 0x08CF6648 to 0x08B09A10.
GT_FUNCTION(0x08A2E008u, MPDINetwork_clearUserList, Word, (Game &game)) {
    return func_08B09A10(game, word(game, 0x08CF6648u));
}

// Passes the object held at 0x08CF6648 to 0x08B09A7C.
GT_FUNCTION(0x08A2E014u, MPDINetwork_refreshUserList, Word, (Game &game)) {
    return func_08B09A7C(game, word(game, 0x08CF6648u));
}

// Passes the object held at 0x08CF6648 to 0x08B09518.
GT_FUNCTION(0x08A2E020u, func_08A2E020, Word, (Game &game)) {
    return func_08B09518(game);
}

// Calls 0x08A2E02C with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A2E07Cu, func_08A2E07C, Word, (Game &game)) {
    return func_08A2E02C(game, 1u, 0xFFFFu);
}

// Passes the object held at 0x08CF6640 to 0x08A2E8CC.
GT_FUNCTION(0x08A2EDD8u, func_08A2EDD8, Word, (Game &game)) {
    return func_08A2E8CC(game, word(game, 0x08CF6640u));
}

// Calls 0x08A31634 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A31684u, func_08A31684, Word, (Game &game)) {
    return func_08A31634(game, 1u, 0xFFFFu);
}

// Passes the object held at 0x08CF6668 to 0x08A31B54.
GT_FUNCTION(0x08A31CB0u, func_08A31CB0, Word, (Game &game)) {
    return func_08A31B54(game, word(game, 0x08CF6668u));
}

// Calls 0x08A31D68 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A31DB8u, func_08A31DB8, Word, (Game &game)) {
    return func_08A31D68(game, 1u, 0xFFFFu);
}

// Passes the object held at 0x08CF6684 to 0x08A31FD8.
GT_FUNCTION(0x08A320B8u, func_08A320B8, Word, (Game &game)) {
    return func_08A31FD8(game, word(game, 0x08CF6684u));
}

// Calls 0x08A32404 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A32454u, func_08A32454, Word, (Game &game)) {
    return func_08A32404(game, 1u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP(0x08A2F3FCu, gt::game::st_08A2DFE4::func_08A2F3FC, gt::ReturnKind::Word);
