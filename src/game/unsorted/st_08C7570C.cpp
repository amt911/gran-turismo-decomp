// Structured rewrites of functions from 08C7570C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C7570C {

using namespace gt::game::structured;

namespace {

// A register the original leaves changed: it runs on into the next function without restoring it.
static u32 &kept_register_r3009(AllegrexContext &ctx, unsigned number) { return ctx.gpr[number]; }

} // namespace

// Address of the character at `position` of the string object; a shared representation (word at data-4 not negative) first
// runs 0x08C75524(string, position). A position not below the length goes to the range error at 0x08B5AEDC.
void func_08C7570C(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    u32 data = word(rt, string);
    if (position >= word(rt, data - 0xCu)) {
        // No epilogue: if the range error returns, it runs on into the next function with the frame still open.
        kept_register_r3009(ctx, 16u) = position;
        kept_register_r3009(ctx, 17u) = string;
        throw_call(frame, ctx, 0x08B5AEDCu, 0x08C75770u, {text_08CB581C});
        return;
    }
    if (s32_at(rt, data - 4u) >= 0) {
        call(rt, ctx, 0x08C75524u, {string, position});
        data = word(rt, string);
    }
    give(ctx, data + position);
}

} // namespace st_08C7570C
} // namespace gt::game

GT_DECOMP(0x08C7570Cu, gt::game::st_08C7570C::func_08C7570C, gt::ReturnKind::Word);
