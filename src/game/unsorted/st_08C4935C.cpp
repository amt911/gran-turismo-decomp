// Structured rewrites of functions from 08C4935C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4935C {

using namespace gt::game::structured;

namespace {

static void put_wide_207(Runtime &rt, u32 address, u64 value) {
    put(rt, address, static_cast<u32>(value));
    put(rt, address + 4u, static_cast<u32>(value >> 32));
}

// The signed conversion 0x08B71CE0, with `bias` (the high word of a power of two, as a double) added through 0x08B71328 when the source is negative.
static u64 biased_double_207(Runtime &rt, AllegrexContext &ctx, s32 source, u32 bias) {
    u64 value = call_wide(rt, ctx, 0x08B71CE0u, {static_cast<u32>(source)});
    if (source < 0)
        value = call_wide(rt, ctx, 0x08B71328u, {static_cast<u32>(value), static_cast<u32>(value >> 32), 0u, bias});
    return value;
}

} // namespace

// Sifts `value` down from `hole` in the heap of `count` halfword indices at `first`, keyed by a float of each index's row.
// `comparer` is {column, table}. The hole goes to the bottom, then 0x08C4929C places the value going back up towards the start.
void func_08C4935C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 top = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value = static_cast<u32>(static_cast<s16>(argument(ctx, 3)));
    const u32 comparer = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const u32 column = word(rt, comparer);
    const u32 table = word(rt, comparer + 4u);
    u32 hole = top;
    u32 child = top * 2u + 2u;
    while (signed_of(child) < count) {
        u32 pick = child;
        const u32 right = u16_at(rt, first + child * 2u);
        const u32 left = u16_at(rt, first + (child - 1u) * 2u);
        u32 picked = right;
        const u32 rows = word(rt, table);
        const float right_key = float_at(rt, rows + static_cast<u32>(static_cast<s16>(right)) * 240u + column * 4u + 0x98u);
        const float left_key = float_at(rt, rows + static_cast<u32>(static_cast<s16>(left)) * 240u + column * 4u + 0x98u);
        if (right_key < left_key) {
            pick = child - 1u;
            picked = left;
        }
        put16(rt, first + hole * 2u, picked);
        hole = pick;
        child = pick * 2u + 2u;
    }
    u32 last_address = 0u;
    if (static_cast<u32>(count) == child) {
        child -= 1u;
        last_address = first + child * 2u;
        put16(rt, first + hole * 2u, u16_at(rt, last_address));
        hole = child;
    }
    put(rt, frame.at(0u), column);
    put(rt, frame.at(4u), table);
    give(ctx, last_address);
    call(rt, ctx, 0x08C4929Cu, {first, hole, top, value, frame.at(0u)});
}

// Heap sort of the halfword indices in [begin, end): the top goes to the end and 0x08C4935C sifts the displaced one into the smaller heap.
// The third argument points to the comparer {column, table}.
void func_08C49480(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    u32 end = argument(ctx, 1);
    const u32 comparer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const s32 span = signed_of(end - begin);
    const u32 column = word(rt, comparer);
    const u32 table = word(rt, comparer + 4u);
    if ((span >> 1) < 2) {
        give(ctx, 1u);
        return;
    }
    s32 bytes = span - 2;
    s32 count;
    do {
        const u32 top = u16_at(rt, begin);
        end -= 2u;
        const u32 value = static_cast<u32>(s16_at(rt, end));
        count = bytes >> 1;
        put(rt, frame.at(4u), table);
        put(rt, frame.at(0u), column);
        put16(rt, end, top);
        call(rt, ctx, 0x08C4935Cu, {begin, 0u, static_cast<u32>(count), value, frame.at(0u)});
        bytes -= 2;
    } while (count >= 2);
}

