// Structured rewrites of functions from 08ADE8C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADE8C4 {

using namespace gt::game::structured;

// Lists entries through 0x08ADE2B4 (mode 1) into a stack array and passes it to 0x08ADF794 with a0 and the float in f12.
void func_08ADFB98(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE2B4u, {entries, 1u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADF794u, {entries, count, value}, {amount});
}

// Sets the level of every entry matching a0: a1 is clamped to +-0x80, converted by 0x08ADFC5C and applied over f12.
void func_08AE10E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    s32 level = signed_of(argument(ctx, 1));
    const float duration = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE328u, {entries, key, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    if (level < -0x80) level = -0x80;
    else if (level > 0x80) level = 0x80;
    give(ctx, 0x80u);
    const u32 converted = call(rt, ctx, 0x08ADFC5Cu, {static_cast<u32>(level)});
    call(rt, ctx, 0x08AE0F64u, {entries, count, converted}, {duration});
}

// (group, index, column, key, sub, t1, t2, flag): finds (0x08AE991C when sub and flag == 0 and key >= 0, else 0x08AE9798) and fills
// the 56-byte table entry (pointer at 0x08D40A3C) for the header at 0x08D40AC4 + (group*32 + column)*16; -1 when the index is negative.
void func_08AE9CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 group = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 sub_id = argument(ctx, 4);
    const u32 extra5 = argument(ctx, 5);
    const u32 extra6 = argument(ctx, 6);
    const u32 flag = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = ((group * 32u) + column) * 16u + 0x08D40AC4u;
    u32 sub = sub_id;
    if (flag != 0u || signed_of(key) < 0) sub = 0u;
    u32 found;
    if (sub != 0u) {
        found = call(rt, ctx, 0x08AE991Cu, {header, key, sub, extra5, extra6});
    } else {
        found = call(rt, ctx, 0x08AE9798u, {header, key, column, extra5, extra6});
    }
    if (signed_of(found) < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = word(rt, 0x08D40A3Cu);
    u32 entry = table + (found * 8u - found) * 8u;
    const u32 id = word(rt, entry);
    put(rt, header + 0xCu, signed_of(word(rt, header + 4u)) < signed_of(id + 1u) ? word(rt, header) : id + 1u);
    u32 flags = u8_at(rt, entry + 4u);
    u32 merged = flags | 1u;
    if ((flags & 1u) != 0u) {
        const u32 function = word(rt, entry + 0x10u);
        if (function != 0u) {
            s32 replacement = -1;
            if (sub != 0u) replacement = signed_of(call(rt, ctx, 0x08AE9798u, {header, key}));
            call_pointer(rt, ctx, function, {word(rt, entry), word(rt, entry + 0x14u), static_cast<u32>(~replacement) >> 31});
            if (replacement >= 0) entry = word(rt, 0x08D40A3Cu) + (static_cast<u32>(replacement) * 8u - static_cast<u32>(replacement)) * 8u;
            flags = u8_at(rt, entry + 4u);
            merged = flags | 1u;
        }
    }
    put8(rt, entry + 4u, merged);
    put(rt, entry + 0x28u, 0u);
    put(rt, entry + 0x2Cu, 0u);
    put(rt, entry + 0x30u, 0u);
    put(rt, entry + 0x34u, 0u);
    put16(rt, entry + 6u, key);
    put(rt, entry + 8u, sub);
    put(rt, entry + 0x18u, group);
    put16(rt, entry + 0x20u, index);
    put16(rt, entry + 0x22u, flag);
    put(rt, entry + 0xCu, 0u);
    put(rt, entry + 0x10u, 0u);
    put(rt, entry + 0x14u, 0u);
    give(ctx, word(rt, entry));
}

} // namespace st_08ADE8C4
} // namespace gt::game

GT_DECOMP(0x08ADFB98u, gt::game::st_08ADE8C4::func_08ADFB98, gt::ReturnKind::Word);
GT_DECOMP(0x08AE10E8u, gt::game::st_08ADE8C4::func_08AE10E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9CD8u, gt::game::st_08ADE8C4::func_08AE9CD8, gt::ReturnKind::Word);
