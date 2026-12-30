// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// 0x08B7634C: walks the linked records of a0 / a1 (a1 = the first node: relative links, the word +4 of a node the distance back to its owner entry, a word 0 at
// +0 ending the list): for each owner (0x08B75F68 gives its type code, 0x08B75EDC(code, a0) a selector; the type is kept in the bits 3..10 of the word
// +0x10 of a0, set when that field is all ones (0x7F8) and otherwise flagged with bit 4 when it differs) 0x08B75DA0(code, selector, node + 8, sp)
// reads a value; when it has bits within the width 0x08B75C8C gives (1, 2, 3 bytes, else all 32) it is counted and replaces the word +0 of a0 when smaller.
// v0 = how many values were counted.
u32 count_values_in_nodes(Game &game, u32 target, u32 node) {
    u32 answer = 0u;
    u32 next_back_distance = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    u32 count = 0u;
    answer = word(game, node);
    if (answer == 0u) {
        return 0u;
    }
    u32 previous_owner = 0u;
    u32 type_code = 0u;
    u32 selector = 0u;
    for (;;) {
        const u32 back = word(game, node + 4u);
        if (back != 0u) {
            const u32 owner = node + 4u - back;
            u32 code = type_code & 0xFFu;
            if (previous_owner != owner) {
                type_code = get_augmentation_encoding(game, owner);
                code = type_code & 0xFFu;
                selector = func_08B75EDC(game, code, target);
                const u32 flags = word(game, target + 0x10u);
                previous_owner = owner;
                if ((flags & 0x7F8u) == 0x7F8u) {
                    put(game, target + 0x10u, (flags & ~0x7F8u) | ((code << 3) & 0x7F8u));
                } else if (type_code != ((flags >> 3) & 0xFFu)) {
                    put(game, target + 0x10u, flags | 4u);
                }
            }
            read_encoded_value_3(game, code, selector, node + 8u, address_of(local_0));
            const u32 width = get_encoded_value_size(game, code);
            next_back_distance = width;
            u32 mask = 0xFFFFFFFFu;
            if (width < 4u) mask = (1u << ((width << 3) & 31u)) - 1u;
            const u32 value = local_0;
            if ((mask & value) != 0u) {
                ++count;
                if (value < word(game, target)) put(game, target, value);
            }
        }
        const u32 following = word(game, node) + node;
        next_back_distance = word(game, following + 4u);
        node = following + 4u;
        if (next_back_distance == 0u) break;
    }
    return count;
}

// 0x08ABADE0 (a0 = the owner, a1 = the request object, flag_word = a flag byte, f12 / f13 = two floats): by the kind word at a1 + 4 (0: the format 0x08CB434C, 1:
// 0x08CB4358, 2: 0x08CB4368 and the word +0x10 as the extra argument; others and a null a1 give 0) a result record is made (0x08ABAD70), the target
// 0x08AB9EF0(format) is asked for (a failure drops the record with 0x08ABA914 and gives 0), a text is formatted (0x08B3767C into sp, 0x400 bytes, with
// 0x08AD354C and the word +8) and the target's virtual +0x28(target, text, flag, extra) with the floats answers: its result is stored in the record (a0
// at +0, a1 at +0xC, the answer at +8) and v0 = the record, else the record is dropped and v0 = 0.
u32 make_request_record(Game &game, u32 owner, u32 request, u32 flag_word, float first, float second) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x430u);
    if (request == 0u) {
        return 0u;
    }
    const u32 kind = word(game, request + 4u);
    u32 format;
    u32 extra_from_request;
    if (kind == 1u) {
        format = text_08CB4358;
        extra_from_request = 0u;
    } else if (kind == 0u) {
        format = text_08CB434C;
        extra_from_request = 0u;
    } else if (kind == 2u) {
        format = text_08CB4368;
        extra_from_request = 1u;
    } else {
        return 0u;
    }
    const u32 record = allocate_pooled_node(game);
    if (record == 0u) {
        return 0u;
    }
    const u32 target = find_first_accepting_object(game, format);
    if (target != 0u) {
        const u32 value = func_08AD354C(game);
        gt_libc_snprintf(game, frame.at(0u), 0x400u, text_08CB435C, value, word(game, request + 8u));
        const u32 extra = extra_from_request != 0u ? word(game, request + 0x10u) : 0u;
        const u32 answer = call_pointer(game, word(game, word(game, target) + 0x28u), {target, frame.at(0u), flag, extra}, {first, second}).v0;
        if (answer != 0u) {
            put(game, record, owner);
            put(game, record + 0xCu, request);
            put(game, record + 8u, answer);
            return record;
        }
    }
    release_pooled_node(game, record);
    return 0u;
}

