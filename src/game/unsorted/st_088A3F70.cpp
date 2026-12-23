// Structured rewrites of functions from 088A3F70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A3F70 {

using namespace gt::game::structured;

namespace {

// The constructor shared by 0x088A8AC4 and 0x088A8B14: two source pointers that stand in for each other when null, and the
// weights 1 - t and t.
static void build_blend_726(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const float weight = float_argument(ctx, 0);
    const u32 from = first != 0u ? first : second;
    const u32 to = second != 0u ? second : first;
    put(rt, self, 0x08CC2C68u);
    put(rt, self + 0x18u, to != 0u ? to + 0xACu : 0u);
    put(rt, self + 4u, from);
    put_float(rt, self + 0xCu, 1.0f - weight);
    put_float(rt, self + 0x10u, weight);
    put(rt, self + 0x14u, 0x08CC4110u);
    put(rt, self + 8u, to);
    give(ctx, 0x08CC4110u);
}

} // namespace

// Passes the question to the object at +0x18 of a0, or answers 0.0 without one.
void func_088A3F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    give_float(ctx, 0.0f);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x0893BE10u, {object});
}

// Appends a1 to the list of up to four words at +0x300 of a0 (count at +0x310). Returns whether there was room.
void func_088A3F98(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const s32 count = s32_at(rt, list + 0x310u);
    const bool has_room = count < 4;
    give(ctx, has_room ? 1u : 0u);
    if (!has_room) return;
    put(rt, list + 0x300u + static_cast<u32>(count) * 4u, argument(ctx, 1));
    put(rt, list + 0x310u, static_cast<u32>(count) + 1u);
}

// Runs 0x088A5F60 on the member at +8 of a0 and, when that is not 0, 0x088A3FF0 on a0. Returns the first result.
void func_088A4068(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x088A5F60u, {self + 8u});
    if (result != 0u) call(rt, ctx, 0x088A3FF0u, {self});
    give(ctx, result);
}

// Copies a float to *a1 and a halfword (as a word) to *a2 from the parameter block at +0x4C8 of *a0.
void func_088A5A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 float_block = word(rt, word(rt, holder) + 0x4C8u);
    put_float(rt, argument(ctx, 1), float_at(rt, float_block + 0x1B34u));
    const u32 root = word(rt, holder);
    const u32 half_block = word(rt, root + 0x4C8u);
    put(rt, argument(ctx, 2), u16_at(rt, half_block + 0x1B3Au));
    give(ctx, root);
}

// The address of the 0x180-byte entry of *a0 selected by its signed byte at +8; the entries start at +0x38.
void func_088A65E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const s32 index = s8_at(rt, table + 8u);
    give(ctx, table + 0x38u + static_cast<u32>(index) * 0x180u);
}

// Resets the record at a0: the big-endian 0x65 at +4, its flags, its three 0x180-byte entries and the block at +0xC.
void func_088A70CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 4u, __builtin_bswap32(0x65u));
    for (u32 offset = 8u; offset <= 0xBu; ++offset) put8(rt, self + offset, 0u);
    u32 entry = self + 0x30u;
    for (u32 index = 0u; index < 3u; ++index, entry += 0x180u) {
        call(rt, ctx, 0x089322CCu, {entry + 8u});
        put(rt, entry + 8u, 0xFFFFFFFFu);
        put(rt, entry + 0xCu, 0xFFFFFFFFu);
    }
    call(rt, ctx, 0x089582F8u, {self + 0xCu});
    put16(rt, self + 0x4BEu, 0u);
    put8(rt, self + 0x2Du, 0xFFu);
    put(rt, self + 0x30u, 0u);
    put8(rt, self + 0x2Cu, 0u);
    put8(rt, self + 0x2Eu, 0u);
    put8(rt, self + 0x2Fu, 0u);
    put16(rt, self + 0x4B8u, 0u);
    put16(rt, self + 0x4BAu, 0u);
    put16(rt, self + 0x4BCu, 0u);
    give(ctx, 0u);
}

