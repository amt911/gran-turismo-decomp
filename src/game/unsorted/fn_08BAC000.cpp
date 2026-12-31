// Functions from 08BAC000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BAC008u, Class_08CC2158_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2158;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC018u, Class_08CC2128_destroy, Word, (Game &game, Ptr<Object_08BAC018> self)) {
    self->method_table = methods_08CC2128;
    return methods_08CC2128;
}

GT_FUNCTION(0x08BAC028u, Class_08CC2128_destroy_and_free, Void, (Game &game, Ptr<Object_08BAC018> self)) {
    self->method_table = methods_08CC2128;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC048u, Class_08CC2140_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2140;
    return methods_08CC2140;
}

GT_FUNCTION(0x08BAC058u, Class_08CC2140_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2140;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC068u, Class_08CC2170_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2170;
    return methods_08CC2170;
}

GT_FUNCTION(0x08BAC078u, Class_08CC2170_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2170;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC088u, func_08BAC088, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return word(game, self + 60u);
}

GT_FUNCTION(0x08BAC090u, func_08BAC090, Void, (Game &game, Ptr<Object_08898FF8> self)) {
    self->method_table = pointer_cast<Object_088983DC_table>(methods_08CC20E8);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC0A0u, func_08BAC0A0, Word, (Game &game, Ptr<Object_08898FF8> self)) {
    self->method_table = pointer_cast<Object_088983DC_table>(methods_08CC20E8);
    return methods_08CC20E8;
}

GT_FUNCTION(0x08BAC0B0u, Class_08CC23E0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC23E0;
    return methods_08CC23E0;
}

