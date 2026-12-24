// Structured rewrites of functions from 08C6A6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6A6C0_r430 {

using namespace gt::game::structured;

namespace {

// The character a stream node {vtable, -, cursor at +8, end at +0xC} is on: the byte at the cursor, or virtual 0x24 past the end.
static u32 peek_character_r430(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const u32 cursor = word(rt, node + 8u);
    if (cursor < word(rt, node + 0xCu)) return u8_at(rt, cursor);
    return call_virtual(rt, ctx, node, 0x24u, {node});
}

} // namespace

// Reads a bool from stream A {node, character} (B = end): as 0/1, or with format bit 0 by the item's two names (+0x1C false, +0x14
// true). *out gets the value, flags gets 4 on failure (name path also 2 at a boundary). Returns A's {node, character}.
void func_08C6A6C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0), stream_a = argument(ctx, 1), stream_b = argument(ctx, 2);
    const u32 format = argument(ctx, 3), flags = argument(ctx, 4), out = argument(ctx, 5);
    GuestFrame frame(ctx, 0x80u);
    const u32 format_flags = word(rt, format + 0xCu);
    u32 a_node = word(rt, stream_a);
    const u32 b_start = word(rt, stream_b);
    u32 a_value = word(rt, stream_a + 4u);
    u32 b_value = word(rt, stream_b + 4u);

    if ((format_flags & 1u) == 0u) {
        // Without the flag the value is parsed as a number: only 0 and 1 are valid.
        const u32 a_copy = frame.at(0x14u), b_copy = frame.at(0x0Cu), number = frame.at(0x00u);
        put(rt, a_copy + 4u, a_value);
        put(rt, number, 0xFFFFFFFFu);
        put(rt, a_copy, a_node);
        put(rt, a_copy + 4u, a_value);
        put(rt, b_copy + 4u, b_value);
        put(rt, b_copy, b_start);
        const u64 end = call_wide(rt, ctx, 0x08C699FCu, {context, a_copy, b_copy, format, flags, number});
        const u32 parsed = word(rt, number);
        if (parsed < 2u) {
            put8(rt, out, parsed != 0u);
        } else {
            put(rt, flags, word(rt, flags) | 4u);
        }
        give_pair(ctx, static_cast<u32>(end), static_cast<u32>(end >> 32));
        return;
    }

    // The item with the two names is cached per key in the holder at format + 0x6C.
    const u32 key = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u});
    const u32 entry = word(rt, word(rt, format + 0x6Cu) + 0xCu) + key * 4u;
    u32 item = word(rt, entry);
    if (item == 0u) {
        const u32 fresh = call(rt, ctx, 0x08B62344u, {0x68u});
        put(rt, fresh, 0x08CDBAD8u);
        put(rt, fresh + 4u, 0u);
        put(rt, fresh + 8u, 0u);
        put(rt, fresh + 0xCu, 0u);
        put8(rt, fresh + 0x10u, 0u);
        put(rt, fresh + 0x14u, 0u);
        put(rt, fresh + 0x18u, 0u);
        put(rt, fresh + 0x1Cu, 0u);
        put(rt, fresh + 0x20u, 0u);
        put8(rt, fresh + 0x24u, 0u);
        put8(rt, fresh + 0x25u, 0u);
        put8(rt, fresh + 0x64u, 0u);
        call(rt, ctx, 0x08C661C4u, {fresh, format + 0x6Cu});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, format + 0x6Cu), fresh, key});
        item = word(rt, entry);
    }

    // Fetch the current character of each stream; a node that has none left is dropped.
    u32 a_current = 0xFFFFFFFFu;
    u32 node = 0u;
    if (a_node != 0u) {
        node = a_node;
        if (a_value == 0xFFFFFFFFu) {
            a_value = peek_character_r430(rt, ctx, a_node);
            if (a_value == 0xFFFFFFFFu) node = 0u;
        }
        a_current = a_value;
    }
    u32 b_node = 0u;
    u32 b_current = 0xFFFFFFFFu;
    if (b_start != 0u) {
        b_node = b_start;
        if (b_value == 0xFFFFFFFFu) {
            b_value = peek_character_r430(rt, ctx, b_start);
            if (b_value == 0xFFFFFFFFu) b_node = 0u;
        }
        b_current = b_value;
    }

    bool boundary = false;
    bool check_lengths = false;
    u32 index = 0u;
    bool name_20 = true;  // the name at +0x1C (length +0x20) still matches
    bool name_18 = true;  // the name at +0x14 (length +0x18) still matches
    if ((a_current == 0xFFFFFFFFu) == (b_current == 0xFFFFFFFFu)) {
        if (word(rt, item + 0x20u) == 0u) {
            put8(rt, out, 0u);
        } else if (word(rt, item + 0x18u) != 0u) {
            put(rt, flags, word(rt, flags) | 4u);
        } else {
            put8(rt, out, 1u);
        }
        boundary = true;
    } else {
        while (true) {
            u32 character = 0xFFFFFFFFu;
            if (node != 0u) {
                if (a_value == 0xFFFFFFFFu) {
                    a_value = peek_character_r430(rt, ctx, node);
                    if (a_value == 0xFFFFFFFFu) {
                        node = 0u;
                    } else {
                        character = static_cast<u32>(static_cast<s32>(static_cast<s8>(a_value)));
                    }
                } else {
                    character = static_cast<u32>(static_cast<s32>(static_cast<s8>(a_value)));
                }
            }
            if (name_20) {
                if (index >= word(rt, item + 0x20u)) {
                    check_lengths = true;
                    break;
                }
                name_20 = s8_at(rt, word(rt, item + 0x1Cu) + index) == signed_of(character);
            }
            if (name_18) {
                if (index >= word(rt, item + 0x18u)) {
                    name_18 = true;
                    check_lengths = true;
                    break;
                }
                name_18 = s8_at(rt, word(rt, item + 0x14u) + index) == signed_of(character);
            }
            if (!name_20 && !name_18) {
                put(rt, flags, word(rt, flags) | 4u);
                break;
            }

            // Step stream A and look at what follows.
            u32 next = 0xFFFFFFFFu;
            if (node != 0u) {
                const u32 cursor = word(rt, node + 8u);
                if (cursor < word(rt, node + 0xCu)) {
                    put(rt, node + 8u, cursor + 1u);
                } else {
                    call_virtual(rt, ctx, node, 0x28u, {node});
                }
                next = peek_character_r430(rt, ctx, node);
                a_value = next;
                if (next == 0xFFFFFFFFu) node = 0u;
            }
            u32 b_next = 0xFFFFFFFFu;
            if (b_node != 0u) {
                if (b_value == 0xFFFFFFFFu) {
                    b_value = peek_character_r430(rt, ctx, b_node);
                    if (b_value == 0xFFFFFFFFu) b_node = 0u;
                }
                b_next = b_value;
            }
            if ((next == 0xFFFFFFFFu) == (b_next == 0xFFFFFFFFu)) boundary = true;
            index += 1u;
            if (boundary) {
                check_lengths = true;
                break;
            }
        }
    }
    if (check_lengths) {
        if (name_20 && word(rt, item + 0x20u) == index) {
            put8(rt, out, 0u);
        } else if (name_18 && word(rt, item + 0x18u) == index) {
            put8(rt, out, 1u);
        } else {
            put(rt, flags, word(rt, flags) | 4u);
        }
    }
    if (boundary) put(rt, flags, word(rt, flags) | 2u);
    give_pair(ctx, node, a_value);
}

