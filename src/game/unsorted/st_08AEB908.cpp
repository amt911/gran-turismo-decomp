// Structured rewrites of functions from 08AEB908 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEB908 {

using namespace gt::game::structured;

// Calls the import 0x08C7AA20(*a0, 1, 0) when a0 is non-null; leaves its result in v0, or v0 untouched.
void func_08AEB908(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (handle != 0u) call(rt, ctx, 0x08C7AA20u, {word(rt, handle), 1u, 0u});
}

// Calls the import 0x08C7AA08(*a0, 1) when a0 is non-null; leaves its result in v0, or v0 untouched.
void func_08AEB930(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (handle != 0u) call(rt, ctx, 0x08C7AA08u, {word(rt, handle), 1u});
}

// Returns the object address plus 0x20A0 plus (word at +0x2094 + a1) / (word at +0x2098), the unsigned remainder.
void func_08AECFE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 addend = argument(ctx, 1);
    const u32 divisor = word(rt, object + 0x2098u);
    if (divisor == 0u) return;  // the asm breaks before the remainder
    const u32 offset = word(rt, object + 0x2094u) + addend;
    give(ctx, object + static_cast<u32>(remainder(signed_of(offset), signed_of(divisor))) + 0x20A0u);
}

// Asks 0x08AEDA20(0x08C92364, a1) for an object; when it returns one, stores min(a1, 0x4000) (1 when a1 <= 0)
// at its +0x60A4 as a halfword and returns that value, else returns 0.
void func_08AEDBF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08AEDA20u, {argument(ctx, 0), 0x08C92364u});
    if (object == 0u) return;
    const u32 value = signed_of(count) <= 0 ? 1u : (signed_of(count) < 0x4000 ? count : 0x4000u);
    put16(rt, object + 0x60A4u, value);
    give(ctx, value);
}

// Asks 0x08AEDA20(a0, 0) for an object and returns the 64-bit value at its +0x60A8 (0 when there is none).
void func_08AEDCF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08AEDA20u, {argument(ctx, 0), 0u});
    if (object == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    give_pair(ctx, word(rt, object + 0x60A8u), word(rt, object + 0x60ACu));
}

// Clears bit 0 of the byte at +4 of entry a0 (0x38 bytes each) of the table whose pointer is at 0x08D41B6C.
void func_08AEF1A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 entry = word(rt, 0x08D41B6Cu) + index * 0x38u;
    const u32 value = u8_at(rt, entry + 4u) & ~1u;
    put8(rt, entry + 4u, value);
    give(ctx, index * 0x38u);
}

// Calls 0x08AEFD90(a0, 0x08C926AC) and returns the word at its result + 0x20 minus the word at + 0x24, or -1 when it
// returns null.
void func_08AF0978(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08AEFD90u, {argument(ctx, 0), 0x08C926ACu});
    if (object == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    give(ctx, word(rt, object + 0x20u) - word(rt, object + 0x24u));
}

} // namespace st_08AEB908
} // namespace gt::game

GT_DECOMP(0x08AEB908u, gt::game::st_08AEB908::func_08AEB908, gt::ReturnKind::Word);
GT_DECOMP(0x08AEB930u, gt::game::st_08AEB908::func_08AEB930, gt::ReturnKind::Word);
GT_DECOMP(0x08AECFE4u, gt::game::st_08AEB908::func_08AECFE4, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDBF8u, gt::game::st_08AEB908::func_08AEDBF8, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDCF4u, gt::game::st_08AEB908::func_08AEDCF4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AEF1A8u, gt::game::st_08AEB908::func_08AEF1A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AF0978u, gt::game::st_08AEB908::func_08AF0978, gt::ReturnKind::Word);
