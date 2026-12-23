// Structured rewrites of functions from 08AC718C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC718C {

using namespace gt::game::structured;

// Tears the global state down: clears the byte at 0x08CFFF99, releases the shared block at 0x08CFFF9C and clears it,
// spins on the byte at 0x08CFFF98 through 0x08B2EFDC while it is zero, then runs the shutdown calls and tail-calls
// 0x08B2EE2C(0x08CFFF58).
void func_08AC87E4(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = word(rt, 0x08CFFF9Cu);
        give(ctx, 0x08D00000u);
        put8(rt, 0x08CFFF99u, 0u);
        call(rt, ctx, 0x08B1B99Cu, {state});
        const u32 flag = u8_at(rt, 0x08CFFF98u);
        put(rt, 0x08CFFF9Cu, 0u);
        give(ctx, flag);
        if (flag == 0u) {
            for (;;) {
                call(rt, ctx, 0x08B2EFDCu, {0xFFFFFFFFu, 0xFFFFFFFFu});
                if (u8_at(rt, 0x08CFFF98u) != 0u) break;
            }
        }
        const u32 result = call(rt, ctx, 0x08AEB954u);
        call(rt, ctx, 0x08AD9784u, {result});
        call(rt, ctx, 0x08AD9404u);
        call(rt, ctx, 0x08B2EE2Cu, {0x08CFFF30u});
        call(rt, ctx, 0x08B2EE2Cu, {0x08CFFF44u});
    }
    tail_call(ctx, 0x08B2EE2Cu, {0x08CFFF58u});
}

// Runs 0x08AD5B80(self+8) and then links self: word at +4 = self, word at +0 = 0.
void func_08AC8B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AD5B80u, {self + 8u});
    put(rt, self + 4u, self);
    put(rt, self, 0u);
}

// Same as 08AC8B7C: runs 0x08AD5B80(self+8) and then links self (word at +4 = self, word at +0 = 0).
void func_08AC8BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AD5B80u, {self + 8u});
    put(rt, self + 4u, self);
    put(rt, self, 0u);
}

// (a1 = a holder whose word +4 is a block): releases the nonzero pointers in [block+0x30, block+0x34) through 0x08AD5358,
// then walks them again clearing each slot, running 0x08AD5394(pointer) and the pointer's virtual +4; finally
// tail-calls 0x08AC9240(block). Returns immediately when the block is null.
void func_08AC98C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = word(rt, owner + 4u);
    if (block == 0u) return;
    const u32 begin = word(rt, block + 0x30u);
    const u32 end = word(rt, block + 0x34u);
    if (begin != end) {
        u32 cursor = begin;
        do {
            const u32 value = word(rt, cursor);
            if (value != 0u) call(rt, ctx, 0x08AD5358u, {value});
            cursor += 4u;
        } while (cursor != word(rt, block + 0x34u));
    }
    u32 cursor = word(rt, block + 0x30u);
    if (cursor != word(rt, block + 0x34u)) {
        do {
            const u32 value = word(rt, cursor);
            const u32 address = cursor;
            cursor += 4u;
            if (value != 0u) {
                put(rt, address, 0u);
                call(rt, ctx, 0x08AD5394u, {value});
                call_virtual(rt, ctx, value, 4u, {value});
            }
        } while (cursor != word(rt, block + 0x34u));
    }
    tail_call(ctx, 0x08AC9240u, {block});
}

// (a0 = object, a1 = buffer, a2 = length): with a null object pointer at [a0] returns 0x80001002, otherwise
// tail-calls 0x08ACA378(object, [object+4], buffer, length).
void func_08ACA438(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    const u32 object = word(rt, holder);
    give(ctx, object);
    give_pair(ctx, object, holder);
    if (object == 0u) {
        give(ctx, 0x80001002u);
        return;
    }
    tail_call(ctx, 0x08ACA378u, {object, word(rt, holder + 4u), buffer, length});
}