GT_FUNCTION(0x08BAC0C0u, Class_08CC23E0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC23E0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC0F4u, func_08BAC0F4, Word, (Game &game, Ptr<Object_08BA6068> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BAC104u, Class_08CC2288_destroy, Word, (Game &game, Ptr<Object_0889AD18> self)) {
    self->method_table = methods_08CC2288;
    return func_08AF86DC(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BAC114u, Class_08CC2288_destroy_and_free, Void, (Game &game, Ptr<Object_0889AD18> self)) {
    self->method_table = methods_08CC2288;
    {
        GT_FRAME(0x10u);
        func_08AF86DC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC148u, Class_08CC22B0_destroy, Word, (Game &game, Ptr<Object_0889966C> self)) {
    self->method_table = methods_08CC22B0;
    return func_08AF86DC(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BAC158u, Class_08CC22B0_destroy_and_free, Void, (Game &game, Ptr<Object_0889966C> self)) {
    self->method_table = methods_08CC22B0;
    {
        GT_FRAME(0x10u);
        func_08AF86DC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC18Cu, Class_08CC2260_destroy, Word, (Game &game, Ptr<Object_0889A57C> self)) {
    self->method_table = methods_08CC2260;
    return func_08AF86DC(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BAC19Cu, Class_08CC2260_destroy_and_free, Void, (Game &game, Ptr<Object_0889A57C> self)) {
    self->method_table = methods_08CC2260;
    {
        GT_FRAME(0x10u);
        func_08AF86DC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAC1D0u, func_08BAC1D0, Word, (Game &game, Ptr<Object_08BAC1D0> self)) {
    return self->f0;
}

GT_FUNCTION(0x08BAC1D8u, func_08BAC1D8, Word, (Game &, Ptr<Object_08AF5D60_4> first)) {
    return first;
}

GT_FUNCTION(0x08BAC1E0u, func_08BAC1E0, Word, (Game &, Ptr<Vector3> first)) {
    return first;
}

GT_FUNCTION(0x08BAC228u, func_08BAC228, Word, (Game &game, Ptr<Object_0889D610> block)) {
    return relocate_block(game, block);
}

// return_first rows
GT_FUNCTION(0x08BAC230u, func_08BAC230, Word, (Game &, u32 object)) {
    return object;
}

GT_FUNCTION(0x08BAC238u, func_08BAC238, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08BAC248u, func_08BAC248, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

GT_FUNCTION(0x08BAC25Cu, func_08BAC25C, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

GT_FUNCTION(0x08BAC270u, func_08BAC270, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

// `v` turned by the unit quaternion `q` {x, y, z, w}, as 2 * (R * v) with R built from half-sized products. Note the order of the writes: x, then z, then y.
GT_FUNCTION(0x08BAC284u, rotate_vector_by_quaternion, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector4> q, Ptr<Vector3> v)) {
    const float qz = q->z, qy = q->y, qx = q->x;
    const float zz = hot::psp_mul(qz, qz);
    const float yy = hot::psp_mul(qy, qy);
    const float qw = q->w;
    const float half = float_of(0x3F000000u);
    const float xx = hot::psp_mul(qx, qx);
    const float zw = hot::psp_mul(qz, qw);
    const float xw = hot::psp_mul(qx, qw);
    const float xy = hot::psp_mul(qx, qy);
    const float yw = hot::psp_mul(qy, qw);
    const float xz = hot::psp_mul(qx, qz);
    const float yz = hot::psp_mul(qy, qz);
    // half of the rotation matrix, named by row (the coordinate that comes out) and column (the coordinate of `v`)
    const float half_less_zz = half - zz;
    const float half_less_yy = half - yy;
    const float row_z_x = xz - yw;
    const float row_y_x = xy + zw;
    const float row_z_y = xw + yz;
    const float half_less_xx = half - xx;
    const float row_y_y = half_less_zz - xx;
    const float row_x_x = half_less_yy - zz;
    const float row_x_y = xy - zw;
    const float vx = v->x;
    const float vy = v->y;
    const float row_x_z = xz + yw;
    const float z_from_x = hot::psp_mul(vx, row_z_x);
    const float z_from_y = hot::psp_mul(vy, row_z_y);
    const float x_from_x = hot::psp_mul(vx, row_x_x);
    const float x_from_y = hot::psp_mul(vy, row_x_y);
    const float row_z_z = half_less_xx - yy;
    const float y_from_x = hot::psp_mul(vx, row_y_x);
    const float y_from_y = hot::psp_mul(vy, row_y_y);
    const float row_y_z = yz - xw;
    const float vz = v->z;
    const float x_from_xy = x_from_x + x_from_y;
    const float y_from_xy = y_from_x + y_from_y;
    const float z_from_z = hot::psp_mul(vz, row_z_z);
    const float x_from_z = hot::psp_mul(vz, row_x_z);
    const float z_from_xy = z_from_x + z_from_y;
    const float y_from_z = hot::psp_mul(vz, row_y_z);
    const float half_x = x_from_xy + x_from_z;
    const float half_z = z_from_xy + z_from_z;
    const float half_y = y_from_xy + y_from_z;
    const float out_x = half_x + half_x;
    const float out_z = half_z + half_z;
    const float out_y = half_y + half_y;
    out->x = out_x;
    out->z = out_z;
    out->y = out_y;
}

// --- 0x08BAC354: the same copy, 0x20 bytes per step ---------------------------------------------------------------------------
GT_FUNCTION(0x08BAC354u, copy_32_byte_records, Void, (Game &game, Ptr<Object_08BAC354> source, Ptr<Object_08BAC354_1> limit, Ptr<Object_08BAC354_2> destination)) {
    if (source != limit) {
        Ptr<Object_08BAC354> source_cursor = source;
        for (;;) {
            u32 fields[7];
            if (destination != 0u) {
                for (u32 offset = 0u; offset < 0x1Cu; offset += 4u) fields[offset / 4u] = word(game, source_cursor + offset);
                for (u32 offset = 0u; offset < 0x1Cu; offset += 4u) put(game, destination + offset, fields[offset / 4u]);
                destination->f1C = source_cursor->f1C;
            }
            ++source_cursor;
            ++destination;
            if (source_cursor == limit) break;
        }
    }
}

// 0x08BAC3C0 (a0 = first 0x20-byte slot, a1 = one past the last slot, a2 = a 0x20-byte source): copies the source into every slot from a0
// up to (not including) a1: seven words, then the byte at +0x1C. v0 = that byte and v1 = the source's word at +4 afterwards.
GT_FUNCTION(0x08BAC3C0u, fill_slot_range_from_source, Void, (Game &game, Ptr<Object_08BAC354_1> first, Ptr<Object_08BAC354_1> end, Ptr<Object_08BAC3C0_2> source)) {
    if (end == first) return;
    Ptr<Object_08BAC354_1> slot = first;
    do {
        u32 block[7];
        for (u32 i = 0; i < 7u; ++i) block[i] = source->f0[i];
        const u32 last = source->last;
        for (u32 i = 0; i < 7u; ++i) slot->f0[i] = block[i];
        slot->f1C = last;
        ++slot;
    } while (end != slot);
}

// The difference of two vectors of three floats: out = first - second.
GT_FUNCTION(0x08BAC428u, subtract_vectors, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 3u; ++i) out[i] = first[i] - second[i];
}

GT_FUNCTION(0x08BAC45Cu, func_08BAC45C, Void, (Game &, Ptr<Object_08BAC45C> cursor, Ptr<Object_08BAC354_1> last)) {
    while (cursor != last) ++cursor;
}

// 0x08BAC46C (a0 = a vector of 0x20-byte elements, a1 = the destination, a2 = the first element to move): moves the elements from a2
// to the end down to a1 (0x1C bytes and a byte each), 0x08BAC45C(destination end, the old end, frame) closes the gap, the vector's end
// (+4) drops by the moved size rounded down to 0x20, and a1 is returned.
GT_FUNCTION(0x08BAC46Cu, erase_slot_range, Void, (Game &game, Ptr<Object_08BAC46C> vector, Ptr<Object_08BAC45C> destination, Ptr<Object_08BAC354_1> first)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(vector->end - first) >> 5;
    Ptr<Object_08BAC45C> to = destination;
    Ptr<Object_08BAC354_1> from = first;
    for (s32 index = 0; index < count; ++index) {
        u32 values[7];
        for (u32 slot = 0u; slot < 7u; ++slot) values[slot] = from->f0[slot];
        for (u32 slot = 0u; slot < 7u; ++slot) to->f0[slot] = values[slot];
        to->f1C = from->f1C;
        ++from;
        ++to;
    }
    func_08BAC45C(game, to, vector->end);
    const u32 moved = (first - destination) & ~((1u << 5) - 1u);
    vector->end = vector->end - moved;
}

GT_FUNCTION(0x08BAC53Cu, copy_record_range, Word, (Game &game, Ptr<Object_08BAC354_1> begin, u32 end, Ptr<Object_08BAC354_1> dest)) {
    // Copies the records of [begin, end) to `dest` — seven words and the byte at +0x1C, 0x20 bytes apart — skipping
    // the stores while `dest` is null; returns the destination after the last record.
    for (Ptr<Object_08BAC354_1> source = begin; source != end; ++source, ++dest) {
        if (dest == 0u) continue;
        const u32 w0 = source->f0[0u];
        const u32 w1 = source->f0[1u];
        const u32 w2 = source->f0[2u];
        const u32 w3 = source->f0[3u];
        const u32 w4 = source->f0[4u];
        const u32 w5 = source->f0[5u];
        const u32 w6 = source->f0[6u];
        dest->f0[0u] = w0;
        dest->f0[1u] = w1;
        dest->f0[2u] = w2;
        dest->f0[3u] = w3;
        dest->f0[4u] = w4;
        dest->f0[5u] = w5;
        dest->f0[6u] = w6;
        dest->f1C = source->f1C;
    }
    return dest;
}

// Copies the 0x20-byte entry at a2 (7 words and a byte) into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
GT_FUNCTION(0x08BAC5ACu, fill_reallocated_vector_records, Void, (Game &game, Ptr<Object_08BAC5AC> dest, u32 count, Ptr<Object_08BAC5AC_2> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[7];
            for (u32 i = 0u; i < 7u; ++i) block[i] = source->f0[i];
            for (u32 i = 0u; i < 7u; ++i) dest->f0[i] = block[i];
            const u32 answer = source->f1C;
            dest->f1C = answer;
        }
        ++dest;
    } while (count != done);
}

GT_FUNCTION(0x08BAC618u, copy_vector_suffix_to_new_end, Void, (Game &game, Ptr<Object_08BAC354_1> begin, Ptr<Object_08BAC354_1> end, Ptr<Object_08BAC618_2> dest)) {
    // Copies the records of [begin, end) to `dest` — seven words and the byte at +0x1C, 0x20 bytes apart — skipping
    // the stores while `dest` is null; returns the destination after the last record.
    for (Ptr<Object_08BAC354_1> source = begin; source != end; ++source, ++dest) {
        if (dest == 0u) continue;
        const u32 w0 = source->f0[0u];
        const u32 w1 = source->f0[1u];
        const u32 w2 = source->f0[2u];
        const u32 w3 = source->f0[3u];
        const u32 w4 = source->f0[4u];
        const u32 w5 = source->f0[5u];
        const u32 w6 = source->f0[6u];
        dest->f0 = w0;
        dest->f4 = w1;
        dest->f8 = w2;
        dest->fC = w3;
        dest->f10 = w4;
        dest->f14 = w5;
        dest->f18 = w6;
        dest->f1C = source->f1C;
    }
}

// Copies the 0x20-byte entry at a2 (7 words and a byte) into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
GT_FUNCTION(0x08BAC688u, fill_vector_tail_records, Void, (Game &game, Ptr<Object_08BAC688> dest, u32 count, Ptr<Object_08BAC688_2> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[7];
            for (u32 i = 0u; i < 7u; ++i) block[i] = source->f0[i];
            for (u32 i = 0u; i < 7u; ++i) dest->f0[i] = block[i];
            const u32 answer = source->f1C;
            dest->f1C = answer;
        }
        ++dest;
    } while (count != done);
}

GT_FUNCTION(0x08BAC6F4u, func_08BAC6F4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC23E0;
    return methods_08CC23E0;
}

GT_FUNCTION(0x08BAC704u, func_08BAC704, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC23E0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BACAD4u, func_08BACAD4, Void, (Game &game, Ptr<Object_08909D98> self)) {
    self->fC = 0.0f;
    self->f0 = 0.0f;
    self->f4 = 0u;
    self->f8[0u] = 0u;
}

GT_FUNCTION(0x08BACAE8u, func_08BACAE8, Word, (Game &game, Ptr<Object_08BACAE8> self)) {
    self->method_table = pointer_cast<Object_08BACAE8_0>(methods_08CBF488);
    return methods_08CBF488;
}

GT_FUNCTION(0x08BACAF8u, func_08BACAF8, Void, (Game &game, Ptr<Object_08BACAE8> self)) {
    self->method_table = pointer_cast<Object_08BACAE8_0>(methods_08CBF488);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BACB08u, func_08BACB08, Void, (Game &game, Ptr<Object_08BACB08> self, Ptr<Object_088737EC> value)) {
    self->method_table = methods_08CC22D8;
    self->f4 = value;
    self->f8 = 0u;
}

GT_FUNCTION(0x08BACB20u, func_08BACB20, Word, (Game &game, Ptr<Object_08BACB08> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BACB30u, Class_08CC22D8_destroy_and_free, Void, (Game &game, Ptr<Object_08BACB08> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BACF28u, func_08BACF28, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BACF38u, Class_08CC22F8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BACF6Cu, func_08BACF6C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD1F4u, Class_08CC2318_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD228u, func_08BAD228, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD238u, Class_08CC2338_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD26Cu, func_08BAD26C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BAD27Cu, Class_08CC2358_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD2B0u, func_08BAD2B0, Word, (Game &game, Ptr<Object_0889BAB0> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BAD2C0u, Class_08CC2378_destroy_and_free, Void, (Game &game, Ptr<Object_0889BAB0> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD2F4u, func_08BAD2F4, Word, (Game &game, Ptr<Object_08899D58> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BAD304u, Class_08CC2398_destroy_and_free, Void, (Game &game, Ptr<Object_08899D58> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD338u, func_08BAD338, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2408;
    return methods_08CC2408;
}

GT_FUNCTION(0x08BAD348u, func_08BAD348, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2408;
    operator_delete(game, self);
}

// Deletes a1: its member at +0x28, its base, then the memory.
GT_FUNCTION(0x08BAD358u, Class_08CC23F0_destroy_and_free, Void, (Game &game, Ptr<u32>, Ptr<Object_08BAD358_1> self)) {
    {
        GT_FRAME(0x10u);
        if (self == 0u) return;
        const u32 member = self->f28;
        if (member != 0u) operator_delete_array(game, member);
        self->f28 = 0u;
        LightMutex_delete_mutex(game, self);
    }
    operator_delete(game, self);
}

// 0x08BAD3B0
GT_FUNCTION(0x08BAD3B0u, func_08BAD3B0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_locked_callback_list_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_locked_callback_list_is_ready)) != 0u) {
        g_locked_callback_list = methods_08CC23F0;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_locked_callback_list_is_ready));
    }
    return &g_locked_callback_list;
}

GT_FUNCTION(0x08BAD428u, func_08BAD428, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2408;
    return methods_08CC2408;
}

GT_FUNCTION(0x08BAD438u, func_08BAD438, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2408;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD448u, Class_08CC24F0_destroy, Word, (Game &game, Ptr<Object_0889E6E8> self)) {
    self->method_table = methods_08CC24F0;
    return methods_08CC24F0;
}

GT_FUNCTION(0x08BAD458u, Class_08CC24F0_destroy_and_free, Void, (Game &game, Ptr<Object_0889E6E8> self)) {
    self->method_table = methods_08CC24F0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD468u, Class_08CC2548_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2548;
    return methods_08CC2548;
}

GT_FUNCTION(0x08BAD478u, Class_08CC2548_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2548;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD488u, func_08BAD488, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    return methods_08CC2578;
}

GT_FUNCTION(0x08BAD498u, func_08BAD498, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD4A8u, Class_08CC2560_call_object_virtual, Void, (Game &game, Ptr<u32>, Ptr<Object_08BAD4A8_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->f0->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BAD540u, func_08BAD540, Word, (Game &game, Ptr<Object_08BAD540> self)) {
    return prepare_held_objects(game, self->held_object);
}

GT_FUNCTION(0x08BAD548u, func_08BAD548, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    return methods_08CC2578;
}

GT_FUNCTION(0x08BAD558u, func_08BAD558, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    operator_delete(game, self);
}

// Destructor: drops the shared owner (strong count, then weak count) and runs the base destructor.
GT_FUNCTION(0x08BAD568u, Class_08CC2530_destroy_and_free, Void, (Game &game, Ptr<Object_08BAD540> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0889E258_control> owner = self->owner;
        self->method_table = methods_08CC2530;
        if (owner != 0) {
            const u32 uses = owner->use_count;
            owner->use_count = uses - 1u;
            if (uses == 1u) {
                call_pointer(game, owner->vtable->f8, {owner});
                const u32 weak = owner->weak_count;
                owner->weak_count = weak - 1u;
                if (weak == 1u) call_pointer(game, owner->vtable->method, {owner});
            }
        }
        self->method_table = methods_08CC2548;
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD6BCu, func_08BAD6BC, Word, (Game &game, Ptr<Object_0889E6E8> self)) {
    self->method_table = methods_08CC24F0;
    return methods_08CC24F0;
}

GT_FUNCTION(0x08BAD6CCu, func_08BAD6CC, Void, (Game &game, Ptr<Object_0889E6E8> self)) {
    self->method_table = methods_08CC24F0;
    operator_delete(game, self);
}

// Deleting destructor: destroys two arrays of four members and a base member.
GT_FUNCTION(0x08BAD6DCu, Class_08CC2460_destroy_and_free, Void, (Game &game, Ptr<Object_0889DD7C> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_0886FA90> base = address_of(self->block);
        const u32 first = self + 0x3720u;
        self->method_table = methods_08CC2460;
        self->block.method_table = methods_08CC2590;
        base->secondary_method_table = methods_08CC26B4;
        if (first != 0u) {
            u32 element = self + 0x3770u;
            if (first != element) {
                u32 slot = self + 0x375Cu;
                for (u32 left = 4u; left != 0u; --left) {
                    const Ptr<Object_08BAD6DC_table> table = word(game, slot);
                    element -= 0x14u;
                    const u32 method = table->f0;
                    call_address(game, method, {element});
                    slot -= 0x14u;
                }
            }
        }
        const Ptr<Object_088845A0_second_array> second = address_of(base->second_array[0u]);
        if (second != 0u && second != base + 0x88u) {
            u32 element = base + 0x88u;
            u32 slot = base + 0x6Cu;
            for (u32 left = 4u; left != 0u; --left) {
                const Ptr<Object_08BAD6DC_table_v2> table = word(game, slot);
                element -= 0x1Cu;
                const u32 method = table->f0;
                call_address(game, method, {element});
                slot -= 0x1Cu;
            }
        }
        base->method_table = methods_08CBF428;
        base->secondary_method_table = methods_08CC16A0;
        Class_08CC2420_destroy(game, address_of(self->f4));
        self->method_table = methods_08CC24F0;
    }
    operator_delete(game, self);
}

// 0x08BAD7F0 (a0 = this): the two vtable words 0x08CC2460 (at +0) and 0x08CC2590 / 0x08CC26B4 (at +0x3698), then the 4
// objects at this + 0x375C (stride -0x14) and the 4 at this + 0x3698 + 0x6C (stride -0x1C) are destroyed through their
// first virtual. The block's own words become 0x08CBF428 / 0x08CC16A0, 0x0889E9F4(this + 4) finishes and the vtable at
// +0 becomes 0x08CC24F0, which is v0.
GT_FUNCTION(0x08BAD7F0u, Class_08CC2460_destroy, Word, (Game &game, Ptr<Object_0889DD7C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0886FA90> block = address_of(self->block);  // s4
    self->method_table = methods_08CC2460;
    block->method_table = methods_08CC2590;
    block->secondary_method_table = methods_08CC26B4;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_08BAD7F0_entry> entry = self + 0x375Cu - index * 0x14u;
        call_pointer(game, *entry->f0, {entry});
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_08BAD7F0_entry_v2> entry = block + 0x6Cu - index * 0x1Cu;
        call_pointer(game, *entry->f0, {entry});
    }
    block->method_table = methods_08CBF428;
    block->secondary_method_table = methods_08CC16A0;
    Class_08CC2420_destroy(game, address_of(self->f4));
    self->method_table = methods_08CC24F0;
    return methods_08CC24F0;
}

GT_FUNCTION(0x08BAD900u, Class_08CC2760_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2760;
    return methods_08CC2760;
}

GT_FUNCTION(0x08BAD910u, Class_08CC2760_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2760;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD920u, Class_08CC2790_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2790;
    return methods_08CC2790;
}

GT_FUNCTION(0x08BAD930u, Class_08CC2790_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2790;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAD940u, func_08BAD940, Word, (Game &game, u32 self)) {
    return func_0889FDB4(game, self + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BAD948u, func_08BAD948, Word, (Game &game, u32 self, u32 index)) {
    return Class_08CC2590_get_element_address(game, self + 0xFFFFFFFCu, index);
}

// 0x08BAD950: writes the three floats at source into the object word(self) reads, re-reading that word per element
// (v0 = v1 = the last re-read, f0 = the last float).
GT_FUNCTION(0x08BAD950u, store_three_floats, Void, (Game &game, Ptr<Object_08BAD950> self, Ptr<Vector3> source)) {
    const float x = source->x;
    self->destination->f0 = bits_of(x);
    const float y = source->y;
    const Ptr<Object_08BAD950_dest2> dest2 = self->destination;
    dest2->y = bits_of(y);
    const float z = source->z;
    const Ptr<Object_08BAD950_dest2> dest3 = self->destination;
    dest3->z = bits_of(z);
}

// Copies four floats from a1 into the object pointed to by *self (re-reading *self for each element); v0 = *self.
GT_FUNCTION(0x08BAD978u, store_four_floats, Void, (Game &game, Ptr<Object_08BAD978> self, u32 src)) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        put(game, self->f0 + offset, bits_of(float_at(game, src + offset)));
    }
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAD9ACu, Class_08CC2590_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC2590_destroy_and_free(game, self - 4u);
}

// Deleting destructor (this is 4 bytes into the object): destroys two arrays of four members.
GT_FUNCTION(0x08BAD9B4u, Class_08CC2590_destroy_and_free, Void, (Game &game, Ptr<Object_0889FC80> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_088A09DC_small> first = address_of(self->f88[0u]);
        self->method_table = methods_08CC2590;
        self->secondary_method_table = methods_08CC26B4;
        if (first != 0u) {
            u32 element = self + 0xD8u;
            if (first != element) {
                u32 slot = self + 0xC4u;
                for (u32 left = 4u; left != 0u; --left) {
                    const Ptr<Object_08BAD9B4_table> table = word(game, slot);
                    element -= 0x14u;
                    const u32 method = table->f0;
                    call_address(game, method, {element});
                    slot -= 0x14u;
                }
            }
        }
        const Ptr<Object_088A8568> second = address_of(self->f18[0u]);
        if (second != 0u && second != first) {
            u32 element = first;
            u32 slot = self + 0x6Cu;
            for (u32 left = 4u; left != 0u; --left) {
                const Ptr<Object_08BAD9B4_table_v2> table = word(game, slot);
                element -= 0x1Cu;
                const u32 method = table->f0;
                call_address(game, method, {element});
                slot -= 0x1Cu;
            }
        }
        self->secondary_method_table = methods_08CC16A0;
        self->method_table = methods_08CBF428;
    }
    operator_delete(game, self);
}

// store_four_words(p*, v4): **p = v4, one float at a time, reading *p again for each store.
GT_FUNCTION(0x08BADAA8u, store_four_words, Void, (Game &game, Ptr<Object_08BADAA8> self, Ptr<u32> source)) {
    for (u32 i = 0; i < 4u; ++i) {
        const u32 value = source[i];
        self->f0[i] = value;
    }
}

// store_three_words(p*, v3): **p = v3, one float at a time, reading *p again for each store.
GT_FUNCTION(0x08BADADCu, store_three_words, Word, (Game &game, Ptr<Object_08BADADC> self, Ptr<Object_08BADADC_1> combined)) {
    Ptr<Object_08BADADC_result> target = self->f0;
    target->f0 = combined->f0;
    target = self->f0;
    target->f4 = combined->f4;
    target = self->f0;
    const Ptr<Object_08BADADC_result> result = target;
    target->f8 = combined->f8;
    return result;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BADB04u, Class_08CC2590_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC2590_destroy(game, self - 4u);
}

// Destructor (this is 4 bytes into the object): destroys two arrays of four members.
GT_FUNCTION(0x08BADB0Cu, Class_08CC2590_destroy, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088A09DC_small> first = address_of(self->f88[0u]);
    self->method_table = methods_08CC2590;
    self->secondary_method_table = methods_08CC26B4;
    if (first != 0u) {
        u32 element = self + 0xD8u;
        if (first != element) {
            u32 slot = self + 0xC4u;
            for (u32 left = 4u; left != 0u; --left) {
                const Ptr<Object_08BADB0C_table> table = word(game, slot);
                element -= 0x14u;
                const u32 method = table->f0;
                low_word_before(game, table); call_address(game, method, {element});
                slot -= 0x14u;
            }
        }
    }
    const Ptr<Object_088A8568> second = address_of(self->f18[0u]);
    if (second != 0u && second != first) {
        u32 element = first;
        u32 slot = self + 0x6Cu;
        for (u32 left = 4u; left != 0u; --left) {
            const Ptr<Object_08BADB0C_table_v2> table = word(game, slot);
            element -= 0x1Cu;
            const u32 method = table->f0;
            low_word_before(game, table); call_address(game, method, {element});
            slot -= 0x1Cu;
        }
    }
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC16A0;
    return methods_08CBF428;
}

GT_FUNCTION(0x08BADBFCu, func_08BADBFC, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADC0Cu, func_08BADC0C, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08BADC1Cu, func_08BADC1C, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08BADC2Cu, func_08BADC2C, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADC3Cu, Class_08CC28F8_destroy, Word, (Game &game, Ptr<Object_088A35C8> self)) {
    self->method_table = methods_08CC28F8;
    return methods_08CC28F8;
}

GT_FUNCTION(0x08BADC4Cu, Class_08CC28F8_destroy_and_free, Void, (Game &game, Ptr<Object_088A35C8> self)) {
    self->method_table = methods_08CC28F8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADC5Cu, func_08BADC5C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC64u, func_08BADC64, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC6Cu, func_08BADC6C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADC74u, func_08BADC74, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC7Cu, func_08BADC7C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC84u, func_08BADC84, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC8Cu, func_08BADC8C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC94u, func_08BADC94, Void, (Game &)) {
}

GT_FUNCTION(0x08BADC9Cu, func_08BADC9C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCA4u, func_08BADCA4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCACu, func_08BADCAC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCB4u, func_08BADCB4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCBCu, func_08BADCBC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCC4u, func_08BADCC4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCCCu, func_08BADCCC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCD4u, func_08BADCD4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCDCu, func_08BADCDC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCE4u, func_08BADCE4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCECu, func_08BADCEC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADCF4u, func_08BADCF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADCFCu, func_08BADCFC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD04u, func_08BADD04, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADD0Cu, func_08BADD0C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADD14u, func_08BADD14, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD1Cu, func_08BADD1C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD24u, func_08BADD24, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD2Cu, Class_08CC28E0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC28E0;
    return methods_08CC28E0;
}

GT_FUNCTION(0x08BADD3Cu, Class_08CC28E0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC28E0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADD4Cu, func_08BADD4C, Void, (Game &game, Ptr<Object_08891080_2> self, u32 value)) {
    self->is_initialized = value;
}

GT_FUNCTION(0x08BADD54u, func_08BADD54, Word, (Game &game, Ptr<Object_08891080_2> self)) {
    return self->used_count;
}

GT_FUNCTION(0x08BADD5Cu, Class_08CC2990_destroy, Word, (Game &game, Ptr<Object_088A2FA4> self)) {
    self->method_table = methods_08CC2990;
    return methods_08CC2990;
}

GT_FUNCTION(0x08BADD6Cu, Class_08CC2990_destroy_and_free, Void, (Game &game, Ptr<Object_088A2FA4> self)) {
    self->method_table = methods_08CC2990;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADD7Cu, func_08BADD7C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADD84u, func_08BADD84, Word, (Game &)) {
    return 0u;
}

// Adjustor thunk: moves the first argument back to the object start.
GT_FUNCTION(0x08BADD8Cu, func_08BADD8C, Word, (Game &game, u32 self_part, u32 second, u32 third)) {
    return Class_08CC2800_invoke_hook_if_set(game, self_part + 0xFFFFFFFCu, second, third);
}

GT_FUNCTION(0x08BADD94u, func_08BADD94, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC28C8;
    return methods_08CC28C8;
}

GT_FUNCTION(0x08BADDA4u, func_08BADDA4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC28C8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADDB4u, Class_08CC28B0_call_object_virtual, Void, (Game &game, Ptr<u32>, Ptr<Object_08BADDB4_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->f0->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BADE4Cu, func_08BADE4C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC28C8;
    return methods_08CC28C8;
}

GT_FUNCTION(0x08BADE5Cu, func_08BADE5C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC28C8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADE6Cu, Class_08CC2800_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC2800_destroy_and_free(game, self + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BADE74u, Class_08CC2800_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC2800_destroy(game, self + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BADE7Cu, Class_08CC2AD8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2AD8;
    return methods_08CC2AD8;
}

GT_FUNCTION(0x08BADE8Cu, Class_08CC2AD8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2AD8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADE9Cu, Class_08CC2AE8_destroy, Word, (Game &game, Ptr<Object_088A4F94> self)) {
    self->method_table = methods_08CC2AE8;
    return methods_08CC2AE8;
}

GT_FUNCTION(0x08BADEACu, Class_08CC2AE8_destroy_and_free, Void, (Game &game, Ptr<Object_088A4F94> self)) {
    self->method_table = methods_08CC2AE8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADEBCu, func_08BADEBC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADEC4u, func_08BADEC4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADECCu, func_08BADECC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADED4u, func_08BADED4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADEDCu, func_08BADEDC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADEE4u, func_08BADEE4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADEECu, func_08BADEEC, Void, (Game &)) {
}

GT_FUNCTION(0x08BADEF4u, func_08BADEF4, Void, (Game &)) {
}

GT_FUNCTION(0x08BADEFCu, func_08BADEFC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF24u, func_08BADF24, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF2Cu, func_08BADF2C, Void, (Game &)) {
}

GT_FUNCTION(0x08BADF34u, func_08BADF34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF3Cu, func_08BADF3C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF44u, func_08BADF44, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF4Cu, func_08BADF4C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF54u, func_08BADF54, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF5Cu, func_08BADF5C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF64u, func_08BADF64, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADF6Cu, func_08BADF6C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BADF74u, func_08BADF74, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADF7Cu, func_08BADF7C, Float, (Game &)) {
    return 0.0f;
}

// Clears the words the second and third arguments point at.
GT_FUNCTION(0x08BADF84u, func_08BADF84, Void, (Game &game, u32, Ptr<u32> destination, Ptr<u32> other_destination)) {
    *destination = 0x0u;
    *other_destination = 0x0u;
}

GT_FUNCTION(0x08BADF90u, func_08BADF90, Void, (Game &)) {
}

GT_FUNCTION(0x08BADF98u, func_08BADF98, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADFA0u, func_08BADFA0, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BADFA8u, func_08BADFA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADFB0u, func_08BADFB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADFB8u, func_08BADFB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BADFC0u, func_08BADFC0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BADFC8u, func_08BADFC8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BADFD0u, func_08BADFD0, Void, (Game &)) {
}

GT_FUNCTION(0x08BADFD8u, Class_08CC2AB0_destroy, Word, (Game &game, Ptr<Object_088A7C14> self)) {
    self->method_table = methods_08CC2AB0;
    return methods_08CC2AB0;
}

GT_FUNCTION(0x08BADFE8u, Class_08CC2AB0_destroy_and_free, Void, (Game &game, Ptr<Object_088A7C14> self)) {
    self->method_table = methods_08CC2AB0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BADFF8u, Class_08CC2A98_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2A98;
    return methods_08CC2A98;
}

GT_FUNCTION(0x08BAE008u, Class_08CC2A98_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2A98;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAE018u, func_08BAE018, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2AD8;
    return methods_08CC2AD8;
}

GT_FUNCTION(0x08BAE028u, func_08BAE028, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 32u;
}

GT_FUNCTION(0x08BAE030u, func_08BAE030, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BAE038u, func_08BAE038, Void, (Game &game, Ptr<Object_088A3654> self, Ptr<Car> value)) {
    self->car = value;
}

GT_FUNCTION(0x08BAE040u, func_08BAE040, Void, (Game &game, Ptr<Object_088A3654> self, u32 value)) {
    put8(game, self + 616u, value);
}

GT_FUNCTION(0x08BAE048u, func_08BAE048, Word, (Game &game, Ptr<Object_088A3654> self)) {
    return self->car != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08BAE054u, func_08BAE054, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 632u;
}

GT_FUNCTION(0x08BAE05Cu, Class_08CC29A8_forward_to_member_2, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Object_0881AFA0_1> member = address_of(self->car_parameter);
    {
                  GT_FRAME(0x10u);
                  {
                      const u32 result = func_088A6C54(game, pointer_cast<Object_088A6C54>(member));
                      return result;
                  }
              }
}

GT_FUNCTION(0x08BAE078u, func_08BAE078, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x1Cu;
}

// Constructor: clears the fields and sets 50.0 at +0x18.
GT_FUNCTION(0x08BAE088u, Class_08CC2AE8_construct, Word, (Game &game, Ptr<Object_088A4F94> self)) {
    self->method_table = 0u;
    self->f4 = 0u;
    self->info_and_object.car_parameter[0u].f0 = 0u;
    self->info_and_object.info_object = 0u;
    self->f14 = 0u;
    self->secondary_method_table = 0u;
    self->f18 = 50.0f;
    self->f1C = 0u;
    return self;
}

GT_FUNCTION(0x08BAE0BCu, func_08BAE0BC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2AD8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAE0CCu, Class_08CC2BE8_destroy_2, Word, (Game &game, Ptr<Object_088A5450> self)) {
    self->method_table = methods_08CC2BE8;
    {
        GT_FRAME(0x10u);
        destroy_three_record_blocks(game, pointer_cast<Object_088A532C>(self));
    }
    return forward_to_accepting_object(game, self);
}

GT_FUNCTION(0x08BAE100u, func_08BAE100, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2C18;
    return methods_08CC2C18;
}

GT_FUNCTION(0x08BAE110u, func_08BAE110, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2C18;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAE120u, Class_08CC2C00_call_object_virtual, Void, (Game &game, Ptr<Object_08BAE120>, Ptr<Object_08BAE120_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->method_table->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BAE1B8u, Class_08CC2BE8_destroy, Void, (Game &game, Ptr<Object_088A5450> self)) {
    self->method_table = methods_08CC2BE8;
    destroy_three_record_blocks(game, pointer_cast<Object_088A532C>(self));
}

GT_FUNCTION(0x08BAE1C8u, func_08BAE1C8, Word, (Game &game, Ptr<Object_08BAE120> self)) {
    self->method_table = methods_08CC2C18;
    return methods_08CC2C18;
}

GT_FUNCTION(0x08BAE1D8u, func_08BAE1D8, Void, (Game &game, Ptr<Object_08BAE120> self)) {
    self->method_table = methods_08CC2C18;
    operator_delete(game, self);
}

// Allocates and constructs a 0x4D8-byte object from a0.
GT_FUNCTION(0x08BAE1E8u, Class_08CC2BE8_clone, Word, (Game &game, Ptr<Object_088A5450> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088A5450> object = func_08B2B3EC(game, 0x4D8u);
    func_088A73E4(game, object);
    object->method_table = methods_08CC2BE8;
    copy_from_3(game, object, pointer_cast<Object_088A5450_1>(source));
    return object;
}

GT_FUNCTION(0x08BAE240u, func_08BAE240, Word, (Game &game, Ptr<Object_08BAE240> self)) {
    return self->f0;
}

GT_FUNCTION(0x08BAE248u, func_08BAE248, Word, (Game &game, Ptr<Object_08BAE248> self)) {
    return self->f0;
}

GT_FUNCTION(0x08BAE250u, func_08BAE250, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08BAE264u, func_08BAE264, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08BAE278u, func_08BAE278, DoubleWord, (Game &, u32 low_word, u32 high_word)) {
    return pair(low_word, high_word);
}

GT_FUNCTION(0x08BAE28Cu, func_08BAE28C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BAE294u, copy_vector3_2, Void, (Game &game, Ptr<Object_08BAE294> self, Ptr<Vector3> object)) {
    float xz_value = object->x;
    self->x = bits_of(xz_value);
    const float y_value = object->y;
    self->y = bits_of(y_value);
    xz_value = object->z;
    self->z = bits_of(xz_value);
}

// compute_cross_product(out, a, b): out = a x b (cross product), stored z, x, y; every load comes before the stores.
GT_FUNCTION(0x08BAE2B0u, compute_cross_product, Void, (Game &game, Ptr<Object_08BAE2B0> out, Ptr<Vector3> a, Ptr<Vector3> b)) {
    const float bx = b->x, ax = a->x, ay = a->y, bz = b->z;
    const float az = a->z, by = b->y;
    const float ay_bx = hot::psp_mul(ay, bx);
    float cross_y = hot::psp_mul(az, bx);
    float cross_z = hot::psp_mul(by, ax);
    float cross_x = hot::psp_mul(ay, bz);
    const float ax_bz = hot::psp_mul(bz, ax);
    const float az_by = hot::psp_mul(az, by);
    cross_z = cross_z - ay_bx;
    cross_y = cross_y - ax_bz;
    cross_x = cross_x - az_by;
    out->z = cross_z;
    out->x = cross_x;
    out->y = cross_y;
}

// add_vector3_2(d3, a3, b3): d = a + b.
GT_FUNCTION(0x08BAE2FCu, add_vector3_2, Void, (Game &game, Ptr<float> out, Ptr<float> first, Ptr<float> second)) {
    for (u32 i = 0; i < 3u; ++i) out[i] = first[i] + second[i];
}

// Subtracts the three floats at a1 from those at a0 in place: a0[i] -= a1[i].
GT_FUNCTION(0x08BAE330u, subtract_vector3_in_place, Void, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        put(game, dst + offset, bits_of(float_at(game, dst + offset) - float_at(game, src + offset)));
    }
}

// Class_08CC2C30_insert_entity_transform_sorted for the object that starts 4 bytes before `member`
GT_FUNCTION(0x08BAE38Cu, func_08BAE38C, Word, (Game &game, u32 member, u32 entity, u32 id, u32 other, float value_a, float value_b, float value_c)) {
    return Class_08CC2C30_insert_entity_transform_sorted(game, member + 0xFFFFFFFCu, entity, id, other, value_a, value_b, value_c);
}

// Class_08CC2C30_insert_relative_transform_sorted for the object that starts 4 bytes before `member`
GT_FUNCTION(0x08BAE394u, func_08BAE394, Word, (Game &game, u32 member, u32 first, u32 second, u32 third, u32 extra, u32 fourth, float near_limit, float second_w, float third_w)) {
    return Class_08CC2C30_insert_relative_transform_sorted(game, member + 0xFFFFFFFCu, first, second, third, extra, fourth, near_limit, second_w, third_w);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAE39Cu, Class_08CC2C30_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC2C30_destroy_and_free(game, self - 4u);
}

GT_FUNCTION(0x08BAE3A4u, Class_08CC2C30_destroy_and_free, Void, (Game &game, Ptr<Object_088A7C78> self)) {
    // Destructor entered through the second base (a0 - 4): releases the two ranges and their buffers.
    GT_FRAME(0x20u);
    self->method_table = methods_08CC2C30;
    self->second_method_table = methods_08CC2C4C;
    release_loaded_model(game, pointer_cast<Object_088A8420>(self));
    func_08BAE078(game, self->f20, self->f24);
    const u32 second = self->f20;
    if (second != 0u) gt_libc_free(game, second);
    func_08BAC238(game, self->f14, self->f18);
    const u32 first = self->f14;
    if (first != 0u) gt_libc_free(game, first);
    self->second_method_table = methods_08CC2A98;
    self->method_table = methods_08CC2AB0;
    operator_delete(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAE448u, Class_08CC2C30_destroy_from_part, Void, (Game &game, u32 self)) {
    Class_08CC2C30_destroy(game, self - 4u);
}

GT_FUNCTION(0x08BAE450u, Class_08CC2C30_destroy, Void, (Game &game, Ptr<Object_088A7C78> self)) {
    // Destructor entered through the second base (a0 - 4): releases the two ranges and their buffers.
    GT_FRAME(0x20u);
    self->method_table = methods_08CC2C30;
    self->second_method_table = methods_08CC2C4C;
    release_loaded_model(game, pointer_cast<Object_088A8420>(self));
    func_08BAE078(game, self->f20, self->f24);
    const u32 second = self->f20;
    if (second != 0u) gt_libc_free(game, second);
    func_08BAC238(game, self->f14, self->f18);
    const u32 first = self->f14;
    if (first != 0u) gt_libc_free(game, first);
    self->method_table = methods_08CC2AB0;
    self->second_method_table = methods_08CC2A98;
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08BAE4ECu, Class_08CC2C68_destroy, Void, (Game &game, Ptr<Object_088A8568> self)) {
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC2760;
    operator_delete(game, self);
}

// Installs both vtables.
GT_FUNCTION(0x08BAE508u, Class_08CC2C68_set_vtables, Word, (Game &game, Ptr<Object_088A8568> self)) {
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC2760;
    return methods_08CBF428;
}

GT_FUNCTION(0x08BAE524u, func_08BAE524, Void, (Game &game, Ptr<Object_088A9A0C> self)) {
    self->method_table = methods_08CC2760;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAE534u, func_08BAE534, Void, (Game &game, Ptr<Object_088A9858> self)) {
    self->method_table = methods_08CC2790;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAE544u, func_08BAE544, Word, (Game &game, u32 self)) {
    return func_088A9B30(game, self + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BAE54Cu, func_08BAE54C, Word, (Game &game, u32 self, u32 index)) {
    return func_088A9B3C(game, self + 0xFFFFFFFCu, index);
}

GT_FUNCTION(0x08BAE554u, func_08BAE554, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    self->method_table = methods_08CC2760;
    return methods_08CC2760;
}

GT_FUNCTION(0x08BAE564u, func_08BAE564, Word, (Game &game, Ptr<Object_088A9858> self)) {
    self->method_table = methods_08CC2790;
    return methods_08CC2790;
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08BAE574u, Class_08CC2DF8_destroy, Void, (Game &game, Ptr<Object_088A95A4> self)) {
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC2760;
    operator_delete(game, self);
}

// Thunk that tail-calls 0x08BAE598 with self - 4.
GT_FUNCTION(0x08BAE590u, Class_08CC2CB8_destroy_from_part, Void, (Game &game, u32 self)) {
    static_cast<void>(game.rt);
    Class_08CC2CB8_destroy(game, self - 0x4u);
}

// Installs both vtables.
GT_FUNCTION(0x08BAE688u, Class_08CC2DF8_set_vtables, Word, (Game &game, Ptr<Object_088A95A4> self)) {
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC2760;
    return methods_08CBF428;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAE6A4u, Class_08CC2CB8_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC2CB8_destroy_and_free(game, self - 4u);
}

// Destructor of a game object at a0: sets its two vtable pointers, tears down the 4 entries of the
// array at +0x114 (object pointers whose first word is a virtual function) and the 4 entries at
// +0x84 (pointers to objects at +0x114), resets the vtable pointers, then tail-calls operator_delete.
GT_FUNCTION(0x08BAE6ACu, Class_08CC2CB8_destroy_and_free, Void, (Game &game, Ptr<Object_08899D84> self)) {
    {
        GT_FRAME(0x20);
        self->method_table = pointer_cast<Object_08899D84_0>(methods_08CC2CB8);
        self->secondary_method_table = methods_08CC2DDC;
        // The destructor of each element, from the last one back: the first virtual of its table.
        const auto destroy_elements = [&](u32 first, u32 end, u32 size) {
            if (first == 0u) return;
            for (u32 element = end; element != first;) {
                element -= size;
                call_address(game, word(game, word(game, element)), {element});
            }
        };
        destroy_elements(self + 0x114, self + 0x144, 0xC);
        destroy_elements(self + 0xA4, self + 0x114, 0x1C);
        self->secondary_method_table = methods_08CC16A0;
        self->method_table = pointer_cast<Object_08899D84_0>(methods_08CBF428);
    }
    operator_delete(game, self);
}

// convert_ints_to_vector3(out, x, y, z): out[0] = (float) of the 32-bit integer stored at x, out[1] = (float) of the one at y, out[2] = (float) of the one at z.
// Branches: none (a straight line).
GT_FUNCTION(0x08BAE7A0u, convert_ints_to_vector3, Void, (Game &game, Ptr<Vector3> out, Ptr<u32> x, Ptr<u32> y, Ptr<Object_08BAE7A0_3> z)) {
    out->x = static_cast<float>(signed_of(*x));
    out->y = static_cast<float>(signed_of(*y));
    const u32 last = z->f0;
    const float z_float = static_cast<float>(signed_of(last));
    out->z = z_float;
}

// compute_dot_product(a3, b3*) -> the same, with b behind a pointer.
GT_FUNCTION(0x08BAE7C8u, compute_dot_product, Float, (Game &game, Ptr<Vector3> self, Ptr<Object_08BAE7C8_1> position_slot)) {
    const Ptr<Vector3> b = position_slot->vector;
    float sum = hot::psp_mul(self->x, b->x) + 0.0f;
    sum = sum + hot::psp_mul(self->y, b->y);
    return sum + hot::psp_mul(self->z, b->z);
}

GT_FUNCTION(0x08BAE804u, func_08BAE804, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2EC0;
    return methods_08CC2EC0;
}

GT_FUNCTION(0x08BAE814u, func_08BAE814, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2EC0;
    operator_delete(game, self);
}

// copy_four_word_array(d4, s4): d = s.
GT_FUNCTION(0x08BAE824u, copy_four_word_array, Void, (Game &game, Ptr<u32> destination, Ptr<u32> source)) {
    for (u32 i = 0; i < 4u; ++i) destination[i] = source[i];
}

GT_FUNCTION(0x08BAE8C0u, func_08BAE8C0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2EC0;
    return methods_08CC2EC0;
}

GT_FUNCTION(0x08BAE8D0u, func_08BAE8D0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2EC0;
    operator_delete(game, self);
}

// Deleting destructor: drops the six shared references and the member at +0x20, then frees the object (the second argument).
GT_FUNCTION(0x08BAE8E0u, Class_08CC2EA8_destroy, Void, (Game &game, Ptr<u32>, Ptr<Object_08BAE8E0_1> object)) {
    {
        GT_FRAME(0x10);
        if (object == 0u) return;
        release_block(game, object->f58);
        release_block(game, object->f50);
        LightMutex_delete_mutex(game, object + 0x20u);
        release_block(game, object->f1C);
        release_block(game, object->f14);
        release_block(game, object->fC);
        release_block(game, object->f4);
    }
    operator_delete(game, object);
}

GT_FUNCTION(0x08BAEBACu, Class_08CC2F48_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2F48;
    return methods_08CC2F48;
}

GT_FUNCTION(0x08BAEBBCu, Class_08CC2F48_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2F48;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAEBCCu, func_08BAEBCC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBD4u, func_08BAEBD4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBDCu, func_08BAEBDC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBE4u, func_08BAEBE4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBECu, func_08BAEBEC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BAEBF4u, func_08BAEBF4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEBFCu, func_08BAEBFC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAEC04u, func_08BAEC04, Void, (Game &game, Ptr<Object_088AF0B0> self)) {
    self->method_table = pointer_cast<Object_088AF0B0_0>(methods_08CC2158);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAEC14u, func_08BAEC14, Word, (Game &game, Ptr<Object_088AF0B0> self)) {
    self->method_table = pointer_cast<Object_088AF0B0_0>(methods_08CC2158);
    return methods_08CC2158;
}

GT_FUNCTION(0x08BAEC24u, Class_08CC3000_destroy, Word, (Game &game, Ptr<Object_08BAEC24> self)) {
    self->method_table = methods_08CC3000;
    return methods_08CC3000;
}

GT_FUNCTION(0x08BAEC34u, Class_08CC3000_destroy_and_free, Void, (Game &game, Ptr<Object_08BAEC24> self)) {
    self->method_table = methods_08CC3000;
    operator_delete(game, self);
}

// Installs the two callbacks of the object and of the target at +8.
GT_FUNCTION(0x08BAEC44u, install_object_target_callbacks, Word, (Game &game, Ptr<Object_08BAEC44> self)) {
    const Ptr<Object_08BAEC44_target> target = self->target;
    self->callback = 0x08BAF170u;
    self->callback_context = self;
    target->f78 = self;
    target->invoke_callback = 0x08BAF064u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BAF064u;
}

GT_FUNCTION(0x08BAEC74u, func_08BAEC74, Word, (Game &)) {
    return 0x08BAF588u;
}

// Release a shared pointer (35 instructions): s = this[0]; a null s leaves v0 alone. The counter at s + 4 is decremented (ll / sc, one thread: a plain load and
// store), v0 = 1; when it was 1 the virtual slot +8 of s runs on s, then the counter at s + 8 is decremented the same way (v0 = 1) and, when it was 1, the
// virtual slot +0xC runs on s as a tail call (v0 = the vtable, v1 = s + 8).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null s (the `beqz` lands on the epilogue with v0 untouched; its delay slot only sets
// v1 = 4) and a weak counter of 1 (the final tail call: v0 = the vtable word loaded, v1 = s + 8, t9 = slot 0xC, a0 = s, then the jump with the stack released in its delay slot).
GT_FUNCTION(0x08BAEC80u, release_shared_reference_2, Void, (Game &game, Ptr<Object_08BAEC80> self)) {
    const Ptr<Object_08BAEC80_shared> shared = self->shared;
    if (shared == 0u) {
        return;
    }
    {
        GT_FRAME(0x10u);
        const u32 strong = shared->strong_reference_count;
        shared->strong_reference_count = strong - 1u;
        if (strong != 1u) return;
        call_pointer(game, shared->f0->f8, {shared});
        const u32 weak = shared->weak_reference_count;
        shared->weak_reference_count = weak - 1u;
        if (weak != 1u) return;
    }
    const Ptr<Object_08BAEC80_vtable> vtable = shared->f0;
    call_address(game, vtable->fC, {shared});
}

// func_XXXXXXXX (fields_tail): see fields_tail (offset of a1, target, offset of a0).
GT_FUNCTION(0x08BAED0Cu, func_08BAED0C, Word, (Game &game, Ptr<Object_08BAED0C> self)) {
    const u32 first = self->text;
    const Ptr<Object_089625E0> second = self->base_object;
    return free_block_4(game, second, first);
}

// Installs (enable_word set) or removes the two callbacks of the object at +8.
GT_FUNCTION(0x08BAEF34u, enable_or_remove_target_callbacks, Word, (Game &game, Ptr<Object_08BAEF34> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    const Ptr<Object_08BAEF34_result> target = self->target;
    if (enable != 0u) {
        target->run_callback = 0x08BAF270u;
        target->f74 = 0x08BAF064u;
        target->run_callback_context = self;
        target->f78 = self;
        return target;
    }
    target->f78 = self;
    target->f74 = 0x08BAF064u;
    target->run_callback = 0u;
    target->run_callback_context = 0u;
    return 0x08BAF064u;
}

// Constructors that only set a vtable: func_08BAEF88 (0x08CBF488), func_08AF20E8 (0x08CBFE70), func_0887E1E0 (0x08CBF908, then
// +8 and +4 cleared).
GT_FUNCTION(0x08BAEF88u, func_08BAEF88, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BAF680u, lock_weak_reference, Void, (Game &game, Ptr<Object_08BAF680> out, Ptr<Object_088AFBA4> source)) {
    const Ptr<Object_08BAF680_control> control = source->control;
    out->f4 = control;
    if (control != 0u) {
        for (;;) {
            const u32 uses = control->use_count;
            if (uses == 0u) break;
            if (control->use_count == uses) {
                control->use_count = uses + 1u;
                break;
            }
        }
    }
    const u32 object = source->weak_object;
    out->f0 = object;
}

// Assigns a shared pair to self: when pair is null it clears the pair and releases the old control block;
// otherwise it retains the new block, releases the old one and stores the new block at self+0x2C.
GT_FUNCTION(0x08BAF6D4u, assign_shared_pair, Void, (Game &game, Ptr<Object_08BAF6D4> self, Ptr<Object_08BAF6D4_1> pair)) {
    GT_FRAME(0x10u);
    if (pair == 0u) {
        const u32 holder = self->holder;
        self->f28 = 0u;
        self->holder = 0u;
        if (holder == 0u) return;
        if (!count_down(game, holder + 4u)) return;
        call_virtual(game, holder, 8u, {holder});
        if (!count_down(game, holder + 8u)) return;
        frame.close();
        call_virtual(game, holder, 0xCu, {holder});
        return;
    }
    const u32 value = pair->f0;
    const u32 old_holder = self->holder;
    self->f28 = value;
    const u32 new_holder = pair->f4;
    if (new_holder == old_holder) return;
    if (new_holder != 0u) count_up(game, new_holder + 4u);
    const u32 current = self->holder;
    if (current != 0u) {
        if (!count_down(game, current + 4u)) {
            self->holder = new_holder;
            return;
        }
        call_virtual(game, current, 8u, {current});
        if (!count_down(game, current + 8u)) {
            self->holder = new_holder;
            return;
        }
        call_virtual(game, current, 0xCu, {current});
    }
    self->holder = new_holder;
}

// make_string_unshareable(this): p = *this; unless p - 12 is the shared empty buffer 0x08D75298 (then v0 = that address): when the count p[-1] is
// positive, resize_string_gap(this, 0, 0, 0, t0 = p) runs and p is read again; then p[-1] = -1 (v0 = -1).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): p - 12 == 0x08D75298 (beq to the epilogue: v0 is the address left in v0 by the addiu before the branch, the delay slot only saves ra) and a positive count (the call; blez skips it, its delay slot a3 = 0 runs on both paths, and p is read again after the call).
GT_FUNCTION(0x08BAFF30u, make_string_unshareable, Void, (Game &game, Ptr<Object_08BAFF30> self)) {
    constexpr u32 kEmpty = data_shared_empty_cell;
    u32 p = self->string_data;
    if (p - 12u == kEmpty) {
        return;
    }
    if (static_cast<s32>(word(game, p - 4u)) > 0) {
        GT_FRAME(0x10u);
        (void)resize_string_gap(game, pointer_cast<Object_08B943A0>(self), 0u, 0u, 0u);
        p = self->string_data;
    }
    put(game, p - 4u, 0xFFFFFFFFu);
}

} // namespace gt::game