// Partial sort of halfword indices, smallest key first: makes a heap of [first, middle), lets each smaller element of [middle, last)
// replace its top, then sorts it with 0x08C49480. The fourth argument is the comparer {column, table}.
void func_08C49524(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 comparer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const s32 count = signed_of(middle - first) >> 1;
    const u32 column = word(rt, comparer);
    const u32 table = word(rt, comparer + 4u);
    put(rt, frame.at(0xCu), table);
    put(rt, frame.at(0x8u), column);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        u32 cursor = first + static_cast<u32>(parent) * 2u;
        for (s32 hole = parent; hole >= 0; --hole, cursor -= 2u) {
            const u32 value = static_cast<u32>(s16_at(rt, cursor));
            call(rt, ctx, 0x08C4935Cu, {first, static_cast<u32>(hole), static_cast<u32>(count), value, frame.at(0x8u)});
        }
    }
    for (u32 cursor = middle; cursor < last; cursor += 2u) {
        const s32 index = s16_at(rt, cursor);
        const s32 head = s16_at(rt, first);
        const u32 rows = word(rt, table);
        const float key = float_at(rt, rows + static_cast<u32>(index) * 240u + column * 4u + 0x98u);
        const float head_key = float_at(rt, rows + static_cast<u32>(head) * 240u + column * 4u + 0x98u);
        if (key < head_key) {
            const u32 value = static_cast<u32>(s16_at(rt, cursor));
            put(rt, frame.at(4u), table);
            put(rt, frame.at(0u), column);
            put16(rt, cursor, static_cast<u32>(head));
            call(rt, ctx, 0x08C4935Cu, {first, 0u, static_cast<u32>(count), value, frame.at(0u)});
        }
    }
    put(rt, frame.at(0x10u), column);
    put(rt, frame.at(0x14u), table);
    call(rt, ctx, 0x08C49480u, {first, middle, frame.at(0x10u)});
}

// Copies the 0x54-byte records of [first, last) to the destination (a null destination is skipped) and returns the destination's end.
void func_08C49E50(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (; source != last; source += 0x54u, destination += 0x54u) {
        if (destination == 0u) continue;
        for (u32 offset = 0u; offset < 0x50u; offset += 0x10u) {
            const u32 word0 = word(rt, source + offset);
            const u32 word1 = word(rt, source + offset + 4u);
            const u32 word2 = word(rt, source + offset + 8u);
            const u32 word3 = word(rt, source + offset + 0xCu);
            put(rt, destination + offset, word0);
            put(rt, destination + offset + 4u, word1);
            put(rt, destination + offset + 8u, word2);
            put(rt, destination + offset + 0xCu, word3);
        }
        put(rt, destination + 0x50u, word(rt, source + 0x50u));
    }
    give(ctx, destination);
}

// Copies the 6-byte records (three halfwords) of [first, last) to the destination (a null destination is skipped) and returns its end.
void func_08C49F24(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (; source != last; source += 6u, destination += 6u) {
        if (destination == 0u) continue;
        const u32 x = u16_at(rt, source);
        const u32 y = u16_at(rt, source + 2u);
        const u32 z = u16_at(rt, source + 4u);
        put16(rt, destination, x);
        put16(rt, destination + 2u, y);
        put16(rt, destination + 4u, z);
    }
    give(ctx, destination);
}

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end}: moves them to a new block and frees the old one.
// A negative count goes to the length error 0x08B5ADDC.
void func_08C4A4AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 source = vector;
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 0) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        // Should the error return, the original reads on through whatever it left in the argument registers.
        source = argument(ctx, 0);
        count = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, source + 8u);
    const u32 begin = word(rt, source);
    if (!(static_cast<u32>(signed_of(capacity_end - begin) >> 1) < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, source + 4u);
    const s32 size = signed_of(end - begin) >> 1;
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) call(rt, ctx, guest::free, {old_block});
    const u32 new_end = block + static_cast<u32>(size) * 2u;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, new_end);
}

