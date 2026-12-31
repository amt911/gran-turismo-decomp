// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void copy4(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i < 4u; ++i) put(rt, to + 4u * i, word(rt, from + 4u * i));
}

u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

u32 row_of(Game &game, u32 object, u32 index) {
    return call_virtual(game, object, 0xC4u, {object, 0u, index}).v0;
}

void fill_halfwords(Game &game, u32 object, u32 fields, u32 table, u32 slot) {
    for (u32 i = 0u; i < 18u; ++i) {
        const u32 entry = word(game, table + 4u * i);
        if (entry == 0u) return;
        if (s8_at(game, entry) == 0) return;
        put16(game, fields + 2u + 2u * i, call_virtual(game, object, slot, {object, entry}).v0);
    }
}

bool key_less(Runtime &rt, u32 left, u32 right) {
    const u32 left_flag = u8_at(rt, left);
    const u32 right_flag = u8_at(rt, right);
    if (left_flag == 0u && right_flag != 0u) return true;
    if (left_flag != 0u && right_flag == 0u) return false;
    const s32 left_length = static_cast<s32>(word(rt, left + 8u));
    const s32 right_length = static_cast<s32>(word(rt, right + 8u));
    if (left_length != right_length) return left_length < right_length;
    if (left_length <= 0) return false;
    const u32 left_data = word(rt, left + 4u);
    const u32 right_data = word(rt, right + 4u);
    for (s32 i = 0; i < left_length; ++i) {
        const u32 a = u8_at(rt, left_data + static_cast<u32>(i));
        const u32 b = u8_at(rt, right_data + static_cast<u32>(i));
        if (a < b) return true;
        if (b < a) return false;
    }
    return false;
}

