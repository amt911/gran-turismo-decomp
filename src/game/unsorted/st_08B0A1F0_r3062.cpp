// Structured rewrites of functions from 08B0A1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0A1F0_r3062 {

using namespace gt::game::structured;

// Handles an owner record (argument 0, kind at +4) for argument 1. Kind 1 runs 0x08B08D30 on the text at +0x14 if the key at +0x10
// matches; kind 2 posts through 0x08B30660. A match, a successful post or any other kind then sends a 0x20-byte record to 0x08B09538.
void func_08B0A1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const Saved callers(rt, ctx, frame,
                        {{20u, 0x40u}, {16u, 0x30u}, {31u, 0x48u}, {21u, 0x44u}, {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}});
    const u32 kind = word(rt, owner + 0x4u);
    if (kind == 1u) {
        const u32 entry = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 text = word(rt, owner + 0x14u);
        if (text == 0u) {
            give(ctx, text);
            return;
        }
        const u32 expected = word(rt, owner + 0x10u);
        give(ctx, text);
        if (call(rt, ctx, 0x08B089D4u, {entry}) != expected) return;
        call(rt, ctx, 0x08B08D30u, {entry, word(rt, owner + 0x14u)});
    } else if (kind == 2u) {
        const u32 entry = call(rt, ctx, 0x08B0980Cu, {arg});
        if (call(rt, ctx, 0x08B08898u, {entry}) == 0u) return;
        const u32 service = call(rt, ctx, 0x08B09A04u, {arg});
        const u32 field_8 = word(rt, owner + 0x8u);
        const u32 field_c = word(rt, owner + 0xCu);
        const u32 value = word(rt, entry);
        const u32 key = call(rt, ctx, 0x08B089D4u, {entry});
        put(rt, frame.at(0x0u), 0u);
        put(rt, frame.at(0x4u), 0u);
        // The second argument register is not set here: it stays as the last callee left it.
        call(rt, ctx, 0x08B30660u, {service, argument(ctx, 1), field_8, field_c, value, key, 1u, 1u});
    }
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    put(rt, frame.at(0x24u), owner);
    put(rt, frame.at(0x10u), 0x20u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    give(ctx, 0x20u);
    call(rt, ctx, 0x08B09538u, {frame.at(0x10u)});
}

} // namespace st_08B0A1F0_r3062
} // namespace gt::game

GT_DECOMP(0x08B0A1F0u, gt::game::st_08B0A1F0_r3062::func_08B0A1F0, gt::ReturnKind::Word);