// Copies the 0x18-byte records of [first, last) to the destination (a null destination is skipped) and returns its end.
void func_08C4AD94(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (; source != last; source += 0x18u, destination += 0x18u) {
        if (destination == 0u) continue;
        const u32 word0 = word(rt, source);
        const u32 word1 = word(rt, source + 4u);
        const u32 word2 = word(rt, source + 8u);
        const u32 word3 = word(rt, source + 0xCu);
        const u32 word4 = word(rt, source + 0x10u);
        const u32 word5 = word(rt, source + 0x14u);
        put(rt, destination, word0);
        put(rt, destination + 4u, word1);
        put(rt, destination + 8u, word2);
        put(rt, destination + 0xCu, word3);
        put(rt, destination + 0x10u, word4);
        put(rt, destination + 0x14u, word5);
    }
    give(ctx, destination);
}

// Converts a typed value {type token, payload pointer} to the 64-bit number stored at `out`, matching the token against each type.
// Returns 1 when converted, 0 for an unknown type (or an empty payload that no later type takes).
void func_08C4DF20(Runtime &rt, AllegrexContext &ctx) {
    const u32 descriptor = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08B9DDB0u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            const GuestResult converted = call_full(rt, ctx, 0x08B70F28u, {}, {float_at(rt, payload)});
            put(rt, out, converted.v0);
            put(rt, out + 4u, converted.v1);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08C4D18Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(rt, payload + 4u);
            const u32 low = word(rt, payload);
            put(rt, out + 4u, high);
            put(rt, out, low);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC473Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, call_wide(rt, ctx, 0x08B71CE0u, {static_cast<u32>(s8_at(rt, payload))}));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC48B4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, biased_double_207(rt, ctx, s8_at(rt, payload), 0x40700000u));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC45C4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, call_wide(rt, ctx, 0x08B71CE0u, {static_cast<u32>(s16_at(rt, payload))}));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC444Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, biased_double_207(rt, ctx, s16_at(rt, payload), 0x40F00000u));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC42D4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, call_wide(rt, ctx, 0x08B71CE0u, {word(rt, payload)}));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08B9E8D4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, biased_double_207(rt, ctx, s32_at(rt, payload), 0x41F00000u));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC415Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(rt, payload + 4u);
            const u32 low = word(rt, payload);
            put_wide_207(rt, out, call_wide(rt, ctx, 0x08B6EE80u, {low, high}));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC3FE4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            const u32 low = word(rt, payload);
            const u32 high = word(rt, payload + 4u);
            // 0x08B6EE4C orders the 64-bit value against zero: a positive answer means it converts directly.
            if (signed_of(call(rt, ctx, 0x08B6EE4Cu, {low, high, 0u, 0u})) > 0) {
                put_wide_207(rt, out, call_wide(rt, ctx, 0x08B6EE80u, {low, high, high << 31}));
            } else {
                // Otherwise half of it (the lost bit kept) is converted and doubled.
                const u32 half_low = (low & 1u) | (high << 31) | (low >> 1);
                const u64 half = call_wide(rt, ctx, 0x08B6EE80u, {half_low, high >> 1, high << 31});
                const u32 half_first = static_cast<u32>(half);
                const u32 half_second = static_cast<u32>(half >> 32);
                put_wide_207(rt, out, call_wide(rt, ctx, 0x08B71328u, {half_first, half_second, half_first, half_second}));
            }
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08B9CEBCu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, biased_double_207(rt, ctx, s8_at(rt, payload), 0x40700000u));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC4A2Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put_wide_207(rt, out, call_wide(rt, ctx, 0x08B71CE0u, {static_cast<u32>(s8_at(rt, payload))}));
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Converts a typed value {type token, payload pointer} to the boolean byte stored at `out` (one type stores its raw byte).
// Returns 1 when a type matched, 0 otherwise.
void func_08C4E448(Runtime &rt, AllegrexContext &ctx) {
    const u32 descriptor = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08B9DDB0u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, float_at(rt, payload) == 0.0f ? 0u : 1u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08C4D18Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(rt, payload + 4u);
            const u32 low = word(rt, payload);
            const u32 differs = call(rt, ctx, 0x08B71A08u, {low, high, 0u, 0u});
            put8(rt, out, differs != 0u ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC473Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, s8_at(rt, payload) != 0 ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC48B4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, u8_at(rt, payload) != 0u ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC45C4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, s16_at(rt, payload) != 0 ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC444Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, u16_at(rt, payload) != 0u ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC42D4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, word(rt, payload) != 0u ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08B9E8D4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, word(rt, payload) != 0u ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC415Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(rt, payload + 4u);
            const u32 low = word(rt, payload);
            put8(rt, out, (low | high) != 0u ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC3FE4u)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            const u32 high = word(rt, payload + 4u);
            const u32 low = word(rt, payload);
            put8(rt, out, (low | high) != 0u ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08B9CEBCu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, u8_at(rt, payload));
            give(ctx, 1u);
            return;
        }
    }
    token = word(rt, descriptor);
    if (token == call(rt, ctx, 0x08BC4A2Cu)) {
        const u32 payload = word(rt, descriptor + 4u);
        if (payload != 0u) {
            put8(rt, out, s8_at(rt, payload) != 0 ? 1u : 0u);
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Checked cast of a handle: returns the held object's address + 8 when its type (virtual +8, or a default when empty) is the static at 0x08D77380,
// else 0. Both statics are built on first use under their guards.
void func_08C4E6B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (handle == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 held = word(rt, handle);
    u32 type;
    if (held != 0u) {
        type = call_virtual(rt, ctx, held, 8u, {held});
    } else {
        type = 0x08D75878u;
        if (s8_at(rt, 0x08D75290u) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D75290u}) != 0u) {
            put(rt, 0x08D75878u + 4u, 0u);
            put(rt, 0x08D75878u + 8u, 0u);
            put(rt, 0x08D75878u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D75290u});
        }
    }
    if (s8_at(rt, 0x08D77378u) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D77378u}) != 0u) {
        put(rt, 0x08D77380u + 8u, 0u);
        put(rt, 0x08D77380u + 4u, 0u);
        put(rt, 0x08D77380u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D77378u});
    }
    if (type != 0x08D77380u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, handle) + 8u);
}

