// Functions from 08908000 on, in address order.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Clips three parameter intervals against each other. For k = 0..2, with x = a1[k], d = a1[k+3], lo = a0[k] and hi = a0[k+3]:
// when |d| < 1e-5 the interval is empty and the function returns 0 if x < lo or hi < x; otherwise the bounds (hi - x) / d and
// (lo - x) / d (smaller first) narrow the running range [best_lo, best_hi] (starting at -FLT_MAX..FLT_MAX). An empty
// running range returns 0; otherwise it is written to a2 (lower) and a3 (upper) and the function returns 1. v1 is left at 3.
GT_FUNCTION(0x08908260u, intersect_ray_with_box, Word, (Game &game, Ptr<float> lo_base, Ptr<float> x_base, Ptr<float> out_lo, Ptr<float> out_hi)) {
    const float epsilon = std::bit_cast<float>(0x3727C5ACu);
    float best_lo = std::bit_cast<float>(0xFF7FFFFFu);
    float best_hi = std::bit_cast<float>(0x7F7FFFFFu);
    for (u32 k = 0; k < 3u; ++k) {
        const float x = x_base[k];
        const float d = x_base[k + 3u];
        const float lo = lo_base[k];
        const float hi = lo_base[k + 3u];
        const float magnitude = d < 0.0f ? -d : d;
        if (magnitude < epsilon) {
            if (x < lo || hi < x) {
                return 0u;
            }
        }
        const float a = (hi - x) / d;
        const float b = (lo - x) / d;
        const float first = a < b ? a : b;
        const float second = a < b ? b : a;
        if (best_lo < first) best_lo = first;
        if (second < best_hi) best_hi = second;
        if (best_hi < best_lo) {
            return 0u;
        }
    }
    *out_lo = best_lo;
    *out_hi = best_hi;
    return 1u;
}

// func_08AF6D14 with other constants:
GT_FUNCTION(0x08908DB8u, func_08908DB8, Word, (Game &game, Ptr<Object_08908DB8> self)) {
    return self->tag + 0xBCB0AFD0u == 0u ? 1u : 0u;
}

// The vertex furthest along a direction (or against it) among those a list indexes, or 0.
GT_FUNCTION(0x08908E4Cu, find_extreme_vertex, Word, (Game &game, Ptr<Object_08908E4C> self, Ptr<Vector3> direction, u32 against_flag)) {
    const bool against = (against_flag & 0xFFu) != 0u;
    const s32 count = static_cast<s32>(self->count);
    Ptr<Vector3> best = 0u;
    if (count > 0) {
        Ptr<Object_08908E4C_element> element = self->f24;
        const Ptr<Vector3> vertices = self->vertices;
        const float z = direction->z;
        const float x = direction->x;
        const float y = direction->y;
        float furthest = -100.0f;
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Vector3> vertex = vertices + (static_cast<u32>(element->vertex_index) << 4);
            ++element;
            const float along_x = hot::psp_mul(vertex->x, x);
            const float along_y = hot::psp_mul(vertex->y, y);
            const float along_z = hot::psp_mul(vertex->z, z);
            const float distance = hot::psp_mul(against ? -1.0f : 1.0f, (along_x + along_y) + along_z);
            if (furthest < distance) {
                furthest = distance;
                best = vertex;
            }
        }
    }
    return best;
}

GT_FUNCTION(0x08908EF0u, func_08908EF0, Void, (Game &game, Ptr<Object_08908EF0> self, u32 owner)) {
    func_08BD5B0C(game, owner, address_of(self->fC));
}

GT_FUNCTION(0x08908F00u, apply_to_members, Void, (Game &game, Ptr<Object_08908F00> self, u32 target)) {
    {
        GT_FRAME(0x10u);
        func_08BD5AF4(game, target, address_of(self->f1C));
        apply_to_each_array_word(game, target, address_of(self->f20), self->word_count);
    }
    apply_to_each_table_entry(game, target, address_of(self->f24), self->entry_count);
}

