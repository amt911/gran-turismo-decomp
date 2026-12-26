// Structured rewrites of functions from 08C3DB24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases a GUI object (a1): destroys it through 0x08AD6950 when it is non-null, then tail-calls the shared release 0x08B64654.
GT_FUNCTION(0x08C3DB24u, func_08C3DB24, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08AD6950(game, object);
    }
    func_08B64654(game, object);
}

// Fills count 8-byte pairs at destination with the pair pointed to by source; returns destination.
GT_FUNCTION(0x08C3E19Cu, func_08C3E19C, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    const u32 low = word(game, source);
    const u32 high = word(game, source + 4u);
    if (count == 0u) return;
    u32 cursor = destination;
    for (u32 index = 0u; index != count; ++index) {
        put(game, cursor, low);
        put(game, cursor + 4u, high);
        cursor += 8u;
    }
}

// Prepares a copy (0x08C402FC), then builds each of the count 32-byte elements of the array at source+0 in place with 0x08AF7684.
GT_FUNCTION(0x08C40554u, func_08C40554, Void, (Game &game, u32 self, u32 source, u32 count)) {
    Frame frame(game, 0x20u);
    func_08C402FC(game, self, source);
    u32 array = word(game, source);
    if (array == 0u) {
        return;
    }
    if (count == 0u) {
        return;
    }
    for (u32 index = 0u;;) {
        func_08AF7684(game, array + index * 32u, self);
        ++index;
        if (count == index) break;
        array = word(game, source);
    }
}

// out[i] = 1.0f when a[i] < b[i] else 0.0f for the three float components (NaN compares false); leaves f0 = b[2] and v0 = out + 8.
GT_FUNCTION(0x08C465ECu, func_08C465EC, Void, (Game &game, u32 out, u32 a, u32 b)) {
    put_float(game, out, float_at(game, a) < float_at(game, b) ? 1.0f : 0.0f);
    put_float(game, out + 4u, float_at(game, a + 4u) < float_at(game, b + 4u) ? 1.0f : 0.0f);
    const float third = float_at(game, b + 8u);
    put_float(game, out + 8u, float_at(game, a + 8u) < third ? 1.0f : 0.0f);
}

// Copies 16-bit elements from [first, end) to destination (skipping stores when destination is null); returns destination advanced by the count.
GT_FUNCTION(0x08C46FA4u, func_08C46FA4, Word, (Game &game, u32 first, u32 end, u32 destination)) {
    u32 source = first;
    while (source != end) {
        if (destination != 0u) put16(game, destination, u16_at(game, source));
        source += 2u;
        destination += 2u;
    }
    return destination;
}

// Fills [first, end) with the sign-extended halfword at source; v0 is first (or untouched when the range is empty).
GT_FUNCTION(0x08C4AF08u, func_08C4AF08, Void, (Game &game, u32 first, u32 end, u32 a2)) {
    const s32 value = s16_at(game, a2);
    if (end == first) return;
    u32 cursor = first;
    do {
        put16(game, cursor, static_cast<u32>(value));
        cursor += 2u;
    } while (end != cursor);
}

// Copies 16-bit elements from [first, end) to destination (skipping stores when destination is null); returns destination advanced by the count.
GT_FUNCTION(0x08C4AF2Cu, func_08C4AF2C, Void, (Game &game, u32 first, u32 end, u32 destination)) {
    u32 source = first;
    while (source != end) {
        if (destination != 0u) put16(game, destination, u16_at(game, source));
        source += 2u;
        destination += 2u;
    }
}

// Initialises a GUI object (a0): calls 0x08B2B6A4, stores vtable 0x08CD7EB0 at its head, then tail-calls 0x08C4C964.
GT_FUNCTION(0x08C4C9DCu, func_08C4C9DC, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        func_08B2B6A4(game, self, a1, a2, a3);
        put(game, self, 0x08CD7EB0u);
    }
    func_08C4C964(game, self);
}

// Decrements the counter at object+8; when it wraps to -1 tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C4CB9Cu, func_08C4CB9C, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 8u) - 1u;
    put(game, object + 8u, count);
    if (count == 0xFFFFFFFFu) func_08B64654(game, object);
}

// Stores a value byte (a1) into the typed value a0 according to its type tag; returns 1 when stored, 0 when no tag matched.
GT_FUNCTION(0x08C4D2E4u, func_08C4D2E4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 value = a1 & 0xFFu;
    const s32 signed_value = static_cast<s8>(value);
    const u32 tag = word(game, self);
    if (tag == static_cast<u32>(func_08B9DDB0(game))) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put_float(game, data, static_cast<float>(value));
            return 1u;
        }
    }
    if (word(game, self) == func_08C4D18C(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            const u64 both = func_08B71CE0(game, static_cast<u32>(signed_value));
            u32 low = static_cast<u32>(both);
            u32 high = static_cast<u32>(both >> 32);
            if (signed_value < 0) {
                const u64 both_2 = func_08B71328(game, low, high, 0u, 0x40700000u);
                low = static_cast<u32>(both_2);
                high = static_cast<u32>(both_2 >> 32);
            }
            put(game, data, low);
            put(game, data + 4u, high);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC473C(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC48B4(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC45C4(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put16(game, data, value);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC444C(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put16(game, data, value);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC42D4(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put(game, data, value);
            return 1u;
        }
    }
    if (word(game, self) == static_cast<u32>(func_08B9E8D4(game))) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put(game, data, value);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC415C(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put(game, data, value);
            put(game, data + 4u, 0u);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC3FE4(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put(game, data, value);
            put(game, data + 4u, 0u);
            return 1u;
        }
    }
    if (word(game, self) == static_cast<u32>(func_08B9CEBC(game))) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    if (word(game, self) == func_08BC4A2C(game)) {
        const u32 data = word(game, self + 4u);
        if (data != 0u) {
            put8(game, data, value);
            return 1u;
        }
    }
    return 0u;
}

} // namespace gt::game