// lower_bound in a tree keyed by strings (length at data - 0xC): `map` has its header node at +4 and the root at +8, `key` points to the string.
// Returns the first node not less than the key, or the header.
void func_08C4EF88(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, map + 8u);
    u32 bound = map + 4u;
    if (node != 0u) {
        const u32 text = word(rt, key);
        do {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 length = word(rt, text - 0xCu);
            const u32 shorter = length < node_length ? length : node_length;
            s32 order = signed_of(node_length - length);
            const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), text, shorter}));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                bound = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    give(ctx, bound);
}

} // namespace st_08C4935C
} // namespace gt::game

GT_DECOMP(0x08C4935Cu, gt::game::st_08C4935C::func_08C4935C, gt::ReturnKind::Word);
GT_DECOMP(0x08C49480u, gt::game::st_08C4935C::func_08C49480, gt::ReturnKind::Word);
GT_DECOMP(0x08C49524u, gt::game::st_08C4935C::func_08C49524, gt::ReturnKind::Word);
GT_DECOMP(0x08C49E50u, gt::game::st_08C4935C::func_08C49E50, gt::ReturnKind::Word);
GT_DECOMP(0x08C49F24u, gt::game::st_08C4935C::func_08C49F24, gt::ReturnKind::Word);
GT_DECOMP(0x08C4A4ACu, gt::game::st_08C4935C::func_08C4A4AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4AD94u, gt::game::st_08C4935C::func_08C4AD94, gt::ReturnKind::Word);
GT_DECOMP(0x08C4DF20u, gt::game::st_08C4935C::func_08C4DF20, gt::ReturnKind::Word);
GT_DECOMP(0x08C4E448u, gt::game::st_08C4935C::func_08C4E448, gt::ReturnKind::Word);
GT_DECOMP(0x08C4E6B0u, gt::game::st_08C4935C::func_08C4E6B0, gt::ReturnKind::Word);
GT_DECOMP(0x08C4EF88u, gt::game::st_08C4935C::func_08C4EF88, gt::ReturnKind::Word);