// 0x089F9860: puts a default 0x40-byte record at index a1 of the vector at a0 + 0xA8 (begin +0xA8, end +0xAC, capacity +0xB0): an index within the count of the
// virtual +0x1C8 is handed to 0x08C0D458(vector, element, element); otherwise a record (0x089D76A8 at sp, vtable 0x08CCFC90, two sub-objects 0x089FA09C at sp + 0x20 /
// sp + 0x30) is appended: built in place (copy of the eight words, 0x089FA280 for the sub-objects) or through 0x08C0D100(vector, end, sp) when full; the temporaries
// are destroyed (0x089F9B74 twice, 0x089D6684). v0 = the last call's.
u32 insert_default_record(Game &game, u32 self, s32 index) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[8], local_0, 0u);
    const u32 vector = self + 0xA8u;
    if (index >= 0) {
        const s32 count = static_cast<s32>(call_pointer(game, word(game, word(game, self) + 0x1C8u), {self}).v0);
        if (index < count) {
            const u32 element = word(game, vector) + (static_cast<u32>(index) << 6);
            return insert_record_at_3(game, vector, element, element);
        }
    }
    constexpr u32 kVtable = methods_08CCFC90;
    const u32 first_member = frame.at(0x20u);
    const u32 second_member = frame.at(0x30u);
    Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&local_0[0]));
    local_0[0] = kVtable;
    construct_with_default_record_2(game, first_member);
    construct_with_default_record_2(game, second_member);
    u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        insert_record(game, vector, end, pointer_cast<Object_08BE5988>(&local_0[0]));
    } else {
        if (end != 0u) {
            put(game, end + 0xCu, local_0[3]);
            put(game, end + 4u, local_0[1]);
            put(game, end + 0x10u, local_0[4]);
            put(game, end + 0x14u, local_0[5]);
            put(game, end + 8u, local_0[2]);
            put(game, end + 0x18u, local_0[6]);
            put(game, end + 0x1Cu, local_0[7]);
            put(game, end, kVtable);
            copy_color_array_storage(game, end + 0x20u, first_member);
            copy_color_array_storage(game, end + 0x30u, second_member);
            end = word(game, vector + 4u);
        }
        end += 0x40u;
        put(game, vector + 4u, end);
    }
    local_0[0] = kVtable;
    destroy_range_and_free(game, second_member);
    destroy_range_and_free(game, first_member);
    return func_089D6684(game, &local_0[0]);
}

u32 scan_polygon_edges(Game &game, u32 record, u32 count, float x, float y, float &nearest, float &farthest) {
    u32 result = 0u;
    const u32 last = count - 1u;
    u32 vertex = 0u;
    u32 next_vertex;
    do {
        u32 following_index = 0u;
        next_vertex = count;
        if (vertex != last) {
            next_vertex = vertex + 1u;
            following_index = next_vertex;
        }
        const u32 current = record + (vertex << 3);
        const u32 following = record + (following_index << 3);
        const float current_y = float_at(game, current + 4u);
        const float edge_y = -(float_at(game, following + 4u) - current_y);
        const float current_x = float_at(game, current);
        const float rise = current_y - y;
        const float run = current_x - x;
        const float edge_x = float_at(game, following) - current_x;
        const float sum = hot::psp_mul(edge_y, run) + hot::psp_mul(edge_x, rise);
        if (!(edge_y == 0.0f)) {
            const float distance = sum / edge_y;
            if (edge_y < 0.0f) {
                if (farthest < distance) farthest = distance;
            } else if (distance < nearest) {
                nearest = distance;
            }
        }
        result = next_vertex < count ? 1u : 0u;
        vertex = next_vertex;
    } while (next_vertex < count);
    return result;
}

// 0x088B70DC (a0 = the object, a1 = the index, a2 = the side flag, a3 = the point, the result stored over the point's x): a negative index does nothing; a zero flag
// tail-jumps to 0x088B6F80; otherwise the polygon of record a1 (a0 + 0xA4 + 0x48 * a1, vertex count +0x40) is intersected with the point's ray (scan_polygon_edges,
// the extremes starting at +/- FLT_MAX): x + the smallest positive distance + 0.01 for a positive flag, x + the largest negative - 0.01 otherwise is stored. v0 = a1 << 6 before the
// scan, 0 after it.
void range_through_polygon_by_side(Game &game, u32 object, s32 index, s32 flag, u32 point) {
    constexpr float kLargest = 3.4028234663852886e38f;
    if (index < 0) return;
    if (flag == 0) {
        range_through_polygon_nearest_2(game, object, static_cast<u32>(index), point);
        return;
    }
    const u32 record = object + 0xA4u + (static_cast<u32>(index) << 3) + (static_cast<u32>(index) << 6);
    const u32 count = word(game, record + 0x40u);
    const float x = float_at(game, point);
    float nearest = kLargest;
    float farthest = -kLargest;
    if (count != 0u) scan_polygon_edges(game, record, count, x, float_at(game, point + 4u), nearest, farthest);
    const float tolerance = std::bit_cast<float>(0x3C23D70Au);
    const float result = flag > 0 ? nearest + x + tolerance : x + farthest - tolerance;
    put_float(game, point, result);
}