void copy_words(Runtime &rt, u32 to, u32 from, u32 bytes) {
    for (u32 offset = 0u; offset < bytes; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

u32 copy_comparator(Game &game, u32 to, u32 from, u32 tag) {
    u32 result = 0u;
    put(game, to, word(game, from));
    for (u32 offset = 0x04u; offset <= 0x0Cu; offset += 4u) put(game, to + offset, word(game, from + offset));
    put8(game, to + 0x10u, u8_at(game, from + 0x10u));
    put8(game, to + 0x11u, u8_at(game, from + 0x11u));
    for (u32 offset = 0x14u; offset <= 0x38u; offset += 4u) put(game, to + offset, word(game, from + offset));
    const u32 bytes = (word(game, from + 0x40u) - word(game, from + 0x3Cu)) & 0xFFFFFFF0u;  // `ins game.rt, zero, 0, 4`
    put(game, to + 0x3Cu, 0u);
    put(game, to + 0x40u, 0u);
    put(game, to + 0x44u, 0u);
    const u32 storage = allocate_memory(game, bytes, 4u);
    put(game, to + 0x44u, storage + bytes);
    put(game, to + 0x3Cu, storage);
    put(game, to + 0x40u, storage);
    result = copy_block_range(game, word(game, from + 0x3Cu), word(game, from + 0x40u), storage);
    put(game, to + 0x40u, result);
    put(game, to + 0x48u, word(game, from + 0x48u));
    return result;
}

void destroy_comparator(Game &game, u32 object, u32 tag) {
    func_08BF5B28(game, word(game, object + 0x3Cu), word(game, object + 0x40u));
    const u32 begin = word(game, object + 0x3Cu);
    if (begin == 0u) return;
    free_memory(game, begin);
}

u32 pool_row(Game &game, u32 key_slot, u32 size) {
    const u32 registry = get_size_class_pools(game);
    put(game, key_slot, size);
    u32 row = word(game, registry + 0x34u);
    if (row == 0u || word(game, row + 0x10u) != size) {
        row = word(game, find_upper_bound(game, word(game, registry + 0x24u), word(game, registry + 0x28u), key_slot, 0x08BB1B40u));
        put(game, registry + 0x34u, row);
    }
    return row;
}

u32 pool_push(Runtime &rt, u32 row, u32 item) {
    const u32 count = word(rt, row + 0x1Cu);
    const u32 head = word(rt, row + 0xCu);
    put(rt, row + 0x1Cu, count - 1u);
    put(rt, item, head);
    put(rt, row + 0xCu, item);
    return count - 1u;
}

u32 release_counted(Game &game, u32 key_slot, u32 node) {
    const u32 count = word(game, node + 0x10u) - 1u;
    put(game, node + 0x10u, count);
    if (count != 0u) return count;
    const u32 payload = word(game, node + 0xCu);
    const u32 payload_row = pool_row(game, key_slot, 4u);
    if (payload != 0u) (void)pool_push(game, payload_row, payload);
    put(game, node + 0xCu, 0u);
    release_node_chain(game, node);
    const u32 node_row = pool_row(game, key_slot, 0x14u);
    return pool_push(game, node_row, node);
}

void pool_setup(Game &game) {
    constexpr u32 state = &g_pool_state;
    constexpr u32 guard = &g_pool_state_is_ready;
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, state + 0x18u, 0x1001u);
    put(game, state, 0u);
    put(game, state + 4u, 0u);
    put(game, state + 8u, 0u);
    put(game, state + 0x14u, &g_pool_list_sentinel);
    put(game, state + 0x1Cu, 0u);
    put(game, state + 0x20u, 0u);
    put(game, state + 0x24u, 0u);
    put(game, state + 0xCu, &g_pool_list_sentinel);
    put(game, state + 0x10u, 0u);
    cxa_guard_release(game, guard);
    libc_atexit(game, 0x088B8234u);
}

void pool_release(Runtime &rt, u32 block) {
    constexpr u32 state = &g_pool_state;
    u32 at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < block;
        const u32 next = word(rt, at);
        if (below && block < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || block < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    const u32 after = word(rt, at);
    if (block + (size << 3u) != after) {
        put(rt, block, after);
    } else {
        put(rt, block + 4u, size + word(rt, after + 4u));
        put(rt, block, word(rt, after));
    }
    const u32 at_size = word(rt, at + 4u);
    if (block != at + (at_size << 3u)) {
        put(rt, at, block);
    } else {
        put(rt, at + 4u, at_size + word(rt, block + 4u));
        put(rt, at, word(rt, block));
    }
    put(rt, state + 0x14u, at);
}

} // namespace

// 0x0888329C (self = a0, resource = a1). A null a1 returns at once (v0 untouched). Otherwise func_0886F8D4(resource) answers
// an object, and a null answer returns too (v0 = 0). In this build both func_0886F8D4 and func_0886F8DC are `jr ra; move v0,
// zero` stubs, so the body below never runs; it is still the original's, and a mod that fills the stubs would exercise it.
// The 19 words at 0x08C899B4 (four quads, then three words) go to the frame; the index picks a 0x26-byte record at
// self + 0x1710 whose byte +0xC gates the one-time halfword fill above (the object's slot 0x40 > 0 selects slot 0x54, else
// slot 0x44 > 0 selects slot 0x60). The record's halfword indices are then read through slot 0xC4 (four floats each):
// +0xE / +0x10 / +0x12 are three axes (the second and third normalised, then crossed), +0x1A / +0x1C / +0x1E a position
// (the cross of the second and third goes to self + 0xC3C, the position's w into self + 0xC90), +0x20 the minimum and
// maximum of the second and third components at self + 0xC6C..0xC80, +0x22 a count in bits 10-13 of self + 0x16C0,
// +0x24 a four-float block at self + 0xCD0, and +0xA / +0x12 (stepping two bytes per wheel) four wheel bases that fill
// self + 0x1060 / 0x1074 and 0xDA8. v0 = self's flag word +0x16E0 with bits 0x1C set.
GT_FUNCTION(0x0888329Cu, load_geometry_from_resource, Void, (Game &game, Ptr<Object_088737EC> self, u32 resource)) {
    GT_FRAME(0x160u);
    GT_LOCAL(Vector4, local_10, 0x10u);
    GT_LOCAL(Vector4, local_20, 0x20u);
    GT_LOCAL(Vector4, local_30, 0x30u);
    if (resource == 0u) return;
    const u32 object = func_0886F8D4(game);
    if (object == 0u) return;
    for (u32 i = 0u; i < 0x40u; i += 4u) put(game, frame.at(0xD0u + i), word(game, data_08C899B4 + i));
    for (u32 i = 0u; i < 3u; ++i) {
        put(game, frame.at(0xD0u + 0x40u + 4u * i), word(game, data_08C899F4 + 4u * i));
    }
    u32 index = func_0886F8DC(game);
    const Ptr<Object_0888329C_again> record = self + index * 38u + 0x1710u;
    if (record->fC.f0 == 0u) {
        index = func_0886F8DC(game);
        const Ptr<Object_0888329C_again> again = self + index * 38u + 0x1710u;
        if (again->fC.f0 == 0u) {
            again->fC.f0 = 1u;
            // a1 is still the table's word +0x44 (the copy loop's last load): the stub func_0886F8DC does not write it.
            const u32 leftover = g_08C899F8;
            if (static_cast<s32>(call_virtual(game, object, 0x40u, {object, leftover}).v0) > 0) {
                fill_halfwords(game, object, again + 0xCu, frame.at(0xD0u), 0x54u);
            } else if (static_cast<s32>(call_virtual(game, object, 0x44u, {object, leftover}).v0) > 0) {
                fill_halfwords(game, object, again + 0xCu, frame.at(0xD0u), 0x60u);
            }
        }
    }
    // s2 = the record's field pointer, which the wheels loop later steps by two bytes.
    u32 fields = record + 0xCu;
    copy4(game, frame.at(0x40u), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 2u)))));
    copy4(game, address_of(local_30), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 4u)))));
    copy4(game, address_of(local_20), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 6u)))));
    put_float(game, frame.at(0x4Cu), 1.0f);   // the first row's w
    local_30.w = 0.0f;   // the second row's w, out of its length
    const float first_length = std::sqrt(get_squared_length_vector4(game, &local_30));
    scale_vector4(game, &local_30.x, 1.0f / first_length);
    local_20.w = 0.0f;   // the third row's w, out of its length
    const float second_length = std::sqrt(get_squared_length_vector4(game, &local_20));
    scale_vector4(game, &local_20.x, 1.0f / second_length);
    cross_vector3(game, frame.at(0u), pointer_cast<Vector3>(&local_20), pointer_cast<Vector3>(&local_30));
    // The 4x4 at +0x50: the cross, then the second, third and first axes as rows.
    put_float(game, frame.at(0x50u), float_at(game, frame.at(0u)));
    put_float(game, frame.at(0x54u), float_at(game, frame.at(4u)));
    put_float(game, frame.at(0x58u), float_at(game, frame.at(8u)));
    put_float(game, frame.at(0x5Cu), 0.0f);
    copy4(game, frame.at(0x60u), address_of(local_20));
    copy4(game, frame.at(0x70u), address_of(local_30));
    copy4(game, frame.at(0x80u), frame.at(0x40u));
    copy4(game, address_of(local_10), frame.at(0u));
    local_10.w = 0.0f;
    copy_three_floats_2(game, self + 0xC18u, frame.at(0x50u));
    set_from_rotation_matrix(game, address_of(self->rotation), frame.at(0x50u));
    self->flags |= 3u;
    // The position: three rows of slot 0xC4, the first axis' w forced to 1 and the second's to 0 for the lengths.
    if (s16_at(game, (fields + 0x1Au)) >= 0) {
        copy4(game, frame.at(0u), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x1Au)))));
        copy4(game, address_of(local_10), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x1Cu)))));
        const Ptr<Vector4> third = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x1Eu))));
        local_20.x = third->x;
        local_20.y = third->y;
        local_20.z = third->z;
        local_20.w = third->w;
        self->rotation.f88 = float_at(game, frame.at(0xCu)) + 1.0f;
        put_float(game, frame.at(0xCu), 1.0f);
        local_10.w = 0.0f;
        const float third_length = std::sqrt(get_squared_length_vector4(game, &local_10));
        scale_vector4(game, &local_10.x, 1.0f / third_length);
        local_20.w = 0.0f;
        const float fourth_length = std::sqrt(get_squared_length_vector4(game, &local_20));
        scale_vector4(game, &local_20.x, 1.0f / fourth_length);
        cross_vector3(game, frame.at(0x50u), pointer_cast<Vector3>(&local_20), pointer_cast<Vector3>(&local_10));
        // The 4x4 at +0x90: that cross, then the second axis, the first and the position row.
        put_float(game, frame.at(0xA0u), local_20.x);
        put_float(game, frame.at(0xA4u), local_20.y);
        put_float(game, frame.at(0xA8u), local_20.z);
        put_float(game, frame.at(0xB0u), local_10.x);
        put_float(game, frame.at(0xACu), local_20.w);
        put_float(game, frame.at(0xB8u), local_10.z);
        put_float(game, frame.at(0xB4u), local_10.y);
        put_float(game, frame.at(0xC0u), float_at(game, frame.at(0u)));
        put_float(game, frame.at(0x90u), float_at(game, frame.at(0x50u)));
        put_float(game, frame.at(0xBCu), local_10.w);
        put_float(game, frame.at(0xC8u), float_at(game, frame.at(8u)));
        put_float(game, frame.at(0x94u), float_at(game, frame.at(0x54u)));
        put_float(game, frame.at(0xC4u), float_at(game, frame.at(4u)));
        put_float(game, frame.at(0x40u), float_at(game, frame.at(0x50u)));
        put_float(game, frame.at(0x44u), float_at(game, frame.at(0x54u)));
        put_float(game, frame.at(0x98u), float_at(game, frame.at(0x58u)));
        put_float(game, frame.at(0x48u), float_at(game, frame.at(0x58u)));
        put_float(game, frame.at(0x4Cu), 0.0f);
        put_float(game, frame.at(0x9Cu), 0.0f);
        put_float(game, frame.at(0xCCu), float_at(game, frame.at(0xCu)));
        build_plane_from_normal_point(game, &local_30, frame.at(0x90u));
        const Ptr<Vector4> tag_block = self + 0xC3Cu;
        tag_block->x = local_30.x;
        tag_block->w = local_30.w;
        tag_block->y = local_30.y;
        tag_block->z = local_30.z;
        self->flags |= 0x40u;
    }
    // +8: the first two components scaled by pi/180 into self + 0xC60 / 0xC68 (the raw ones stay on the frame).
    if (s16_at(game, (fields + 8u)) >= 0) {
        const Ptr<Vector4> row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 8u))));
        const float degrees = std::bit_cast<float>(0x3C8EFA35u);
        put_float(game, frame.at(0x50u), row->x);
        self->rotation.f58 = row->x * degrees;
        put_float(game, frame.at(0x54u), row->y);
        self->rotation.f60 = row->y * degrees;
        put_float(game, frame.at(0x58u), row->z);
        put_float(game, frame.at(0x5Cu), row->w);
        self->flags |= 0x2000u;
    }
    // +0x20: the second and third components clamped below at zero into self + 0xC7C / 0xC80, the first into +0xC6C/0xC70.
    if (s16_at(game, (fields + 0x20u)) >= 0) {
        const Ptr<Vector4> row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x20u))));
        const float x = row->x;
        put_float(game, frame.at(0x50u), x);
        const float y = row->y;
        put_float(game, frame.at(0x54u), y);
        const float z = row->z;
        put_float(game, frame.at(0x58u), z);
        const float w = row->w;
        self->rotation.f68 = x;
        put_float(game, frame.at(0x5Cu), w);
        self->rotation.f64 = x;
        self->rotation.f74 = 0.0f < y ? y : 0.0f;
        self->rotation.f78 = 0.0f < z ? z : 0.0f;
        self->rotation.f80 = w;
        self->flags |= 0x780u;
    }
    // +0x22: the second component rounded into bits 10-13 of self + 0x16C0, the first into self + 0xC8C.
    if (s16_at(game, (fields + 0x22u)) >= 0) {
        const Ptr<Vector4> row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x22u))));
        const float x = row->x;
        const float y = row->y;
        put_float(game, frame.at(0x50u), x);
        put_float(game, frame.at(0x54u), y);
        put_float(game, frame.at(0x58u), row->z);
        const s32 rounded = trunc_w_s(y + 0.5f);
        self->rotation.f84 = x;
        self->rotation.fAB8 = insert_bits(self->rotation.fAB8, static_cast<u32>(rounded), 10u, 4u);
        put_float(game, frame.at(0x5Cu), row->w);
        self->flags |= 0x1800u;
    }
    // +0x24: four floats into self + 0xCD0.
    if (s16_at(game, (fields + 0x24u)) >= 0) {
        const Ptr<Vector4> row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x24u))));
        const Ptr<Vector4> block = self + 0xCD0u;
        block->x = row->x;
        block->y = row->y;
        block->z = row->z;
        block->w = row->w;
        self->flags |= 0x4000u;
    }
    // Four wheels: indices +0xA and +0x12 of the record (two bytes further every wheel) are the wheel basis and its
    // reference point; copy_vector3 stores the basis at self + 0x1074 + 0x24i, the reference row stays on the frame.
    const float degrees = std::bit_cast<float>(0x3C8EFA35u);
    for (u32 wheel = 0u; wheel < 4u; ++wheel) {
        const u32 basis = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0xAu))));
        copy4(game, frame.at(0x50u), basis);
        const Ptr<Object_0888329C_reference> reference = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x12u))));
        fields += 2u;
        copy4(game, frame.at(0x40u), reference);
        put_float(game, frame.at(0x4Cu), reference->fC);
        copy_vector3(game, self + 0x1074u + 0x24u * wheel, frame.at(0x50u));
        const float x = float_at(game, frame.at(0x40u));
        const float y = float_at(game, frame.at(0x44u));
        const float z = float_at(game, frame.at(0x48u));
        const float angle = compute_float_remainder_checked(game, self->wheel_angles[wheel] +
                                           ((x + self->wheel_offsets[wheel]) * 0.5f) *
                                               self->angle, 360.0f);
        self->wheel_angles[wheel] = angle;
        self->wheel_offsets[wheel] = x;
        put_float(game, self + 0x1060u + 0x24u * wheel, angle * degrees);
        put_float(game, self + 0x1068u + 0x24u * wheel, y * degrees);
        put_float(game, self + 0x1064u + 0x24u * wheel, z * degrees);
        put_float(game, self + 0x106Cu + 0x24u * wheel, x * degrees);
        put_float(game, self + 0xDA8u + 0xB8u * wheel, x * degrees);
        put_float(game, frame.at(0x40u), angle);
    }
    const u32 flags = self->flags | 0x1Cu;
    self->flags = flags;
}