// a0 = string rep pointer (length word at -0xC of its characters), a1 = position, a2 = message pointer: returns the
// position, or throws std::out_of_range (0x08B5AEDC) when the position is past the length.
void func_08C73530(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    const u32 message = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    if (word(rt, data - 0xCu) < position) {
        call(rt, ctx, 0x08B5AEDCu, {message});
        return;
    }
    give(ctx, position);
}

// Compares the string *a0 (length at -0xC) with the C string a1: memcmp of the shorter length, else the difference of the lengths.
void func_08C73E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0u), length);
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    put(rt, frame.at(4u), text_length);
    const u32 shorter = text_length < length ? text_length : length;
    const u32 answer = call(rt, ctx, guest::memcmp, {data, text, shorter});
    const u32 difference = length - text_length;
    give(ctx, answer == 0u ? difference : answer);
}

// Compares a2 characters from position a1 of the string *a0 (length at -0xC) with the string *a3 (lengths at -0xC); throws if a1 is past the end.
void func_08C73FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0x10u), count);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        return;
    }
    const u32 other = word(rt, argument(ctx, 3));
    const u32 rest = length - position;
    const u32 other_length = word(rt, other - 0xCu);
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0x10u), cut);
    put(rt, frame.at(0u), other_length);
    const u32 shorter = other_length < cut ? other_length : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, other, shorter});
    const u32 difference = cut - other_length;
    give(ctx, answer == 0u ? difference : answer);
}

// Compares a2 characters from position a1 of the string *a0 (length at -0xC) with the C string a3; throws if a1 is past the end.
void func_08C74110(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 text = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {31u, 0x34u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0x10u), count);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        return;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0x10u), cut);
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    put(rt, frame.at(0u), text_length);
    const u32 shorter = text_length < cut ? text_length : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, text, shorter});
    const u32 difference = cut - text_length;
    give(ctx, answer == 0u ? difference : answer);
}

// Compare member (a0 = string, a1 = position, a2 = count, a3 = other characters, t0 = their number): a position past the length
// throws 0x08B5AEDC; 0x08B36170 compares the smaller of the count and the other number, and a zero answer yields cut - number.
void func_08C741BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 number = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0u), count);
    put(rt, frame.at(4u), number);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        return;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0u), cut);
    const u32 compared = number < cut ? number : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, other, compared});
    const u32 difference = cut - number;
    give(ctx, answer == 0u ? difference : answer);
}

} // namespace st_08C6A6C0_r430
} // namespace gt::game

GT_DECOMP(0x08C6A6C0u, gt::game::st_08C6A6C0_r430::func_08C6A6C0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C73530u, gt::game::st_08C6A6C0_r430::func_08C73530, gt::ReturnKind::Word);
GT_DECOMP(0x08C73E84u, gt::game::st_08C6A6C0_r430::func_08C73E84, gt::ReturnKind::Word);
GT_DECOMP(0x08C73FE0u, gt::game::st_08C6A6C0_r430::func_08C73FE0, gt::ReturnKind::Word);
GT_DECOMP(0x08C74110u, gt::game::st_08C6A6C0_r430::func_08C74110, gt::ReturnKind::Word);
GT_DECOMP(0x08C741BCu, gt::game::st_08C6A6C0_r430::func_08C741BC, gt::ReturnKind::Word);
