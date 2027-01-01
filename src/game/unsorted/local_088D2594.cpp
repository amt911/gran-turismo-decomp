// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08B5DE48: a once-only initialiser guarded by the flag byte at 0x08D6E11C (counter byte at +1): the thread that raises the counter to
// 1 runs 0x08B5DDFC and sets the flag; the others wait on it (platform::delay_thread with 0x64) after platform::cpu_resume_intr; when the word at 0x08D6E124 is zero the
// function tail-jumps to 0x08B5DDFC. v0 = 0x08D70000 otherwise.
void run_once_guard(Game &game) {
    u32 answer = 0u;
    u32 guard_word = 0u;
    constexpr u32 kFlag = &g_08D6E11C;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const u32 flag = static_cast<u32>(s8_at(game, kFlag));
        if (flag == 0u) {
            const u32 token = platform::cpu_suspend_intr(game);
            const u32 counter = u8_at(game, kFlag + 1u) + 1u;
            const u32 count = static_cast<u32>(static_cast<s32>(static_cast<s8>(counter)));
            put8(game, kFlag + 1u, static_cast<u8>(count));
            if (count == 1u) {
                platform::cpu_resume_intr(game, token);
                initialize_global_object(game);
                put8(game, kFlag, static_cast<u8>(count));
            } else {
                platform::cpu_resume_intr(game, token);
                answer = static_cast<u32>(s8_at(game, kFlag));
                if (answer == 0u) {
                    do {
                        platform::delay_thread(game, 0x64u);
                    } while (static_cast<u32>(s8_at(game, kFlag)) == 0u);
                }
            }
        }
        guard_word = g_global_object_handle;
        tail = guard_word == 0u;
    }
    if (tail) initialize_global_object(game);
}

// 0x08C3E8DC: insertion sort of the eight-byte records [a0, a1) by the float at +4 (ascending): a record smaller than the first is moved
// to the front shifting the others up, any other goes through the guarded insert 0x08C3E7E0 with a stack copy. v0 follows the last
// step (the old first word, the insert's result or the cursor).
void sort_float_records(Game &game, u32 first, u32 last) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C3E7E0_1, local_0, 0u);
    if (first == last) return;
    u32 offset = 8u;
    if (first + 8u == last) return;
    u32 cursor = first + 8u;
    for (;;) {
        const float key = float_at(game, cursor + 4u);
        const float front = float_at(game, first + 4u);
        const u32 key_word = word(game, cursor);
        if (key < front) {
            const u32 moved = static_cast<u32>(static_cast<s32>(offset) >> 3);
            if (static_cast<s32>(moved) > 0) {
                u32 from = cursor;
                u32 to = cursor + 8u;
                for (u32 step = 0u; step != moved; ++step) {
                    from -= 8u;
                    const u32 low = word(game, from);
                    const u32 high = word(game, from + 4u);
                    to -= 8u;
                    put(game, to, low);
                    put(game, to + 4u, high);
                }
            }
            put(game, first, key_word);
            put_float(game, first + 4u, key);
        } else {
            local_0.f0 = key_word;
            local_0.inserted_key = key;
            insert_record_by_float_key(game, cursor, &local_0);
        }
        cursor += 8u;
        offset += 8u;
        if (last == cursor) break;
    }
}

// 0x08C75EFC: copy-assigns the reference-counted string source to a0 (data pointers, representation 0xC before them, count at -4): a different
// representation that is unshareable (negative count) is cloned (0x08C74458), a shareable one gets a reference (0x08B6085C) unless it is the
// empty representation at 0x08D77498; the old representation loses one (0x08B60804, freed by 0x08C74884 at zero or below). v0 = a0.
u32 assign_string(Game &game, u32 self, u32 source) {
    GT_FRAME(0x30u);
    u32 old_data = word(game, self);
    const u32 other_data = word(game, source);
    if (old_data - 0xCu != other_data - 0xCu) {
        constexpr u32 kEmpty = &g_empty_string_rep;
        u32 new_data = 0u;
        if (static_cast<s32>(word(game, other_data - 0xCu + 8u)) < 0) {
            new_data = clone_string_data(game, other_data - 0xCu, frame.at(0u), 0u);
            old_data = word(game, self);
        } else {
            if (other_data - 0xCu != kEmpty) {
                func_08B6085C(game, other_data - 4u, 1u);
                old_data = word(game, self);
            }
            new_data = other_data;
        }
        const u32 old_representation = old_data - 0xCu;
        if (old_representation != kEmpty) {
            const u32 remaining = exchange_and_add(game, old_data - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(remaining) <= 0) func_08C74884(game, old_representation);
        }
        put(game, self, new_data);
    }
    return self;
}