// 0x088B6F80 (a0 = the object, a1 = the index, a2 = the point, the result stored over the point's x): the same intersection of the polygon of record a1 with the
// point's ray, but x moves to the nearer of the two extremes: x + the smallest positive distance + 0.01 when it is closer than the largest negative one, else x +
// that - 0.01. v0 = a1 << 6 (also for a negative index, which stores nothing), 0 after the scan.
void range_through_polygon_nearest(Game &game, u32 object, s32 index, u32 point) {
    constexpr float kLargest = 3.4028234663852886e38f;
    if (index < 0) return;
    const u32 record = object + 0xA4u + (static_cast<u32>(index) << 3) + (static_cast<u32>(index) << 6);
    const u32 count = word(game, record + 0x40u);
    const float x = float_at(game, point);
    float nearest = kLargest;
    float farthest = -kLargest;
    if (count != 0u) scan_polygon_edges(game, record, count, x, float_at(game, point + 4u), nearest, farthest);
    const float tolerance = std::bit_cast<float>(0x3C23D70Au);
    const float result = std::fabs(nearest) < std::fabs(farthest) ? nearest + x + tolerance : x + farthest - tolerance;
    put_float(game, point, result);
}

// 0x08B77E28: closes the stdio-like stream a0 (a null one gives 0): its flush (0x08B7807C) runs for a stream in write mode, the stream's close function (+0x2C, with the
// context +0x1C) for any with one (a negative answer gives -1), the buffer (+0x10, flag 0x80) and the pushed-back buffer (+0x30, unless it is the inline one at +0x40)
// and the second buffer (+0x44) are freed (0x08B354A4 on 0x08B796C4's record) and the flags (+0xC) cleared. v0 = 0, the flush's result or -1.
u32 close_stream(Game &game, u32 stream) {
    GT_FRAME(0x10u);
    if (stream == 0u) {
        return 0u;
    }
    const u32 context = libc_reent(game);
    if (word(game, context + 0x38u) == 0u) {
        const u32 again = libc_reent(game);
        initialize_standard_streams(game, again);
    }
    const u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (stream + 0xCu)))));
    if (flags == 0u) {
        return 0u;
    }
    u32 result = 0u;
    if ((flags & 8u) != 0u) {
        result = flush_stream_2(game, stream);
    }
    const u32 close_function = word(game, stream + 0x2Cu);
    if (close_function != 0u) {
        const s32 answer = static_cast<s32>(call_pointer(game, close_function, {word(game, stream + 0x1Cu)}).v0);
        if (answer < 0) {
            result = 0xFFFFFFFFu;
        }
    }
    const u32 now = u16_at(game, stream + 0xCu);
    if ((now & 0x80u) != 0u) {
        const u32 owner = libc_reent(game);
        func_08B354A4(game, owner, word(game, stream + 0x10u));
        put(game, stream + 0x10u, 0u);
    }
    const u32 pushed_back = word(game, stream + 0x30u);
    if (pushed_back != 0u) {
        if (pushed_back == stream + 0x40u) {
            put(game, stream + 0x30u, 0u);
        } else {
            const u32 owner = libc_reent(game);
            func_08B354A4(game, owner, word(game, stream + 0x30u));
            put(game, stream + 0x30u, 0u);
        }
    }
    const u32 second = word(game, stream + 0x44u);
    if (second != 0u) {
        const u32 owner = libc_reent(game);
        func_08B354A4(game, owner, second);
        put(game, stream + 0x44u, 0u);
    }
    put16(game, stream + 0xCu, 0u);
    return result;
}

u32 wsbw(u32 value) {
    return ((value & 0xFFu) << 24) | ((value & 0xFF00u) << 8) | ((value & 0xFF0000u) >> 8) | ((value & 0xFF000000u) >> 24);
}

