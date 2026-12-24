// Structured rewrites of functions from 08ADE8C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADE8C4 {

using namespace gt::game::structured;

// Steps the listed active entries by dt (f12): runs their table's +0xC callback, counts ticks and time, and advances the
// state byte +0xE9 or releases the entry through 0x08ADE0E4.
void func_08ADE8C4(Runtime &rt, AllegrexContext &ctx) {
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AEB808u);
    constexpr u32 table = 0x08D40674u;
    GuestFrame list(ctx, (word(rt, table + 0x28u) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {entries}));
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        if ((s8_at(rt, entry + 0x8Fu) & 1) == 0) {
            give(ctx, 0u);
            continue;
        }
        const u32 callback = word(rt, word(rt, entry + 0x90u) + 0xCu);
        if (callback != 0u) call_pointer(rt, ctx, callback, {entry}, {dt});
        const u32 flags = word(rt, entry + 0xCu);
        if ((flags & 0x100u) != 0u) {
            const u32 ticks = word(rt, entry + 0xECu);
            put(rt, entry + 0xF0u, 0u);
            put(rt, entry + 0xECu, ticks + 1u);
        }
        const s32 kind = s16_at(rt, entry + 0xEAu);
        if (kind >= 0) {
            const u32 kinds = word(rt, table + 0x24u);
            const s32 ticks = s32_at(rt, entry + 0xECu);
            const s32 limit = s32_at(rt, kinds + static_cast<u32>(kind) * 0x100u + 0xECu);
            if (ticks < limit) put_float(rt, entry + 0xF0u, float_at(rt, entry + 0xF0u) + dt);
        }
        if ((flags & 0x10u) != 0u && (u8_at(rt, entry + 0x11u) & 1u) == 0u) {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u});
            continue;
        }
        const u32 stage = u8_at(rt, entry + 0xE9u);
        const s32 signed_stage = static_cast<s8>(stage);
        if (signed_stage <= 0 || !(float_at(rt, entry + 0x34u) <= float_at(rt, entry + 0x30u))) {
            give(ctx, static_cast<u32>(signed_stage));
            put(rt, entry + 0xFCu, 0u);
        } else if (signed_stage < 2) {
            give(ctx, stage + 1u);
            put8(rt, entry + 0xE9u, stage + 1u);
            put(rt, entry + 0xFCu, 0u);
        } else {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u});
            continue;
        }
        put16(rt, entry + 0x70u, 0u);
        put8(rt, entry + 0x8Eu, 0u);
    }
}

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

// Lists the entries matching a0 through 0x08ADE3A8 into a stack array and passes it to 0x08ADFD8C with a1.
void func_08ADFEA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE3A8u, {entries, key, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADFD8Cu, {entries, count, value});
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

// (self, mode, a2, a3): object = 0x08B0A5F0(self, mode ^ 2); when non-null, answers its virtual +0xF0(object, mode == 2 ? a2 : -1, a3)
// (also left in v1), else 0.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 third = argument(ctx, 3);
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B0A5F0u, {argument(ctx, 0), mode});
        if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    }
    give_pair(ctx, answer, answer);
}

} // namespace st_08ADE8C4
} // namespace gt::game

GT_DECOMP(0x08ADE8C4u, gt::game::st_08ADE8C4::func_08ADE8C4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFB98u, gt::game::st_08ADE8C4::func_08ADFB98, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFEA0u, gt::game::st_08ADE8C4::func_08ADFEA0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE10E8u, gt::game::st_08ADE8C4::func_08AE10E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9CD8u, gt::game::st_08ADE8C4::func_08AE9CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08ADE8C4::func_08B0A6E0, gt::ReturnKind::Word);