// 0x089C4EFC: recursively validates a tree (first children at +0xC of the nodes of the list at +0x44, siblings at +0x54, list link at
// +0x18): walks the ancestors via 0x089BAB0C while the sum of the node sizes (+8) is not below the limit of 0x08A7BF7C, and stores the
// verdict in bit 2 of the flags at +0x60 (set when a node fits, clear when the walk reaches the root or loops).
void validate_tree(Game &game, u32 self) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    u32 head = word(game, self + 0x44u);
    if (head != 0u) {
        u32 list = head;
        u32 child = word(game, list + 0xCu);
        for (;;) {
            if (child != 0u) {
                do {
                    validate_tree_2(game, child);
                    child = word(game, child + 0x54u);
                } while (child != 0u);
            }
            list = word(game, list + 0x18u);
            if (list == 0u) break;
            child = word(game, list + 0xCu);
        }
        head = word(game, self + 0x44u);
    }
    u32 current = self;
    u32 verdict = 0u;
    for (;;) {
        u32 node = head;
        u32 sum = 0u;
        if (head != 0u) {
            do {
                answer = word(game, node + 8u);
                node = word(game, node + 0x18u);
                sum += answer;
            } while (node != 0u);
        }
        const u32 limit = get_key_count(game, current);
        verdict = 1u;
        if (sum < limit) break;
        const u32 parent = get_linked_or_self(game, current);
        verdict = 0u;
        if (parent == current) break;
        current = get_linked_or_self(game, current);
        if (current == 0u) {
            verdict = 0u;
            break;
        }
        head = word(game, self + 0x44u);
    }
    const u32 flags = (word(game, self + 0x60u) & ~4u) | ((verdict & 1u) << 2);
    put(game, self + 0x60u, flags);
}

// 0x08B38938: reads one character through the cursor kept at a0 + 8 (0x08B1AC1C); a backslash followed (when the byte at *a0 + 0xC is set) by
// a character 0x30..0x76 that the jump table at 0x08C950F0 maps to an escape code (0, 7-0xD) consumes that character and returns the
// code; anything else returns the character itself (0x5C for an unknown escape); -1 at the end of the text.
u32 next_escaped_char(Game &game, u32 self) {
    GT_FRAME(0x10u);
    u32 result = 0xFFFFFFFFu;
    const u32 current = u8_at(game, word(game, self + 8u));
    if (current != 0u) {
        result = read_utf8_code_point(game, self + 8u);
        if (result == 0x5Cu) {
            const u32 config = word(game, self);
            const u32 enabled = u8_at(game, config + 0xCu);
            result = 0x5Cu;
            if (enabled != 0u) {
                const u32 cursor = word(game, self + 8u);
                const u32 index = u8_at(game, cursor) - 0x30u;
                if (index < 0x47u) {
                    const u32 target = methods_08C950F0[index];
                    u32 code = 0u;
                    bool known = true;
                    switch (target) {
                    case 0x08B389B0u: code = 0u; break;
                    case 0x08B389B8u: code = 7u; break;
                    case 0x08B389C0u: code = 8u; break;
                    case 0x08B389C8u: code = 9u; break;
                    case 0x08B389D0u: code = 0xAu; break;
                    case 0x08B389D8u: code = 0xBu; break;
                    case 0x08B389E0u: code = 0xCu; break;
                    case 0x08B389F0u: code = 0xDu; break;
                    default: known = false; break;
                    }
                    if (known) {
                        put(game, self + 8u, cursor + 1u);
                        result = code;
                    }
                }
            }
        }
    }
    return result;
}

// 0x088D2594: sets up the 16 entries of 12 bytes from this + 0x238 (0x088D1DAC with a record of {-1, a1, 0} or, when a2 points at
// 16 words, {-1, a2[i], 0}; 0x088D1D90 for every entry when a2 is null), after one call for this + 0x22C, and ends with 0x088D1D90 on
// this + 0x2F8.
void init_entry_table(Game &game, u32 self, u32 argument_value, u32 values) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D1D90, local_0, 0u);
    GT_LOCAL(Object_088D1D90, record, 0xCu);
    record.f4 = argument_value;
    record.key = 0xFFFFFFFFu;
    record.f8 = 0u;
    copy_three_words(game, self + 0x22Cu, &record);
    if (values == 0u) {
        for (u32 i = 0u; i != 0x10u; ++i) clear_time_entry(game, self + 0x238u + i * 0xCu);
    } else {
        u32 value = word(game, values);
        for (u32 i = 0u; i != 0x10u; ++i) {
            local_0.f4 = value;
            local_0.key = 0xFFFFFFFFu;
            local_0.f8 = 0u;
            copy_three_words(game, self + 0x238u + i * 0xCu, &local_0);
            if (i + 1u != 0x10u) value = word(game, values + (i + 1u) * 4u);
        }
    }
    clear_time_entry(game, self + 0x2F8u);
}