GT_FUNCTION(0x08909038u, find_nearest_facing_plane, Word, (Game &game, Ptr<Object_08909038> mesh, Ptr<Vector3> point, u32 positive_side)) {
    constexpr float kFloatMax = 3.4028234663852886e38f;
    GT_FRAME(0x40u);
    const float sign = (positive_side & 0xFFu) != 0u ? 1.0f : -1.0f;

    Ptr<Vector4> best = 0u;
    float best_distance = kFloatMax;
    u32 count = mesh->count;
    for (u32 i = 0u; i < count; ++i) {
        const Ptr<Object_08909038_face> face = mesh->f24 + i * 16u;
        const Ptr<Vector4> plane = mesh->planes + face->f0 * 16u;
        float side = hot::psp_mul(plane->x, point->x);
        side = side + hot::psp_mul(plane->y, point->y);
        side = side + hot::psp_mul(plane->z, point->z);
        side = side + plane->w;
        side = hot::psp_mul(sign, side);
        if (!(0.0f < side)) continue;
        const float distance = get_min_squared_distance(game, pointer_cast<Object_08908DD0>(face), point);
        count = mesh->count;  // read again after each call
        if (distance < best_distance) {
            best_distance = distance;
            best = plane;
        }
    }
    return best;
}

// 0x08909520 (a0 = table holder, a1 = key): 0x08909468() answers a best match directly (its nonzero v0 is the
// answer and the flag byte is 1). Otherwise the array at +0x14 (count words at +0x10, entries 0x40 bytes) is scanned:
// each entry goes to 0x08908F70(entry, a1), whose v1 is the score compared as a float against 0x7F7FFFFF and then
// against the best so far; the entry with the lowest score is v0 (0 if none compared lower). v1 is the byte flag read
// back out of the frame word the asm stores it in.
GT_FUNCTION(0x08909520u, find_best_entry, DoubleWord, (Game &game, Ptr<Object_08909468> self, Ptr<Vector3> key)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    const Ptr<Object_08908F70> first = find_first_entry_in_front(game, self, key);
    u32 flag = 1u;
    Ptr<Object_08908F70> answer = first;
    if (first == 0u) {
        flag = 0u;
        if (static_cast<s32>(self->count) > 0) {
            float best = std::bit_cast<float>(0x7F7FFFFFu);
            Ptr<Object_08908F70> best_entry = 0u;
            u32 index = 0u;
            for (;;) {
                const Ptr<Object_08908F70> entry = self->entries + (index << 6u);
                const u64 score = find_nearest_entry(game, entry, key);
                bits(local_14) = static_cast<u32>(score >> 32);
                index += 1u;
                const float value = local_14;
                local_10 = static_cast<u32>(score);
                const bool lower = value < best;
                local_20 = static_cast<u32>(score);
                local_24 = static_cast<u32>(score >> 32);
                if (lower) {
                    best = value;
                    best_entry = entry;
                }
                if (static_cast<s32>(index) >= static_cast<s32>(self->count)) break;
            }
            answer = best_entry;
        }
    }
    put8(game, frame.at(4u), flag);
    return pair(answer, word(game, frame.at(4u)));
}

