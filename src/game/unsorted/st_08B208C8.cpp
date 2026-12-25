// Structured rewrites of functions from 08B208C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B208C8 {

using namespace gt::game::structured;

// Counts the entries of an 8-byte-stride list: the word at +4 of each entry, up to the first that is zero.
void func_08B208C8(Runtime &rt, AllegrexContext &ctx) {
    u32 count = 0u;
    for (u32 entry = argument(ctx, 0); word(rt, entry + 4u) != 0u; entry += 8u) ++count;
    give(ctx, count);
}

// Looks up a name (a1) in the table at a0 (entries at +0, count at +4; each entry is value, name). Returns 1 on a match
// and stores the entry's value through a2 when a2 is set; otherwise 0.
void func_08B209C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 count = word(rt, table + 4u);
    u32 found = 0u;
    if (count != 0u) {
        u32 entry = word(rt, table);
        u32 index = 0u;
        do {
            ++index;
            if (call(rt, ctx, guest::strcmp, {word(rt, entry + 4u), name}) == 0u) {
                if (out != 0u) put(rt, out, word(rt, entry));
                found = 1u;
                break;
            }
            entry += 8u;
        } while (index != count);
    }
    give(ctx, found);
}

// Calls 0x08B212D8 with (1u, 0xFFFF).
void func_08B21394(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B212D8u, {1u, 0xFFFFu});
}

// Calls 0x08B212D8 with (0u, 0xFFFF).
void func_08B213A0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B212D8u, {0u, 0xFFFFu});
}

// Calls 0x08B21B10 with (1u, 0xFFFF).
void func_08B21B74(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B21B10u, {1u, 0xFFFFu});
}

// Calls 0x08B21B10 with (0u, 0xFFFF).
void func_08B21B80(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B21B10u, {0u, 0xFFFFu});
}

// a0 is an object, a1 is passed to 0x08B21410. False unless bit 0 of the half at +2 of (a0+0x60)+0xF4 is set; then
// compares the low bytes 0x08B21410 gives for that block and for (a0+0x5C)+0xF4: true when first & (first ^ second).
void func_08B2213C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, word(rt, object + 0x60u) + 0xF4u);
    bool result = false;
    if ((u16_at(rt, block + 2u) & 1u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B21410u, {block, key, 0u}) & 0xFFu;
        const u32 other = word(rt, word(rt, object + 0x5Cu) + 0xF4u);
        const u32 second = call(rt, ctx, 0x08B21410u, {other, key}) & 0xFFu;
        result = (first & (first ^ second)) != 0u;
    }
    give(ctx, result ? 1u : 0u);
}

// Calls 0x08B22DB8 with (1u, 0xFFFF).
void func_08B22E08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B22DB8u, {1u, 0xFFFFu});
}

// Calls 0x08B22DB8 with (0u, 0xFFFF).
void func_08B22E14(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B22DB8u, {0u, 0xFFFFu});
}

// Sets the vtable of a0 to 0x08CD95E0, calls 0x08B1FA64(0x08D68C8C, a0+0x2C), then continues in 0x08B28DC4 with a0+4.
void func_08B23D68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD95E0u);
        give(ctx, 0x08CD95E0u);
        call(rt, ctx, 0x08B1FA64u, {0x08D68C8Cu, object + 0x2Cu});
    }
    tail_call(ctx, 0x08B28DC4u, {object + 4u});
}

// Calls 0x08B23F3C with (0u, 0xFFFF).
void func_08B23F88(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B23F3Cu, {0u, 0xFFFFu});
}

// Calls 0x08B23F3C with (1u, 0xFFFF).
void func_08B23F94(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B23F3Cu, {1u, 0xFFFFu});
}

} // namespace st_08B208C8
} // namespace gt::game

GT_DECOMP(0x08B208C8u, gt::game::st_08B208C8::func_08B208C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B209C4u, gt::game::st_08B208C8::func_08B209C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B21394u, gt::game::st_08B208C8::func_08B21394, gt::ReturnKind::Word);
GT_DECOMP(0x08B213A0u, gt::game::st_08B208C8::func_08B213A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B21B74u, gt::game::st_08B208C8::func_08B21B74, gt::ReturnKind::Word);
GT_DECOMP(0x08B21B80u, gt::game::st_08B208C8::func_08B21B80, gt::ReturnKind::Word);
GT_DECOMP(0x08B2213Cu, gt::game::st_08B208C8::func_08B2213C, gt::ReturnKind::Word);
GT_DECOMP(0x08B22E08u, gt::game::st_08B208C8::func_08B22E08, gt::ReturnKind::Word);
GT_DECOMP(0x08B22E14u, gt::game::st_08B208C8::func_08B22E14, gt::ReturnKind::Word);
GT_DECOMP(0x08B23D68u, gt::game::st_08B208C8::func_08B23D68, gt::ReturnKind::Word);
GT_DECOMP(0x08B23F88u, gt::game::st_08B208C8::func_08B23F88, gt::ReturnKind::Word);
GT_DECOMP(0x08B23F94u, gt::game::st_08B208C8::func_08B23F94, gt::ReturnKind::Word);