// 0x089EFB10: constructor (a0 = the object): base constructor 0x089E20D0, vtables 0x08CBF080 / 0x08CBF2BC, the shared empty string in
// +0x238 / +0x23C, two string members at +0x240 / +0x244 (0x089E4C14), scale 2.0 at +0x234, 1.0 / -1.0 limits at +0x24C..+0x258 and
// zeroed state. v0 = 0.
void construct_with_limits(Game &game, u32 self) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, self);
    put(game, self, methods_of_mGraphFace);
    constexpr u32 kEmptyData = &g_empty_string_table;
    put(game, self + 0x38u, methods_08CBF2BC);
    put_float(game, self + 0x234u, 2.0f);
    put(game, self + 0x22Cu, 1u);
    put(game, self + 0x23Cu, kEmptyData);
    put(game, self + 0x238u, kEmptyData);
    put(game, self + 0x230u, 0u);
    func_089E4C14(game, self + 0x240u, &g_empty_holder);
    func_089E4C14(game, self + 0x244u, &g_empty_holder);
    put_float(game, self + 0x254u, 1.0f);
    put_float(game, self + 0x258u, -1.0f);
    put(game, self + 0x248u, 0u);
    put_float(game, self + 0x24Cu, 1.0f);
    put(game, self + 0x250u, 0u);
    put(game, self + 0x25Cu, 0u);
    put8(game, self + 0x260u, 0u);
    put8(game, self + 0x261u, 0u);
    put8(game, self + 0x262u, 0u);
    put(game, self + 0x264u, 0u);
    put8(game, self + 0xA68u, 0u);
    put(game, self + 0xE68u, 0u);
    put(game, self + 0xE6Cu, 0u);
}

// 0x08AD9F10: initialises the pool record at 0x08D405FC: zeroes its eleven words, runs 0x08AD8960 with the descriptor at 0x08C90B90, allocates
// count * 0x58 bytes (0x08AD84B4; count at +0x28) into +0x24 and, when that succeeds, links the two list heads (+4 and +0x14 point at
// themselves, -1 sentinels), fills the block (0x08AD8C18) and sets the ready word. Returns 1 on success, 0 otherwise.
u32 init_pool_record(Game &game, u32 cursor) {
    constexpr u32 kRecord = &g_entry_system_state;
    GT_FRAME(0x10u);
    for (u32 offset = 0u; offset <= 0x28u; offset += 4u) put(game, kRecord + offset, 0u);
    get_string_or_default_3(game, cursor, text_08C90B90, kRecord + 0x28u, 0x20u);
    const u32 count = word(game, kRecord + 0x28u);
    const u32 bytes = static_cast<u32>(static_cast<s32>(count) * 0x58);
    const u32 block = allocate_aligned_block_2(game, bytes, 1u);
    put(game, kRecord + 0x24u, block);
    u32 ready = 0u;
    if (block != 0u) {
        const u32 first_head = kRecord + 4u;
        const u32 second_head = kRecord + 0x14u;
        put(game, first_head + 0xCu, 0u);
        put(game, second_head + 8u, 0xFFFFFFFFu);
        put(game, first_head + 4u, first_head);
        put(game, first_head + 8u, 0xFFFFFFFFu);
        put(game, second_head + 4u, second_head);
        put(game, second_head + 0xCu, 0u);
        put(game, kRecord + 4u, first_head);
        put(game, kRecord + 0x14u, second_head);
        append_nodes_to_list(game, second_head, block, word(game, kRecord + 0x28u), 0x58u);
        put(game, kRecord, 1u);
        ready = 1u;
    }
    return ready;
}

// 0x08B275A4: drains the pending-bit count (halfword at +0x3E) of the object a0 in steps through 0x08B27474 / 0x08B27444 (arguments 0x10,
// then up to six units per round: min(count, 6) with the remainder 3 or count - 3 passed on), then flushes with the halfword at +0x3C and
// clears the count. A count of 0 stops without the flush; counts 1 and 2 go straight to the flush.
void drain_bit_count(Game &game, u32 self) {
    GT_FRAME(0x20u);
    u32 count = u16_at(game, self + 0x3Eu);
    for (;;) {
        const u32 current = count & 0xFFFFu;
        if (current == 1u) break;
        if (current == 0u) {
            put16(game, self + 0x3Eu, 0u);
            return;
        }
        if (current == 2u) {
            func_08B27474(game, self, u16_at(game, self + 0x3Cu));
            count_code_length_symbol(game, self, u16_at(game, self + 0x3Cu));
            break;
        }
        u32 unit = 6u;
        func_08B27474(game, self, 0x10u);
        count_code_length_symbol(game, self, 0x10u);
        const u32 after = u16_at(game, self + 0x3Eu);
        u32 argument_value = 3u;
        if (after < 7u) {
            unit = after & 0xFFFFu;
            argument_value = after - 3u;
        }
        func_08B27474(game, self, argument_value);
        const u32 reduced = u16_at(game, self + 0x3Eu) - unit;
        put16(game, self + 0x3Eu, static_cast<u16>(reduced));
        count = reduced;
    }
    func_08B27474(game, self, u16_at(game, self + 0x3Cu));
    count_code_length_symbol(game, self, u16_at(game, self + 0x3Cu));
    put16(game, self + 0x3Eu, 0u);
}

