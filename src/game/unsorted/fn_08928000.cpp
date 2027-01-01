// Functions from 08928000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x089280BC: the frame base goes in a1 (addu in the jal delay slot) as the callee's output buffer; v0 = its answer.
GT_FUNCTION(0x089280BCu, query_current_vector, Void, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08926AB8_1, local_0, 0u);
    get_current_vector(game, self, &local_0);
}

// set_position_3 with other constants:
GT_FUNCTION(0x089280D8u, set_scale, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08917E30_2> source)) {
    self->scale_x = source->scale_x;
    const u32 middle = source->f4;
    self->scale_y = middle;
    const u32 last = source->f8;
    self->scale_z = last;
}

GT_FUNCTION(0x089280F4u, get_divided_record_value, Float, (Game &game, Ptr<Object_0891FC34_3> self)) {
    Ptr<Object_089280F4_answer> answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = func_089277B4(game, self);
    }
    const float raw_value = answer->raw_value;
    const float divisor = g_global_scale;
    const float answer_2 = static_cast<float>(static_cast<s32>(bits_of(raw_value)));
    return answer_2 / divisor;
}

GT_FUNCTION(0x08928154u, get_record_float, Float, (Game &game, Ptr<Object_0891FC34_3> self)) {
    Ptr<Object_08928154_answer> answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = func_089277B4(game, self);
    }
    return answer->record_value;
}

GT_FUNCTION(0x08928174u, get_next_record_float, Float, (Game &game, Ptr<Object_0891FC34_3> self)) {
    Ptr<Object_08928174_answer> answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = func_089277B4(game, self);
    }
    return answer->f9C;
}

// Copy the three floats at source+0x20E4 into dest and return dest (f0 gets the first).
GT_FUNCTION(0x08928194u, get_three_floats, Word, (Game &game, Ptr<Object_08917F78> dest, Ptr<Object_08928194_1> source)) {
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    dest->y = bits_of(y);
    dest->x = bits_of(x);
    dest->z = bits_of(z);
    return dest;
}

// 0x089281B8: copy the four floats at source + 0x20F4 to dest; f0 ends as the fourth, f1 as the third.
GT_FUNCTION(0x089281B8u, copy_four_floats, Void, (Game &game, u32 dest, u32 source_object)) {
    const u32 source = source_object + 0x20F4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(game, source + i);
        if (i == 8u) ;
        put(game, dest + i, bits_of(value));
    }
}

// 0x08928880 (a0 = source, a1 = destination): copy a batch of fields (two words, one virtual's word, two floats and
// another word) from the a0 object into a1, through the 0x0892xxxx accessors.
GT_FUNCTION(0x08928880u, copy_state_to_record, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08928880_1> destination)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08926AB8> handle = func_089277B4(game, self);
    const Ptr<Object_08926AB8> object = handle;  // s1 = v0 of the first call, taken in the delay slot of the second jal
    get_vector(game, handle, address_of(destination->vector));
    destination->flags = get_masked_flags(game, self);
    destination->f70 = self->f1FB0;
    destination->f74 = call_pointer(game, object->method_table->f8, {object}).v0;
    destination->lookup_result = query_looked_up_object(game, self);
    destination->divided_value = get_divided_record_value(game, self);
    destination->f80 = get_object_reach_distance(game, self);
    destination->f84 = query_forwarded_object_value(game, self);
}

// set_flags_and_reset_state(this, a, b, c): bytes +0x1FBC.. = a, b, c, +0x1FC0 = whether any is set, the state words cleared, then +0x1FDC's flag word of the
// func_089273D8(this) record = 0 when is_neither_flag_set(this) is non-zero, else 1; byte +0x1FC6 = 1, byte +0x2105 = 0.
GT_FUNCTION(0x08928920u, set_flags_and_reset_state, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 a, u32 b, u32 c)) {
    const u32 byte_a = a & 255u;
    const u32 byte_b = b & 255u;
    const u32 byte_c = c & 255u;
    self->flag_a = byte_a;
    self->flag_b = byte_b;
    self->flag_c = byte_c;
    self->mask_index = (byte_a | byte_b | byte_c) == 0u ? 0u : 1u;
    self->counter = 0u;
    self->selector = 0u;
    self->f1FCD = 0u;
    self->record_selector = 0u;
    self->mode_counter = 0u;
    self->step = 0u;
    self->modes[1u].current_index = 0u;
    self->modes[1u].next_index = 0u;
    GT_FRAME(0x10u);
    const u32 answer = is_neither_flag_set(game, self);
    const Ptr<Object_08928920_record> record = func_089273D8(game, self);
    record->f8 = answer != 0u ? 0u : 1u;
    self->f1FC6 = 1u;
    self->f2105 = 0u;
}

// update_scene_state(self, a, b): refreshes a scene object. self[0x1FC4] = 0, refresh_state_from_record(self + 0x1FD4), update_toggle_and_counter(self, a), revalidate_selection(self, a),
// update_state_machine(self, a); then for k = 0..11: c = func_0892778C(self, k); c is skipped when it is the object func_08927120(self) or when the virtual
// slot 0x34 of c answers other than 1 (the slot is only asked for objects that are not the one func_08927120 gave); otherwise
// update_position_and_velocity(func_0892778C(self, k), a, b, self[0x1FB0]). update_mode_three(self); self[0x1FC4] = (self[0x1FC5] | func_08927120(self)[0xC0]) != 0 and
// self[0x1FC5] = 0. By self[0x1FB8]: 0xA copies the four floats get_child_first_vector(sp + 0x1C, self + 0x1B20) gives (x, y, z, w order sp[0x1C], sp[0x20],
// sp[0x24], sp[0x28]) to self + 0x20E4 and the four of get_child_second_vector(sp + 0xC, self + 0x1B20) to self + 0x20F4; other values: i = func_089275A8(self)
// and, when i >= 0, the object o = get_entry_vehicle_2(a, i) (not null: the four floats at virtual slot 0x38 of o are copied to self + 0x20E4) and self +
// 0x20F4 = (0, 0, 0, 1.0f). copy_state_to_record(self, self + 0x2058); when self[0x1FC4] is set self[0x215C] = func_08927128(self); (sx, sy, sz) =
// get_current_vector(self, sp + 0x2C); when self[0x2114] is 0 or the three floats differ from self[0x2118 .. 0x2120] they replace them and self[0x2114] =
// (byte) cast_down_to_floor_2(a, self + 0x2124, (sx, sy, sz)).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent
// read-only review, branch targets and delay slots included): `if (mode == 0xAu) {`; `if (signed_of(index) >= 0) {`; `if (o != 0u) {`; `if (byte_u(rt,
// self + 0x2114u) != 0u && x == float_at(rt, self + 0x2118u) && y == float_at(rt, self + 0x2118u + 4u) && z == flo...`.
GT_FUNCTION(0x08928A80u, update_scene_state, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> a, Ptr<u32> b)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Vector3, local_0, 0u);
    GT_LOCAL(u32[4], local_C, 0xCu);
    GT_LOCAL(u32[4], local_1C, 0x1Cu);
    GT_LOCAL(Object_08926AB8_1, local_2C, 0x2Cu);
    self->update_flag = 0u;
    refresh_state_from_record(game, address_of(self->state_record));
    update_toggle_and_counter(game, self, a);
    revalidate_selection(game, self, a);
    update_state_machine(game, self, a);
    for (u32 k = 0u; k != 0xCu; ++k) {
        const Ptr<Object_08928A80_object> object = func_0892778C(game, self, k);
        const u32 selected = func_08927120(game, self);
        if (selected != object) {
            if (call_pointer(game, object->method_table->f34, {object}).v0 != 1u) continue;
        }
        const Ptr<Object_08926AE0> target = func_0892778C(game, self, k);
        update_position_and_velocity(game, target, a, b, self->f1FB0);
    }
    update_mode_three(game, self);
    const Ptr<Object_08928A80_scene> current = func_08927120(game, self);
    const u32 current_flag = current->fC0;
    const u32 pending = self->pending_flag;
    const Ptr<Object_08927148_1> mode = self->mode;
    self->pending_flag = 0u;
    self->update_flag = (pending | current_flag) != 0u ? 1u : 0u;
    if (mode == 0xAu) {
        const Ptr<Object_0891A6BC> origin = address_of(self->state_machine);
        get_child_first_vector(game, address_of(local_1C[0]), origin);
        const u32 first_y = local_1C[1];
        const u32 first_z = local_1C[2];
        const u32 first_w = local_1C[3];
        const u32 first_x = local_1C[0];
        self->first_x = first_x;
        self->first_w = first_w;
        self->first_y = first_y;
        self->first_z = first_z;
        get_child_second_vector(game, address_of(local_C[0]), origin);
        const u32 second_y = local_C[1];
        const u32 second_z = local_C[2];
        const u32 second_w = local_C[3];
        const u32 second_x = local_C[0];
        self->second_x = second_x;
        bits(self->second_w) = second_w;
        self->second_y = second_y;
        self->second_z = second_z;
    } else {
        const u32 index = func_089275A8(game, self);
        if (signed_of(index) >= 0) {
            const Ptr<Object_08928A80_o> entry = get_entry_vehicle_2(game, a, index);
            if (entry != 0u) {
                const Ptr<Object_08928A80_floats> floats = call_pointer(game, entry->method_table->f38, {entry}).v0;
                self->first_x = floats->f0;
                self->first_y = floats->first_y;
                self->first_z = floats->first_z;
                self->first_w = floats->first_w;
            }
            self->second_x = 0u;
            self->second_w = 1.0f;
            self->second_y = 0u;
            self->second_z = 0u;
        }
    }
    copy_state_to_record(game, self, address_of(self->state_copy));
    if (self->update_flag != 0u) self->cached_result = func_08927128(game);
    get_current_vector(game, self, &local_2C);
    const float x = float_of(local_2C.x), y = float_of(local_2C.y), z = float_of(local_2C.z);
    bits(local_0.x) = local_2C.x;
    bits(local_0.y) = local_2C.y;
    bits(local_0.z) = local_2C.z;
    if (self->position_valid != 0u && x == self->cached_position.f0 && y == self->cached_position.f4 && z == self->cached_position.f8) return;
    bits(self->cached_position.f0) = bits(local_0.x);
    bits(self->cached_position.f8) = bits(local_0.z);
    bits(self->cached_position.f4) = bits(local_0.y);
    const u32 found = cast_down_to_floor_2(game, a, address_of(self->floor_result), &local_0);
    self->position_valid = found;
}

