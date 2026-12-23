// Structured rewrites of functions from 08B0B7DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0B7DC {

using namespace gt::game::structured;

// (record, callback): with a callback, calls it with each byte-swapped word at the start of the 0x10-byte entries from record+0x24;
// the count is the byte-swapped word at record+0xC. v0 is the raw count word unless a callback changes it.
void func_08B0B7DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 callback = argument(ctx, 1);
    if (callback == 0u) return;
    const u32 raw = word(rt, self + 0xCu);
    const s32 count = signed_of(__builtin_bswap32(raw));
    give(ctx, raw);
    if (count <= 0) return;
    u32 entry = self + 0x24u;
    s32 index = 0;
    do {
        const u32 value = __builtin_bswap32(word(rt, entry));
        ++index;
        entry += 0x10u;
        call(rt, ctx, callback, {value});
    } while (index != count);
}

// (): walks the list at 0x08D7734C (node+4 is an object) calling its vtable slots +0x1C, +0x24, +0x28 and +0x2C in passes.
// Answers 0 when a slot answers 0 (a +0x24 failure skips +0x28 but still runs +0x2C), else 1.
void func_08B0DAB8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kHead = 0x08D7734Cu;
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = word(rt, kHead); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        if (call_virtual(rt, ctx, object, 0x1Cu, {object}) == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    u32 flag = 1u;
    for (u32 node = word(rt, kHead); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        if (call_virtual(rt, ctx, object, 0x24u, {object}) == 0u) {
            flag = 0u;
            break;
        }
    }
    if (flag != 0u) {
        for (u32 node = word(rt, kHead); node != 0u; node = word(rt, node)) {
            const u32 object = word(rt, node + 4u);
            if (call_virtual(rt, ctx, object, 0x28u, {object}) == 0u) {
                flag = 0u;
                break;
            }
        }
    }
    for (u32 node = word(rt, kHead); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        if (call_virtual(rt, ctx, object, 0x2Cu, {object}) == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, flag);
}

// Destroys the object in field +0x90 of `self` (0x08B2E28C) and clears the field; v0 keeps the old pointer unless the callee changes it.
void func_08B103EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x90u);
    give(ctx, object);
    if (object != 0u) {
        call(rt, ctx, 0x08B2E28Cu, {object});
        put(rt, self + 0x90u, 0u);
    }
}

// (self): when the flag byte at 0x08D47494 is set, runs 0x08B34888 on 0x08D47468, 0x08B1FCD4(0x08D4745C, self + 4)
// and tails 0x08B34B24(0x08D47468); otherwise returns with v0 = 0x08D40000.
void func_08B10F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give(ctx, 0x08D40000u);
    if (u8_at(rt, 0x08D47494u) == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {0x08D47468u});
        call(rt, ctx, 0x08B1FCD4u, {0x08D4745Cu, self + 4u});
    }
    tail_call(ctx, 0x08B34B24u, {0x08D47468u});
}

// (kind, code): with code 0xFFFF, kind 1 runs 0x08B28D34 on 0x08D47468 and tails 0x08C4C85C(0x08D4745C); kind 0 installs
// 0x08CD7D50 at 0x08D4745C (0x08B1FD74) and tails 0x08B28BE0(0x08D47468); other inputs just return.
void func_08B1171C(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 0);
    const u32 code = argument(ctx, 1);
    if (kind == 1u) {
        give(ctx, 0xFFFFu);
        if (code != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08B28D34u, {0x08D47468u});
        }
        tail_call(ctx, 0x08C4C85Cu, {0x08D4745Cu});
        return;
    }
    give(ctx, 1u);
    if (kind != 0u) return;
    give(ctx, 0xFFFFu);
    if (code != 0xFFFFu) return;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CD7D50u);
        put(rt, 0x08D4745Cu, 0x08CD7D50u);
        call(rt, ctx, 0x08B1FD74u, {0x08D4745Cu});
    }
    tail_call(ctx, 0x08B28BE0u, {0x08D47468u});
}

// Tears down the object at `self`: sets the 0x08CD7CA8 vtable, runs 0x08B10F7C on it and 0x08B28BE0 on +0x64, then for the members
// at +0x58, +0x4C and +0x40 sets the 0x08CD7C98 vtable and runs 0x08B1FD74; tails 0x08B28BE0(self + 0x14).
void func_08B11918(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CD7CA8u);
        put(rt, self, 0x08CD7CA8u);
        call(rt, ctx, 0x08B10F7Cu, {self});
        call(rt, ctx, 0x08B28BE0u, {self + 0x64u});
        for (const u32 offset : {0x58u, 0x4Cu, 0x40u}) {
            put(rt, self + offset, 0x08CD7C98u);
            call(rt, ctx, 0x08B1FD74u, {self + offset});
        }
    }
    tail_call(ctx, 0x08B28BE0u, {self + 0x14u});
}

} // namespace st_08B0B7DC
} // namespace gt::game

GT_DECOMP(0x08B0B7DCu, gt::game::st_08B0B7DC::func_08B0B7DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0DAB8u, gt::game::st_08B0B7DC::func_08B0DAB8, gt::ReturnKind::Word);
GT_DECOMP(0x08B103ECu, gt::game::st_08B0B7DC::func_08B103EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B10F7Cu, gt::game::st_08B0B7DC::func_08B10F7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1171Cu, gt::game::st_08B0B7DC::func_08B1171C, gt::ReturnKind::Word);
GT_DECOMP(0x08B11918u, gt::game::st_08B0B7DC::func_08B11918, gt::ReturnKind::Word);
