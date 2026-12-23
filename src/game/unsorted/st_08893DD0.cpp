// Structured rewrites of functions from 08893DD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08893DD0 {

using namespace gt::game::structured;

// Copies the record at *holder (a 32-byte header holding the row count at +4 and the rows at +8) to out, and returns the
// address after the copied rows. holder is the holder object, out the destination buffer.
void func_08893DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 container = word(rt, holder);
    const u32 rows = out + 4u;
    put(rt, out, word(rt, container + 4u));
    call(rt, ctx, 0x08B79A88u, {rows, word(rt, container + 8u), word(rt, container + 4u) * 32u});
    const u32 row_count = word(rt, word(rt, holder) + 4u);
    give(ctx, rows + row_count * 32u);
}

// Copies the 0x24 bytes at src to the block word(object) points at (unaligned if either is), then returns src plus
// 0x08894020(word(dst+0x18), word(dst+0x1C), src+0x20, dst+0x20). object holds the destination block pointer.
void func_08894264(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 dst = word(rt, object);
    if (((src | dst) & 3u) != 0u) {
        for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
            const u32 w0 = unaligned_word(rt, src + offset);
            const u32 w1 = unaligned_word(rt, src + offset + 4u);
            const u32 w2 = unaligned_word(rt, src + offset + 8u);
            const u32 w3 = unaligned_word(rt, src + offset + 12u);
            put(rt, dst + offset, w0);
            put(rt, dst + offset + 4u, w1);
            put(rt, dst + offset + 8u, w2);
            put(rt, dst + offset + 12u, w3);
        }
        put(rt, dst + 0x20u, unaligned_word(rt, src + 0x20u));
    } else {
        for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
            const u32 w0 = word(rt, src + offset);
            const u32 w1 = word(rt, src + offset + 4u);
            const u32 w2 = word(rt, src + offset + 8u);
            const u32 w3 = word(rt, src + offset + 12u);
            put(rt, dst + offset, w0);
            put(rt, dst + offset + 4u, w1);
            put(rt, dst + offset + 8u, w2);
            put(rt, dst + offset + 12u, w3);
        }
        put(rt, dst + 0x20u, word(rt, src + 0x20u));
    }
    const u32 added = call(rt, ctx, 0x08894020u, {word(rt, dst + 0x18u), word(rt, dst + 0x1Cu), src + 0x20u, dst + 0x20u});
    give(ctx, src + added);
}

// Initialises the object's stream state: +0xC = 0x20, +0x8 = 0, +0x14 = byte-swapped word 0x14 from 0x08894B60(*object), resets
// the sub-objects at +0x1C and +0x3C via 0x0892B440, and clears +0x40 of the +0x1C one, +0x18 and +0x24.
void func_08894E24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object + 0xCu, 0x20u);
    put(rt, object + 0x8u, 0u);
    const u32 first = call(rt, ctx, 0x08894B60u, {word(rt, object)});
    const u32 raw = word(rt, first + 0x14u);
    const u32 swapped = (raw >> 24) | ((raw >> 8) & 0xFF00u) | ((raw << 8) & 0xFF0000u) | (raw << 24);
    put(rt, object + 0x14u, swapped);
    const u32 sub = word(rt, object + 0x1Cu);
    call(rt, ctx, 0x0892B440u, {sub});
    call(rt, ctx, 0x0892B440u, {sub + 0x20u});
    put(rt, sub + 0x40u, 0u);
    put8(rt, object + 0x18u, 0u);
    put(rt, object + 0x24u, 0u);
}

// Reads the next 32-byte record of the object's stream into dst; returns 1 on success, 0 when the stream is ended (+0x18)
// or exhausted (then 0x08894E10 runs on the object). object is the stream, dst the destination buffer.
void func_088950E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 dst = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 copied = 0u;
    if (u8_at(rt, object + 0x18u) == 0u) {
        const u32 owner = word(rt, object);
        call(rt, ctx, 0x08894B60u, {owner});
        const u32 raw = word(rt, given(ctx) + 0xCu);
        const u32 limit = (raw >> 24) | ((raw >> 8) & 0xFF00u) | ((raw << 8) & 0xFF0000u) | (raw << 24);
        const s32 count = s32_at(rt, object + 8u);
        if (count < signed_of(limit)) {
            const u32 src = word(rt, object + 0xCu) + owner;
            u8 bytes[32];
            for (u32 i = 0u; i < 32u; ++i) bytes[i] = static_cast<u8>(u8_at(rt, src + i));
            for (u32 i = 0u; i < 32u; ++i) put8(rt, dst + i, bytes[i]);
            const u32 offset = word(rt, object + 0xCu);
            const u32 next_count = word(rt, object + 8u);
            put(rt, object + 8u, next_count + 1u);
            put(rt, object + 0xCu, offset + 0x20u);
            copied = 1u;
        } else {
            call(rt, ctx, 0x08894E10u, {object});
            copied = 0u;
        }
    }
    give(ctx, copied);
}

