// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08899BE4: sets the graphics library's state up in the usual order (0x08AFBF3C first, the unit scale 1.0 for 0x08B5A838, the switches 0x08B55AAC for 3, 4, 5, 6, 0 (on) and 8,
// the table 0x08CDD0A0 for 0x08B55AF8, ...) over the 480 x 272 screen and tail-jumps to 0x08AFBEF4.
void set_up_screen_state(Game &game) {
    bool tail = false;
    {
        GT_FRAME(0x10u);
        disable_render_states(game);
        const float next_f0 = 1.0f;
        const float next_f2 = 1.0f;
        const float next_f3 = 1.0f;
        const float next_f1 = 1.0f;
        render::set_colour_from(game, next_f0, next_f1, next_f2, next_f3);
        for (const u32 state : {3u, 4u, 5u, 6u}) render::set_texture_option(game, state, 0u);
        render::set_texture_option(game, 0u, 1u);
        render::set_texture_option(game, 8u, 0u);
        render::set_texture(game, 0u, data_08CDD0A0, 3u, 4u);
        render::set_texture_size(game, 0u, 4u, 2u);
        const float next_f0_2 = 1.0f;
        const float next_f1_2 = 1.0f;
        render::set_texture_scale(game, next_f0_2, next_f1_2);
        const float next_f0_3 = 0.0f;
        const float next_f1_3 = 0.0f;
        render::set_texture_offset(game, next_f0_3, next_f1_3);
        render::enable(game, 0x6Fu);
        const float next_f0_4 = 0.5f;
        render::set_alpha_test_scaled(game, 6u, next_f0_4);
        render::enable(game, 2u);
        render::enable(game, 0x71u);
        render::set_stencil_test(game, 1u, 0xFFu, 0xFFu);
        render::set_stencil_action(game, 0x8000u, 0x8023u, 0x8023u);
        render::set_colour_written(game, 0u, 0u, 0u, 1u);
        render::draw_textured_rectangle(game, 0u, 0u, 0x1E0u, 0x110u, 0u, 0u, 0x1E0u, 0x110u);
        render::set_colour_written(game, 1u, 1u, 1u, 1u);
        render::set_stencil_test(game, 2u, 0x80u, 0x80u);
        render::set_stencil_action(game, 0x8000u, 0x8000u, 0x8000u);
        tail = true;
    }
    if (tail) set_up_render_state(game);
}

// 0x08C42530: the first of the elements [a0, a1) (4-byte pointers to a pointer to a string) whose string 0x08B35FD8(**element, a2) finds equal to the key a2, or a1 when none
// (the search is unrolled by four with a remainder of up to three). v0 = that position.
u32 find_element_by_string(Game &game, u32 position, u32 last, u32 key) {
    GT_FRAME(0x20u);
    const auto matches = [&](u32 element) {
        return gt_libc_strcmp(game, word(game, word(game, element)), key) == 0u;
    };
    const s32 blocks = static_cast<s32>(last - position) >> 4;
    for (s32 block = 0; block < blocks; ++block) {
        for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
            if (matches(position + offset)) {
                return position + offset;
            }
        }
        position += 0x10u;
    }
    const s32 remaining = static_cast<s32>(last - position) >> 2;
    u32 checks = remaining == 3 ? 3u : remaining == 2 ? 2u : remaining == 1 ? 1u : 0u;
    for (u32 offset = 0u; offset < checks * 4u; offset += 4u) {
        if (matches(position + offset)) {
            return position + offset;
        }
    }
    return last;
}