// Runs 0x08927120 on the object (its result is the record), then 0x08928D44 on the object; the object's byte at +0x2107 picks the scale
// (9 times the first float, times 1/16 when set), and 0x08B4E360 runs on the object with the record's floats at +0x84 / +0x88 and 16/9 (or the scale).
// Returns the object.
GT_FUNCTION(0x08928D74u, build_projection_matrix, Void, (Game &game, Ptr<Object_0886CBE8_1> self, Ptr<Object_0891FC34_3> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08928D74_record> record = func_08927120(game, object);
    const float view_factor = get_angle_in_radians(game, object);
    const u32 flag = static_cast<u32>(object->projection_flag);
    const float scaled_factor = hot::psp_mul(view_factor, std::bit_cast<float>(0x41100000u));
    const float wide_aspect = std::bit_cast<float>(0x3FE38E39u);
    if (flag != 0u) {
        const float reduced_factor = hot::psp_mul(scaled_factor, std::bit_cast<float>(0x3D800000u));
        const float wide_record_y = record->wide_y;
        const float wide_record_x = record->wide_x;
        build_perspective_matrix(game, self, reduced_factor, wide_aspect, wide_record_x, wide_record_y);
    } else {
        const float record_y = record->wide_y;
        const float record_x = record->wide_x;
        const float default_aspect = std::bit_cast<float>(0x3FE38E39u);
        build_perspective_matrix(game, self, view_factor, default_aspect, record_x, record_y);
    }
}

// construct_scene_object(self): the constructor of a 0x21A0-byte scene object. Eight sub-objects get their own constructors in the order construct_scene_subobjects(self),
// Class_08CC5CC0_construct_2(self + 0x290), construct_big_scene_subobject(self + 0x4E0), Class_08CC5B98_construct_2(self + 0x900), Class_08CC5BF0_construct(self + 0xB00), Class_08CC5D18_construct_2(self + 0xD00),
// construct_big_scene_subobject(self + 0xF00), Class_08CC60B8_construct_2(self + 0x1320) (word [0x1320] = 0x08CC5A28 after it), Class_08CC60B8_construct_2(self + 0x1520) ([0x1520] = 0x08CC59D0),
// Class_08CC60B8_construct_2(self + 0x1720) ([0x1720] = 0x08CC6020), Class_08CC5B40_construct_2(self + 0x1920), Class_08CC5C48_construct(self + 0x1B20), Class_08CC5D70_construct_2(self + 0x1D30),
// Class_08CC6078_construct_2(self + 0x1FD4), Class_08CC6078_construct(self + 0x2010) ([0x2010] = 0x08CC5990, [0x2158] = -1, [0x2154] = 0), then [0x215C] = func_08927128() (a
// counter), the records at 0x2160 / 0x2174 (two small tables: [0x2160] = 0x08CC6200, [0x2164] = 0x08CC6288, [0x2168] = self, [0x216C] = 0x08CC62A0, [0x2170]
// = self, [0x2174] = 0x08CC5928, [0x2178] = self + 0x2160, [0x217C] = self + 0x2164), the pointers to the sub-objects at 0x1F70 .. 0x1FA4 and every other
// field of the object zeroed or set to its default (flags 1 / 3 / 2, the floats 11.0f and 50.0f at 0x20D4 / 0x20D8). v0 = 3.
// Branches the compared cases do not take: none (the coverage run of the fast gate ran every branch and region).
GT_FUNCTION(0x08928E24u, construct_scene_object, Void, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_0891C614> object_D00 = address_of(self->fD00);
    const Ptr<u32> object_1320 = address_of(self->f1320);
    const Ptr<u32> object_1520 = address_of(self->f1520);
    const Ptr<u32> object_1720 = address_of(self->f1720);
    const Ptr<Object_08918EF4> object_1920 = address_of(self->f1920);
    const Ptr<Object_0891A6BC> object_1B20 = address_of(self->state_machine);
    const Ptr<Object_0891C6A0> object_1D30 = address_of(self->f1D30);
    const Ptr<Object_08918B40> object_F00 = address_of(self->second_tables);
    local_0 = self + 0x290u;
    construct_scene_subobjects(game, self);
    local_4 = self + 0x4E0u;
    Class_08CC5CC0_construct_2(game, local_0);
    local_8 = self + 0x900u;
    construct_big_scene_subobject(game, local_4);
    Class_08CC5B98_construct_2(game, local_8);
    Class_08CC5BF0_construct(game, address_of(self->fB00));
    Class_08CC5D18_construct_2(game, object_D00);
    construct_big_scene_subobject(game, object_F00);
    Class_08CC60B8_construct_2(game, object_1320);
    self->f1320 = methods_08CC5A28;
    Class_08CC60B8_construct_2(game, object_1520);
    self->f1520 = methods_08CC59D0;
    Class_08CC60B8_construct_2(game, object_1720);
    self->f1720 = methods_08CC6020;
    Class_08CC5B40_construct_2(game, object_1920);
    Class_08CC5C48_construct(game, object_1B20);
    Class_08CC5D70_construct_2(game, object_1D30);
    Class_08CC6078_construct_2(game, address_of(self->state_record));
    Class_08CC6078_construct(game, address_of(self->alternate_record));
    self->floor_result.f34 = 0xFFFFFFFFu;
    self->alternate_record.method_table = methods_08CC5990;
    self->floor_result.f30 = 0u;
    const u32 counter = func_08927128(game);
    const Ptr<Object_08928E24_a1> records_2160 = address_of(self->records);
    self->cached_result = counter;
    records_2160->method_table = methods_08CC6288;
    self->records.f0 = methods_08CC6200;
    const u32 second_record = self + 0x2164u;
    const Ptr<Object_08928E24_a3> records_2174 = address_of(self->secondary_records);
    records_2160->f8 = self;
    self->f216C = methods_08CC62A0;
    self->owner = self;
    records_2174->second_record = second_record;
    records_2174->f4 = records_2160;
    self->secondary_records.f0 = methods_08CC5928;
    self->entries[1u] = local_0;
    self->entries[2u] = local_8;
    self->entries[5u] = object_D00;
    self->entries[3u] = local_4;
    self->entries[6u] = object_1320;
    self->entries[7u] = object_1520;
    self->entries[8u] = object_1720;
    self->entries[12u] = object_F00;
    self->entries[9u] = object_1920;
    self->entries[10u] = object_1B20;
    self->entries[11u] = object_1D30;
    self->entries[0u] = self;
    self->entries[4u] = object_F00;
    self->current_entry = self;
    self->previous_entry = self;
    self->f1FB0 = 0u;
    self->mode = 0u;
    self->flag_a = 0u;
    self->flag_b = 0u;
    self->flag_c = 0u;
    self->mask_index = 0u;
    self->update_flag = 0u;
    self->default_entry = 2u;
    self->pending_flag = 0u;
    self->f1FC6 = 0u;
    self->initialized_flag = 1u;
    self->record_selector = 1u;
    self->counter = 0u;
    self->selector = 0u;
    self->f1FCD = 0u;
    self->enabled = 1u;
    self->locked_flag = 0u;
    self->mode_counter = 0u;
    self->step = 0u;
    self->state_copy.vector.x = 0u;
    const Ptr<Object_08928E24_t0> group_20B4 = self + 0x20B4u;
    group_20B4->fC = 0u;
    group_20B4->f4 = 0u;
    group_20B4->f8 = 0u;
    const Ptr<Object_08928880_1> settings = address_of(self->state_copy);
    settings->divided_value = 11.0f;
    settings->f80 = 50.0f;
    settings->f84 = 3u;
    settings->f88 = 0u;
    settings->flags = 0u;
    settings->f70 = 0u;
    settings->f74 = 0u;
    settings->lookup_result = 0u;
    self->f2104 = 0u;
    self->f2105 = 0u;
    self->f2106 = 0u;
    self->projection_flag = 0u;
    self->position_valid = 0u;
    self->cached_position.f0 = 0.0f;
    const Ptr<Object_08928E24_t2> triple_2118 = address_of(self->cached_position);
    triple_2118->f8 = 0.0f;
    triple_2118->f4 = 0.0f;
    self->answer_flag = 0u;
    u32 entry = self;
    for (u32 i = 0u; i != 2u; ++i) {
        put(game, entry + 0x2184u, 0u);
        put(game, entry + 0x2188u, 0u);
        put(game, entry + 0x218Cu, 0u);
        put(game, entry + 0x2190u, 0u);
        entry += 0x10u;
    }
    self->scale_x = 0u;
    self->scale_z = 0u;
    self->scale_y = 0u;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08929104 (a0 = the object, "fp"): the big constructor. Runs the eighteen sub-initialisers, writes their vtable-like
// pointers, then fills the 0x1F70.. blocks: the member pointers of the five sub-objects, the flags, the two constants
// 11.0f / 50.0f of the block at +0x2058, and the two 16-byte zero records after +0x2184. v0 = 3 on exit (the `addiu
// v0, 3` before the writes); 2 is only the value stored at +0x1FD0. Frame 0x40.
GT_FUNCTION(0x08929104u, construct_big_scene_object, Word, (Game &game, Ptr<Object_0891FC34_3> fp)) {
    GT_FRAME(0x40u);
    const Ptr<Object_0891C578> a_290 = address_of(fp->f290);

    construct_scene_subobjects(game, fp);
    const Ptr<Object_08918B40> a_4e0 = address_of(fp->first_tables);
    Class_08CC5CC0_construct_2(game, a_290);
    const Ptr<Object_0891A454> a_900 = address_of(fp->f900);
    construct_big_scene_subobject(game, a_4e0);
    Class_08CC5B98_construct_2(game, a_900);
    Class_08CC5BF0_construct(game, address_of(fp->fB00));
    Class_08CC5D18_construct_2(game, address_of(fp->fD00));
    construct_big_scene_subobject(game, address_of(fp->second_tables));
    Class_08CC60B8_construct_2(game, address_of(fp->f1320));
    fp->f1320 = methods_08CC5A28;
    Class_08CC60B8_construct_2(game, address_of(fp->f1520));
    fp->f1520 = methods_08CC59D0;
    Class_08CC60B8_construct_2(game, address_of(fp->f1720));
    fp->f1720 = methods_08CC6020;
    Class_08CC5B40_construct_2(game, address_of(fp->f1920));
    Class_08CC5C48_construct(game, address_of(fp->state_machine));
    Class_08CC5D70_construct_2(game, address_of(fp->f1D30));
    Class_08CC6078_construct_2(game, address_of(fp->state_record));
    Class_08CC6078_construct(game, address_of(fp->alternate_record));
    fp->floor_result.f34 = 0xFFFFFFFFu;
    fp->alternate_record.method_table = methods_08CC5990;
    fp->floor_result.f30 = 0u;
    const u32 answer = func_08927128(game);
    fp->cached_result = answer;

    fp->records.method_table = methods_08CC6288;
    fp->records.f0 = methods_08CC6200;
    fp->records.f8 = fp;
    fp->f216C = methods_08CC62A0;
    fp->owner = fp;
    fp->secondary_records.second_record = fp + 0x2164u;
    fp->secondary_records.f4 = address_of(fp->records);
    fp->secondary_records.f0 = methods_08CC5928;

    fp->entries[1u] = a_290;
    fp->entries[2u] = a_900;
    fp->entries[3u] = a_4e0;
    fp->entries[5u] = fp + 0xD00u;
    fp->entries[6u] = fp + 0x1320u;
    fp->entries[7u] = fp + 0x1520u;
    fp->entries[8u] = fp + 0x1720u;
    fp->entries[12u] = fp + 0xF00u;
    fp->entries[9u] = fp + 0x1920u;
    fp->entries[10u] = fp + 0x1B20u;
    fp->entries[11u] = fp + 0x1D30u;
    fp->entries[0u] = fp;
    fp->entries[4u] = fp + 0xF00u;
    fp->current_entry = fp;
    fp->previous_entry = fp;
    fp->f1FB0 = 0u;
    fp->mode = 0u;
    fp->flag_a = 0u;
    fp->flag_b = 0u;
    fp->flag_c = 0u;
    fp->mask_index = 0u;
    fp->update_flag = 0u;
    fp->default_entry = 2u;
    fp->pending_flag = 0u;
    fp->f1FC6 = 0u;
    fp->initialized_flag = 1u;
    fp->record_selector = 1u;
    fp->counter = 0u;
    fp->selector = 0u;
    fp->f1FCD = 0u;
    fp->enabled = 1u;
    fp->locked_flag = 0u;
    fp->mode_counter = 0u;
    fp->step = 0u;
    fp->state_copy.vector.x = 0u;
    fp->state_copy.vector.w = 0u;
    fp->state_copy.vector.y = 0u;
    fp->state_copy.vector.z = 0u;

    const Ptr<Object_08928880_1> block = address_of(fp->state_copy);
    block->divided_value = 11.0f;
    block->f80 = 50.0f;
    block->f84 = 3u;
    block->f88 = 0u;
    block->flags = 0u;
    block->f70 = 0u;
    block->f74 = 0u;
    block->lookup_result = 0u;

    fp->f2104 = 0u;
    fp->f2105 = 0u;
    fp->f2106 = 0u;
    fp->projection_flag = 0u;
    fp->position_valid = 0u;
    fp->cached_position.f0 = 0.0f;
    fp->cached_position.f8 = 0.0f;
    fp->cached_position.f4 = 0.0f;
    fp->answer_flag = 0u;
    for (u32 base = fp; base != fp + 0x20u; base += 0x10u) {
        put(game, base + 0x2184u, 0u);
        put(game, base + 0x2188u, 0u);
        put(game, base + 0x218Cu, 0u);
        put(game, base + 0x2190u, 0u);
    }
    fp->scale_x = 0u;
    fp->scale_z = 0u;
    fp->scale_y = 0u;

    return 3u;
}

// Zeroes the three words at a1.
GT_FUNCTION(0x089293E4u, func_089293E4, Void, (Game &game, Ptr<Object_089293E4>, Ptr<Object_089293E4_1> out)) {
    out->f8 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
}

GT_FUNCTION(0x089293F4u, func_089293F4, Word, (Game &)) {
    return 0u;
}

// Field 0x215Cu of the object at +0x8.
GT_FUNCTION(0x089293FCu, func_089293FC, Word, (Game &game, Ptr<Object_089293E4> self)) {
    const Ptr<Object_0891FC34_3> object = self->lookup_object;
    return object->cached_result;
}

GT_FUNCTION(0x08929408u, func_08929408, Float, (Game &game, Ptr<Object_089293E4> self)) {
    return get_angle_in_radians(game, self->lookup_object);
}

GT_FUNCTION(0x08929410u, func_08929410, Float, (Game &)) {
    return std::bit_cast<float>(0x3FE38E39u);
}

// Clears the two words of the second argument.
GT_FUNCTION(0x08929424u, func_08929424, Void, (Game &game, Ptr<Object_089293E4>, Ptr<Object_08929424_1> object)) {
    object->f4 = 0x0u;
    object->f0 = 0x0u;
}

GT_FUNCTION(0x08929430u, func_08929430, Float, (Game &game, Ptr<Object_089293E4> self)) {
    return get_divided_record_value(game, self->lookup_object);
}

GT_FUNCTION(0x08929438u, func_08929438, Float, (Game &game, Ptr<Object_089293E4> self)) {
    return get_reciprocal_record_value(game, self->lookup_object);
}

GT_FUNCTION(0x08929440u, func_08929440, Float, (Game &)) {
    return std::bit_cast<float>(0x3CBF258Cu);
}

GT_FUNCTION(0x08929454u, func_08929454, Float, (Game &game, Ptr<Object_089293E4> self)) {
    return get_record_float(game, self->lookup_object);
}

GT_FUNCTION(0x0892945Cu, func_0892945C, Float, (Game &game, Ptr<Object_089293E4> self)) {
    return get_next_record_float(game, self->lookup_object);
}

GT_FUNCTION(0x08929464u, func_08929464, Float, (Game &game, Ptr<Object_089293E4> self)) {
    return get_object_reach_distance(game, self->lookup_object);
}

GT_FUNCTION(0x0892946Cu, Class_08CC6200_get_button_mask, Word, (Game &game, Ptr<Object_089293E4> self)) {
    // Merges a flag word from the object's source with two device checks into one button-like mask.
    GT_FRAME(0x10u);
    const u32 flags = get_masked_flags(game, self->lookup_object);
    const Ptr<Object_0891FC34_3> device = self->lookup_object;
    const u32 high = (flags & 0x400u) != 0u ? 0x1000u : 0u;
    const u32 enabled = device->enabled;
    const u32 low = flags & 0x3FFu;
    const u32 extra = flags & 0x800u;
    const u32 extra_bit = extra != 0u ? 0x2000u : 0u;
    const u32 mask = (enabled != 0u ? 0x800u : 0u) | extra_bit | high | low;
    const u32 blocked = forward_to_object_method(game, device);
    const u32 ready = blocked != 0u ? 0u : 0x400u;
    const u32 top = (flags & 0x1000u) != 0u ? 0x4000u : 0u;
    return top | ready | mask;
}

// Class_08CC6200_get_looked_up_index(this): the answer of query_looked_up_object(this[2]) is a small index; the jump table at 0x08C8A890 (read from the ELF) maps 0..5 to 0..5, anything
// else answers 0. v0 = the answer, v1 = the index.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an index of 6 or more (the `beqz` lands on the epilogue with v0 = 0 from its delay slot).
GT_FUNCTION(0x089294F8u, Class_08CC6200_get_looked_up_index, Word, (Game &game, Ptr<Object_089293E4> self)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        result = query_looked_up_object(game, self->lookup_object);
    }
    return result < 6u ? result : 0u;
}

GT_FUNCTION(0x0892956Cu, func_0892956C, Word, (Game &game, Ptr<Object_089293E4> self)) {
    return func_089275A8(game, self->lookup_object);
}

GT_FUNCTION(0x08929574u, Class_08CC6200_get_scale_vector, Void, (Game &game, Ptr<Object_089293E4> self, Ptr<Object_08929574_1> output)) {
    // Copies the object's scale to a vector: the uniform one when positive, else the three components.
    GT_FRAME(0x10);
    const Ptr<Object_08929574_found> found = func_089277B4(game, self->lookup_object);
    const float uniform = found->uniform_scale;
    if (0.0f < uniform) {
        output->f0 = uniform;
        output->scale_z = uniform;
        output->scale_y = uniform;
    } else {
        Ptr<Object_0891FC34_3> source = self->lookup_object;
        bits(output->f0) = source->scale_x;
        source = self->lookup_object;
        bits(output->scale_y) = source->scale_y;
        source = self->lookup_object;
        bits(output->scale_z) = source->scale_z;
    }
}

GT_FUNCTION(0x089295F0u, func_089295F0, Word, (Game &)) {
    return 0u;
}

// func_0887C9D0 with other constants:
GT_FUNCTION(0x089295F8u, func_089295F8, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08929608u, func_08929608, Word, (Game &, Ptr<Object_089293E4> self)) {
    return self + 12u;
}

GT_FUNCTION(0x08929610u, func_08929610, Void, (Game &game, Ptr<Object_089293E4> self, Ptr<Object_08917E30_2> source)) {
    set_scale(game, self->lookup_object, source);
}

GT_FUNCTION(0x08929618u, func_08929618, Void, (Game &)) {
}

GT_FUNCTION(0x08929620u, func_08929620, Word, (Game &game, Ptr<Object_08929620> self)) {
    const Ptr<Object_08929620_inner> inner = self->inner;
    return inner->f2114;
}

// Whether both bits 0x18 of the flags are set.
GT_FUNCTION(0x0892962Cu, func_0892962C, Word, (Game &game, Ptr<Object_08929620> self)) {
    const Ptr<Object_08929620_inner> object = self->inner;
    return (object->flags & 0x18u) == 0x18u ? 1u : 0u;
}

// Field 0x2130u of the object at +0x4.
GT_FUNCTION(0x08929644u, func_08929644, Word, (Game &game, Ptr<Object_08929620> self)) {
    const Ptr<Object_08929620_inner> object = self->inner;
    return object->f2130;
}

// Field 0x2134u of the object at +0x4.
GT_FUNCTION(0x08929650u, func_08929650, Word, (Game &game, Ptr<Object_08929620> self)) {
    const Ptr<Object_08929620_inner> object = self->inner;
    return object->flags;
}

// func_088A02E4 with other constants:
GT_FUNCTION(0x0892965Cu, func_0892965C, Word, (Game &game, Ptr<Object_08929620> self)) {
    const Ptr<Object_08929620_inner> object = self->inner;
    const u32 flags = object->flags;
    return (flags >> 1u) & 0x1u;
}

// Tests the two mode bits.
GT_FUNCTION(0x0892966Cu, func_0892966C, Word, (Game &game, Ptr<Object_08929620> self)) {
    const Ptr<Object_08929620_inner> owner = self->inner;
    return (owner->flags & 0x18u) == 0x8u ? 1u : 0u;
}

// Tests the two mode bits.
GT_FUNCTION(0x08929684u, func_08929684, Word, (Game &game, Ptr<Object_08929620> self)) {
    const Ptr<Object_08929620_inner> owner = self->inner;
    return (owner->flags & 0x18u) == 0x10u ? 1u : 0u;
}

GT_FUNCTION(0x0892969Cu, Class_08CC6200_get_first_record_float, Float, (Game &game, Ptr<Object_089293E4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892969C_record> record = func_089277B4(game, self->lookup_object);
    return record->first_record_value;
}

// Class_08CC6200_get_second_record_float / Class_08CC6200_get_first_record_float(this) -> the float at +0x88 / +0x84 of func_089277B4(this->ptr8).
GT_FUNCTION(0x089296BCu, Class_08CC6200_get_second_record_float, Float, (Game &game, Ptr<Object_089293E4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089296BC_record> record = func_089277B4(game, self->lookup_object);
    return record->second_record_value;
}

// Class_08CC6200_get_record_flags(this) -> flags of the record func_089277B4 gives for +0x8: its +0xAC bits 14 (1), 13 (4),
// 8 (8), 9 (16) and 10 (32), and 2 unless its float +0xA4 is above 0.
GT_FUNCTION(0x089296DCu, Class_08CC6200_get_record_flags, Word, (Game &game, Ptr<Object_089293E4> self)) {
    GT_FRAME(0x10u);
    const u32 bits = Ptr<Object_089296DC_given>(func_089277B4(game, self->lookup_object))->fAC;
    u32 flags = (bits >> 14) & 1u;
    if ((bits & 0x2000u) != 0u) flags |= 4u;
    if ((bits & 0x100u) != 0u) flags |= 8u;
    if ((bits & 0x200u) != 0u) flags |= 16u;
    if ((bits & 0x400u) != 0u) flags |= 32u;
    const Ptr<Object_089296DC_record> record = func_089277B4(game, self->lookup_object);
    if (!(0.0f < record->fA4)) flags |= 2u;
    return flags;
}

// Class_08CC6200_get_current_rotation(this, float out[4]): get_current_matrix(+0x8, &a), set_from_rotation_matrix(&b, &a), out = b.
GT_FUNCTION(0x08929774u, Class_08CC6200_get_current_rotation, Void, (Game &game, Ptr<Object_089293E4> self, Ptr<u32> out)) {
    const Ptr<Object_0891FC34_3> object = self->lookup_object;
    GT_FRAME(0x60u);
    (void)get_current_matrix(game, object, frame.at(0x10u));
    set_from_rotation_matrix(game, frame.at(0u), frame.at(0x10u));
    for (u32 i = 0; i < 4u; ++i) out[i] = word(game, frame.at(4u * i));
}

// Class_08CC6200_get_record_vector(this, vec3 *out): *out = the vector at +0x70 of func_089277B4(this->ptr8).
GT_FUNCTION(0x089297D8u, Class_08CC6200_get_record_vector, Void, (Game &game, Ptr<Object_089293E4> self, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    const Ptr<u32> v = address_of(Ptr<Object_089297D8_given>(func_089277B4(game, self->lookup_object))->f70);
    for (u32 k = 0u; k < 3u; ++k) out[k] = v[k];
}

GT_FUNCTION(0x0892981Cu, Class_08CC6200_copy_position, Word, (Game &game, Ptr<Object_089293E4> self, Ptr<Vector3> destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08917F78, local_0, 0u);
    const Ptr<Object_08917F78> result = get_three_floats(game, &local_0, pointer_cast<Object_08928194_1>(self->lookup_object));
    const float y_value = float_of(local_0.y);
    const float z_value = float_of(local_0.z);
    const float x_value = float_of(local_0.x);
    destination->y = y_value;
    destination->x = x_value;
    destination->z = z_value;
    return result;
}

// Class_08CC6200_get_current_vector(this, vec3 *out): *out = get_current_vector(this->ptr8) (through a stack copy).
GT_FUNCTION(0x08929864u, Class_08CC6200_get_current_vector, Void, (Game &game, Ptr<Object_089293E4> self, Ptr<Object_08929864_1> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08926AB8_1, tmp, 0u);
    (void)get_current_vector(game, self->lookup_object, &tmp);
    const u32 x = tmp.x;
    const u32 y = tmp.y;
    const u32 z = tmp.z;
    out->y = y;
    out->f0 = x;
    out->z = z;
}

GT_FUNCTION(0x089298C0u, func_089298C0, Void, (Game &game, Ptr<Object_089298A8> pair)) {
    func_089298A8(game, pair);
}

// reset_input_and_fields with other constants:
GT_FUNCTION(0x089298C8u, reset_input_state_and_fields, Void, (Game &game, Ptr<Object_089298C8> self)) {
    {
        GT_FRAME(0x10u);
        self->f20 = 0u;
        self->f24 = 0u;
        self->f28 = 0u;
        func_089298C0(game, address_of(self->f2C));
        self->f34 = 0u;
        self->f38 = 0u;
        clear_input_state(game, pointer_cast<Object_0892B440>(self));
    }
    func_089298A8(game, address_of(self->f2C));
}

GT_FUNCTION(0x0892991Cu, reset_input_and_fields, Void, (Game &game, Ptr<Object_0892991C> self)) {
    {
        GT_FRAME(0x10u);
        self->f20 = 0u;
        self->held = 0u;
        self->f28 = 0u;
        func_089298C0(game, address_of(self->f2C));
        self->count = 0u;
        self->tail_second = 0u;
        clear_input_state(game, pointer_cast<Object_0892B440>(self));
    }
    func_089298A8(game, address_of(self->f2C));
}

GT_FUNCTION(0x08929970u, func_08929970, Void, (Game &)) {
}

GT_FUNCTION(0x08929978u, func_08929978, Void, (Game &)) {
}

GT_FUNCTION(0x089299C0u, func_089299C0, Void, (Game &game, u32 pair)) {
    func_089298A8(game, pair);
}

GT_FUNCTION(0x089299C8u, func_089299C8, Float, (Game &game, Ptr<float> self)) {
    return *self;
}

GT_FUNCTION(0x089299D0u, func_089299D0, Float, (Game &game, Ptr<Object_089299D0> self)) {
    return self->f4;
}

// 0x089299D8: 0x08929DD0(a0) then the vtable 0x08CC62D0 at +0.
GT_FUNCTION(0x089299D8u, Class_08CC62D0_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08929DD0(game, self);
    *self = methods_08CC62D0;
    return methods_08CC62D0;
}

GT_FUNCTION(0x08929A08u, Class_08CC62D0_construct_2, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08929DD0(game, self);
    *self = methods_08CC62D0;
}

GT_FUNCTION(0x08929A38u, func_08929A38, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC62D0;
    return func_08929DE0(game, self);
}

GT_FUNCTION(0x08929A48u, Class_08CC62D0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC62D0;
    return func_08929DE0(game, self);
}

GT_FUNCTION(0x08929A58u, Class_08CC62D0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC62D0;
    {
        GT_FRAME(0x10u);
        func_08929DE0(game, self);
    }
    operator_delete(game, self);
}

// func_08B79788 with other constants:
GT_FUNCTION(0x08929A8Cu, func_08929A8C, Word, (Game &)) {
    return &g_shared_vector_object;
}

GT_FUNCTION(0x08929A98u, func_08929A98, Word, (Game &)) {
    return 1u;
}

// Address of a static object when the second argument is 0, else null.
GT_FUNCTION(0x08929AA0u, func_08929AA0, Word, (Game &, Ptr<u32>, u32 disabled)) {
    return disabled != 0u ? 0u : (&g_08CF28DC).address;
}

// func_08929AA0 with other constants:
GT_FUNCTION(0x08929AB8u, func_08929AB8, Word, (Game &, Ptr<u32>, u32 disabled)) {
    return disabled != 0u ? 0u : (&g_08CF28DC).address;
}

GT_FUNCTION(0x08929AD0u, func_08929AD0, Word, (Game &)) {
    return table_08CF28D8;
}

// --- 0x08929ADC (348 bytes): the one-time registration (a0 = 1) or release (a0 = 0) of the shared objects at
// 0x08CF28D0..0x08CF28F0, gated on a1 = 0xFFFF; a0 and a1 are plain enums, everything it touches is a global.
GT_FUNCTION(0x08929ADCu, init_or_release_shared_objects, Void, (Game &game, u32 mode, u32 selector)) {
    GT_FRAME(0x30u);
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            return;
        }
        func_0892A794(game, pointer_cast<Object_0892A698>(&g_shared_vector_object), data_08C8A8A8);
        func_0892A794(game, pointer_cast<Object_0892A698>(&g_08CF28E4), data_08C8A8A8);
        func_08929C8C(game, pointer_cast<Object_08929C50>(&g_08CF28DC), pointer_cast<Object_08929C78_1>(&g_08CF28E4));
        Class_08CC62D0_construct_2(game, table_08CF28D8);
        func_08929EF8(game, &g_08CF28D0, text_08CA1AAC, table_08CF28D8);
        const u32 previous = g_shared_object_list;
        g_shared_object_list = &g_shared_object_list_previous;
        g_shared_object_list_previous = previous;
        g_shared_object_link = &g_08CF28D0;
          // the `lui v0, 1` the asm leaves v0 with on this exit
        return;
    }
    if (mode != 0u) {
        return;
    }
    if (selector != 0xFFFFu) {
        return;
    }
    func_08929F0C(game);
    Class_08CC62D0_destroy(game, table_08CF28D8);
    call_pointer(game, word(game, g_08CF28DC), {&g_08CF28DC});
    destroy_vector_range(game, g_08CF28E4, word(game, &g_shared_vector_object - 8u));
    if (g_08CF28E4 != 0u) gt_libc_free(game, g_08CF28E4);
    destroy_vector_range(game, g_shared_vector_object, g_shared_vector_end);
    const u32 block = g_shared_vector_object;
    if (block != 0u) gt_libc_free(game, block);
}

GT_FUNCTION(0x08929C50u, func_08929C50, Word, (Game &game, Ptr<Object_08929C50> self)) {
    self->method_table = pointer_cast<Object_08929C50_0>(methods_08CC62F8);
    self->registry = 0u;
    return methods_08CC62F8;
}

GT_FUNCTION(0x08929C64u, func_08929C64, Void, (Game &game, Ptr<Object_08929C50> self)) {
    self->method_table = pointer_cast<Object_08929C50_0>(methods_08CC62F8);
    self->registry = 0u;
}

GT_FUNCTION(0x08929C78u, func_08929C78, Word, (Game &game, Ptr<Object_08929C50> self, Ptr<Object_08929C78_1> value)) {
    self->registry = value;
    self->method_table = pointer_cast<Object_08929C50_0>(methods_08CC62F8);
    return methods_08CC62F8;
}

GT_FUNCTION(0x08929C8Cu, func_08929C8C, Void, (Game &game, Ptr<Object_08929C50> self, Ptr<Object_08929C78_1> value)) {
    self->registry = value;
    self->method_table = pointer_cast<Object_08929C50_0>(methods_08CC62F8);
}

GT_FUNCTION(0x08929CA0u, func_08929CA0, Word, (Game &game, Ptr<Object_08929C50> self)) {
    self->method_table = pointer_cast<Object_08929C50_0>(methods_08CC62F8);
    return methods_08CC62F8;
}

GT_FUNCTION(0x08929CB0u, Class_08CC62F8_destroy, Word, (Game &game, Ptr<Object_08929C50> self)) {
    self->method_table = pointer_cast<Object_08929C50_0>(methods_08CC62F8);
    return methods_08CC62F8;
}

GT_FUNCTION(0x08929CC0u, Class_08CC62F8_destroy_and_free, Void, (Game &game, Ptr<Object_08929C50> self)) {
    self->method_table = pointer_cast<Object_08929C50_0>(methods_08CC62F8);
    operator_delete(game, self);
}

GT_FUNCTION(0x08929CD0u, Class_08CC62F8_init_record_and_notify, Word, (Game &game, Ptr<Object_08929C50> self, u32 name, u32 source, Ptr<Object_08929CD0_3> record)) {
    // Initialises the record in a3, registers it and tells the listener; returns the record.
    GT_FRAME(0x20u);
    clear_input_record(game, pointer_cast<Object_0892991C>(record));
    const Ptr<Object_08929C78_1> registry = self->registry;
    if (registry != 0u) {
        const u32 text = func_08B21894(game, source);
        const u32 hash = get_bit_set_word(game, text, 0u);
        record->hash_flags = (hash & 0x1FFu) | record->hash_flags;
        const Ptr<Object_0892A1A0_result> found = find_registry_entry_by_key(game, registry, name);
        if (found != 0u) call_pointer(game, self->method_table->fC, {self, found + 4u, source, record});
    }
    return record;
}

GT_FUNCTION(0x08929D88u, func_08929D88, Void, (Game &game, Ptr<u32> table_class_methods)) {
    *table_class_methods = methods_08CC6318;
}

GT_FUNCTION(0x08929DD0u, func_08929DD0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC6318;
}

GT_FUNCTION(0x08929DE0u, func_08929DE0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC6318;
    return methods_08CC6318;
}

GT_FUNCTION(0x08929DF0u, Class_08CC6318_destroy, Word, (Game &game, Ptr<u32> table_class_methods)) {
    *table_class_methods = methods_08CC6318;
    return methods_08CC6318;
}

GT_FUNCTION(0x08929E00u, Class_08CC6318_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC6318;
    operator_delete(game, self);
}

GT_FUNCTION(0x08929E10u, func_08929E10, Word, (Game &)) {
    return &g_static_global_object;
}

GT_FUNCTION(0x08929E1Cu, func_08929E1C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08929E24u, func_08929E24, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08929E2Cu, func_08929E2C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08929E34u, func_08929E34, Word, (Game &)) {
    return &g_static_class_instance;
}

GT_FUNCTION(0x08929E40u, func_08929E40, Word, (Game &)) {
    return &g_static_class_instance;
}

// The vtable slot 0x10 / 0x18 pair: when slot 0x10 answers non-zero that answer is the result; else the object is
// handed on to slot 0x18 (a tail call through the vtable, read after the first call).
GT_FUNCTION(0x08929E4Cu, call_primary_or_fallback, Word, (Game &game, Ptr<Object_08929E4C> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = call_pointer(game, self->method_table->f10, {self}).v0;
    }
    if (result != 0u) {
        low_word_before(game, result); return result;
    }
    return call_pointer(game, self->method_table->f18, {self}).v0;
}

// Same as above with slots 0x14 / 0x1C.
GT_FUNCTION(0x08929E9Cu, call_alternate_or_fallback, Word, (Game &game, Ptr<Object_08929E9C> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = call_pointer(game, self->method_table->f14, {self}).v0;
    }
    if (result != 0u) {
        low_word_before(game, result); return result;
    }
    return call_pointer(game, self->method_table->f1C, {self}).v0;
}

GT_FUNCTION(0x08929EECu, func_08929EEC, Void, (Game &game, Ptr<Object_08929EEC> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x08929EF8u, func_08929EF8, Void, (Game &game, Ptr<Object_08929EF8> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x08929F04u, func_08929F04, Void, (Game &)) {
}

GT_FUNCTION(0x08929F0Cu, func_08929F0C, Void, (Game &)) {
}

// find_value_or_default(...) -> find_value_by_name_or_single(...), or the default at 0x08CF290C when it returns null.
GT_FUNCTION(0x0892A07Cu, find_value_or_default, Word, (Game &game, Ptr<u8> name)) {
    constexpr u32 kFallback290C = table_class_methods;
    GT_FRAME(0x10u);
    const u32 found = find_value_by_name_or_single(game, name);
    return found != 0u ? found : kFallback290C;
}

// find_owner_descriptor_entry with other constants:
GT_FUNCTION(0x0892A0A4u, find_entry_by_key, Word, (Game &game, Ptr<Object_0892A0A4> self, u32 key)) {
    const u32 end = self->end;
    Ptr<Object_0892A0A4_result> found = 0u;
    for (Ptr<Object_0892A0A4_result> entry = self->begin; entry != end; ++entry)
        if (entry->key == key) {
            found = entry;
            break;
        }
    return found;
}

// find_registry_entry_by_key with other constants:
GT_FUNCTION(0x0892A0F8u, find_entry_by_first_word, Word, (Game &game, Ptr<Object_0892A0F8> self, u32 key)) {
    const u32 end = self->end;
    Ptr<Object_0892A0F8_result> found = 0u;
    for (Ptr<Object_0892A0F8_result> entry = self->begin; entry != end; ++entry)
        if (entry->key == key) {
            found = entry;
            break;
        }
    return found;
}

GT_FUNCTION(0x0892A14Cu, find_owner_descriptor_entry, Word, (Game &game, Ptr<Object_0892A14C> owner, u32 key)) {
    const u32 end = owner->f4;
    Ptr<Object_0892A14C_result> found = 0u;
    for (Ptr<Object_0892A14C_result> entry = owner->begin; entry != end; ++entry)
        if (entry->key == key) {
            found = entry;
            break;
        }
    return found;
}

GT_FUNCTION(0x0892A1A0u, find_registry_entry_by_key, Word, (Game &game, Ptr<Object_08929C78_1> registry, u32 key)) {
    const u32 end = registry->f4;
    Ptr<Object_0892A1A0_result> found = 0u;
    for (Ptr<Object_0892A1A0_result> entry = registry->begin; entry != end; ++entry)
        if (entry->key == key) {
            found = entry;
            break;
        }
    return found;
}

// func_0892A794 with other constants:
GT_FUNCTION(0x0892A2B0u, func_0892A2B0, Word, (Game &game, Ptr<Object_0892A2B0> self, u32 range)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    return copy_range_byte_pairs(game, pointer_cast<Object_0892A1F4>(self), range);
}

// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// 0x0892A2C0 (a0 = a byte vector {begin, end}, a1 = a {count, source} pair): makes room for `count` two-byte records
// through 0x08BDDBA0 (append at begin + 2*count) when the vector has that many, else through 0x08BDE864 (grow by
// count - room, with a zero pair on the stack), then copies `count` two-byte records from the source to the vector's
// new begin. v0 = 0.
GT_FUNCTION(0x0892A2C0u, assign_byte_pairs, Word, (Game &game, Ptr<Object_0892A2C0> self, Ptr<Object_0892A2C0_1> pair_value)) {
    const u32 begin = self->begin;
    const Ptr<Object_08BDDBA0_2> end = self->end;
    const u32 count = pair_value->count;
    const u32 room = static_cast<u32>(static_cast<s32>((end - begin)) >> 1);  // the record count the vector holds: (end - begin) >> 1
    GT_FRAME(0x20u);
    put16(game, frame.at(0u), 0u);  // the filler record pair_value, stored in the `beqz` delay slot on both paths
    if (count < room) {
        copy_pairs_and_trim_3(game, self, begin + count * 2u, end);
    } else {
        insert_byte_pair_copies_2(game, self, end, count - room, frame.at(0u));
    }
    if (pair_value->count != 0u) {
        u32 position = 0u;
        u32 written = 0u;
        do {
            written += 1u;
            const Ptr<Object_0892A2C0_from> from = pair_value->f4 + position;
            const Ptr<Object_0892A2C0_to> to = self->begin + position;
            to->f0 = from->f0;
            to->f1 = from->f1;
            position += 2u;
        } while (written < pair_value->count);
    }
    return 0u;
}

// 0x0892A37C (a0 = target, a1 = source): *a0 = word(a1); 0x0892A1F4(a0 + 4, word(a1 + 4)); the word(a1 + 8) is read
// after that call and handed to the tail call 0x0892A2C0(a0 + 0x10, it).
GT_FUNCTION(0x0892A37Cu, assign_record_fields, Void, (Game &game, Ptr<Object_0892A37C> self, Ptr<Object_0892A37C_1> source)) {
    self->f0 = source->f0;
    {
        GT_FRAME(0x10u);
        copy_range_byte_pairs(game, address_of(self->byte_range), source->f4);
    }
    assign_byte_pairs(game, address_of(self->byte_pairs), source->f8);
}

GT_FUNCTION(0x0892A3C4u, func_0892A3C4, Word, (Game &game, Ptr<Object_0892A3C4> self, u32 pair_value)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    return assign_byte_pairs(game, pointer_cast<Object_0892A2C0>(self), pair_value);
}

GT_FUNCTION(0x0892A3D4u, func_0892A3D4, Void, (Game &game, Ptr<Object_0892A3D4> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x0892A3E4u, func_0892A3E4, Void, (Game &game, Ptr<Object_0892A3E4> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x0892A3F4u, func_0892A3F4, Word, (Game &game, Ptr<Object_0892A3F4> self, u32 pair_value)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    return assign_byte_pairs(game, pointer_cast<Object_0892A2C0>(self), pair_value);
}

GT_FUNCTION(0x0892A404u, func_0892A404, Void, (Game &game, Ptr<Object_0892A404> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x0892A414u, func_0892A414, Void, (Game &game, Ptr<Object_0892A414> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

// 0x0892A58C (a0 = a destination record, a1 = a source record): the halfword at a1 + 0 goes to a0 + 0, then
// 0x0892A454(a0 + 4, *(a1 + 4)); v0 is the original a0 and v1 the halfword.
GT_FUNCTION(0x0892A58Cu, func_0892A58C, Word, (Game &game, Ptr<Object_0892A58C> destination, Ptr<Object_0892A58C_1> source)) {
    const u32 half = source->f0;
    destination->f0 = static_cast<u16>(half);
    return resize_and_assign_elements(game, address_of(destination->records), source->f4);
}

GT_FUNCTION(0x0892A5A4u, func_0892A5A4, Word, (Game &game, Ptr<Object_0892A5A4> vector, u32 record)) {
    vector->f8 = 0u;
    vector->f0 = 0u;
    vector->f4 = 0u;
    return resize_and_assign_elements(game, pointer_cast<Object_0892A454>(vector), record);
}

GT_FUNCTION(0x0892A5E4u, func_0892A5E4, Word, (Game &game, Ptr<Object_0892A5E4> self, u32 range)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    return copy_range_byte_pairs(game, pointer_cast<Object_0892A1F4>(self), range);
}

GT_FUNCTION(0x0892A5F4u, func_0892A5F4, Void, (Game &game, Ptr<Object_0892A5F4> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x0892A604u, func_0892A604, Void, (Game &game, Ptr<Object_0892A454> self)) {
    self->capacity = 0u;
    self->begin = 0u;
    self->end = 0u;
}

GT_FUNCTION(0x0892A68Cu, func_0892A68C, Void, (Game &game, Ptr<Object_0892A68C> first)) {
    (void)first;
    first->f0 = 0u;
    func_0892A604(game, address_of(first->f4));
}

// 0892A698: sets up a range of 16-byte elements from a list header and calls the element helpers.
GT_FUNCTION(0x0892A698u, resize_and_set_elements, Word, (Game &game, Ptr<Object_0892A698> self, Ptr<Object_0892A698_1> list)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_0892A68C> fill_element = sp + 4u;
    const u32 want = list->wanted_count;
    func_0892A68C(game, fill_element);
    const Ptr<Object_0892A58C> begin = self->begin;
    const Ptr<Object_08BDD878_1> end = self->end;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    if (want < count) {
        erase_16byte_record_range(game, self, begin + (want << 4), end);
    } else {
        insert_record_copies_2(game, self, end, want - count, fill_element);
    }
    destroy_records(game, word(game, sp + 8u), word(game, sp + 0xCu));
    const u32 p8 = word(game, sp + 8u);
    if (p8 != 0u) gt_libc_free(game, p8);
    const u32 n = list->wanted_count;
    if (n != 0u) {
        u32 i = 0u;
        do {
            const Ptr<u32> base = list->base;
            const Ptr<Object_0892A58C> a2v = self->begin;
            const u32 a1v = base[i];
            func_0892A58C(game, a2v + (i << 4), a1v);
            ++i;
        } while (i < list->wanted_count);
    }
    return 0u;
}

GT_FUNCTION(0x0892A794u, func_0892A794, Void, (Game &game, Ptr<Object_0892A698> self, u32 list)) {
    self->capacity = 0u;
    self->begin = 0u;
    self->end = 0u;
    resize_and_set_elements(game, self, list);
}

// func_0892A68C with other constants:
GT_FUNCTION(0x0892A7A4u, func_0892A7A4, Void, (Game &game, Ptr<Object_0892A7A4> first)) {
    (void)first;
    first->f0 = 0u;
    func_0892A604(game, address_of(first->f4));
}

GT_FUNCTION(0x0892A7B0u, func_0892A7B0, Word, (Game &game, Ptr<Object_0892A7B0> vector, u32 record)) {
    vector->f8 = 0u;
    vector->f0 = 0u;
    vector->f4 = 0u;
    return resize_and_assign_elements(game, pointer_cast<Object_0892A454>(vector), record);
}

GT_FUNCTION(0x0892A7C0u, func_0892A7C0, Void, (Game &game, Ptr<Object_0892A7C0> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x0892A7D0u, func_0892A7D0, Void, (Game &game, Ptr<Object_0892A7D0> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x0892A7E0u, func_0892A7E0, Word, (Game &game, Ptr<Object_0892A698> self, u32 list)) {
    self->capacity = 0u;
    self->begin = 0u;
    self->end = 0u;
    return resize_and_set_elements(game, self, list);
}

// Builds a descriptor on the stack and registers it for the object's id; returns the object.
GT_FUNCTION(0x0892A7F0u, Class_08CC62F8_build_record_and_apply_entry, Word, (Game &game, Ptr<Object_08929C50>, Ptr<Object_0892A14C> owner, Ptr<Object_0892A7F0_2> source, Ptr<Object_0892A7F0_3> object)) {
    GT_FRAME(0x200u);
    clear_input_record(game, pointer_cast<Object_0892991C>(object));
    const u32 info = func_08B21894(game, pointer_cast<Object_08B21894>(source));
    const u32 bits = get_bit_set_word(game, info, 0u);
    object->record_bits = (bits & 0x1FFu) | object->record_bits;
    const u32 scratch = frame.at(0xF0u);
    const u32 key = source->key;
    build_packet_from_record(game, scratch, source);
    const u32 descriptor = frame.at(0u);
    Ptr<Object_0892A7F0_from> from = scratch;
    Ptr<Object_0892A7F0_to> to = descriptor;
    const u32 limit = frame.at(0x1D0u);
    do {
        const u32 word0 = from->f0;
        const u32 word1 = from->f4;
        const u32 word2 = from->f8;
        const u32 word3 = from->fC;
        to->f0 = word0;
        to->f4 = word1;
        to->f8 = word2;
        to->fC = word3;
        ++from;
        ++to;
    } while (from != limit);
    const u32 tail0 = from->f0;
    const u32 tail1 = from->f4;
    const u32 tail2 = from->f8;
    to->f0 = tail0;
    to->f8 = tail2;
    to->f4 = tail1;
    put8(game, to + 0xCu, u8_at(game, from + 0xCu));
    func_0892A978(game, descriptor);
    const Ptr<Object_0892A14C_result> entry = find_owner_descriptor_entry(game, owner, key);
    if (entry != 0u) {
        const u32 name = func_08B21C64(game, descriptor);
        apply_changes_from_pairs(game, address_of(entry->change_pairs), name, object);
        apply_table_parameter_commands(game, address_of(entry->parameter_commands), frame.at(4u), object);
    }
    const u32 flags = object->f7;
    if ((flags & 6u) == 6u) object->f7 = static_cast<u8>(flags & ~6u);
    return object;
}

// 0x0892A92C: round the signed value a0 to a multiple of 4 (adding 2 or -2 before the shift) and clamp it to
// [-0x2000, 0x2000].
GT_FUNCTION(0x0892A92Cu, divide_by_four_clamped, Word, (Game &, s32 value)) {
    u32 rounded = static_cast<u32>(static_cast<s32>((static_cast<u32>(value < 0 ? value - 2 : value + 2))) >> 2u);
    if (static_cast<s32>(rounded) < -0x2000) rounded = 0xFFFFE000u;
    if (static_cast<s32>(rounded) >= 0x2000) rounded = 0x2000u;
    return rounded;
}

GT_FUNCTION(0x0892A978u, func_0892A978, Void, (Game &game, u32 descriptor)) {
    func_08B21C64(game, descriptor);
}

// Records a looked-up handle with its kind (kinds 2 and 3 only when the lookup succeeds).
GT_FUNCTION(0x0892A980u, set_handle_with_kind, Void, (Game &game, Ptr<Object_0892A7F0_3> slot, u32 name, u32 kind)) {
    GT_FRAME(0x10u);
    const u32 handle = divide_by_four_clamped(game, name);
    if (kind - 2u < 2u && handle == 0u) {
        return;
    }
    const u32 flags = slot->flags;
    slot->handle = static_cast<u16>(handle);
    slot->kind = static_cast<u8>(kind);
    slot->flags = static_cast<u8>(flags | 1u);
}

GT_FUNCTION(0x0892A9E4u, set_first_capped_value, Void, (Game &game, Ptr<Object_0892A7F0_3> self, u32 size, u32 flags)) {
    GT_FRAME(0x10u);
    const u32 handle = get_capped_eighth_count(game, size);
    if (handle != 0u) {
        self->first_capped_handle = handle;
        const u32 value = ((self->flags | 2u) & ~0x60u) | flags;
        self->flags = value;
    }
}

GT_FUNCTION(0x0892AA38u, set_second_capped_value, Void, (Game &game, Ptr<Object_0892A7F0_3> parameters, u32 size)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0892A7F0_3> self = parameters;
        const u32 half = get_capped_eighth_count(game, size);
        if (half != 0u) {
            const u32 flags = self->flags | 0x4u;
            self->second_capped_half = half;
            self->flags = flags;
        }
    }
}

GT_FUNCTION(0x0892AA78u, set_fifth_capped_value, Void, (Game &game, Ptr<Object_0892A7F0_3> self, u32 size, u32 force_word)) {
    GT_FRAME(0x10u);
    const u32 force = force_word & 0xFFu;
    const u32 handle = get_capped_eighth_count(game, size);
    if (force != 0u || handle != 0u) {
        self->fifth_capped_handle = handle;
        const u32 value = self->parameter_flags | 1u;
        self->parameter_flags = value;
    }
}

GT_FUNCTION(0x0892AACCu, set_fourth_capped_value, Void, (Game &game, Ptr<Object_0892A7F0_3> parameters, u32 size)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0892A7F0_3> self = parameters;
        const u32 half = get_capped_eighth_count(game, size);
        if (half != 0u) {
            const u32 flags = self->flags | 0x10u;
            self->fourth_capped_half = half;
            self->flags = flags;
        }
    }
}

GT_FUNCTION(0x0892AB0Cu, set_third_capped_value, Void, (Game &game, Ptr<Object_0892A7F0_3> parameters, u32 size)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0892A7F0_3> self = parameters;
        const u32 half = get_capped_eighth_count(game, size);
        if (half != 0u) {
            const u32 flags = self->flags | 0x8u;
            self->third_capped_half = half;
            self->flags = flags;
        }
    }
}

GT_FUNCTION(0x0892AB4Cu, func_0892AB4C, Void, (Game &game, Ptr<Object_0892A7F0_3> parameters, u32 value)) {
    const u32 answer = parameters->parameter_flags;
    parameters->f6 = value;
    const u32 answer_2 = answer | 2u;
    parameters->parameter_flags = answer_2;
}

// Stores the second byte of the value at +0x12.
GT_FUNCTION(0x0892AB60u, func_0892AB60, Void, (Game &game, Ptr<Object_0892A7F0_3> parameters, u32 amount)) {
    const s32 high = static_cast<s32>(amount) >> 8;
    parameters->f12 = static_cast<u8>(high);
}

// func_0892AB60 with other constants:
GT_FUNCTION(0x0892AB6Cu, func_0892AB6C, Void, (Game &game, Ptr<Object_0892A7F0_3> parameters, u32 amount)) {
    const s32 high = static_cast<s32>(amount) >> 8;
    parameters->f13 = static_cast<u8>(high);
}

// 0x0892B180: walks the 16-bit records between the two words of `list` (+0 cursor, +4 end): each record's two bytes feed two
// calls; returns the end word.
GT_FUNCTION(0x0892B180u, apply_parameter_commands, Word, (Game &game, Ptr<Object_0892AE14_1> table, Ptr<Object_0892B0A0> list, Ptr<Object_0892B180_2> owner, Ptr<Object_0892A7F0_3> parameters)) {
    GT_FRAME(0x20u);
    const u32 source = func_08B21894(game, pointer_cast<Object_08B21894>(owner));
    const u32 flags_word = collect_bit_flags(game, list, source);
    Ptr<Object_0892B0A0_cursor> cursor = list->begin;
    if (cursor != list->end) {
        do {
            const u32 second_byte = cursor->f1;
            const u32 command = cursor->command;
            const u32 amount = get_signed_entry(game, address_of(owner->signed_entries), second_byte);
            apply_parameter_command(game, flags_word, table, parameters, command, amount, 0u);
            ++cursor;
        } while (list->end != cursor);
    }
    return list->end;
}

// 0x0892B268 (a0 = vector of byte pairs (begin, end), a1, a2 = parameters): stores 0.1f at (a2 + 0x2C) + 4; when a pair of type 0x10
// has a later pair with the same value class (0x0892B240) and a non-zero type, stores 0.5f there instead; then calls
// 0x0892AE14 once per pair with a block of (2, 0x20) on the frame, the pair's index (0x08B21590) looking up a halfword in one of two
// tables (type 1 reads the signed table negated, unless the halfword at a2 + 4 is set, which skips the call).
// v0 = a2 + 0x2C for an empty vector, else the end word read last.
GT_FUNCTION(0x0892B268u, apply_table_parameter_commands, Void, (Game &game, Ptr<Object_0892B268> self, u32 source, Ptr<Object_0892A7F0_3> parameters)) {
    u32 answer_2 = 0u;
    GT_FRAME(0x50u);
    const Ptr<Object_0892B268_extra> extra = address_of(parameters->extra);
    put(game, frame.at(0x10u), extra);
    put(game, frame.at(0x14u), source);
    extra->f4 = 0x3DCCCCCDu;
    Ptr<Object_0892B268_begin> begin = self->begin;
    u32 end = self->f4;
    if (begin != end) {
        bool found = false;
        Ptr<Object_0892B268_begin> outer = begin;
        do {
            if (outer->f0 == 0x10u) {
                const u32 kind = outer->f1;
                const s32 class_of_kind = static_cast<s32>(classify_value_range(game, kind));
                if (class_of_kind >= 0) {
                    Ptr<Object_0892B268_begin> inner = begin;
                    do {
                        const u32 other_kind = inner->f1;
                        const u32 flag = inner->f0;
                        ++inner;
                        if (kind != other_kind) {
                            const s32 other_class = static_cast<s32>(classify_value_range(game, other_kind));
                            if (class_of_kind == other_class && flag != 0u) {
                                const Ptr<Object_0892B268_answer> answer = word(game, frame.at(0x10u));   // re-read: a callee may have changed the slot
                                answer->f4 = 0x3F000000u;
                                begin = self->begin;
                                end = self->f4;
                                found = true;
                                break;
                            }
                        }
                    } while (inner != end);
                    if (found) break;
                }
            }
            ++outer;
        } while (outer != end);
    }
    if (begin == end) return;
    Ptr<Object_0892B268_begin> cursor = begin;
    do {
        put(game, frame.at(0u), 2u);
        put(game, frame.at(4u), 0x20u);
        const u32 kind = cursor->f1;
        const u32 type = cursor->f0;
        const u32 index = get_signed_entry(game, word(game, frame.at(0x14u)), kind);
        u32 amount = 0u;
        bool run = true;
        if (type != 1u) {
            amount = table_parameter_command_amounts[index];
        } else if (s16(parameters->handle) != 0) {
            run = false;
        } else {
            amount = 0u - static_cast<u32>(table_parameter_command_negated_amounts[index]);
        }
        if (run) apply_parameter_command(game, 0u, frame.at(0u), parameters, type, amount, 0u);
        ++cursor;
        answer_2 = self->f4;
    } while (cursor != answer_2);
}

GT_FUNCTION(0x0892B410u, func_0892B410, Word, (Game &game, Ptr<Object_0892B410> self, u32 new_value)) {
    const u32 answer = self->f0;
    self->f0 = new_value;
    const u32 answer_2 = ~answer & new_value;
    self->f4 = answer_2;
    return answer_2;
}

GT_FUNCTION(0x0892B428u, func_0892B428, Word, (Game &game, Ptr<Object_0892B428> table, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    return (table->f4 & mask) != 0u ? 1u : 0u;
}

// clear_input_state(state): clears a 32-byte input state (bytes, halves).
GT_FUNCTION(0x0892B440u, clear_input_state, Void, (Game &game, Ptr<Object_0892B440> state)) {
    for (const u32 at : {22u, 0u, 31u, 1u, 2u, 3u}) state->f0[at] = 0u;
    state->f4 = 0u;
    state->f6 = 0u;
    state->f7 = 0u;
    for (u32 at = 8u; at <= 16u; at += 2u) put16(game, state + at, 0u);
    for (u32 at = 18u; at <= 21u; ++at) state->f0[at] = 0u;
    for (u32 at = 23u; at <= 30u; ++at) state->f0[at] = 0u;
}

// copy_input_state(dst, src) -> dst, after copying 32 bytes (words when both are aligned, halfwords else).
GT_FUNCTION(0x0892B4B0u, copy_input_state, Void, (Game &game, u32 dst, u32 src)) {
    if (((src | dst) & 3u) == 0u) {
        for (u32 i = 0; i < 32u; i += 4u) put(game, dst + i, word(game, src + i));
    } else {
        for (u32 i = 0; i < 32u; i += 2u) put16(game, dst + i, u16_at(game, src + i));
    }
}

// is_input_state_equal(a, b) -> whether the 32 bytes at a and b are equal (gt_libc_memcmp(a, b, 32) == 0).
GT_FUNCTION(0x0892B538u, is_input_state_equal, Word, (Game &game, Ptr<Object_08838DA8_1> source, Ptr<Object_08838DA8_1> buffer)) {
    GT_FRAME(0x10u);
    return gt_libc_memcmp(game, source, buffer, 32u) == 0u ? 1u : 0u;
}

// 0x0892B558 (a0 = a record): clears the frame bytes +0x16..+0x1F and +3, has 0x08948B54(sp) fill the frame, then copies the
// eight bytes at sp + 0x16 to the record's +0x16, the frame bytes +0x1E and +0x1F to +0x1E and +0x1F and the frame byte +3 to
// +3; v0 ends at the record + 0x16.
GT_FUNCTION(0x0892B558u, fill_record_bytes, Void, (Game &game, Ptr<Object_0892991C> record, u32 kind, u32 count)) {
    GT_FRAME(0x30u);
    for (u32 offset = 0x16u; offset <= 0x1Fu; ++offset) put8(game, frame.at(offset), 0u);
    put8(game, frame.at(3u), 0u);
    set_two_bytes_and_raise_level(game, frame.at(0u), kind, count);
    const u32 data = frame.at(0x16u);
    const u32 first = u8_at(game, data) | (u8_at(game, data + 1u) << 8) | (u8_at(game, data + 2u) << 16) | (u8_at(game, data + 3u) << 24);
    const u32 second =
        u8_at(game, data + 4u) | (u8_at(game, data + 5u) << 8) | (u8_at(game, data + 6u) << 16) | (u8_at(game, data + 7u) << 24);
    const u32 flag = u8_at(game, frame.at(3u));
    const u32 second_last = u8_at(game, frame.at(0x1Eu));
    const u32 last = u8_at(game, frame.at(0x1Fu));
    record->first_low_byte = first;
    record->first_byte1 = first >> 8;
    record->first_byte2 = first >> 16;
    record->first_high_byte = first >> 24;
    record->second_low_byte = second;
    record->second_byte1 = second >> 8;
    record->second_byte2 = second >> 16;
    record->second_high_byte = second >> 24;
    record->f3 = flag;
    record->last = last;
    record->second_last = second_last;
}

// copy_32_byte_record(source, dest): copies a 32-byte record.
GT_FUNCTION(0x0892B5F4u, copy_32_byte_record, Void, (Game &game, Ptr<u8> source, Ptr<u8> dest)) {
    for (u32 i = 0; i < 32u; ++i) dest[i] = static_cast<u8>(source[i]);
}

// copy_and_unpack_record(dst, src): copies the 12-byte record (bit 0 of the first byte only) and unpacks bits
// 1..5 of its first halfword into byte 12.
GT_FUNCTION(0x0892B6B0u, copy_and_unpack_record, Void, (Game &game, Ptr<Object_0892B6B0> dst, Ptr<Object_088994F8_2> src)) {
    dst->f0 = u8_at(game, src) & 1u;
    dst->f1 = u8_at(game, src + 1u);
    dst->f2 = src->f2;
    dst->f4 = src->f4;
    for (u32 i = 6u; i < 12u; ++i) put8(game, dst + i, u8_at(game, src + i));
    const u32 answer = (u32(src->f0) >> 1) & 0x1Fu;
    dst->fC = static_cast<u8>(answer);
}

GT_FUNCTION(0x0892B714u, func_0892B714, Word, (Game &game, u32 object)) {
    return find_first_nonzero_answer_2(game, object);
}

GT_FUNCTION(0x0892B71Cu, func_0892B71C, Word, (Game &game, u32 object)) {
    return find_first_nonzero_answer_2(game, object);
}

// 0x0892B724: initializes self — stores buffer_start at +8 and +0x10, value at +0xC, and clears +0, +4 and +0x14..+0x17.
GT_FUNCTION(0x0892B724u, initialize_buffer_cursor, Void, (Game &game, Ptr<Object_0892B724> self, u32 buffer_start, u32 value)) {
    self->fC = value;
    self->f10 = buffer_start;
    self->f17 = 0u;
    self->f4 = 0u;
    self->f8 = buffer_start;
    self->f0 = 0u;
    self->f14 = 0u;
    self->f15 = 0u;
    self->f16 = 0u;
}

GT_FUNCTION(0x0892B74Cu, func_0892B74C, Void, (Game &game, Ptr<Object_0892B724> first)) {
    (void)first;
    initialize_buffer_cursor(game, first, 1u, 7u);
}

GT_FUNCTION(0x0892B758u, func_0892B758, Void, (Game &game, Ptr<Object_0892B758> object)) {
    func_0892B74C(game, pointer_cast<Object_0892B724>(object));
}

GT_FUNCTION(0x0892B760u, func_0892B760, Void, (Game &game, u32 object)) {
    func_0892B74C(game, object);
}

GT_FUNCTION(0x0892B768u, func_0892B768, Word, (Game &game, Ptr<Object_0892B758> self)) {
    return self->enabled;
}

GT_FUNCTION(0x0892B770u, func_0892B770, Void, (Game &game, Ptr<Object_0892B770> self, u32 value)) {
    self->f4 = value;
}

GT_FUNCTION(0x0892B7D0u, func_0892B7D0, Void, (Game &game, Ptr<Object_0892B758> self)) {
    const u32 answer = self->enabled ^ 1u;
    self->enabled = answer;
}

GT_FUNCTION(0x0892B7E0u, func_0892B7E0, Word, (Game &game, Ptr<Object_0892B758> self)) {
    return self->current_index;
}

GT_FUNCTION(0x0892B8F0u, func_0892B8F0, Word, (Game &game, u32 self)) {
    const u32 value = u8_at(game, self + data_pending_item_flag_offset);
    return false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
}

GT_FUNCTION(0x0892B904u, func_0892B904, Void, (Game &game, u32 self, u32 byte_value)) {
    put8(game, self + data_pending_item_flag_offset, byte_value);
}

GT_FUNCTION(0x0892B918u, func_0892B918, Word, (Game &game, u32 self)) {
    const u32 value = u8_at(game, self + data_08CDDDA4);
    return true ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
}

GT_FUNCTION(0x0892B92Cu, func_0892B92C, Void, (Game &game, u32 self, u32 byte_value)) {
    put8(game, self + data_08CDDDA4, byte_value);
}

GT_FUNCTION(0x0892B940u, func_0892B940, Word, (Game &game, u32 self)) {
    const u32 value = u8_at(game, self + data_08CDDD9C);
    return false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
}

GT_FUNCTION(0x0892B954u, func_0892B954, Void, (Game &game, u32 self, u32 byte_value)) {
    put8(game, self + data_08CDDD9C, byte_value);
}

GT_FUNCTION(0x0892B968u, func_0892B968, Word, (Game &game, Ptr<Object_08895E74_2> self)) {
    return self->f260 + 0x90u;
}

// 0x0892B9DC (a0 = object, a1 = an argument): 0x08B2235C(a1, a0); the object at +0x2C, when there is one, takes the
// virtual at +0xC with (it, word(a0 + 0x260) + 0x40); last, the word at +0x260 of a0 becomes zero (v0 = it).
GT_FUNCTION(0x0892B9DCu, detach_and_clear_slot, Void, (Game &game, Ptr<Object_0892B9DC> self, Ptr<Object_0892B9DC_1> argument_value)) {
    GT_FRAME(0x10u);
    remove_object_node_locked(game, argument_value, self);
    const Ptr<Object_08B22204_1> object = pointer_cast<Object_08B22204_1>(self->mutex.channel.waiters);
    if (object != 0u) call_pointer(game, object->f0->fC, {object, self->f260 + 0x40u});
    const Ptr<u32> slot = self->f260;
    *slot = 0u;
}

// set_up_and_attach(this, other, a, b): set_up_resources_from_value(this, a, b), append_object_node_locked(other, this), func_0892B74C(the object
// +0x260 + 0x78), then +0x90 = +0x94 = 0 on that object.
GT_FUNCTION(0x0892BAA8u, set_up_and_attach, Void, (Game &game, Ptr<Object_08865F04_1> self, u32 other, u32 factory, u32 value)) {
    GT_FRAME(0x10u);
    (void)set_up_resources_from_value(game, self, factory, value);
    (void)append_object_node_locked(game, other, pointer_cast<Object_08A18764>(self));
    (void)func_0892B74C(game, address_of(self->state->f78));
    const Ptr<Object_0892BA30_current> object = self->state;
    object->f90 = 0u;
    object->f94 = 0u;
}

GT_FUNCTION(0x0892BB04u, func_0892BB04, Word, (Game &game, Ptr<Object_08895E74_2> owner)) {
    const Ptr<Object_0892BB04_kept_v1> inner = owner->f260;
    return word(game, inner + 152u);
}

GT_FUNCTION(0x0892BB10u, func_0892BB10, Word, (Game &game, Ptr<Object_08895E74_2> self)) {
    return self->f260 + 4u;
}

// forward_input_to_held_object(this, x): the virtual +0x10 of the object behind +0x260 (object, the halfword at +0x2 of
// +0x60, x, &its +0x5C), then +0x6C = that +0x5C.
GT_FUNCTION(0x0892BB1Cu, forward_input_to_held_object, Void, (Game &game, Ptr<Object_08895E74_2> self, u32 argument)) {
    const Ptr<Object_0892BB04_kept_v1> holder = self->f260;
    const u32 object = holder->held_object;
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)call_slot(game, object, 0x10u, {object, self->f60->f2, argument, holder + 0x5Cu});
    }
    const u32 answer = self->f260 + 0x5Cu;
    self->f6C = answer;
}

GT_FUNCTION(0x0892BB78u, func_0892BB78, Word, (Game &game, Ptr<Object_0892BB78> self)) {
    return self->f260 + static_cast<std::uint32_t>(120);
}

GT_FUNCTION(0x0892BB84u, func_0892BB84, Word, (Game &game, Ptr<Object_08895E74_2> self)) {
    return self->f260 + static_cast<std::uint32_t>(120);
}

GT_FUNCTION(0x0892BB90u, func_0892BB90, Word, (Game &game, Ptr<Object_0892BB90> self)) {
    return self->f260 + static_cast<std::uint32_t>(144);
}

// Class_08CC6740_process_queued_input_record(this): push_record_to_queue(this); s = this[0x98]; its first word is an object that, when set, has its virtual slot 2 run as (object, 1, this[0x18],
// s + 4); then handle_button_input(this[0x98] + 0x78, s + 4, s + 4) and the tail call func_0892B410(this[0x98] + 0x90, (s + 4)[0xE]). A null object leaves v0 = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null object (the `beqz` lands on the epilogue with v0 = 0; its delay slot only sets a0).
GT_FUNCTION(0x0892BCC0u, Class_08CC6740_process_queued_input_record, Word, (Game &game, Ptr<Object_0892B974> self)) {
    u32 tail_first;
    u32 tail_second;
    {
        GT_FRAME(0x10u);
        push_record_to_queue(game, self);
        const Ptr<Object_0892BB9C_record> state = self->member.f0;
        const Ptr<Object_0892991C> block = address_of(state->input);
        const Ptr<Object_0892BCC0_object> object = state->f0;
        if (object == 0u) {
            low_word_before(game, 0u); return 0u;
        }
        const u32 slot = object->f0->f8;
        call_pointer(game, slot, {object, 1u, self->queue.f20, block});
        handle_button_input(game, self->member.f0 + 0x78u, block, block);
        tail_first = self->member.f0 + 0x90u;
        tail_second = block->tail_second;
    }
    return func_0892B410(game, tail_first, tail_second);
}

// func_0892BF64 with other constants:
GT_FUNCTION(0x0892BF4Cu, func_0892BF4C, Void, (Game &game, Ptr<Object_0892BF4C> self)) {
    self->f10 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

// func_0892BF64(this): clears the byte at +0x0 and the words at +0x4..+0x10.
GT_FUNCTION(0x0892BF64u, func_0892BF64, Void, (Game &game, Ptr<Object_088A3710_1> self)) {
    self->f10 = 0u;
    self->count = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

} // namespace gt::game
