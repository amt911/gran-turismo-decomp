// Structured rewrites of functions from 08891650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08891650 {

using namespace gt::game::structured;

// Moves the pending object at self+0xA4 into self+0 and its queued word into self+4 when pending is set; if the flag
// byte at self+0xAD is set, frees the new object and clears the flag; always clears self+0, self+4 and the bytes at
// self+0x10 and self+0x11. Returns the initial word at self+0 when it is null (and when the pending path is skipped).
void func_08891650(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, self);
    if (first == 0u) {
        give(ctx, first);
        return;
    }
    const u32 pending = word(rt, self + 0xA4u);
    if (pending != 0u) {
        const u32 queued = word(rt, self + 0xA8u);
        put(rt, self, pending);
        put(rt, self + 0xA4u, 0u);
        put(rt, self + 4u, queued);
        put(rt, self + 0xA8u, 0u);
    }
    const u32 flag = u8_at(rt, self + 0xADu);
    if (flag == 0u) {
        put8(rt, self + 0x10u, 0u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        put8(rt, self + 0x11u, 0u);
        give(ctx, flag);
        return;
    }
    call(rt, ctx, guest::free, {word(rt, self)});
    put8(rt, self + 0xADu, 0u);
    put8(rt, self + 0x10u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put8(rt, self + 0x11u, 0u);
}

// Clears the words at self+0x30 and self+0x34, the byte at self+0x8448, the word at self+0x844C and the word at +0x41C
// of four slots 0x3E8 apart; returns self+0x10000 (v0 from the address computation).
void func_08893160(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = self + 0x10000u;
    put(rt, base - 0x7BB4u, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put8(rt, base - 0x7BB8u, 0u);
    u32 cursor = self;
    for (u32 count = 4u; count != 0u; --count) {
        put(rt, cursor + 0x41Cu, 0u);
        cursor += 0x3E8u;
    }
    give(ctx, base);
}

// Per-frame pass over the list self[0x58][0x10]: fills four 0x10-byte entries at frame+0xC with {0, 1.0f, 0, 0}, runs
// virtual 0xA8 of self[0xB04] on each, and when some entry's first float is above 0 links a stack record into
// self[0xB88][0x68] and draws each element whose entry is lit. Returns the last value left in v0.
void func_0889B810(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    const u32 holder = word(rt, self + 0x58u);
    give(ctx, holder);
    if (holder == 0u) return;
    const u32 list = word(rt, holder + 0x10u);
    if (list == 0u) return;
    const u32 objects = word(rt, self + 0xB88u);
    give(ctx, objects);
    if (objects == 0u) return;
    const u32 entries = frame.at(0xCu);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = entries + index * 0x10u;
        put(rt, entry, 0u);
        put_float(rt, entry + 4u, 1.0f);
        put(rt, entry + 8u, 0u);
        put8(rt, entry + 0xCu, 0u);
    }
    u32 lit = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 object = word(rt, self + 0xB04u);
        call_virtual(rt, ctx, object, 0xA8u, {object, entries + index * 0x10u, index});
        if (0.0f < float_at(rt, entries + index * 0x10u)) lit = 1u;
    }
    if (lit == 0u) return;
    const u32 owner = word(rt, word(rt, self + 0xB88u) + 0x68u);
    const u32 record = frame.at(0u);
    put(rt, record, 0x08CC2260u);
    put(rt, record + 4u, owner);
    put(rt, record + 8u, 0u);
    put(rt, owner + 4u, record);
    if (s32_at(rt, list + 0x38u) > 0) {
        u32 offset = 0u;
        for (s32 index = 0; index < s32_at(rt, list + 0x38u); ++index) {
            const u32 entry = entries + (static_cast<u32>(index) & 3u) * 0x10u;
            const float height = float_at(rt, entry);
            if (!(height <= 0.0f)) {
                const u32 element = word(rt, list + 0x3Cu) + offset;
                call(rt, ctx, 0x08B569A0u);
                call_float(rt, ctx, 0x08B56364u, {},
                           {float_at(rt, element), float_at(rt, element + 4u), float_at(rt, element + 8u)});
                const float raw = call_float(rt, ctx, 0x08B66D54u, {}, {float_at(rt, element + 0x10u)});
                const float angle = psp_mul(raw, 360.0f) / float_of(0x40490FDBu) - 90.0f;
                const float other = call_float(rt, ctx, 0x08B66FBCu, {},
                                               {float_at(rt, element + 0xCu), float_at(rt, element + 0x14u)});
                call_float(rt, ctx, 0x08B5606Cu, {}, {psp_mul(other, 360.0f) / float_of(0x40490FDBu)});
                float scale;
                if (flag == 0u) {
                    call_float(rt, ctx, 0x08B56128u, {}, {angle});
                    call_float(rt, ctx, 0x08B55FB0u, {}, {float_at(rt, entry + 8u)});
                    scale = float_at(rt, 0x08CE2FE0u + 8u);
                } else {
                    scale = float_at(rt, 0x08CE2FE0u + 0xCu);
                }
                const float size = psp_mul(scale, float_at(rt, entry + 4u));
                call_float(rt, ctx, 0x08B562E0u, {}, {size, size, size});
                put_float(rt, record + 8u, height);
                put_float(rt, owner + 0x1Cu, height);
                call(rt, ctx, 0x08B54FB8u, {0x6Du});
                call(rt, ctx, 0x08AFA170u,
                     {word(rt, self + 0xB88u), word(rt, self + 0xB8Cu + flag * 4u), 0u, 0u});
                call(rt, ctx, 0x08B58874u, {0x6Du});
                call(rt, ctx, 0x08B56940u);
            }
            offset += 0x18u;
        }
    }
    put(rt, owner + 4u, 0u);
    put(rt, record, 0x08CC2260u);
    call(rt, ctx, 0x08AF86DCu, {record});
}

} // namespace st_08891650
} // namespace gt::game

GT_DECOMP(0x08891650u, gt::game::st_08891650::func_08891650, gt::ReturnKind::Word);
GT_DECOMP(0x08893160u, gt::game::st_08891650::func_08893160, gt::ReturnKind::Word);
GT_DECOMP(0x0889B810u, gt::game::st_08891650::func_0889B810, gt::ReturnKind::Word);