// 0x08B308FC (a0 = the object, a1 = a pass-through, a2 / a3 / t0 / t1 = four arguments, t0 / t1 their low bytes): without a negative word +0xC, 0x08B2FC48(object, sp + 0x18, 0x10, 0, 0)
// lists n 0x98-byte entries (first two words a pair); with the byte +5 set every entry whose 0x08B36170(sp + 0x10, object + 0xA0, 6) is non-zero is run through
// 0x08B30660(object, ..., pair, a1, arguments, stack: t1, 0) and counted when that returns 0, v0 = 0 when any was, else 1; without the byte one call with (word +0xA8 | 1, word +0xAC)
// decides v0 = 1 / 0.
u32 run_entries_for_pair(Game &game, u32 object, u32 pass_through, u32 first, u32 second, u32 a4, u32 a5) {
    u32 answer = 0u;
    const u32 byte_a = a4 & 0xFFu;
    const u32 byte_b = a5 & 0xFFu;
    GT_FRAME(0x9E0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    put(game, frame.at(0x9A0u), first);
    put(game, frame.at(0x9A4u), second);
    put(game, frame.at(0x9A8u), byte_a);
    put(game, frame.at(0x9ACu), byte_b);
    answer = word(game, object + 0xCu);
    if (static_cast<s32>(answer) < 0) {
        return 0u;
    }
    const u32 entries = frame.at(0x18u);
    const s32 count = static_cast<s32>(get_member_list(game, object, entries, 0x10u, 0u, 0u));
    if (count <= 0) {
        return 0u;
    }
    if (u8_at(game, object + 5u) != 0u) {
        u32 cursor = entries;
        s32 index = 0;
        s32 matched = 0;
        const u32 pattern = object + 0xA0u;
        do {
            const u32 pair_low = word(game, cursor);
            const u32 pair_high = word(game, cursor + 4u);
            ++index;
            const u32 hit = gt_libc_memcmp(game, frame.at(0x10u), pattern, 6u);
            cursor += 0x98u;
            if (hit != 0u) {
                local_0 = word(game, frame.at(0x9ACu));
                local_4 = 0u;
                const u32 result = send_matching_data(game, object, pattern, pair_low, pair_high, pass_through, word(game, frame.at(0x9A0u)), word(game, frame.at(0x9A4u)), word(game, frame.at(0x9A8u)));
                matched += static_cast<s32>((result < 1u ? 1u : 0u));
            }
        } while (index != count);
        return matched > 0 ? 0u : 1u;
    }
    const u32 low = word(game, object + 0xA8u) | 1u;
    const u32 high = word(game, object + 0xACu);
    local_0 = word(game, frame.at(0x9ACu));
    local_4 = 0u;
    const u32 result = send_matching_data(game, object, entries, low, high, pass_through, word(game, frame.at(0x9A0u)), word(game, frame.at(0x9A4u)), word(game, frame.at(0x9A8u)));
    return result != 0u ? 1u : 0u;
}

// 0x08B62EA0 (a0 = the table, a1 = a mode, a2 = a base, a3 = another table, t0 = an extra argument kept at sp): equal a2 and t0 with equal words +4 of a0 and a3 give 6; otherwise the
// entries of a0 (count +0xC, 8-byte entries with a flags word at +0x14 + 8 * i, walked from the last) whose flag 2 is set have their object (word +0x10 of the entry) asked, through its virtual +0x20,
// with (a1, a2 + offset, a3, t0), the offset being the flags >> 8 (read through a2 when flag 1 is set; an a1 of -3 skips such an entry): the first answer of 4 or more is returned (|1 for
// flag 1); no answer gives 1.
u32 query_flagged_entries(Game &game, u32 table, u32 mode, u32 base, u32 other, u32 extra) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = extra;
    if (base == extra && word(game, table + 4u) == word(game, other + 4u)) {
        return 6u;
    }
    const u32 count = word(game, table + 0xCu);
    s32 slot = static_cast<s32>(count) - 1;
    u32 object_cursor = table + count * 8u + 8u;
    for (u32 done = 0u; done != count;) {
        const u32 flags = word(game, table + (static_cast<u32>(slot) << 3) + 0x14u);
        ++done;
        const bool direct = (flags & 1u) != 0u;
        bool answered = false;
        if ((flags & 2u) != 0u) {
            u32 offset = static_cast<u32>(static_cast<s32>(flags) >> 8);
            bool skip = false;
            if (direct) {
                if (mode == 0xFFFFFFFDu) {
                    skip = true;
                    --slot;
                } else {
                    offset = word(game, word(game, base) + offset);
                }
            }
            if (!skip) {
                const u32 object = word(game, object_cursor);
                const u32 answer = call_pointer(game, word(game, word(game, object) + 0x20u), {object, mode, base + offset, other, local_0}).v0;
                if (!(static_cast<s32>(answer) < 4)) {
                    return direct ? (answer | 1u) : answer;
                }
                answered = true;
            }
            if (skip) {
                object_cursor -= 8u;
                continue;
            }
        }
        (void)answered;
        --slot;
        object_cursor -= 8u;
    }
    return 1u;
}

