// Structured rewrites of functions from 08C6A6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6A6C0_r2071 {

using namespace gt::game::structured;

namespace {

static u32 peek_character_r2071(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const u32 cursor = word(rt, node + 8u);
    if (cursor < word(rt, node + 0xCu)) return u8_at(rt, cursor);
    return call_virtual(rt, ctx, node, 0x24u, {node});
}

} // namespace

// a0 = string rep pointer (length word at -0xC of its characters), a1 = position, a2 = message pointer: returns the
// position, or throws std::out_of_range (0x08B5AEDC) when the position is past the length.
void func_08C73530(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    const u32 message = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    if (word(rt, data - 0xCu) < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {message});
        call(rt, ctx, 0x08C73564u);  // no epilogue: falls into the next function
        frame.release();             // and sp stays lowered
        return;
    }
    give(ctx, position);
}

// a0 = string object (data pointer at +0), a1 = position, a2 = count, a3 = helper argument: returns 0 when
// 0x3FFFFFFC - (length - position) is not below count, else calls the length-error helper 0x08B5ADDC(a3) (v0 = a3).
void func_08C73EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    const u32 remaining = length - argument(ctx, 1);
    const bool too_long = 0x3FFFFFFCu - remaining < argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    give(ctx, 0u);
    if (too_long) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5ADDCu, {argument(ctx, 3)});
        call(rt, ctx, 0x08C73F3Cu);  // no epilogue: falls into the next function
        frame.release();            // and sp stays lowered
    }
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
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw
        call(rt, ctx, 0x08C74068u);                 // no epilogue: falls into the next function
        frame.release();                            // and sp stays lowered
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

// Compares a substring of the string a0 points to (offset a1, at most a2 bytes) with one of the string a3 points to
// (offset t0, at most t1 bytes): memcmp (0x08B36170) of the common part, else the difference of the two lengths.
// An offset past the end calls 0x08B5AEDC with the text at 0x08CB5830.
void func_08C74068(Runtime &rt, AllegrexContext &ctx) {
    const u32 left_offset = argument(ctx, 1);
    const u32 left_limit = argument(ctx, 2);
    const u32 right_offset = argument(ctx, 4);
    const u32 right_limit = argument(ctx, 5);
    const u32 left = word(rt, argument(ctx, 0));
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    put(rt, frame.at(0x0u), left_limit);
    put(rt, frame.at(0x4u), right_limit);
    const u32 left_length = word(rt, left - 0xCu);
    if (left_length < left_offset) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});
        call(rt, ctx, 0x08C74110u);  // no epilogue: falls into the next function
        frame.release();            // and sp stays lowered
        return;
    }
    const u32 right = word(rt, argument(ctx, 3));
    const u32 right_length = word(rt, right - 0xCu);
    if (right_length < right_offset) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});
        call(rt, ctx, 0x08C74110u);  // no epilogue: falls into the next function
        frame.release();            // and sp stays lowered
        return;
    }
    const u32 left_room = left_length - left_offset;
    const u32 right_room = right_length - right_offset;
    const u32 left_count = left_limit < left_room ? left_limit : left_room;
    const u32 right_count = right_limit < right_room ? right_limit : right_room;
    put(rt, frame.at(0x0u), left_count);
    put(rt, frame.at(0x4u), right_count);
    const u32 common = right_count < left_count ? right_count : left_count;
    const u32 order = call(rt, ctx, 0x08B36170u, {left + left_offset, right + right_offset, common});
    give(ctx, order != 0u ? order : left_count - right_count);
}

} // namespace st_08C6A6C0_r2071
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6A6C0_r2071;

