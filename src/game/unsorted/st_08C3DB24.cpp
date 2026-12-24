// Structured rewrites of functions from 08C3DB24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3DB24 {

using namespace gt::game::structured;

// Releases a GUI object (a1): destroys it through 0x08AD6950 when it is non-null, then tail-calls the shared release 0x08B64654.
void func_08C3DB24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AD6950u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Fills count 8-byte pairs at destination with the pair pointed to by source; returns destination.
void func_08C3E19C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 4u);
    give(ctx, destination);
    if (count == 0u) return;
    u32 cursor = destination;
    for (u32 index = 0u; index != count; ++index) {
        put(rt, cursor, low);
        put(rt, cursor + 4u, high);
        cursor += 8u;
    }
    give(ctx, cursor);
}

// Prepares a copy (0x08C402FC), then builds each of the count 32-byte elements of the array at source+0 in place with 0x08AF7684.
void func_08C40554(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08C402FCu, {self, source, count});
    u32 array = word(rt, source);
    if (array == 0u) {
        give(ctx, 0u);
        return;
    }
    if (count == 0u) {
        give(ctx, array);
        return;
    }
    for (u32 index = 0u;;) {
        call(rt, ctx, 0x08AF7684u, {array + index * 32u, self});
        ++index;
        if (count == index) break;
        array = word(rt, source);
    }
}

// out[i] = 1.0f when a[i] < b[i] else 0.0f for the three float components (NaN compares false); leaves f0 = b[2] and v0 = out + 8.
void func_08C465EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    give(ctx, out + 8u);
    put_float(rt, out, float_at(rt, a) < float_at(rt, b) ? 1.0f : 0.0f);
    put_float(rt, out + 4u, float_at(rt, a + 4u) < float_at(rt, b + 4u) ? 1.0f : 0.0f);
    const float third = float_at(rt, b + 8u);
    give_float(ctx, third);
    put_float(rt, out + 8u, float_at(rt, a + 8u) < third ? 1.0f : 0.0f);
}

// Copies 16-bit elements from [first, end) to destination (skipping stores when destination is null); returns destination advanced by the count.
void func_08C46FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    u32 source = first;
    while (source != end) {
        if (destination != 0u) put16(rt, destination, u16_at(rt, source));
        source += 2u;
        destination += 2u;
    }
    give(ctx, destination);
}

// Fills [first, end) with the sign-extended halfword at source; v0 is first (or untouched when the range is empty).
void func_08C4AF08(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const s32 value = s16_at(rt, argument(ctx, 2));
    if (end == first) return;
    u32 cursor = first;
    do {
        put16(rt, cursor, static_cast<u32>(value));
        cursor += 2u;
    } while (end != cursor);
    give(ctx, cursor);
}

// Copies 16-bit elements from [first, end) to destination (skipping stores when destination is null); returns destination advanced by the count.
void func_08C4AF2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    u32 source = first;
    while (source != end) {
        if (destination != 0u) put16(rt, destination, u16_at(rt, source));
        source += 2u;
        destination += 2u;
    }
    give(ctx, destination);
}

// Initialises a GUI object (a0): calls 0x08B2B6A4, stores vtable 0x08CD7EB0 at its head, then tail-calls 0x08C4C964.
void func_08C4C9DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2B6A4u, {self});
        give(ctx, 0x08CD7EB0u);
        put(rt, self, 0x08CD7EB0u);
    }
    tail_call(ctx, 0x08C4C964u, {self});
}

// Decrements the counter at object+8; when it wraps to -1 tail-calls 0x08B64654(object).
void func_08C4CB9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 8u) - 1u;
    give(ctx, count);
    put(rt, object + 8u, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

// Stores a value byte (a1) into the typed value a0 according to its type tag; returns 1 when stored, 0 when no tag matched.
void func_08C4D2E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    const s32 signed_value = static_cast<s8>(value);
    const u32 tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9DDB0u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put_float(rt, data, static_cast<float>(value));
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08C4D18Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            call(rt, ctx, 0x08B71CE0u, {static_cast<u32>(signed_value)});
            u32 low = given(ctx);
            u32 high = given_high(ctx);
            if (signed_value < 0) {
                call(rt, ctx, 0x08B71328u, {low, high, 0u, 0x40700000u});
                low = given(ctx);
                high = given_high(ctx);
            }
            put(rt, data, low);
            put(rt, data + 4u, high);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC473Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC48B4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC45C4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put16(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC444Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put16(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC42D4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08B9E8D4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC415Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            put(rt, data + 4u, 0u);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC3FE4u)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put(rt, data, value);
            put(rt, data + 4u, 0u);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08B9CEBCu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, self) == call(rt, ctx, 0x08BC4A2Cu)) {
        const u32 data = word(rt, self + 4u);
        if (data != 0u) {
            put8(rt, data, value);
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

} // namespace st_08C3DB24
} // namespace gt::game

GT_DECOMP(0x08C3DB24u, gt::game::st_08C3DB24::func_08C3DB24, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E19Cu, gt::game::st_08C3DB24::func_08C3E19C, gt::ReturnKind::Word);
GT_DECOMP(0x08C40554u, gt::game::st_08C3DB24::func_08C40554, gt::ReturnKind::Word);
GT_DECOMP(0x08C465ECu, gt::game::st_08C3DB24::func_08C465EC, gt::ReturnKind::Word);
GT_DECOMP(0x08C46FA4u, gt::game::st_08C3DB24::func_08C46FA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C4AF08u, gt::game::st_08C3DB24::func_08C4AF08, gt::ReturnKind::Word);
GT_DECOMP(0x08C4AF2Cu, gt::game::st_08C3DB24::func_08C4AF2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C4C9DCu, gt::game::st_08C3DB24::func_08C4C9DC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4CB9Cu, gt::game::st_08C3DB24::func_08C4CB9C, gt::ReturnKind::Word);
GT_DECOMP(0x08C4D2E4u, gt::game::st_08C3DB24::func_08C4D2E4, gt::ReturnKind::Word);