// 0x08A99CB0 (a0 = the list object (handles from +0x14, end +0x18), a1 = a string, a2 = the first index, a3 = a count or negative for all): for each index from a2 up to the end
// (a2 + a3, or the list size when a3 is negative) a temporary string pair is made (0x08A76AA0, 0x08A76ABC from a1 and from the entry's handle word), 0x08A7858C(sp, 0x08CF6FC0, 2, sp + 4) gives a
// checked object whose virtual +0x30 decides: non-zero returns that index, zero goes on; the temporary strings are released (0x08A5B9EC). v0 = the index or -1.
u32 find_matching_index(Game &game, u32 list, u32 text, s32 first, s32 span) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    s32 end = span + first;
    if (span < 0) end = static_cast<s32>(word(game, list + 0x18u) - word(game, list + 0x14u)) >> 2;
    if (!(first < end)) {
        return 0xFFFFFFFFu;
    }
    s32 index = first;
    u32 offset = static_cast<u32>(first) << 2;
    const u32 pair_a = frame.at(4u);
    const u32 pair_b = frame.at(8u);
    const u32 slot_end = frame.at(0xCu);
    do {
        Holder_make_empty(game, address_of(local_0));
        Holder_copy_3(game, pair_a, text);
        Holder_copy_3(game, pair_b, word(game, list + 0x14u) + offset);
        apply_binary_operator(game, address_of(local_0), table_08CF6FC0, 2u, pair_a);
        const u32 object = local_0;
        if (object == 0u) gt_core_null_object_check(game);
        const bool found = call_pointer(game, word(game, word(game, object) + 0x30u), {object}).v0 != 0u;
        u32 cursor = slot_end - 4u;
        for (;;) {
            gt_core_holder_destroy(game, cursor);
            if (cursor == pair_a) break;
            cursor -= 4u;
        }
        gt_core_holder_destroy(game, &local_0);
        if (found) {
            return static_cast<u32>(index);
        }
        ++index;
        offset += 4u;
    } while (index != end);
    return 0xFFFFFFFFu;
}

// 0x08A98E14: moves the string elements (words from +0x14 of the object a0) of the index range between a1 and a2 by one place: for a1 < a2 each of the elements a1 + 1..a2 is assigned (0x08A5BAD8,
// unless it is already that slot) to its predecessor, for a2 < a1 each of a1 - 1 down to a2 to its successor, and the string kept from element a1 (made by 0x08A76ABC) is assigned into slot a2 (and
// released, 0x08A5B9EC). v0 = 0 without a downward range, else the last call's.
void shift_string_elements(Game &game, u32 self, s32 first, s32 last) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, kept, 0u);
    const auto move_kept_into_last = [&](u32 base) {
        const u32 slot = base + (static_cast<u32>(last) << 2);
        if (slot != address_of(kept)) gt_core_holder_reset(game, slot, kept);
        gt_core_holder_destroy(game, &kept);
    };
    if (first < last) {
        Holder_copy_3(game, address_of(kept), word(game, self + 0x14u) + (static_cast<u32>(first) << 2));
        u32 base = word(game, self + 0x14u);
        u32 destination = static_cast<u32>(first) << 2;
        u32 source = destination + 4u;
        for (s32 step = 0; step != last - first;) {
            const u32 destination_slot = base + destination;
            const u32 source_slot = base + source;
            ++step;
            source += 4u;
            destination += 4u;
            if (source_slot != destination_slot) {
                gt_core_holder_reset(game, destination_slot, word(game, source_slot));
                base = word(game, self + 0x14u);
            }
        }
        move_kept_into_last(base);
    }
    if (last < first) {
        Holder_copy_3(game, address_of(kept), word(game, self + 0x14u) + (static_cast<u32>(first) << 2));
        u32 base = word(game, self + 0x14u);
        u32 destination = static_cast<u32>(first) << 2;
        u32 source = destination - 4u;
        s32 index = first;
        do {
            const u32 destination_slot = base + destination;
            const u32 source_slot = base + source;
            source -= 4u;
            destination -= 4u;
            --index;
            if (source_slot != destination_slot) {
                gt_core_holder_reset(game, destination_slot, word(game, source_slot));
                base = word(game, self + 0x14u);
            }
        } while (last < index);
        move_kept_into_last(base);
    }
}