// 0x08909628 (a0 = the object; v0 = 1 when the kind at +0xC is 3 or 4, else 0): the object's word +4 is set to 1 and its byte +0x15 cleared; a kind
// below 7 selects one of the jump table's handlers at 0x08C8A578, whose cases touch the byte +1, the byte +0x14, the byte +0x15 and the word +4. A
// kind of 3 or 4 with a non-zero word +0x10 then sets the byte +0x15 and the word +4 to 1.
GT_FUNCTION(0x08909628u, reset_state_by_kind, Word, (Game &game, Ptr<Object_08909628> object)) {
    const u32 kind = object->kind;
    object->f4 = 0x1u;
    object->f15 = 0u;
    if (kind < 0x7u) {
        switch (kind) {
        case 0x1u:
            object->f1 = 0u;
            break;
        case 0x2u:
            object->f1 = 0x1u;
            break;
        case 0x3u:
        case 0x6u:
            object->f14 = 0x1u;
            object->f4 = 0x2u;
            break;
        case 0x4u:
            object->f4 = 0x2u;
            object->f14 = 0u;
            break;
        case 0x5u:
            object->f14 = 0x1u;
            object->f15 = 0x1u;
            object->f4 = 0x1u;
            break;
        default:
            break;
        }
    }
    if (kind - 0x3u >= 0x2u) {
        return 0u;
    }
    if (object->f10 != 0u) {
        object->f15 = 0x1u;
        object->f4 = 0x1u;
    }
    return 0x1u;
}

// reset_script_binding_record with other constants:
GT_FUNCTION(0x089096D8u, reset_to_defaults, Void, (Game &game, Ptr<Object_08909628> self)) {
    self->f8 = 0x3D051EB8u;
    self->kind = 3u;
    self->f18 = 0x3F800000u;
    self->f14 = 1u;
    self->width = 1920u;
    self->height = 1080u;
    self->f24 = 0xBF000000u;
    self->f28 = 0x3E619B91u;
    self->f2C = 0u;
    self->f0 = 0u;
    self->f1 = 0u;
    self->f4 = 1u;
    self->f10 = 0u;
    self->f15 = 0u;
    reset_state_by_kind(game, self);
}

// reset_script_binding_record(this): the record at this takes its start values (floats 0.03, 1.0, -0.5, 0.2199, ints 3, 1920, 1080, flags).
GT_FUNCTION(0x0890974Cu, reset_script_binding_record, Void, (Game &game, Ptr<Object_08909628> self)) {
    self->f8 = 0x3D051EB8u;
    self->kind = 3u;
    self->f18 = 0x3F800000u;
    self->f14 = 1u;
    self->width = 1920u;
    self->height = 1080u;
    self->f24 = 0xBF000000u;
    self->f28 = 0x3E619B91u;
    self->f2C = 0u;
    self->f0 = 0u;
    self->f1 = 0u;
    self->f4 = 1u;
    self->f10 = 0u;
    self->f15 = 0u;
    reset_state_by_kind(game, self);
}

// 1, or the word at +4 when the object is on and byte +0x15 is clear.
GT_FUNCTION(0x089097C0u, get_conditional_object_word, Word, (Game &game, Ptr<Object_089097C0> self)) {
    u32 result = 1u;
    if (self->f0 != 0u && self->f15 == 0u) result = self->f4;
    return result;
}

// A byte of the object, or whether its flag byte equals "requested_state is zero".
GT_FUNCTION(0x089097F0u, get_state_byte_or_flag_match, Word, (Game &game, Ptr<Object_089097F0> self, u32 requested_state)) {
    const u32 wanted = requested_state == 0u ? 1u : 0u;
    if (static_cast<s32>(self->f4) < 2) {
        return self->state_byte;
    }
    return (wanted ^ self->f14) == 0u ? 1u : 0u;
}

// Toggles the byte at a0+1 while the word at a0+0xC is zero.
GT_FUNCTION(0x08909818u, toggle_flag_if_kind_zero, Word, (Game &game, Ptr<Object_08909818> self)) {
    const u32 busy = self->busy;
    if (busy != 0u) return busy;
    const u32 value = (self->f1 ^ 1u) != 0u ? 1u : 0u;
    self->f1 = static_cast<u8>(value);
    return value;
}

