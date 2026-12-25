// Structured rewrites of functions from 08A2DFE4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Passes the object held at 0x08CF6648 to 0x08B094AC.
void func_08A2DFE4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08B094ACu, {word(rt, 0x08CF6648u)});
}

// Passes the object held at 0x08CF6648 to 0x08B09A10.
void func_08A2E008(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08B09A10u, {word(rt, 0x08CF6648u)});
}

// Passes the object held at 0x08CF6648 to 0x08B09A7C.
void func_08A2E014(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08B09A7Cu, {word(rt, 0x08CF6648u)});
}

// Passes the object held at 0x08CF6648 to 0x08B09518.
void func_08A2E020(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08B09518u, {word(rt, 0x08CF6648u)});
}

// Calls 0x08A2E02C with the fixed arguments 1 and 0xFFFF.
void func_08A2E07C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A2E02Cu, {1u, 0xFFFFu});
}

// Passes the object held at 0x08CF6640 to 0x08A2E8CC.
void func_08A2EDD8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A2E8CCu, {word(rt, 0x08CF6640u)});
}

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

// Calls 0x08A31634 with the fixed arguments 1 and 0xFFFF.
void func_08A31684(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A31634u, {1u, 0xFFFFu});
}

// Passes the object held at 0x08CF6668 to 0x08A31B54.
void func_08A31CB0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A31B54u, {word(rt, 0x08CF6668u)});
}

// Calls 0x08A31D68 with the fixed arguments 1 and 0xFFFF.
void func_08A31DB8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A31D68u, {1u, 0xFFFFu});
}

// Passes the object held at 0x08CF6684 to 0x08A31FD8.
void func_08A320B8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A31FD8u, {word(rt, 0x08CF6684u)});
}

// Calls 0x08A32404 with the fixed arguments 1 and 0xFFFF.
void func_08A32454(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A32404u, {1u, 0xFFFFu});
}

} // namespace st_08A2DFE4
} // namespace gt::game

GT_DECOMP(0x08A2DFE4u, gt::game::st_08A2DFE4::func_08A2DFE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E008u, gt::game::st_08A2DFE4::func_08A2E008, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E014u, gt::game::st_08A2DFE4::func_08A2E014, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E020u, gt::game::st_08A2DFE4::func_08A2E020, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E07Cu, gt::game::st_08A2DFE4::func_08A2E07C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2EDD8u, gt::game::st_08A2DFE4::func_08A2EDD8, gt::ReturnKind::Word);
GT_DECOMP(0x08A2F3FCu, gt::game::st_08A2DFE4::func_08A2F3FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A31684u, gt::game::st_08A2DFE4::func_08A31684, gt::ReturnKind::Word);
GT_DECOMP(0x08A31CB0u, gt::game::st_08A2DFE4::func_08A31CB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A31DB8u, gt::game::st_08A2DFE4::func_08A31DB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A320B8u, gt::game::st_08A2DFE4::func_08A320B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A32454u, gt::game::st_08A2DFE4::func_08A32454, gt::ReturnKind::Word);