// 0x08B2A438 (a0 = the 8-byte block, a1 = the data, a2 = the key word, round_flag_word = a flag byte, f12 / f13 = two floats): mixes the block with the data and the key
// (byte-swapped words, 0x08B29E88 / 0x08B1ECC8 / 0x08B1EDE0 / 0x08C4FF60 into the 0x9F0-byte workspace at sp + 8), runs 0x08B2A370 over the block's second word
// with f12, with a set flag a second mixing round (0x08B2A3EC) and finally over the first word with f13. v0 = the last call's.
void mix_block(Game &game, u32 block, u32 data, u32 key, u32 round_flag_word, float first, float second) {
    const u32 round_flag = round_flag_word & 0xFFu;
    GT_FRAME(0xA00u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 words = block + 8u;
    GT_LOCAL(Object_08B1EDE8, workspace, 8u);
    const u32 seed = gt_game_crc32(game, 0u, words, data);
    put(game, block + 4u, wsbw(seed ^ key));
    const u32 random = wsbw(get_time_mixed_random(game));
    const u32 swapped = (((random & 0xFFu) << 24) | ((random & 0xFF00u) << 8) | ((random & 0xFF0000u) >> 8) | ((random & 0xFF000000u) >> 24));
    put(game, block, random);
    local_0[1] = random;
    func_08B1EDE0(game, address_of(workspace), wsbw(word(game, block + 4u)) + swapped);
    const u32 head = word(game, block);
    const u32 tail_word = word(game, block + 4u);
    local_0[0] = (((tail_word & 0xFFu) << 24) | ((tail_word & 0xFF00u) << 8) | ((tail_word & 0xFF0000u) >> 8) | ((tail_word & 0xFF000000u) >> 24)) ^ (((head & 0xFFu) << 24) | ((head & 0xFF00u) << 8) | ((head & 0xFF0000u) >> 8) | ((head & 0xFF000000u) >> 24));
    local_0[1] = head;
    const u32 inner = block + 4u;
    decrypt_bytes_xor_then_subtract(game, words, data, &workspace, address_of(local_0[0]));
    swap_ranges_at_scaled_offset(game, inner, data + 4u, inner, 4u, first);
    if (round_flag != 0u) {
        func_08B1EDE0(game, address_of(workspace), key ^ wsbw(word(game, block)));
        shuffle_elements_3(game, inner, data + 4u, &workspace, 0u, 0u);
    }
    swap_ranges_at_scaled_offset(game, block, data + 8u, block, 4u, second);
}

// 0x08AE8D50: applies the event a1 to the slots of the object a0 (a signed-byte count at +0x36, halfword ids from +0x38): the strength s = the halfword +0x4C, scaled by
// (halfword event +0x12 >> 12) with flag 0x200, by 0x08AD986C(halfword event +0x16) with flag 0x800; an adjustment from the halfword +0x10 (flag 0x100) plus, for a table kind 1
// (word +0x14 of *(a0 + 0x10)), (byte of that table - 0x40) * 64, scaled by the signed bytes +0x52 / +0x53 into another 0x08AD986C factor; every non-negative slot id is
// passed to 0x08AEF874(id, 5, s, 0). v0 = the count when it is not positive, else 0.
void apply_event_to_slots(Game &game, u32 object, u32 event) {
    GT_FRAME(0x20u);
    const u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (event + 2u)))));
    const u32 table = word(game, object + 0x10u);
    const auto scale = [](u32 value, u32 factor) { return static_cast<u32>(static_cast<s32>(value * factor) >> 12); };
    u32 strength = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (object + 0x4Cu)))));
    if ((flags & 0x200u) != 0u) {
        strength = scale(strength, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (event + 0x12u))))));
    }
    if ((flags & 0x800u) != 0u) {
        const u32 factor = compute_fixed_point_sine(game, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (event + 0x16u))))));
        strength = scale(strength, factor);
    }
    u32 adjustment = 0u;
    if ((flags & 0x100u) != 0u) adjustment = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (event + 0x10u)))));
    if (word(game, table + 0x14u) == 1u) {
        const u32 kind = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (object + 0xBu)))));
        adjustment += (u8_at(game, table + kind * 6u + 0x3Du) - 0x40u) << 6;
    }
    u32 count_byte;
    if (adjustment == 0u) {
        count_byte = u8_at(game, object + 0x36u);
    } else {
        const u32 range = static_cast<s32>(adjustment) < 0 ? static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (object + 0x52u))))) : static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (object + 0x53u)))));
        const u32 factor = compute_fixed_point_sine(game, scale(range << 7, adjustment));
        strength = scale(strength, factor);
        count_byte = u8_at(game, object + 0x36u);
    }
    s32 slots = static_cast<s8>(count_byte);
    if (slots <= 0) return;
    u32 cursor = object + 0x38u;
    s32 index = 0;
    u32 id = static_cast<u32>(s16_at(game, cursor));
    for (;;) {
        ++index;
        cursor += 2u;
        if (static_cast<s32>(id) >= 0) {
            dispatch_channel_event(game, id, 5u, strength, 0u);
            count_byte = u8_at(game, object + 0x36u);
        }
        slots = static_cast<s8>(count_byte);
        const bool more = index < slots;
        if (!more) break;
        id = static_cast<u32>(s16_at(game, cursor));
    }
}