// Returns 1 when the object has a 0x6C field, its virtual +0x24 returns non-zero, and the 32 bytes of 0x0892BB10(field)
// pass 0x0892B538 and 0x0892B4B0 on object+0x100 with both signed halfwords +8 and +0xA of the buffer <= 0; else 0.
void func_08896228(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    u32 result = 0u;
    if (word(rt, self + 0x6Cu) != 0u) {
        call_virtual(rt, ctx, self, 0x24u, {self});
        if (given(ctx) != 0u) {
            const u32 source = call(rt, ctx, 0x0892BB10u, {word(rt, self + 0x6Cu)});
            const u32 buffer = frame.at(0u);
            if ((source & 3u) != 0u) {
                for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
                    const u32 h0 = u16_at(rt, source + offset);
                    const u32 h1 = u16_at(rt, source + offset + 2u);
                    const u32 h2 = u16_at(rt, source + offset + 4u);
                    const u32 h3 = u16_at(rt, source + offset + 6u);
                    put16(rt, buffer + offset, h0);
                    put16(rt, buffer + offset + 2u, h1);
                    put16(rt, buffer + offset + 4u, h2);
                    put16(rt, buffer + offset + 6u, h3);
                }
            } else {
                for (u32 offset = 0u; offset < 0x20u; offset += 16u) {
                    const u32 w0 = word(rt, source + offset);
                    const u32 w1 = word(rt, source + offset + 4u);
                    const u32 w2 = word(rt, source + offset + 8u);
                    const u32 w3 = word(rt, source + offset + 12u);
                    put(rt, buffer + offset, w0);
                    put(rt, buffer + offset + 4u, w1);
                    put(rt, buffer + offset + 8u, w2);
                    put(rt, buffer + offset + 12u, w3);
                }
            }
            const u32 next = self + 0x100u;
            const u32 found = call(rt, ctx, 0x0892B538u, {next, buffer});
            if (found != 0u) {
                call(rt, ctx, 0x0892B4B0u, {next, buffer});
                if (s16_at(rt, buffer + 8u) <= 0 && s16_at(rt, buffer + 0xAu) <= 0) result = 1u;
            } else {
                call(rt, ctx, 0x0892B4B0u, {next, buffer});
            }
        }
    }
    give(ctx, result);
}

// Clears the object's +0xF0 byte; if +0xEC is set, tail-calls 0x08894E10(object+0xB4), else calls 0x08894EC4(object+0xB4)
// and tail-calls 0x08894E8C(object+0xB4, word(object+0xF4)).
void func_088963F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sub = object + 0xB4u;
    if (word(rt, object + 0xECu) != 0u) {
        {
            GuestFrame frame(ctx, 0x10u);
            put8(rt, object + 0xF0u, 0u);
        }
        tail_call(ctx, 0x08894E10u, {sub});
        return;
    }
    u32 arg1 = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, object + 0xF0u, 0u);
        call(rt, ctx, 0x08894EC4u, {sub});
        arg1 = word(rt, object + 0xF4u);
    }
    tail_call(ctx, 0x08894E8Cu, {sub, arg1});
}

// Delivers the object's pending events through notify(user, kind, object, a, b, &value): kind 0 for the +0xB0 value (then
// cleared) unless suspended (+0xA9 set, counts +0xAC), kind 1 when state +0xEC is 1 and +0xF1 is set (then cleared).
void func_08896454(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 notify = argument(ctx, 3);
    const u32 user = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (u8_at(rt, self + 0xA9u) != 0u) {
        put(rt, self + 0xACu, word(rt, self + 0xACu) + 1u);
    } else {
        const u32 value = word(rt, self + 0xB0u);
        if (value != 0u) {
            put(rt, frame.at(0u), value);
            call(rt, ctx, notify, {user, 0u, self, a, b, frame.at(0u)});
            put(rt, self + 0xB0u, 0u);
        }
    }
    if (word(rt, self + 0xECu) == 1u && u8_at(rt, self + 0xF1u) == 1u) {
        put(rt, frame.at(4u), 0u);
        call(rt, ctx, notify, {user, 1u, self, a, b, frame.at(4u)});
        put8(rt, self + 0xF1u, 0u);
    }
}

// Constructor of the object: base constructor 0x08898EE8, vtable 0x08CC1F60, the a1/a2 words at +0x58/+0x5C, two embedded
// members at +0x70 and +0xB4 built by 0x08895D88, flags cleared; returns 1.
void func_08896970(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08898EE8u, {self});
    put(rt, self, 0x08CC1F60u);
    put(rt, self + 0x68u, 0xFFFFFFFFu);
    put(rt, self + 0x58u, first);
    put(rt, self + 0x5Cu, second);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x6Cu, 0u);
    call(rt, ctx, 0x08895D88u, {self + 0x70u});
    put8(rt, self + 0xA8u, 0u);
    put8(rt, self + 0xA9u, 0u);
    put(rt, self + 0xACu, 0u);
    put(rt, self + 0xB0u, 0u);
    call(rt, ctx, 0x08895D88u, {self + 0xB4u});
    put8(rt, self + 0xF8u, 1u);
    put(rt, self + 0xFCu, 0u);
    put(rt, self + 0xECu, 0u);
    put8(rt, self + 0xF0u, 0u);
    put(rt, self + 0xF4u, 0u);
    give(ctx, 1u);
}

