// Structured rewrites of functions from 08AD0C9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD0C9C {

using namespace gt::game::structured;

// a0 = self, a1 = 8 name pointers: sizes every named resource, loads them (through a temporary area when memory allows)
// and creates one object per loaded name at self+0x74+4*i. Ends in the unlock tail call 0x08B34B24(self + 4).
void func_08AD0C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 names = argument(ctx, 1);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x140u);
        const u32 pointers = frame.at(0x0u);
        const u32 sizes = frame.at(0x20u);
        const u32 vtable = word(rt, self);
        put(rt, frame.at(0x100u), self + 4u);
        call_pointer(rt, ctx, word(rt, vtable + 0x6Cu), {self, names});
        call(rt, ctx, 0x08B34888u, {word(rt, frame.at(0x100u))});
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            put(rt, pointers + offset, 0u);
            put(rt, sizes + offset, 0u);
        }

        u32 total = 0u;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            const u32 name = word(rt, names + offset);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), name});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0x80u) + i * 4u));
            if (word(rt, frame.at(0x40u)) != 0u) continue;
            const u32 size = (word(rt, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
            put(rt, sizes + offset, size);
            total = total + size + 0x80u;
        }

        if (total != 0u) {
            const u32 saved = call(rt, ctx, 0x08B2E0B0u);
            const u32 available = call(rt, ctx, 0x08B35418u);
            u32 reserve = 0u;
            if (total < available) {
                const u32 spare = (available - total) >> 1;
                if (spare != 0u) reserve = call(rt, ctx, guest::malloc, {spare});
            }
            for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
                const u32 name = word(rt, names + offset);
                if (name == 0u) break;
                if (s8_at(rt, name) == 0) continue;
                const u32 size = word(rt, sizes + offset);
                if (size != 0u) {
                    const u32 pointer = call(rt, ctx, 0x08B15490u, {size, 1u});
                    put(rt, pointers + offset, pointer);
                }
            }
            call(rt, ctx, guest::free, {reserve});
            call(rt, ctx, 0x08B2E0A4u, {saved});
        }

        u32 object = self;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u, object += 4u) {
            const u32 name = word(rt, names + offset);
            put(rt, object + 0x74u, 0u);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            const u32 size = word(rt, sizes + offset);
            if (size == 0u) continue;
            call(rt, ctx, 0x08B10170u, {frame.at(0xC0u), name, word(rt, pointers + offset), size, 1u});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0xC0u) + i * 4u));
            const u32 created = word(rt, frame.at(0x60u));
            put(rt, object + 0x74u, created);
            if (call(rt, ctx, 0x08AF6CE8u, {created}) == 0u) continue;
            call(rt, ctx, 0x08AF771Cu, {created, 0u});
            call(rt, ctx, 0x08AF7B0Cu, {created, 0xFFFFFFFFu});
        }
        lock = word(rt, frame.at(0x100u));
    }
    give(ctx, lock);  // v0 holds the unlock argument the tail call jumps through
    tail_call(ctx, 0x08B34B24u, {lock});
}