// 0x08BB43C8 (vector = a0, position = a1, value = a2): inserts *value (a counted pointer, `value` points at the slot holding
// it) into the vector of counted pointers before `position`.
// With room (end != capacity) the last element is copied to [end] and end grows by one word (a null end sets it to 4), the
// bits are shifted right from the last element down to position + 1 — each step increments the moved node's count and
// releases the overwritten one (the loop runs ((end - 8) - position) / 4 times) — then the node's count is taken for the new
// slot, the old element at `position` released and the later reference of the inserted value dropped again.
// Without room: the capacity is 0x3FFFFFFF-reported (throw_length_error(0x08CA0A48)) first, otherwise 1 element for an empty
// vector, twice the size when that did not overflow, the maximum when it did; the buffer comes from the block pool
// (allocate_pool_block, the allocate body the original inlines), the head [begin, position) is copied with counts taken, the new
// element stored, the tail [position, end) copied behind it, the old range released (release_range_2) and the old buffer given
// back to the pool (set up on first use). v0 = the new end of storage, or the leftover the original's last step leaves.
GT_FUNCTION(0x08BB43C8u, insert_counted_pointer, Void, (Game &game, Ptr<Object_08BB43C8> vector, Ptr<Object_08BB24B0_1> position, Ptr<Object_08BB43C8_2> value)) {
    GT_FRAME(0x50u);
    const u32 key_slot = frame.at(4u);
    const u32 bytes_slot = frame.at(0x10u);
    const Ptr<Object_08BB24B0_1> end = vector->end;
    u32 result = vector->capacity;
    if (end == result) {
        u32 size = static_cast<u32>(static_cast<s32>(end - vector->begin) >> 2);
        if (size == 0x3FFFFFFFu) size = static_cast<u32>(throw_length_error(game, text_08CA0A48));
        u32 bytes;
        if (size == 0u) {
            bytes = 4u;
        } else {
            const u32 doubled = size << 1u;
            bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2u;
        }
        put(game, bytes_slot, bytes);
        const Ptr<u32> fresh = allocate_pool_block(game, bytes);
        const Ptr<Object_08BB43C8_cursor> cursor = copy_counted_pointers(game, pointer_cast<Object_08BB2620>(vector->begin), position, fresh);
        if (cursor != 0u) {
            const Ptr<Object_08BB43C8_item> item = value->item;
            cursor->item = item;
            if (item != 0u) item->reference_count += 1u;
        }
        const Ptr<Object_08BB24B0_1> new_end = copy_counted_pointers(game, pointer_cast<Object_08BB2620>(position), end, address_of(cursor->end));
        release_range_2(game, vector->begin, end);
        const Ptr<u32> old = vector->begin;
        if (old != 0u) {
            pool_setup(game);
            pool_release(game, old - 8u);
        }
        vector->end = new_end;
        result = fresh + bytes;
        vector->capacity = result;
        vector->begin = fresh;
        return;
    }
    if (end == 0u) {
        vector->end = 4u;
    } else {
        const Ptr<Object_08BB43C8_item> last = word(game, end - 4u);
        end->item = last;
        if (last != 0u) {
            result = last->reference_count + 1u;
            last->reference_count = result;
        }
        vector->end = end + 4u;
    }
    const Ptr<Object_08BB43C8_item> item = value->item;
    if (item != 0u) {
        result = item->reference_count + 1u;
        item->reference_count = result;
    }
    const Ptr<Object_08BB24B0_1> new_end = vector->end;
    const u32 shifted = (new_end - 8u) - position;
    result = new_end - 4u;  // the blez's delay slot
    const s32 steps = static_cast<s32>(shifted) >> 2;
    if (steps > 0) {
        u32 source = new_end - 0xCu;
        u32 target = new_end - 8u;
        for (s32 left = steps; left > 0; --left) {
            const Ptr<Object_08BB43C8_moved> moved = *Ptr<u32>{source};
            if (moved != 0u) {
                result = moved->f10 + 1u;
                moved->f10 = result;
            }
            const Ptr<Object_08BB43C8_item> overwritten = *Ptr<u32>{target};
            *Ptr<u32>{target} = moved;
            if (overwritten != 0u) result = release_counted(game, key_slot, overwritten);
            source -= 4u;
            target -= 4u;
        }
    }
    if (item != 0u) {
        result = item->reference_count + 1u;
        item->reference_count = result;
    }
    const Ptr<Object_08BB43C8_item> previous = position->item;
    position->item = item;
    if (previous != 0u) result = release_counted(game, key_slot, previous);
    if (item != 0u) result = release_counted(game, key_slot, item);
}