// 0x089D0704: constructor (a0 = the object): base constructor 0x08994FD4, vtables 0x08CC9D60 / 0x08CC9FB8, flags +0x14C with bit 0 set and bits 1..6 cleared, floats 0.2 / 1.0 / 1.0 /
// 0.5 at +0x134 / +0x138 / +0x13C / +0x140, the words +0x12C / +0x130 = 1, +0x144 / +0x148 = 0, the empty string 0x08D74FDC at +0x150, strings 0x08969188 at +0x154 and +0x188
// (0x08CF6ED8) and 0x08A76AA0 at +0x17C / +0x180 / +0x184, 16.0 at +0x158 / +0x15C, zeros over +0x160..+0x177 and the other fields (-1 at +0x19C..+0x1A8, +0x1B4, +0x1BC; bit 24 of
// +0xE0 cleared); then tail-jumps to 0x089689C8(object, 1).
void construct_with_strings(Game &game, u32 self) {
    bool tail = false;
    {
        GT_FRAME(0x10u);
        mScrollRange_construct(game, self);
        const u32 flags = (word(game, self + 0x14Cu) | 1u) & ~0x7Eu;
        put(game, self, methods_of_mListBox);
        put(game, self + 0x38u, methods_08CC9FB8);
        put_float(game, self + 0x134u, std::bit_cast<float>(0x3E4CCCCDu));
        put_float(game, self + 0x140u, 0.5f);
        put(game, self + 0x14Cu, flags);
        put(game, self + 0x150u, &g_empty_string_table);
        put(game, self + 0x130u, 1u);
        put_float(game, self + 0x13Cu, 1.0f);
        put(game, self + 0x12Cu, 1u);
        put_float(game, self + 0x138u, 1.0f);
        put(game, self + 0x144u, 0u);
        put(game, self + 0x148u, 0u);
        func_08969188(game, self + 0x154u, &g_empty_holder);
        put_float(game, self + 0x15Cu, 16.0f);
        put_float(game, self + 0x158u, 16.0f);
        for (u32 offset = 0x160u; offset < 0x178u; offset += 4u) put(game, self + offset, 0u);
        put(game, self + 0x178u, 0u);
        Holder_make_empty(game, self + 0x17Cu);
        Holder_make_empty(game, self + 0x180u);
        Holder_make_empty(game, self + 0x184u);
        func_08969188(game, self + 0x188u, &g_empty_holder);
        const u32 other_flags = word(game, self + 0xE0u) & ~0x1000000u;
        put(game, self + 0x1BCu, 0xFFFFFFFFu);
        put(game, self + 0xE0u, other_flags);
        put(game, self + 0x18Cu, 0u);
        put(game, self + 0x190u, 0u);
        put(game, self + 0x194u, 0u);
        put(game, self + 0x198u, 0u);
        put(game, self + 0x19Cu, 0xFFFFFFFFu);
        put(game, self + 0x1A0u, 0xFFFFFFFFu);
        put(game, self + 0x1A4u, 0xFFFFFFFFu);
        put(game, self + 0x1A8u, 0xFFFFFFFFu);
        put(game, self + 0x1B0u, 0u);
        put(game, self + 0x1B4u, 0xFFFFFFFFu);
        put(game, self + 0x1B8u, 0u);
        put(game, self + 0x1C0u, 0u);
        put8(game, self + 0x1C4u, 0u);
        tail = true;
    }
    if (tail) mWidget_set_pack_children(game, self, 1u);
}