// a0 = this, a1 = four floats (w, x, y, z): fills a 4x4 matrix with the four rows from 0x08B4A6A0, adds 1 to the diagonal,
// zeros the upper-right terms and the bottom row's first three, stores it at this + 0x40 and passes it to
// 0x08B4E994(this, this + 0x40, this + 0x80 + this[+0x1C0] * 80). Returns the last call's v0.
void func_08AD17C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {31u, 0x4Cu}});
    put_float(rt, frame.at(0x50u), float_argument(ctx, 8));  // the caller's f20
    const u32 matrix = self + 0x40u;
    const float w = float_at(rt, source);
    const float x = float_at(rt, source + 4u);
    const float y = float_at(rt, source + 8u);
    const float z = float_at(rt, source + 0xCu);
    put_float(rt, frame.at(0x34u), x);
    put_float(rt, frame.at(0x38u), y);
    put_float(rt, frame.at(0x3Cu), z);
    put_float(rt, frame.at(0x00u), w);
    put_float(rt, frame.at(0x04u), x);
    put_float(rt, frame.at(0x08u), y);
    put_float(rt, frame.at(0x0Cu), z);
    put_float(rt, frame.at(0x10u), w);
    put_float(rt, frame.at(0x14u), x);
    put_float(rt, frame.at(0x18u), y);
    put_float(rt, frame.at(0x1Cu), z);
    put_float(rt, frame.at(0x20u), w);
    put_float(rt, frame.at(0x24u), x);
    put_float(rt, frame.at(0x28u), y);
    put_float(rt, frame.at(0x2Cu), z);
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x00u)}, {psp_mul(w, -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {psp_mul(float_at(rt, source + 4u), -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x20u)}, {psp_mul(float_at(rt, source + 8u), -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {psp_mul(float_at(rt, source + 0xCu), -2.0f)});
    const float m00 = float_at(rt, frame.at(0x00u)) + 1.0f;
    const float m11 = float_at(rt, frame.at(0x14u)) + 1.0f;
    const float m22 = float_at(rt, frame.at(0x28u)) + 1.0f;
    put_float(rt, matrix + 0x00u, m00);
    put_float(rt, matrix + 0x04u, float_at(rt, frame.at(0x04u)));
    put_float(rt, matrix + 0x08u, float_at(rt, frame.at(0x08u)));
    put_float(rt, matrix + 0x0Cu, 0.0f);
    put_float(rt, matrix + 0x10u, float_at(rt, frame.at(0x10u)));
    put_float(rt, matrix + 0x14u, m11);
    put_float(rt, matrix + 0x18u, float_at(rt, frame.at(0x18u)));
    put_float(rt, matrix + 0x1Cu, 0.0f);
    put_float(rt, matrix + 0x20u, float_at(rt, frame.at(0x20u)));
    put_float(rt, matrix + 0x24u, float_at(rt, frame.at(0x24u)));
    put_float(rt, matrix + 0x28u, m22);
    put_float(rt, matrix + 0x2Cu, 0.0f);
    put_float(rt, matrix + 0x30u, float_at(rt, frame.at(0x30u)));
    put_float(rt, matrix + 0x34u, float_at(rt, frame.at(0x34u)));
    put_float(rt, matrix + 0x38u, float_at(rt, frame.at(0x38u)));
    put_float(rt, matrix + 0x3Cu, 1.0f);
    put_float(rt, frame.at(0x00u), m00);
    put_float(rt, frame.at(0x14u), m11);
    put_float(rt, frame.at(0x28u), m22);
    put_float(rt, frame.at(0x3Cu), 1.0f);
    put(rt, frame.at(0x0Cu), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    const u32 index = word(rt, self + 0x1C0u);
    give(ctx, index * 64u);
    call(rt, ctx, 0x08B4E994u, {self, matrix, self + index * 80u + 0x80u});
}

// Looks up the entry at `index` in the 0x08D405FC table (word at +0x28 entries, base at +0x24, 0x58 bytes each);
// answers the entry when in range and bit 0 of its word +0xC is set, otherwise 0 (logging when `complain` is set).
void func_08AD9E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 complain = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D405FCu;
    const u32 last = word(rt, table + 0x28u) - 1u;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(last) >= static_cast<s32>(index)) {
        const u32 entry = word(rt, table + 0x24u) + index * 0x58u;
        if ((word(rt, entry + 0xCu) & 0x1u) != 0u) {
            give(ctx, entry);
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 0x2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u,
             {word(rt, 0x08CDFB44u), 0x08C90B68u, 0x6Cu, 0x08C90B74u, index, complain, argument(ctx, 6), argument(ctx, 7)});
    }
    give(ctx, 0u);
}

// a0..a3 and t0/t1: finds 0x08ADBE98(a0, a1, 0, a3); without one answers the pair at 0x08CB65D0. With one, optionally maps
// a2:a3 through 0x08ADCF48 (when t0), widens it with 0x08B6EE80, converts the object's word +0xC with 0x08B71CE0 and
// combines the pairs with 0x08B71720, answering that pair.
void func_08ADD1EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 transform = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08ADBE98u, {object, name, 0u, value_hi, transform, flags, callee_t2, callee_t3});
    if (found == 0u) {
        give_pair(ctx, word(rt, 0x08CB65D0u), word(rt, 0x08CB65D4u));
        give(ctx, word(rt, 0x08CB65D0u));
        return;
    }
    const u32 field = word(rt, found + 0xCu);
    u32 lo = value_lo;
    u32 hi = value_hi;
    if (transform != 0u) {
        const u32 mapped = call(rt, ctx, 0x08ADCF48u, {found, name, value_lo, value_hi, flags, transform, callee_t2, callee_t3});
        lo = mapped;
        hi = static_cast<u32>(static_cast<s32>(mapped) >> 31);
    }
    const u64 widened = call_wide(rt, ctx, 0x08B6EE80u, {lo, hi, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    const u64 converted = call_wide(rt, ctx, 0x08B71CE0u, {field, 0u, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    call_wide(rt, ctx, 0x08B71720u,
              {static_cast<u32>(widened), static_cast<u32>(widened >> 32), static_cast<u32>(converted), static_cast<u32>(converted >> 32),
               0u, 0u, callee_t2, callee_t3});
}

} // namespace st_08AD0C9C
} // namespace gt::game

GT_DECOMP(0x08AD0C9Cu, gt::game::st_08AD0C9C::func_08AD0C9C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD17C4u, gt::game::st_08AD0C9C::func_08AD17C4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9E74u, gt::game::st_08AD0C9C::func_08AD9E74, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD1ECu, gt::game::st_08AD0C9C::func_08ADD1EC, gt::ReturnKind::DoubleWord);