// 0x08C17E04 (a0 = first, a1 = middle, a2 = last, a3 = compare): libstdc++'s heap selection for std::partial_sort over
// 0x2C-byte elements whose comparator is passed by value. The heap [first, middle) is built with
// 0x08C174D4(first, hole, length, &value, &compare) from the last parent down (each call gets its own deep copy of the
// comparator); every element of [middle, last) that 0x08A15D54(compare, element, first) puts before the top replaces it
// (the top moves into the element's place) and sifts down from 0; finally 0x08C178B0(first, middle, &compare) sorts the
// heap. The count is (middle - first) / 0x2C through the compiler's inverse 0xBA2E8BA3 (low half only, as the asm's
// `mult`/`mflo`). v0 = the last call's result, as the original leaves it.
GT_FUNCTION(0x08C17E04u, partial_sort_entries, Void, (Game &game, Ptr<Object_08A15800_1> first, Ptr<Object_08A15800_1> middle, Ptr<Object_08A15800_1> last, Ptr<Object_08A15534> compare)) {
    GT_FRAME(0x250u);
    GT_LOCAL(Object_08A15534, local_64, 0x64u);
    GT_LOCAL(Object_08A15534, local_B0, 0xB0u);
    GT_LOCAL(Object_08C178B0_2, local_FC, 0xFCu);
    // Between the calls the comparator copies live at sp + 0x194 (the heap's), sp + 0xB0 (per heap step), sp + 0x148
    // (per element of [middle, last)) and sp + 0x64 (its working copy); the elements' values at sp + 0x38 and sp + 0xC.
    // The byte addresses sp + 0..sp + 9 are the allocator tags the original hands to each copy and destroy call.
    const s32 length = static_cast<s32>(static_cast<u32>(static_cast<s32>(middle - first) >> 2) * 0xBA2E8BA3u);
    copy_comparator(game, frame.at(0x194u), compare, frame.at(9u));
    if (length >= 2) {
        const s32 top = (length - 2) / 2;
        for (s32 step = 0; step <= top; ++step) {
            const u32 parent = static_cast<u32>(top - step);
            copy_words(game, frame.at(0x38u), first + parent * 0x2Cu, 0x2Cu);
            copy_comparator(game, address_of(local_B0), frame.at(0x194u), frame.at(8u));
            sift_heap_entry(game, first, parent, static_cast<u32>(length), frame.at(0x38u), &local_B0);
            destroy_comparator(game, address_of(local_B0), frame.at(7u));
        }
    }
    destroy_comparator(game, frame.at(0x194u), frame.at(6u));
    for (Ptr<Object_08A15800_1> element = middle; element < last; ++element) {
        if (compare_entries_by_mode(game, compare, element, first) == 0u) continue;
        // The element's old value is saved first: the top moves into its place, then the value sifts down from 0.
        copy_words(game, frame.at(0xCu), element, 0x2Cu);
        copy_comparator(game, frame.at(0x148u), compare, frame.at(5u));
        copy_words(game, element, first, 0x2Cu);
        copy_comparator(game, address_of(local_64), frame.at(0x148u), frame.at(4u));
        sift_heap_entry(game, first, 0u, static_cast<u32>(length), frame.at(0xCu), &local_64);
        destroy_comparator(game, address_of(local_64), frame.at(3u));
        destroy_comparator(game, frame.at(0x148u), frame.at(2u));
    }
    copy_comparator(game, address_of(local_FC), compare, frame.at(1u));
    sort_heap_entries(game, first, middle, &local_FC);
    destroy_comparator(game, address_of(local_FC), frame.at(0u));
}