// Value of a linear ramp at a frame.
GT_FUNCTION(0x0890983Cu, get_ramp_value_at_frame, Float, (Game &game, Ptr<Object_0890983C> self, u32 frame)) {
    float value = 0.0f;
    const u32 answer = self->answer;
    if (answer != 0u) {
        const s32 count = static_cast<s32>(self->count);
        const u32 last = static_cast<u32>(count) - 1u;
        const float span = static_cast<float>(static_cast<s32>(last));
        if (count < 2) {
            const u32 rising = self->rising;
            const float amplitude = self->amplitude;
            value = hot::psp_mul(rising != 0u ? -1.0f : 1.0f, amplitude);
        } else {
            const u32 forward = self->forward;
            const float amplitude = self->amplitude;
            const u32 position = forward == 0u ? last - frame : frame;
            const u32 twice = (position << 1) - last;
            value = hot::psp_mul(amplitude, static_cast<float>(static_cast<s32>(twice))) / span;
        }
    }
    return value;
}

// forward_value_to_children(this, x): func_08AF128C(child, x) for the children this[1] and (when set) this[2]; for this[3], when set, as the tail call.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[2] set (the second call); this[3] null (returns
// 0).
GT_FUNCTION(0x089098B8u, forward_value_to_children, Void, (Game &game, Ptr<Object_089098B8> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        func_08AF128C(game, self->first_child, x);
        const Ptr<Object_08AF128C> second = self->second_child;
        if (second != 0u) func_08AF128C(game, second, x);
    }
    const Ptr<Object_08AF128C> third = self->fC;
    if (third != 0u) func_08AF128C(game, third, x);
}

GT_FUNCTION(0x08909998u, func_08909998, Void, (Game &game, Ptr<Object_088FC45C_1> self, u32 a1)) {
    push_back_word(game, self->word_list, a1);
}

// func_089099A0(this) -> the u16 that this->ptr10 points to, or 0.
GT_FUNCTION(0x089099A0u, func_089099A0, Word, (Game &game, Ptr<Object_089099A0> sub)) {
    const Ptr<u16> p = sub->table;
    return p != 0u ? u32(*p) : 0u;
}

GT_FUNCTION(0x089099ECu, func_089099EC, Word, (Game &game, Ptr<Object_089099B8> self, u32 a1)) {
    self->key = 0u;
    return reset_record_for_new_key(game, self, a1);
}

GT_FUNCTION(0x089099F4u, func_089099F4, Void, (Game &game, Ptr<Object_089099B8> self, u32 a1)) {
    self->key = 0u;
    reset_record_for_new_key(game, self, a1);
}

GT_FUNCTION(0x08909A28u, func_08909A28, Word, (Game &game, Ptr<Object_089099A0> self)) {
    const Ptr<u16> p = self->table;
    return p != 0u ? p + 0x2u : 0u;
}

// get_counted_array_end(this) -> the address after the u16-counted array at this->ptr10 (count, then count
// halves), or NULL; func_08909A28(this) -> the array's first element (ptr10 + 2), or NULL.
GT_FUNCTION(0x08909A38u, get_counted_array_end, Word, (Game &game, Ptr<Object_089099A0> self)) {
    const Ptr<u16> p = self->table;
    return p != 0u ? p + (u32(*p) << 1) + 0x2u : 0u;
}

// 0x08909AF0 (a1 = three floats): tail call update_cached_nearest_node with them in $f12-$f14.
GT_FUNCTION(0x08909AF0u, func_08909AF0, Void, (Game &game, Ptr<Object_089099A0> self, Ptr<Vector3> floats)) {
    const float x = floats->x;
    const float y = floats->y;
    const float z = floats->z;
    update_cached_nearest_node(game, self, x, y, z);
}

// convert_and_forward_value(this, x) -> func_08909AF0(this, get_active_object_vector(x)).
GT_FUNCTION(0x08909B00u, convert_and_forward_value, Void, (Game &game, Ptr<Object_089099A0> self, u32 a1)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_active_object_vector(game, a1);
    }
      // the tail call leaves it in v0
    func_08909AF0(game, self, value);
}

// func_08938EF0 with other constants:
GT_FUNCTION(0x08909C74u, func_08909C74, Word, (Game &game, Ptr<Object_08909C74> self, u32 index)) {
    const u32 answer = self->answer;
    const u32 offset = index << 4;
    return answer + offset;
}