// Factory: kind = guest::type(key); if -1 returns 0; else calls table[kind] (table at self+4) with (word(self), key, a, b,
// flag & 0xFF), and when that returns an object calls 0x08897470(object+0x20, key) and returns the object.
void func_08896CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 a = argument(ctx, 2);
    const u32 b = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 kind = call(rt, ctx, guest::type, {key});
    if (kind == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 object = call_pointer(rt, ctx, word(rt, self + 4u + kind * 4u), {word(rt, self), key, a, b, flag});
    if (object != 0u) call(rt, ctx, 0x08897470u, {object + 0x20u, key});
    give(ctx, object);
}

// Calls 0x08896D94(object+8), copies the 0xB8 bytes at a1 into the block word(object) points at (0x8C bytes, then the
// remaining chunks) and returns a1 + 0xC0.
void func_088972BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08896D94u, {object + 8u});
    const u32 dst = word(rt, object);
    for (u32 offset = 0u; offset < 0x8Cu; offset += 4u) put(rt, dst + offset, unaligned_word(rt, source + offset));
    for (u32 offset = 0x8Cu; offset < 0x9Cu; offset += 4u) put(rt, dst + offset, unaligned_word(rt, source + offset));
    put(rt, dst + 0x9Cu, unaligned_word(rt, source + 0x9Cu));
    for (u32 offset = 0xA0u; offset < 0xB0u; offset += 4u) put(rt, dst + offset, unaligned_word(rt, source + offset));
    put(rt, dst + 0xB0u, unaligned_word(rt, source + 0xB0u));
    put(rt, dst + 0xB4u, unaligned_word(rt, source + 0xB4u));
    give(ctx, source + 0xC0u);
}

// Destructor: stores vtable 0x08CC20A8, releases the objects at +0x38 and +0x30 through their slot +4 and clears both slots,
// calls 0x088F897C(self) and tail-calls 0x08B64654(self).
void func_0889844C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC20A8u);
        const u32 first = word(rt, self + 0x38u);
        if (first != 0u) call_virtual(rt, ctx, first, 4u, {first});
        put(rt, self + 0x38u, 0u);
        const u32 second = word(rt, self + 0x30u);
        if (second != 0u) call_virtual(rt, ctx, second, 4u, {second});
        call(rt, ctx, 0x088F897Cu, {self});
        put(rt, self + 0x30u, 0u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Returns 0 unless self+0x40 (object) and self+0x34 are set; else tail-calls object's virtual +0x34 with (object,
// 0x0894D934(self+0x34), 0x0894CF58(self+0x34, a1)) and f12 passed on.
void func_0889868C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    if (word(rt, self + 0x40u) == 0u || word(rt, self + 0x34u) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 first = 0u;
    u32 last = 0u;
    u32 object = 0u;
    u32 function = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        first = call(rt, ctx, 0x0894D934u, {word(rt, self + 0x34u)});
        object = word(rt, self + 0x40u);
        function = word(rt, word(rt, object) + 0x34u);
        last = call(rt, ctx, 0x0894CF58u, {word(rt, self + 0x34u), second}, {value});
    }
    tail_call(ctx, function, {object, first, last});
}

} // namespace st_08893DD0
} // namespace gt::game

GT_DECOMP(0x08893DD0u, gt::game::st_08893DD0::func_08893DD0, gt::ReturnKind::Word);
GT_DECOMP(0x08894264u, gt::game::st_08893DD0::func_08894264, gt::ReturnKind::Word);
GT_DECOMP(0x08894E24u, gt::game::st_08893DD0::func_08894E24, gt::ReturnKind::Word);
GT_DECOMP(0x088950E0u, gt::game::st_08893DD0::func_088950E0, gt::ReturnKind::Word);
GT_DECOMP(0x08896228u, gt::game::st_08893DD0::func_08896228, gt::ReturnKind::Word);
GT_DECOMP(0x088963F0u, gt::game::st_08893DD0::func_088963F0, gt::ReturnKind::Word);
GT_DECOMP(0x08896454u, gt::game::st_08893DD0::func_08896454, gt::ReturnKind::Void);
GT_DECOMP(0x08896970u, gt::game::st_08893DD0::func_08896970, gt::ReturnKind::Word);
GT_DECOMP(0x08896CD8u, gt::game::st_08893DD0::func_08896CD8, gt::ReturnKind::Word);
GT_DECOMP(0x088972BCu, gt::game::st_08893DD0::func_088972BC, gt::ReturnKind::Word);
GT_DECOMP(0x0889844Cu, gt::game::st_08893DD0::func_0889844C, gt::ReturnKind::Word);
GT_DECOMP(0x0889868Cu, gt::game::st_08893DD0::func_0889868C, gt::ReturnKind::Word);