// (a1 = a string, a2 = a destination buffer, a3 = its length): when the string passes 0x08ACA4BC and the buffer and
// length are set, copies the text at string+8 into a 0x40-byte buffer (0x08ACA30C), reads the count at string+0x22C
// through 0x08ACA438 and formats with snprintf(destination, length, 0x08CB49A4, buffer, count).
// v0 = the last status (0x80001000 when nothing ran).
void func_08ACA674(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    const u32 count_slot = frame.at(0x0u);
    const u32 buffer = frame.at(0x4u);
    const u32 default_status = 0x80001000u;
    if (text == 0u) {
        give(ctx, default_status);
        return;
    }
    if (call(rt, ctx, 0x08ACA4BCu, {text}) == 0u) {
        give(ctx, default_status);
        return;
    }
    if (destination == 0u || length == 0u) {
        give(ctx, default_status);
        return;
    }
    put(rt, count_slot, 0u);
    u32 status = call(rt, ctx, 0x08ACA30Cu, {text + 8u, buffer, 0x40u});
    if (static_cast<s32>(status) < 0) {
        give(ctx, status);
        return;
    }
    status = call(rt, ctx, 0x08ACA438u, {text + 0x22Cu, count_slot});
    if (static_cast<s32>(status) < 0) {
        give(ctx, status);
        return;
    }
    call(rt, ctx, 0x08B3767Cu, {destination, length, 0x08CB49A4u, buffer, word(rt, count_slot)});
    give(ctx, status);
}

// Only for a0 == 1 and a1 == 0xFFFF: calls 0x08B2EE10(0x08D003E8, 2, 0x500), then tail-calls 0x08ACA4A4(0x08D001B4).
// Otherwise returns with v0 = 1 (a0 != 1) or 0xFFFF (a1 != 0xFFFF).
void func_08ACA9B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    if (first != 1u) {
        give(ctx, 1u);
        return;
    }
    if (second != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2EE10u, {0x08D003E8u, 2u, 0x500u});
    }
    tail_call(ctx, 0x08ACA4A4u, {0x08D001B4u});
}

// When a1 and a2 are both set: 0x08C7A870(a1, 0x40000001, 0) gives a handle; a negative handle tail-calls 0x08ACA144(handle).
// Otherwise the handle is stored at [a2] and 0x08C7AFE8(handle) answers, which tail-calls 0x08ACA144(handle) when negative.
// Without a tail, v0 = v1 = 0x80001000 when no call was made, and v0 = v1 = 0 after the second call.
void func_08ACADA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    u32 result = 0x80001000u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u && out != 0u) {
            const u32 handle = call(rt, ctx, 0x08C7A870u, {object, 0x40000001u, 0u});
            if (static_cast<s32>(handle) < 0) {
                tail_call(ctx, 0x08ACA144u, {handle});
                return;
            }
            put(rt, out, handle);
            const u32 status = call(rt, ctx, 0x08C7AFE8u, {handle});
            if (static_cast<s32>(status) < 0) {
                tail_call(ctx, 0x08ACA144u, {status});
                return;
            }
            result = 0u;
        }
        give_pair(ctx, result, result);
    }
}

// Constructs the object at a0: 0x08ABFD0C(self, 0x08D77204, 0x08D771D0), sets its vtable word to 0x08CD6A18,
// clears the two bytes at +0xA4/+0xA5, then tail-jumps to 0x08B28D34 on the sub-object at self+0xA8.
void func_08ACB73C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08ABFD0Cu, {self, 0x08D77204u, 0x08D771D0u});
        put(rt, self, 0x08CD6A18u);
        put8(rt, self + 0xA4u, 0u);
        put8(rt, self + 0xA5u, 0u);
    }
    tail_call(ctx, 0x08B28D34u, {self + 0xA8u});
}

// Same as 08ACB73C: constructs the object at a0 with 0x08ABFD0C, sets its vtable to 0x08CD6A18, clears the bytes at
// +0xA4/+0xA5, then tail-jumps to 0x08B28D34(self+0xA8).
void func_08ACBA80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08ABFD0Cu, {self, 0x08D77204u, 0x08D771D0u});
        put(rt, self, 0x08CD6A18u);
        put8(rt, self + 0xA4u, 0u);
        put8(rt, self + 0xA5u, 0u);
    }
    tail_call(ctx, 0x08B28D34u, {self + 0xA8u});
}

} // namespace st_08AC718C
} // namespace gt::game

GT_DECOMP(0x08AC87E4u, gt::game::st_08AC718C::func_08AC87E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8B7Cu, gt::game::st_08AC718C::func_08AC8B7C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8BACu, gt::game::st_08AC718C::func_08AC8BAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC98C0u, gt::game::st_08AC718C::func_08AC98C0, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA438u, gt::game::st_08AC718C::func_08ACA438, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA674u, gt::game::st_08AC718C::func_08ACA674, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA9B4u, gt::game::st_08AC718C::func_08ACA9B4, gt::ReturnKind::Word);
GT_DECOMP(0x08ACADA8u, gt::game::st_08AC718C::func_08ACADA8, gt::ReturnKind::Word);
GT_DECOMP(0x08ACB73Cu, gt::game::st_08AC718C::func_08ACB73C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACBA80u, gt::game::st_08AC718C::func_08ACBA80, gt::ReturnKind::Word);