// 0x08909C84 (a0 = object): v0 = (0x08909B60(a0) - word at +0x34) >> 4, logical — the number of 16-byte entries between two pointers.
GT_FUNCTION(0x08909C84u, get_nearest_node_index, Word, (Game &game, Ptr<Object_08909B60> self, float x, float y, float z)) {
    GT_FRAME(0x10u);
    return (find_nearest_grid_node(game, self, x, y, z) - self->base_address) >> 4;
}

// relocate_block_pointers(header = a0): rebases the pointers of a block that was built at another address. delta = header - header[4]; header[4] = header;
// header[0x14] += delta (the table of count = (h[0x10] as u16) * (h[0x12] as u16) entries, signed count above zero);
// every non-zero table entry gets + delta and is the head of a zero-terminated chain of words that each get + delta too; then header[0x34] += delta and
// header[0x30] entries of 16 bytes each starting there have their first word += delta. v0 = the last value stored.
// Branches the routes do not take (checked against the asm by hand): a product <= 0 (no table), a zero table entry, an empty chain and a header[0x30] of
// zero; every compared case had a table with non-empty chains.
GT_FUNCTION(0x08909CB4u, relocate_block_pointers, Void, (Game &game, Ptr<Object_08909CB4> header)) {
    u32 first_count = header->first_count;
    u32 second_count = header->second_count;
    const Ptr<Object_08909CB4> old_base = header->old_base;
    const Ptr<Object_08909CB4_entry> old_table = header->old_table;
    header->old_base = header;
    const u32 delta = header - old_base;
    Ptr<Object_08909CB4_entry> table = delta + old_table;
    const u32 count = first_count * second_count;
    header->old_table = table;
    if (signed_of(count) > 0) {
        u32 index = 0u;
        for (;;) {
            const Ptr<Object_08909CB4_entry> entry = table + (index << 2);
            const u32 head = entry->head;
            if (head != 0u) {
                Ptr<u32> chain = delta + head;
                entry->head = chain;
                u32 link = *chain;
                if (link != 0u) {
                    do {
                        *chain = delta + link;
                        ++chain;
                        link = *chain;
                    } while (link != 0u);
                }
                first_count = header->first_count;
                second_count = header->second_count;
            }
            ++index;
            if (!(signed_of(index) < signed_of(second_count * first_count))) break;
            table = header->old_table;
        }
    }
    const u32 old_blocks = header->old_blocks;
    const u32 blocks = header->blocks;
    const u32 first_block = delta + old_blocks;
    header->old_blocks = first_block;
    if (blocks == 0u) {
        return;
    }
    Ptr<Object_08909CB4_cursor> cursor = first_block;
    for (u32 done = 1u;; ++done) {
        const u32 moved = delta + cursor->f0;
        cursor->f0 = moved;
        ++cursor;
        if (blocks == done) break;
    }
}

GT_FUNCTION(0x0890AE5Cu, func_0890AE5C, Void, (Game &game, u32 value)) {
    g_entry_key = value;
}

// 0x0890AE68 (a0 = a word stored in the opposite byte order): v0 = 1 when its byteswap equals 0x08B29E88(0), else 0.
GT_FUNCTION(0x0890AE68u, is_buffer_crc_valid, Word, (Game &game, Ptr<Object_0890AE68> self, Ptr<u8> buffer, u32 length)) {
    GT_FRAME(0x10u);
    const u32 stored = self->stored_checksum;
    const u32 crc = gt_game_crc32(game, 0u, buffer, length);
    return (__builtin_bswap32(stored) ^ crc) < 1u ? 1u : 0u;
}

GT_FUNCTION(0x0890AE9Cu, func_0890AE9C, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEA4u, func_0890AEA4, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEACu, func_0890AEAC, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEB4u, func_0890AEB4, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEBCu, func_0890AEBC, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEC4u, func_0890AEC4, Void, (Game &)) {
}

