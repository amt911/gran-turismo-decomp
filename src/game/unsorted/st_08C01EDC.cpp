// Structured rewrites of functions from 08C01EDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C01EDC {

using namespace gt::game::structured;

// Fills [dest, end) with the signed byte at *source; dest is a0, end a1, source a2. v0 ends as the last dest + 1 (or dest when empty).
void func_08C01EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 dest = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 value = static_cast<u32>(s8_at(rt, source));
    if (end == dest) return;
    give(ctx, dest);
    u32 cursor = dest;
    do {
        put8(rt, cursor, value);
        cursor += 1u;
        give(ctx, cursor);
    } while (end != cursor);
}

// Copies the word at src+0x10 into the sub-object at self+0x1C0 after 0x089641C4(sub) when the two differ; a0 is the outer object.
void func_08C0810C(Runtime &rt, AllegrexContext &ctx) {
    const u32 sub = argument(ctx, 0) + 0x1C0u;
    const u32 src = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (src != sub) {
        call(rt, ctx, 0x089641C4u, {sub});
        put(rt, sub + 0x10u, word(rt, src + 0x10u));
    }
}

// Tail-calls 0x08A0AE60 with a0 = object + 0x20 and a1 = 0.
void func_08C10128(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A0AE60u, {argument(ctx, 0) + 0x20u, 0u});
}

// If a1 (object) is non-null, calls 0x08A1B380(object) and then tail-calls 0x08B64654(object); a0 is set to it either way.
void func_08C190A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A1B380u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Tail-calls 0x08B64654(a1) when a1 is non-null; a0 is set to a1 either way.
void func_08C1919C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    tail_call(ctx, 0x08B64654u, {object});
}

// If a1 (object) is non-null, calls 0x08ACB500(object) and then tail-calls 0x08B64654(object).
void func_08C1926C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08ACB500u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// If a1 (object) is non-null, calls 0x08A24B9C(object) and then tail-calls 0x08B64654(object).
void func_08C19BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A24B9Cu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Allocates a 0x14-byte object with 0x08B62344 and builds it with 0x08C19CEC(object, source->+0xC, 0); returns the object in v0.
void func_08C19D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, source + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08C19CECu, {object, member, 0u});
    give(ctx, object);
}

// If a1 (object) is non-null, calls 0x08B09290(object) and then tail-calls 0x08B64654(object).
void func_08C1A8AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B09290u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// If a1 (object) is non-null, calls 0x08B0B0FC(object) and then tail-calls 0x08B64654(object).
void func_08C1B6D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B0B0FCu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_08C01EDC
} // namespace gt::game

GT_DECOMP(0x08C01EDCu, gt::game::st_08C01EDC::func_08C01EDC, gt::ReturnKind::Word);
GT_DECOMP(0x08C0810Cu, gt::game::st_08C01EDC::func_08C0810C, gt::ReturnKind::Word);
GT_DECOMP(0x08C10128u, gt::game::st_08C01EDC::func_08C10128, gt::ReturnKind::Word);
GT_DECOMP(0x08C190A0u, gt::game::st_08C01EDC::func_08C190A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C1919Cu, gt::game::st_08C01EDC::func_08C1919C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1926Cu, gt::game::st_08C01EDC::func_08C1926C, gt::ReturnKind::Word);
GT_DECOMP(0x08C19BA8u, gt::game::st_08C01EDC::func_08C19BA8, gt::ReturnKind::Word);
GT_DECOMP(0x08C19D2Cu, gt::game::st_08C01EDC::func_08C19D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A8ACu, gt::game::st_08C01EDC::func_08C1A8AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C1B6D0u, gt::game::st_08C01EDC::func_08C1B6D0, gt::ReturnKind::Word);
