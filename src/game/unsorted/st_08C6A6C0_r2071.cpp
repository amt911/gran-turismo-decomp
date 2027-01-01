// Structured rewrites of functions from 08C6A6C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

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
        call(rt, ctx, 0x08B5AEDCu, {text_08CB5830});  // the out-of-range throw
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

} // namespace st_08C6A6C0_r2071
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6A6C0_r2071;

// Reads a bool from stream A {node, character} (B = end): as 0/1, or with format bit 0 by the item's two names (+0x1C false, +0x14
// true). *out gets the value, flags gets 4 on failure (name path also 2 at a boundary). Returns A's {node, character}.
GT_FUNCTION(0x08C6A6C0u, NumGet_do_get_bool, DoubleWord, (Game &game, Ptr<Object_08C59B3C> value, Ptr<Object_08C6A6C0_1> begin_iterator, Ptr<Object_08C6A6C0_2> end_iterator, Ptr<Object_08C699FC_3> format, u32 state_flags, u32 bool_output)) {
    const Ptr<Object_08C59B3C> context = value;
    const Ptr<Object_08C6A6C0_1> stream_a = begin_iterator;
    const Ptr<Object_08C6A6C0_2> stream_b = end_iterator;
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    GT_LOCAL(u32, local_40, 0x40u);
    GT_LOCAL(u32, local_44, 0x44u);
    // The flag word pointer, the output pointer, b's node and the second name's state live in the frame and are read back from it.
    const auto flags = [&] { return static_cast<u32>(local_38); };
    const auto out = [&] { return static_cast<u32>(local_3C); };
    const auto b_node = [&] { return static_cast<u32>(local_30); };
    const auto name_18 = [&] { return local_34 != 0u; };
    const u32 format_flags = format->format_flags;
    Ptr<Object_08C6A6C0_a_node> a_node = stream_a->f0;
    const u32 b_start = stream_b->b_start;
    u32 a_value = stream_a->a_value;
    u32 b_value = stream_b->b_value;
    local_3C = bool_output;
    local_40 = 0u;
    local_44 = 0u;
    local_38 = state_flags;

    if ((format_flags & 1u) == 0u) {
        // Without the flag the value is parsed as a number: only 0 and 1 are valid.
        const u32 a_copy = frame.at(0x14u);
        const u32 b_copy = frame.at(0x0Cu);
        const u32 number = frame.at(0x00u);
        put(game, a_copy + 4u, a_value);
        put(game, number, 0xFFFFFFFFu);
        put(game, a_copy, a_node);
        put(game, a_copy + 4u, a_value);
        put(game, b_copy + 4u, b_value);
        put(game, b_copy, b_start);
        const u64 end = extract_long(game, context, a_copy, b_copy, format, flags(), number);
        const u32 parsed = word(game, number);
        if (parsed < 2u) {
            put8(game, out(), parsed != 0u);
        } else {
            put(game, flags(), word(game, flags()) | 4u);
        }
        return pair(static_cast<u32>(end), static_cast<u32>(end >> 32));
    }

    // The item with the two names is cached per key in the holder at format + 0x6C.
    const u32 key = LocaleId_index_of(game, &g_number_format_facet);
    const Ptr<Object_08C699FC_cache_slot> entry = format->cache_table->fC + key * 4u;
    Ptr<Object_08C699FC_cache> item = entry->cache;
    if (item == 0u) {
        const Ptr<Object_08C595BC> fresh = operator_new(game, 0x68u);
        fresh->method_table = methods_08CDBAD8;
        fresh->f4 = 0u;
        fresh->f8 = 0u;
        fresh->fC = 0u;
        fresh->f10 = 0u;
        fresh->f14 = 0u;
        fresh->f18 = 0u;
        fresh->f1C = 0u;
        fresh->f20 = 0u;
        fresh->f24 = 0u;
        fresh->f25 = 0u;
        fresh->owns_buffers = 0u;
        {
            const OnException unfinished([&] { delete_unfinished(game, fresh); });
            func_08C661C4(game, fresh, format + 0x6Cu);
        }
        install_slot_entry(game, pointer_cast<Object_08B5C2F8>(format->cache_table), pointer_cast<Object_08B5C2F8_1>(fresh), key);
        item = entry->cache;
    }

    // Fetch the current character of each stream; a node that has none left is dropped.
    u32 a_current = 0xFFFFFFFFu;
    Ptr<Object_08C6A6C0_a_node> node = 0u;
    if (a_node != 0u) {
        node = a_node;
        if (a_value == 0xFFFFFFFFu) {
            a_value = peek_character_r2071(game.rt, game.ctx, a_node);
            if (a_value == 0xFFFFFFFFu) node = 0u;
        }
        a_current = a_value;
    }
    local_30 = 0u;
    u32 b_current = 0xFFFFFFFFu;
    if (b_start != 0u) {
        local_30 = b_start;
        if (b_value == 0xFFFFFFFFu) {
            b_value = peek_character_r2071(game.rt, game.ctx, b_start);
            if (b_value == 0xFFFFFFFFu) local_30 = 0u;
        }
        b_current = b_value;
    }

    bool boundary = false;
    bool check_lengths = false;
    u32 index = 0u;
    bool name_20 = true;  // the name at +0x1C (length +0x20) still matches
    local_34 = 1u;  // the name at +0x14 (length +0x18) still matches
    if ((a_current == 0xFFFFFFFFu) == (b_current == 0xFFFFFFFFu)) {
        if (item->f20 == 0u) {
            put8(game, out(), 0u);
        } else if (item->f18 != 0u) {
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
                if (index >= item->f20) {
                    check_lengths = true;
                    break;
                }
                name_20 = s8_at(game, item->second_string + index) == signed_of(character);
            }
            if (name_18()) {
                if (index >= item->f18) {
                    local_34 = 1u;
                    check_lengths = true;
                    break;
                }
                local_34 = s8_at(game, item->first_string + index) == signed_of(character) ? 1u : 0u;
            }
            if (!name_20 && !name_18()) {
                put(game, flags(), word(game, flags()) | 4u);
                break;
            }

            // Step stream A and look at what follows.
            u32 next = 0xFFFFFFFFu;
            if (node != 0u) {
                const u32 cursor = node->cursor;
                if (cursor < node->limit) {
                    node->cursor = cursor + 1u;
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
                    if (b_value == 0xFFFFFFFFu) local_30 = 0u;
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
        if (name_20 && item->f20 == index) {
            put8(game, out(), 0u);
        } else if (name_18() && item->f18 == index) {
            put8(game, out(), 1u);
        } else {
            put(game, flags(), word(game, flags()) | 4u);
        }
    }
    if (boundary) put(game, flags(), word(game, flags()) | 2u);
    return pair(node, a_value);
}

// Compares the string *self (length at -0xC) with the C string a1: memcmp of the shorter length, else the difference of the lengths.
GT_FUNCTION(0x08C73E84u, compare_with_c_string_2, Word, (Game &game, Ptr<Object_08C73E84> self, Ptr<Object_08838DA8_1> text)) {
    GT_FRAME(0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const Ptr<Object_08838DA8_1> data = self->f0;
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
GT_DECOMP(0x08C73FE0u, gt::game::st_08C6A6C0_r2071::func_08C73FE0, gt::ReturnKind::Word);