bool decrement_reaches_zero(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_holder(Game &game, u32 holder) {
    if (!decrement_reaches_zero(game, holder + 4u)) return;
    call_pointer(game, word(game, word(game, holder) + 8u), {holder});
    if (!decrement_reaches_zero(game, holder + 8u)) return;
    call_pointer(game, word(game, word(game, holder) + 0xCu), {holder});
}

// 0x08887678: for a non-null a2, asks the container a0 (virtual +0x24) for its count and for each index i (virtual +0x28 fills the pair (object, holder) at sp): the
// object is given a1 with a2's virtual +0x20(i) and +0x24(i) answers (when the first is non-zero, through the object's virtual +0xC), and the holder is released. v0 follows the asm.
void notify_container_entries(Game &game, u32 container, u32 argument_value, u32 source) {
    u32 answer = 0u;
    GT_FRAME(0x30u);
    if (source == 0u) return;
    const s32 count = static_cast<s32>(call_pointer(game, word(game, word(game, container) + 0x24u), {container}).v0);
    if (count <= 0) return;
    for (s32 index = 0; index != count;) {
        call_pointer(game, word(game, word(game, container) + 0x28u), {frame.at(0u), container, static_cast<u32>(index)});
        answer = word(game, frame.at(0u));
        if (answer != 0u) {
            const u32 first = call_pointer(game, word(game, word(game, source) + 0x20u), {source, static_cast<u32>(index)}).v0;
            const u32 second = call_pointer(game, word(game, word(game, source) + 0x24u), {source, static_cast<u32>(index)}).v0;
            if (first != 0u) {
                const u32 object = word(game, frame.at(0u));
                call_pointer(game, word(game, word(game, object) + 0xCu), {object, argument_value, first, second});
            }
        }
        const u32 holder = word(game, frame.at(4u));
        if (holder != 0u) release_holder(game, holder);
        ++index;
    }
}

// 0x088EDEB4: when the state word +0x4C8 of the object a0 is 2 (else v0 = 2), under the lock 0x08B344E0 / 0x08B3457C on a0 + 0x1C8 sends each of the four pending slot numbers (bytes at
// +0x4C0..+0x4C3, 0 = none) as one packet: the slot's 0x3FC-byte block (from the buffer word +0x4CC, the last one shortened to the total in +0x4D0) is copied (0x08B79A88) after a
// three-byte header (length, slot, 0) at sp + 4 and handed to the virtual +0xF4 of *(a0 + 0x538)(2, index, 7, sp, 0x400); the slot byte is rewritten and the scan stops after two
// sent packets. A pass that sent none resets the counter +0x4C8 from 2 to 0. v0 = 1, the unlock's result or 2.
u32 send_pending_packets(Game &game, u32 self) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 state = 0u;
    GT_FRAME(0x420u);
    GT_LOCAL(Object_0880D054_2, local_4, 4u);
    const u32 block = self + 0x4C0u;
    state = word(game, self + 0x4C8u);
    if (state != 2u) return 2u;
    const u32 lock = self + 0x1C8u;
    gt_libc_page_heap_heap_lock(game, lock);
    u32 remaining = 2u;
    u32 sent = 0u;
    u32 index = 0u;
    do {
        const u32 slot_address = block + index;
        const u32 slot_byte = u8_at(game, slot_address);
        const u32 slot = (slot_byte - 1u) & 0xFFu;
        const u32 offset = slot * 0x3FCu;
        if (slot_byte != 0u) {
            const u32 total = word(game, block + 0x10u);
            --remaining;
            sent = 1u;
            put8(game, slot_address, static_cast<u8>(slot));
            u32 size = 0x3FCu;
            u32 length_byte = 0xFCu;
            if (total < offset + 0x3FCu) {
                size = total - offset;
                length_byte = size & 0xFFu;
            }
            put8(game, frame.at(1u), static_cast<u8>(slot));
            put8(game, frame.at(0u), static_cast<u8>(length_byte));
            put8(game, frame.at(2u), 0u);
            gt_libc_memcpy(game, &local_4, word(game, block + 0xCu) + offset, size);
            const u32 target = word(game, self + 0x538u);
            call_pointer(game, word(game, word(game, target) + 0xF4u), {target, 2u, index, 7u, frame.at(0u), 0x400u});
            if (remaining == 0u) {
                sent = 1u;
                break;
            }
        }
        ++index;
    } while (index != 4u);
    result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
    if (sent != 0u) return result;
    state = block + 8u;
    answer = word(game, block + 8u) ^ 2u;
    answer_2 = 0u < answer ? 1u : 0u; result = answer_2;
    if (answer_2 != 0u) return result;
    put(game, block + 8u, 0u);
    return 1u;
}

// 0x08ADDF88 (a0 = the object, a1 = a flag): fixed-point (12-bit) strength values from the halfwords +0x24 / +0x26 scaled by the words +0x2C / +0x30 of the table 0x08D40674 and the
// entry (halfword +0x20) * 8 + 0x34 / +0x38 of it, then by (halfword +0x2A * halfword +0x28) >> 7: with the flag set both go to 0x08AD8CB0(object + 0x3C, 2 / 3, value);
// otherwise the halfwords +0x40 / +0x42 of the object take them and the flag bits 4 / 8 of the words +0x3C / +0x3E are set when they changed (or were not marked). v0 follows the asm.
u32 store_scaled_values(Game &game, u32 self, u32 flag) {
    u32 result = 0u;
    u32 answer_8 = 0u;
    u32 answer_7 = 0u;
    u32 answer_6 = 0u;
    u32 answer_5 = 0u;
    u32 answer_4 = 0u;
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 updated_marks = 0u;
    GT_FRAME(0x10u);
    constexpr u32 kTable = &g_settings_pool;
    const auto scale = [](u32 value, u32 factor, unsigned shift) { return static_cast<u32>(static_cast<s32>(value * factor) >> shift); };
    const u32 marks = self + 0x3Cu;
    updated_marks = kTable;
    const u32 first = scale(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x24u))))), word(game, kTable + 0x2Cu), 12);
    const u32 second = scale(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x26u))))), word(game, kTable + 0x30u), 12);
    const u32 entry = kTable + (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x20u))))) << 3);
    u32 value_a = scale(first, word(game, entry + 0x34u), 12);
    u32 value_b = scale(second, word(game, entry + 0x38u), 12);
    const u32 gain = scale(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x2Au))))), static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x28u))))), 7);
    value_b = scale(value_b, gain, 12);
    value_a = scale(value_a, gain, 12);
    if (flag != 0u) {
        set_sound_parameter(game, marks, 2u, value_a);
        return set_sound_parameter(game, marks, 3u, value_b);
    }
    const u32 value_a_low = value_a;
    u32 low;
    answer = (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (marks + 2u))))) >> 2) & 1u; answer_4 = answer;
    bool skip_first = false;
    if (answer == 0u) {
        low = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x3Cu)))));
    } else {
        answer_2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x40u))))); answer_4 = answer_2;
        if (answer_2 == value_a_low) {
            answer_4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (marks + 2u)))));
            skip_first = true;
        } else {
            low = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x3Cu)))));
        }
    }
    if (!skip_first) {
        put16(game, self + 0x40u, static_cast<u16>(value_a_low));
        low |= 4u;
        put16(game, self + 0x3Cu, static_cast<u16>(low));
        answer_3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (marks + 2u))))) | 4u;
        put16(game, marks + 2u, static_cast<u16>(answer_3));
        answer_4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (marks + 2u)))));
    }
    answer_5 = (answer_4 >> 3) & 1u;
    if (answer_5 == 0u) {
        answer_7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x3Cu)))));
    } else {
        answer_6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x42u))))); result = answer_6;
        if (answer_6 == value_b) return result;
        answer_7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x3Cu)))));
    }
    put16(game, self + 0x42u, static_cast<u16>(value_b));
    answer_8 = answer_7 | (8u); result = answer_8;
    put16(game, self + 0x3Cu, static_cast<u16>(answer_8));
    updated_marks = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (marks + 2u))))) | 8u;
    put16(game, marks + 2u, static_cast<u16>(updated_marks));
    return result;
}