// 0x08C518D4 (a0 = tree, a1 = hint, a2 = value): libstdc++'s _Rb_tree::_M_insert_unique_(hint, value) for the tree whose
// nodes are 0x20 bytes — left +0, right +4, parent +8, colour +0xC, the key at +0x10 — with the node count at tree +0x14 and
// end() the node at tree +4; the code reads the leftmost node at tree +0xC and the rightmost at tree +0x10. The arms are
// libstdc++'s: a hint at end() inserts after the rightmost node when the key is above it, else goes through the plain
// insert_unique; a key below the hint's takes the predecessor (0x08B5F174) — below it too, insert before the predecessor when
// it has no right child, else before the hint; a key above the hint's takes the successor (0x08B5F100) the same way; an equal
// key answers the hint. 0x08C51360(tree, x, y, value) links a new node, bumps the count and returns it (v1 = the new count);
// 0x08C515B4(tree, value) is the plain insert_unique and returns {v0 = iterator, v1 = inserted}.
// v0 = the iterator on every path. v1 is the callee's on the insert_unique paths (the original copies that iterator into it)
// and the predecessor's/successor's leftover otherwise; no caller reads it (0x08B3D8E4 is the one that calls this), so the
// registration compares v0 only.
GT_FUNCTION(0x08C518D4u, insert_string_tree_node_with_hint, Word, (Game &game, Ptr<Object_08C51360> tree, Ptr<Object_08B5F174> hint, Ptr<Object_08C51360_3> value)) {
    GT_FRAME(0x40u);
    const auto insert_at = [&](Ptr<Object_08B5F174> x, Ptr<Object_08B5F174> y) { return insert_node_at_2(game, tree, x, y, value); };
    const auto insert_unique = [&] {
        const u32 node = static_cast<u32>(find_or_insert_string_key_2(game, tree, value));
        return node;
    };
    u32 result;
    if (hint == tree + 4u) {
        const Ptr<Object_08B5F174> rightmost = tree->tree_header.rightmost.f0;
        if (tree->tree_header.entry.f0 != 0u && key_less(game, rightmost + 0x10u, value)) result = insert_at(0u, rightmost);
        else result = insert_unique();
    } else if (key_less(game, value, hint + 0x10u)) {
        if (hint == tree->tree_header.leftmost.leftmost) {
            result = insert_at(hint, hint);
        } else {
            const Ptr<Object_08B5F174> before = get_previous_tree_node(game, hint);
            if (!key_less(game, before + 0x10u, value)) result = insert_unique();
            else if (before->rightmost.f0 != 0u) result = insert_at(hint, hint);
            else result = insert_at(0u, before);
        }
    } else if (key_less(game, hint + 0x10u, value)) {
        if (hint == tree->tree_header.rightmost.f0) {
            result = insert_at(0u, hint);
        } else {
            const Ptr<Object_08B5F174> after = tree_increment(game, pointer_cast<Object_08B5F100>(hint));
            if (!key_less(game, value, after + 0x10u)) result = insert_unique();
            else if (hint->rightmost.f0 != 0u) result = insert_at(after, after);
            else result = insert_at(0u, hint);
        }
    } else {
        result = hint;  // equal keys: the hint is what the original answers
    }
    return result;
}

} // namespace gt::game