// 0x08C705A4 / 0x08C5592C (width 0x10 / 8; a0 = the stream object, a1 = a block of eight words): the block is copied around the frame; with a bad / fail state (flags 5 of the word +0x14 of the virtual base at
// a0 + *(*a0 - 0xC)) it returns a0 at once; otherwise the stream buffer (+0x78 of that base) is asked through its virtual +0x14(sp + 0xA0, buffer, sp, 0x10) and a result whose first two words are both -1
// sets the fail flag 4 (0x08C54CFC). v0 = a0.
u32 check_stream_block(Game &game, u32 self, u32 block, u32 width) {
    GT_FRAME(0xD0u);
    u32 words[8];
    for (u32 i = 0; i < 8u; ++i) words[i] = word(game, block + i * 4u);
    for (u32 i = 0; i < 8u; ++i) put(game, frame.at(0x20u + i * 4u), words[i]);
    const u32 base = self + word(game, word(game, self) - 0xCu);
    if ((word(game, base + 0x14u) & 5u) != 0u) return self;
    const u32 buffer = word(game, base + 0x78u);
    for (u32 i = 0; i < 8u; ++i) {
        put(game, frame.at(i * 4u), words[i]);
        put(game, frame.at(0x80u + i * 4u), words[i]);
    }
    catching(game, [&] {
        call_pointer(game, word(game, word(game, buffer) + 0x14u), {frame.at(0xA0u), buffer, frame.at(0u), width});
        u32 result[8];
        for (u32 i = 0; i < 8u; ++i) result[i] = word(game, frame.at(0xA0u + i * 4u));
        for (u32 i = 0; i < 8u; ++i) {
            put(game, frame.at(0x40u + i * 4u), result[i]);
            put(game, frame.at(0x60u + i * 4u), result[i]);
        }
        if (result[0] == 0xFFFFFFFFu && result[1] == 0xFFFFFFFFu) {
            const u32 stream = self + word(game, word(game, self) - 0xCu);
            Ios_clear(game, stream, word(game, stream + 0x14u) | 4u);
        }
    }, [&](u32 exception) { mark_stream(game, self, exception); });
    return self;
}

} // namespace

GT_FUNCTION(0x08899BE4u, set_up_screen_state_2, Void, (Game &game)) {
    set_up_screen_state(game);
}

GT_FUNCTION(0x08A98E14u, shift_string_elements_2, Void, (Game &game, Ptr<Object_08A98E14> self, s32 first, s32 last)) {
    shift_string_elements(game, self, first, last);
}

GT_FUNCTION(0x08A99CB0u, find_matching_index_2, Word, (Game &game, Ptr<Object_08A99CB0> list, Ptr<u32> text, s32 first, s32 span)) {
    return find_matching_index(game, list, text, first, span);
}

GT_FUNCTION(0x08B308FCu, send_data_to_entries, Word, (Game &game, Ptr<Object_08B2F44C> object, Ptr<u8> pass_through, u32 first, u32 second, u32 a4, u32 a5)) {
    return run_entries_for_pair(game, object, pass_through, first, second, a4, a5);
}

GT_FUNCTION(0x08B62EA0u, VmiClassTypeInfo_do_find_public_src, Word, (Game &game, Ptr<Object_08B62724> table, u32 mode, Ptr<Object_08B62EA0_2> base, Ptr<Object_08B62EA0_3> other, u32 extra)) {
    return query_flagged_entries(game, table, mode, base, other, extra);
}

GT_FUNCTION(0x08C42530u, find_element_by_string_2, Word, (Game &game, u32 position, u32 last, Ptr<u8> key)) {
    return find_element_by_string(game, position, last, key);
}

GT_FUNCTION(0x08C5592Cu, check_stream_block_with_eight, Word, (Game &game, Ptr<u32> self, Ptr<u32> block)) {
    return check_stream_block(game, self, block, 8u);
}

GT_FUNCTION(0x08C705A4u, func_08C705A4, Word, (Game &game, Ptr<u32> self, Ptr<u32> block)) {
    return check_stream_block(game, self, block, 0x10u);
}

} // namespace gt::game