// 0x08B0562C (a0 = a vector, a1 = a second, a2 = the result): picks the unit axis least aligned with the vector's y (+4: below 0.5 in magnitude the y axis, else the x axis), builds
// the axis vector at sp, takes its product with the vector (0x08BAE264, pair -> 0x08C4ACC0 -> record -> 0x08BAE2B0 builds the result vector, 0x08BBBEF8 combines it with a1) and finally
// builds the result a2 from 0x08BAE264(a0, a1). v0 = the last call's.
void build_basis_vector(Game &game, u32 first, u32 second, u32 result) {
    GT_FRAME(0x70u);
    const float y = float_at(game, first + 4u);
    u32 axis;
    u32 pair_value;
    u32 record;
    u32 product;
    if (0.5f <= y || y <= -0.5f) {
        axis = frame.at(0x20u);
        pair_value = frame.at(0x10u);
        record = frame.at(0u);
        product = frame.at(0x2Cu);
        put_float(game, axis, 1.0f);
        put(game, axis + 4u, 0u);
        put(game, axis + 8u, 0u);
    } else {
        axis = frame.at(0x2Cu);
        pair_value = frame.at(0x18u);
        record = frame.at(4u);
        product = frame.at(0x20u);
        put_float(game, axis + 4u, 1.0f);
        put(game, axis, 0u);
        put(game, axis + 8u, 0u);
    }
    const u64 both = func_08BAE264(game, axis, first);
    const u32 pair_low = static_cast<u32>(both);
    const u32 pair_high = static_cast<u32>(both >> 32);
    put(game, pair_value + 4u, pair_high);
    put(game, frame.at(0x44u), pair_high);
    put(game, pair_value, pair_low);
    put(game, frame.at(0x40u), pair_low);
    const u32 vector_record = func_08C4ACC0(game, pair_value);
    put(game, record, vector_record);
    compute_cross_product(game, product, word(game, vector_record), word(game, vector_record + 4u));
    normalize_vector(game, second, product);
    const u64 both_2 = func_08BAE264(game, first, second);
    const u32 low = static_cast<u32>(both_2);
    const u32 high = static_cast<u32>(both_2 >> 32);
    put(game, frame.at(0x40u), low);
    put(game, frame.at(0x44u), high);
    put(game, frame.at(8u), low);
    put(game, frame.at(0xCu), high);
    compute_cross_product(game, result, low, high);
}

// 0x0881D18C: for an index a2 of 2 or more (else v0 = 1): the checked handle 0x0881BD98 fills at sp + 8 (null reports 0x08C98F48) gives an owner (0x0881B068) and 0x0881BF5C(owner, a2, a3,
// sp + 0x10, sp + 0xC) answers an entry index and a pair of words; a pair of -1 / -1 makes the text of nothing (0x08A97A6C with 0), otherwise the checked object a3[entry] (null reports
// 0x08C98EFC) has its virtual +0x3C asked and 0x0881A9CC(owner, a2, pair, the word at sp + 0xC, answer) gives the text; either text is moved into a0 (0x08A5BAD8) unless it is its own slot and released.
u32 format_indexed_entry(Game &game, u32 destination, u32 source, u32 index, u32 array) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_0881BF5C_4, local_C, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, local_10, 0x10u);
    if (static_cast<s32>(index) < 2) return static_cast<s32>(index) < 2 ? 1u : 0u;
    GT_LOCAL(u32, handle_slot, 8u);
    mCarCollection_holder_from(game, &handle_slot, source);
    const u32 handle = handle_slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 owner = func_0881B068(game, handle);
    gt_core_holder_destroy(game, &handle_slot);
    const u32 entry = parse_car_argument(game, owner, index, array, &local_10, &local_C);
    const u32 first = local_10.code_low;
    const u32 second = local_10.code_high;
    if (first == 0xFFFFFFFFu && second == 0xFFFFFFFFu) {
        GT_LOCAL(u32, slot, 4u);
        adhoc_new_bool_object(game, address_of(slot), 0u);
        if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
        return gt_core_holder_destroy(game, &slot);
    }
    const u32 object = word(game, array + (entry << 2));
    const u32 extra = local_C.index;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    const u32 text = CarCollection_get_flg(game, owner, index, first, second, extra, answer);
    adhoc_new_bool_object(game, address_of(local_0), text);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x0881D18Cu, MCarCollection_getFlg, Word, (Game &game, u32 destination, u32 source, u32 index, u32 array)) {
    return format_indexed_entry(game, destination, source, index, array);
}