GT_FUNCTION(0x0890AECCu, func_0890AECC, Word, (Game &game, Ptr<Object_0890AECC> self, u32 value)) {
    const Ptr<Object_0890AECC_result> result = self->f0;
    result->f4 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0890AED8u, func_0890AED8, Void, (Game &)) {
}

// func_0887C9D0 with other constants:
GT_FUNCTION(0x0890AEE0u, func_0890AEE0, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x0890AEF0u, func_0890AEF0, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEF8u, func_0890AEF8, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF00u, func_0890AF00, Void, (Game &)) {
}

// func_08886FE8 with other constants:
GT_FUNCTION(0x0890AF08u, func_0890AF08, Void, (Game &game, u32, Ptr<Object_0890AF08_1> object)) {
    constexpr u32 kOne = 0x3F800000u;
    object->f8 = kOne;
    object->f0 = kOne;
    object->f4 = kOne;
}

// func_0890AF20(-, vec3 *out): *out = {1, 1, 1}.
GT_FUNCTION(0x0890AF20u, func_0890AF20, Void, (Game &game, u32, Ptr<Object_0890AF20_1> object)) {
    constexpr u32 kOne = 0x3F800000u;
    object->f8 = kOne;
    object->f0 = kOne;
    object->f4 = kOne;
}

GT_FUNCTION(0x0890AF38u, func_0890AF38, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF40u, func_0890AF40, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AF48u, func_0890AF48, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF50u, func_0890AF50, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF58u, func_0890AF58, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF60u, func_0890AF60, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF68u, func_0890AF68, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF70u, func_0890AF70, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF78u, func_0890AF78, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF80u, func_0890AF80, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AF88u, func_0890AF88, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AF90u, func_0890AF90, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF98u, func_0890AF98, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFA0u, func_0890AFA0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFA8u, func_0890AFA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFB0u, func_0890AFB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFB8u, func_0890AFB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890B004u, func_0890B004, Void, (Game &)) {
}

GT_FUNCTION(0x0890B00Cu, func_0890B00C, Void, (Game &)) {
}

GT_FUNCTION(0x0890B06Cu, find_flag_bit_index, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    constexpr u32 kTable = &g_flag_bit_index_table;
    constexpr u32 kEnd = kTable + 8u;
    local_0 = value;
    const Ptr<Object_08BDA464_result> found = find_lower_bound_by_name(game, kTable, kEnd, address_of(local_0));
    return found != kEnd ? u32(found->bit_index) : 0xFFFFFFFFu;
}

GT_FUNCTION(0x0890B3D0u, func_0890B3D0, Void, (Game &game, Ptr<Object_0890B3D0> self)) {
    self->fE4 = 0u;
}

GT_FUNCTION(0x0890B3D8u, func_0890B3D8, Void, (Game &game, Ptr<Object_08869D04_1> self)) {
    self->entry_count = 0u;
}

// 0x0890B428: address of element `index` (a1) of the 12-byte records at self + 0x44, or 0 when the signed index is
// not below the count at self + 0x5C.
GT_FUNCTION(0x0890B428u, get_entry_at, Word, (Game &game, Ptr<Object_0890B428> self, s32 index)) {
    u32 address = 0u;
    if (index < static_cast<s32>(self->entry_count))
        address = self + static_cast<u32>(index) * 12u + 0x44u;
    return address;
}