// Whether the records at a0 and a1 agree: the word at +4, the bytes +8..+0xB, the three entries from +0x38 (0x08932494),
// the block at +0xC (0x0895832C), the bytes +0x2C..+0x2F, the word at +0x30, the halfwords +0x4B8..+0x4BE and the word +0x4D0.
void func_088A76F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0);
    const u32 right = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 0u);
    if (word(rt, left + 4u) != word(rt, right + 4u)) return;
    for (u32 offset = 8u; offset <= 0xBu; ++offset) {
        if (s8_at(rt, left + offset) != s8_at(rt, right + offset)) return;
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 offset = 0x38u + index * 0x180u;
        if (call(rt, ctx, 0x08932494u, {left + offset, right + offset}) == 0u) return;
    }
    if (call(rt, ctx, 0x0895832Cu, {left + 0xCu, right + 0xCu}) == 0u) return;
    give(ctx, 0u);
    for (u32 offset = 0x2Cu; offset <= 0x2Fu; ++offset) {
        if (s8_at(rt, left + offset) != s8_at(rt, right + offset)) return;
    }
    if (word(rt, left + 0x30u) != word(rt, right + 0x30u)) return;
    for (u32 offset = 0x4B8u; offset <= 0x4BEu; offset += 2u) {
        if (u16_at(rt, left + offset) != u16_at(rt, right + offset)) return;
    }
    give(ctx, word(rt, left + 0x4D0u) == word(rt, right + 0x4D0u) ? 1u : 0u);
}

// Compares (0x088A76F8) the records that a0 and a1 point to.
void func_088A78B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 left = word(rt, argument(ctx, 0));
    const u32 right = word(rt, argument(ctx, 1));
    call(rt, ctx, 0x088A76F8u, {left, right});
}

// Builds at a0 a blend of the sources a1 and a2 (each stands in for the other when null) with the weight f12.
void func_088A8AC4(Runtime &rt, AllegrexContext &ctx) {
    build_blend_726(rt, ctx);
}

// Builds at a0 a blend of the sources a1 and a2 (each stands in for the other when null) with the weight f12.
void func_088A8B14(Runtime &rt, AllegrexContext &ctx) {
    build_blend_726(rt, ctx);
}

// Passes the call to the object at +0xC of a0, when there is one.
void func_088A8BC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x08955358u, {object});
}

// The 64-bit car code of the object at +0x10 of a0, or -1 without one.
void func_088A8EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x10u);
    give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
    if (object != 0u) tail_call(ctx, guest::car_code, {object, object});
}

} // namespace st_088A3F70
} // namespace gt::game

GT_DECOMP(0x088A3F70u, gt::game::st_088A3F70::func_088A3F70, gt::ReturnKind::Float);
GT_DECOMP(0x088A3F98u, gt::game::st_088A3F70::func_088A3F98, gt::ReturnKind::Word);
GT_DECOMP(0x088A4068u, gt::game::st_088A3F70::func_088A4068, gt::ReturnKind::Word);
GT_DECOMP(0x088A5A6Cu, gt::game::st_088A3F70::func_088A5A6C, gt::ReturnKind::Word);
GT_DECOMP(0x088A65E8u, gt::game::st_088A3F70::func_088A65E8, gt::ReturnKind::Word);
GT_DECOMP(0x088A70CCu, gt::game::st_088A3F70::func_088A70CC, gt::ReturnKind::Word);
GT_DECOMP(0x088A76F8u, gt::game::st_088A3F70::func_088A76F8, gt::ReturnKind::Word);
GT_DECOMP(0x088A78B4u, gt::game::st_088A3F70::func_088A78B4, gt::ReturnKind::Word);
GT_DECOMP(0x088A8AC4u, gt::game::st_088A3F70::func_088A8AC4, gt::ReturnKind::Word);
GT_DECOMP(0x088A8B14u, gt::game::st_088A3F70::func_088A8B14, gt::ReturnKind::Word);
GT_DECOMP(0x088A8BC8u, gt::game::st_088A3F70::func_088A8BC8, gt::ReturnKind::Word);
GT_DECOMP(0x088A8EC0u, gt::game::st_088A3F70::func_088A8EC0, gt::ReturnKind::DoubleWord);