GT_FUNCTION(0x08887678u, notify_container_entries_2, Void, (Game &game, Ptr<Object_08887678> container, u32 argument_value, Ptr<Object_08887678_2> source)) {
    notify_container_entries(game, container, argument_value, source);
}

GT_FUNCTION(0x088B6F80u, range_through_polygon_nearest_2, Void, (Game &game, Ptr<Object_088B5DA4> object, s32 index, Ptr<Object_088B6F80_2> point)) {
    range_through_polygon_nearest(game, object, index, point);
}

GT_FUNCTION(0x088B70DCu, range_through_polygon_by_side_2, Void, (Game &game, Ptr<Object_088B5DA4> object, s32 index, s32 flag, Ptr<Object_088B6F80_2> point)) {
    range_through_polygon_by_side(game, object, index, flag, point);
}

GT_FUNCTION(0x088EDEB4u, send_pending_packets_2, Word, (Game &game, Ptr<Object_088ECF3C> self)) {
    return send_pending_packets(game, self);
}

GT_FUNCTION(0x089D0704u, mListBox_construct, Void, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    construct_with_strings(game, self);
}

GT_FUNCTION(0x089F9860u, mFaceColorInterpolator_insert_default_record, Word, (Game &game, Ptr<mFaceColorInterpolator> self, s32 index)) {
    return insert_default_record(game, self, index);
}

GT_FUNCTION(0x08ABADE0u, make_request_record_2, Word, (Game &game, Ptr<Object_08ABA43C> owner, Ptr<Object_08ABADE0_1> request, u32 flag_word, float first, float second)) {
    return make_request_record(game, owner, request, flag_word, first, second);
}

// 0x08AD7EB0 (a0 = the object, a1 = the side (0 or 1), a2 = a value (signed); v0 = as the asm leaves it; the result is the float stored at object + 4 + side * 16 + 0xC): each side's record at
// object + 4 + side * 16 holds a signed byte index at +5 into the table at word(object + 0x24) of 16-byte entries (halfwords +2, +4, +6), and the other side's index sits at object + (1 - side) * 16 + 9 (negative: none).
// With a position ratio r = (value - other.h4) / (own.h2 - other.h4) when the value is below own.h2, or (other.h2 - value) / (other.h2 - own.h4) when it is above own.h4 (both float quotients of
// the integer differences), a ratio of 0 or less (or a NaN) stores 0.0; otherwise (and when there is no ratio: a negative other index, or a value between own.h2 and own.h4, which use pi/2 directly)
// x = r * pi/2 (pi/2 = 0x3FC90FDB) and the result is |x * (1 + x^2 * (x^2 * (x^2 * 1.6e-6... - 8.3e-5...) + 0.00833...) - 0.16666...)| * (own.h6 * 2^-14) * float(object + 0x3C)): the usual short sine polynomial, with the constants
// 0x362E9C4A, 0x394FB221, 0x3C08873E, 0x3E2AAAA4, 0x38800000 as the asm has them.
GT_FUNCTION(0x08ADDF88u, store_scaled_sine_values, Word, (Game &game, Ptr<Object_08ADDF88> self, u32 flag)) {
    return store_scaled_values(game, self, flag);
}

GT_FUNCTION(0x08AE8D50u, apply_event_to_slots_2, Void, (Game &game, Ptr<Object_08AE8D50> object, Ptr<Object_08AE8D50_1> event)) {
    apply_event_to_slots(game, object, event);
}

GT_FUNCTION(0x08B0562Cu, build_basis_vector_2, Void, (Game &game, Ptr<Object_08B0562C> first, u32 second, u32 result)) {
    build_basis_vector(game, first, second, result);
}

GT_FUNCTION(0x08B2A438u, mix_data_block, Void, (Game &game, Ptr<Object_08B2A438> block, u32 data, u32 key, u32 round_flag_word, float first, float second)) {
    mix_block(game, block, data, key, round_flag_word, first, second);
}

GT_FUNCTION(0x08B7634Cu, count_values_in_nodes_2, Word, (Game &game, Ptr<Object_08B76150> target, Ptr<Object_08B7634C_1> node)) {
    return count_values_in_nodes(game, target, node);
}

GT_FUNCTION(0x08B77E28u, close_stream_2, Word, (Game &game, Ptr<Object_08B6197C_1> stream)) {
    return close_stream(game, stream);
}

} // namespace gt::game