// 0x0890B454 (self = table, index = index): looked up entry's byte +8 (0x0890B428(self, index) gives it, 0 when out of range); 0 when null.
GT_FUNCTION(0x0890B454u, get_entry_byte, Word, (Game &game, Ptr<Object_0890B428> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0890B454_found> found = get_entry_at(game, self, index);
    u32 value = 0u;
    if (found != 0u) value = found->f8;
    return value;
}

// Whether any of the 12-byte entries has its flag set.
GT_FUNCTION(0x0890B480u, has_flagged_entry, Word, (Game &game, Ptr<Object_0890B480> self)) {
    const s32 count = static_cast<s32>(self->count);
    u32 found = 0u;
    for (s32 i = 0; i < count; ++i) {
        if (self->entries[i].f0 != 0u) {
            found = 1u;
            break;
        }
    }
    return found;
}

// get_live_target_word with other constants:
GT_FUNCTION(0x0890B4C8u, get_entry_word, Word, (Game &game, Ptr<Object_0890B428> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<u32> found = get_entry_at(game, self, index);
    return found != 0u ? u32(*found) : 0u;
}

GT_FUNCTION(0x0890B4F4u, func_0890B4F4, Void, (Game &)) {
}

GT_FUNCTION(0x0890B4FCu, func_0890B4FC, Void, (Game &)) {
}

// init_or_destroy_global_holder with other constants:
GT_FUNCTION(0x0890B504u, init_or_destroy_global_object, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return Class_08CC5690_construct(game, &g_view_object, text_08CA1738);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return Class_08CC5690_destroy(game, &g_view_object);
    return 0xFFFFu;
}

// reset_all_channels(this): reset_channels_and_cursor on the members at +0x20, +0x10 and +0x28.
GT_FUNCTION(0x0890B56Cu, reset_all_channels, Void, (Game &game, Ptr<Object_08869D04_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)reset_channels_and_cursor(game, pointer_cast<Object_08AF1490>(self->target_slot.f0));
        (void)reset_channels_and_cursor(game, pointer_cast<Object_08AF1490>(self->channels));
    }
    reset_channels_and_cursor(game, pointer_cast<Object_08AF1490>(self->secondary_channels));
}

// reset_all_channels_and_continue(this): reset_all_channels(this), then func_0890B3D8(this) (tail call).
GT_FUNCTION(0x0890B5A0u, reset_all_channels_and_continue, Void, (Game &game, Ptr<Object_08869D04_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)reset_all_channels(game, self);
    }
    func_0890B3D8(game, self);
}

// Passes one of two members on, by the selector (0 or 5).
GT_FUNCTION(0x0890B5C8u, reset_selected_channels, Void, (Game &game, Ptr<Object_0890B5C8> self, u32 selector)) {
    if (selector == 0u) {
        reset_channels_and_cursor(game, self->f20);
    } else if (selector == 5u) {
        reset_channels_and_cursor(game, self->f28);
    }
}

// free_lists_and_records(this): reset_and_free_nodes on the members at +0x20, +0x10 and +0x28, then free_record_vector on
// the one at +0x0.
GT_FUNCTION(0x0890B5F0u, free_lists_and_records, Void, (Game &game, Ptr<Object_08869D04_1> self)) {
    {
        GT_FRAME(0x10u);
        for (const u32 member : {0x20u, 0x10u, 0x28u}) (void)reset_and_free_nodes(game, word(game, self + member));
    }
    free_record_vector(game, self->root);
}

// 0x0890BCA8 (a0 = self, a1 = argument): copies the 0x30 bytes at frame+0x40 down to frame+0 (the last word from frame+0x70 to frame+0x30),
// after 0x08AF4DF4 filled frame+0x40; then 0x0890B92C on (self, frame, 0, 0).
GT_FUNCTION(0x0890BCA8u, build_and_render_view, Word, (Game &game, Ptr<Object_08869D04_1> self, u32 argument_value)) {
    GT_FRAME(0x90u);
    construct_viewport_bounds(game, frame.at(0x40u), argument_value, 0u);
    u32 src = frame.at(0x40u);
    u32 dst = frame.at(0u);
    const u32 end = frame.at(0x70u);
    do {
        for (u32 k = 0u; k < 16u; k += 4u) put(game, dst + k, word(game, src + k));
        src += 0x10u;
        dst += 0x10u;
    } while (src != end);
    put(game, dst, word(game, src));
    return render_view(game, self, frame.at(0u), 0u);
}

} // namespace gt::game