// Reads a bool from stream A {node, character} (B = end): as 0/1, or with format bit 0 by the item's two names (+0x1C false, +0x14
// true). *out gets the value, flags gets 4 on failure (name path also 2 at a boundary). Returns A's {node, character}.
GT_FUNCTION(0x08C6A6C0u, func_08C6A6C0, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 format, u32 a4, u32 a5)) {
    const u32 context = a0, stream_a = a1, stream_b = a2;
    Frame frame(game, 0x80u);
    // The flag word pointer, the output pointer, b's node and the second name's state live in the frame and are read back from it.
    const auto flags = [&] { return word(game, frame.at(0x38u)); };
    const auto out = [&] { return word(game, frame.at(0x3Cu)); };
    const auto b_node = [&] { return word(game, frame.at(0x30u)); };
    const auto name_18 = [&] { return word(game, frame.at(0x34u)) != 0u; };
    const u32 format_flags = word(game, format + 0xCu);
    u32 a_node = word(game, stream_a);
    const u32 b_start = word(game, stream_b);
    u32 a_value = word(game, stream_a + 4u);
    u32 b_value = word(game, stream_b + 4u);
    put(game, frame.at(0x3Cu), a5);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x38u), a4);

    if ((format_flags & 1u) == 0u) {
        // Without the flag the value is parsed as a number: only 0 and 1 are valid.
        const u32 a_copy = frame.at(0x14u), b_copy = frame.at(0x0Cu), number = frame.at(0x00u);
        put(game, a_copy + 4u, a_value);
        put(game, number, 0xFFFFFFFFu);
        put(game, a_copy, a_node);
        put(game, a_copy + 4u, a_value);
        put(game, b_copy + 4u, b_value);
        put(game, b_copy, b_start);
        const u64 end = func_08C699FC(game, context, a_copy, b_copy, format, flags(), number);
        const u32 parsed = word(game, number);
        if (parsed < 2u) {
            put8(game, out(), parsed != 0u);
        } else {
            put(game, flags(), word(game, flags()) | 4u);
        }
        return pair(static_cast<u32>(end), static_cast<u32>(end >> 32));
    }

    // The item with the two names is cached per key in the holder at format + 0x6C.
    const u32 key = func_08B5C2B0(game, 0x08D77484u);
    const u32 entry = word(game, word(game, format + 0x6Cu) + 0xCu) + key * 4u;
    u32 item = word(game, entry);
    if (item == 0u) {
        const u32 fresh = func_08B62344(game, 0x68u);
        put(game, fresh, 0x08CDBAD8u);
        put(game, fresh + 4u, 0u);
        put(game, fresh + 8u, 0u);
        put(game, fresh + 0xCu, 0u);
        put8(game, fresh + 0x10u, 0u);
        put(game, fresh + 0x14u, 0u);
        put(game, fresh + 0x18u, 0u);
        put(game, fresh + 0x1Cu, 0u);
        put(game, fresh + 0x20u, 0u);
        put8(game, fresh + 0x24u, 0u);
        put8(game, fresh + 0x25u, 0u);
        put8(game, fresh + 0x64u, 0u);
        func_08C661C4(game, fresh, format + 0x6Cu);
        func_08B5C2F8(game, word(game, format + 0x6Cu), fresh, key);
        item = word(game, entry);
    }

    // Fetch the current character of each stream; a node that has none left is dropped.
    u32 a_current = 0xFFFFFFFFu;
    u32 node = 0u;
    if (a_node != 0u) {
        node = a_node;
        if (a_value == 0xFFFFFFFFu) {
            a_value = peek_character_r2071(game.rt, game.ctx, a_node);
            if (a_value == 0xFFFFFFFFu) node = 0u;
        }
        a_current = a_value;
    }
    put(game, frame.at(0x30u), 0u);
    u32 b_current = 0xFFFFFFFFu;
    if (b_start != 0u) {
        put(game, frame.at(0x30u), b_start);
        if (b_value == 0xFFFFFFFFu) {
            b_value = peek_character_r2071(game.rt, game.ctx, b_start);
            if (b_value == 0xFFFFFFFFu) put(game, frame.at(0x30u), 0u);
        }
        b_current = b_value;
    }

    bool boundary = false;
    bool check_lengths = false;
    u32 index = 0u;
    bool name_20 = true;  // the name at +0x1C (length +0x20) still matches
    put(game, frame.at(0x34u), 1u);  // the name at +0x14 (length +0x18) still matches
    if ((a_current == 0xFFFFFFFFu) == (b_current == 0xFFFFFFFFu)) {
        if (word(game, item + 0x20u) == 0u) {
            put8(game, out(), 0u);
        } else if (word(game, item + 0x18u) != 0u) {
            put(game, flags(), word(game, flags()) | 4u);
        } else {
            put8(game, out(), 1u);
        }
        boundary = true;
    } else {
        while (true) {
            u32 character = 0xFFFFFFFFu;
            if (node != 0u) {
                if (a_value == 0xFFFFFFFFu) {
                    a_value = peek_character_r2071(game.rt, game.ctx, node);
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
                if (index >= word(game, item + 0x20u)) {
                    check_lengths = true;
                    break;
                }
                name_20 = s8_at(game, word(game, item + 0x1Cu) + index) == signed_of(character);
            }
            if (name_18()) {
                if (index >= word(game, item + 0x18u)) {
                    put(game, frame.at(0x34u), 1u);
                    check_lengths = true;
                    break;
                }
                put(game, frame.at(0x34u), s8_at(game, word(game, item + 0x14u) + index) == signed_of(character) ? 1u : 0u);
            }
            if (!name_20 && !name_18()) {
                put(game, flags(), word(game, flags()) | 4u);
                break;
            }

            // Step stream A and look at what follows.
            u32 next = 0xFFFFFFFFu;
            if (node != 0u) {
                const u32 cursor = word(game, node + 8u);
                if (cursor < word(game, node + 0xCu)) {
                    put(game, node + 8u, cursor + 1u);
                } else {
                    call_virtual(game, node, 0x28u, {node});
                }
                next = peek_character_r2071(game.rt, game.ctx, node);
                a_value = next;
                if (next == 0xFFFFFFFFu) node = 0u;
            }
            u32 b_next = 0xFFFFFFFFu;
            if (b_node() != 0u) {
                if (b_value == 0xFFFFFFFFu) {
                    b_value = peek_character_r2071(game.rt, game.ctx, b_node());
                    if (b_value == 0xFFFFFFFFu) put(game, frame.at(0x30u), 0u);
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
        if (name_20 && word(game, item + 0x20u) == index) {
            put8(game, out(), 0u);
        } else if (name_18() && word(game, item + 0x18u) == index) {
            put8(game, out(), 1u);
        } else {
            put(game, flags(), word(game, flags()) | 4u);
        }
    }
    if (boundary) put(game, flags(), word(game, flags()) | 2u);
    return pair(node, a_value);
}

// Compares the string *a0 (length at -0xC) with the C string a1: memcmp of the shorter length, else the difference of the lengths.
GT_FUNCTION(0x08C73E84u, func_08C73E84, Word, (Game &game, u32 a0, u32 text)) {
    Frame frame(game, 0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 data = word(game, a0);
    const u32 length = word(game, data - 0xCu);
    put(game, frame.at(0u), length);
    const u32 text_length = gt_libc_strlen(game, text);
    put(game, frame.at(4u), text_length);
    const u32 shorter = word(game, frame.at(text_length < length ? 4u : 0u));  // read back after strlen
    const u32 answer = gt_libc_memcmp(game, data, text, shorter);
    const u32 difference = length - text_length;
    return answer == 0u ? difference : answer;
}

} // namespace gt::game

GT_DECOMP(0x08C73530u, gt::game::st_08C6A6C0_r2071::func_08C73530, gt::ReturnKind::Word);
GT_DECOMP(0x08C73EFCu, gt::game::st_08C6A6C0_r2071::func_08C73EFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C73FE0u, gt::game::st_08C6A6C0_r2071::func_08C73FE0, gt::ReturnKind::Word);
GT_DECOMP(0x08C74068u, gt::game::st_08C6A6C0_r2071::func_08C74068, gt::ReturnKind::Word);