struct HalfAngles {
    float s0, c0, s1, c1, s2, c2;
};

HalfAngles half_angles(Game &game, float angle, float second, float third, Frame &frame) {
    const float half = 0.5f;
    const float half_angle = angle * half;
    compute_sine_cosine(game, frame.at(0u), frame.at(4u), half_angle);
    const float half_second = second * half;
    compute_sine_cosine(game, frame.at(8u), frame.at(0xCu), half_second);
    const float half_third = third * half;
    compute_sine_cosine(game, frame.at(0x10u), frame.at(0x14u), half_third);
    return {float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)), float_at(game, frame.at(0xCu)),
            float_at(game, frame.at(0x10u)), float_at(game, frame.at(0x14u))};
}

void compose_angles_b(Game &game, u32 out, float angle_x, float angle_y, float angle_z) {
    Frame frame(game, 0x40u);
    const HalfAngles h = half_angles(game, angle_x, angle_y, angle_z, frame);
    const float sin_cos_xy = h.s0 * h.c1;
    const float cos_cos_xy = h.c1 * h.c0;
    const float sin_sin_xy = h.s0 * h.s1;
    const float cos_sin_xy = h.c0 * h.s1;
    const float cos_cos_cos = h.c2 * cos_cos_xy;
    const float cos_sin_cos = h.c2 * cos_sin_xy;
    const float sin_cos_sin = sin_cos_xy * h.s2;
    const float sin_sin_sin = h.s2 * sin_sin_xy;
    const float sin_cos_cos = sin_cos_xy * h.c2;
    const float cos_sin_sin = cos_sin_xy * h.s2;
    const float sin_sin_cos = h.c2 * sin_sin_xy;
    const float cos_cos_sin = h.s2 * cos_cos_xy;
    put_float(game, out + 4u, cos_sin_cos + sin_cos_sin);
    put_float(game, out + 0xCu, cos_cos_cos - sin_sin_sin);
    put_float(game, out, sin_cos_cos - cos_sin_sin);
    put_float(game, out + 8u, sin_sin_cos + cos_cos_sin);
}

} // namespace

GT_FUNCTION(0x088D2594u, init_entry_table_2, Void, (Game &game, Ptr<Object_088D1858_2> self, u32 argument_value, Ptr<Object_088D2594_2> values)) {
    init_entry_table(game, self, argument_value, values);
}

GT_FUNCTION(0x089C4EFCu, validate_tree_2, Void, (Game &game, Ptr<Object_089B3448> self)) {
    validate_tree(game, self);
}

GT_FUNCTION(0x089EFB10u, mGraphFace_construct, Void, (Game &game, Ptr<mGraphFace> self)) {
    construct_with_limits(game, self);
}

GT_FUNCTION(0x08AD9F10u, init_pool_record_2, Word, (Game &game, Ptr<s8> host)) {
    return init_pool_record(game, host);
}

GT_FUNCTION(0x08B275A4u, func_08B275A4, Void, (Game &game, Ptr<Object_08B272A0> self)) {
    drain_bit_count(game, self);
}

GT_FUNCTION(0x08B38938u, get_next_escaped_char, Word, (Game &game, Ptr<Object_08B388FC> self)) {
    return next_escaped_char(game, self);
}

GT_FUNCTION(0x08B4C94Cu, compose_three_angles, Void, (Game &game, Ptr<Vector4> out, float angle_x, float angle_y, float angle_z)) {
    compose_angles_b(game, out, angle_x, angle_y, angle_z);
}

GT_FUNCTION(0x08B5DE48u, run_once_initialization, Void, (Game &game)) {
    run_once_guard(game);
}

GT_FUNCTION(0x08C3E8DCu, sort_records_by_float_key, Void, (Game &game, Ptr<Object_08C3E8DC> first, Ptr<Object_08C3E840_1> last)) {
    sort_float_records(game, first, last);
}

GT_FUNCTION(0x08C75EFCu, assign_string_object_2, Word, (Game &game, Ptr<Object_08C75EFC> self, Ptr<Object_08C75EFC_1> source)) {
    return assign_string(game, self, source);
}

} // namespace gt::game
