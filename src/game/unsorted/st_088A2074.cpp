// Structured rewrites of functions from 088A2074 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Selects the object at self+0x44: with x != 0 one built by 0x088AFAF0 (flag self+0x40 = 1) that receives x, else a bare one
// with vtable 0x08CC2F00. It is then handed to the sinks at self+0x54 and self+0x50; y goes to 0x0894D094.
GT_FUNCTION(0x088A2074u, Class_08CC2800_set_optional_source_object, Word, (Game &game, Ptr<Object_08891080_2> self, u32 x, u32 y)) {
    GT_FRAME(0x20u);
    // The object being replaced is told to go (virtual slot 4).
    const auto drop_old = [&]() {
        const Ptr<Object_088AF0B0> old = self->source_object;
        if (old != 0u) call_virtual(game, old, 4u, {old});
    };
    if (x != 0u) {
        const u32 has_built = self->has_built;
        self->f48 = x;
        if (has_built == 0u) {
            drop_old();
            const Ptr<Object_088AF0B0> created = static_cast<u32>(operator_new(game, 8u));
            func_088AFAF0(game, created);
            self->source_object = created;
            self->has_built = 1u;
        }
        self->source_object->f4 = x;
    } else if (self->has_built != 0u) {
        drop_old();
        const Ptr<Object_088AF0B0> created = static_cast<u32>(operator_new(game, 4u));
        created->method_table = pointer_cast<Object_088AF0B0_0>(methods_08CC2F00);
        self->source_object = created;
        self->has_built = 0u;
    }
    self->world->listener = self->source_object;
    const Ptr<Object_088AF0F8> link = self->observer;
    self->world->recorder = link;
    initialize_world_entries(game, self->world, self->is_initialized, y, 1u);
    const Ptr<Object_088AF0F8> target = self->observer;
    if (target == 0u) return target;
    target->source_object = x;
    self->observer->f20 = 1u;
    return 1u;
}

// Sets the capacity of self to `count` and allocates each of its arrays and helper objects that is still missing.
// Returns the object at self+0x54.
GT_FUNCTION(0x088A2CD4u, allocate_slot_arrays, Void, (Game &game, Ptr<Object_08891080_2> self, u32 count)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088A6068_1> records = self->records;
    self->slot_count = count;
    self->used_count = 0u;
    if (records == 0u) self->records = static_cast<u32>(operator_new_array(game, count * 1680u));
    // Pool: a 16-byte header (capacity at +0xC) followed by the 0x430-byte entries.
    if (self->entries == 0u) {
        const u32 capacity = self->slot_count;
        const Ptr<Object_088A2CD4_header> header = static_cast<u32>(operator_new_array(game, capacity * 1072u + 0x10u));
        header->fC = capacity;
        const Ptr<Object_088A1324_array> entries = address_of(header->f10);
        for (u32 i = 0u; i != capacity; ++i) construct_mcar_object_member(game, entries + i * 0x430u);
        self->entries = entries;
    }
    // A capacity word followed by the 0x14-byte entries.
    if (self->slot_entries == 0u) {
        const u32 capacity = self->slot_count;
        const Ptr<Object_088A2CD4_header_v2> header = static_cast<u32>(operator_new_array(game, capacity * 20u + 4u));
        header->f0 = capacity;
        const Ptr<Object_088A3710_1> entries = address_of(header->f4);
        for (u32 i = 0u; i != capacity; ++i) func_0892BF64(game, entries + i * 0x14u);
        self->slot_entries = entries;
    }
    if (self->word_array == 0u) {
        self->word_array = static_cast<u32>(operator_new_array(game, self->slot_count * 4u));
        for (s32 i = 0; i < signed_of(self->slot_count); ++i) self->word_array[i] = 0u;
    }
    // Slot-in-use flags.
    if (self->slot_flags == 0u) {
        self->slot_flags = static_cast<u32>(operator_new_array(game, self->slot_count));
        for (s32 i = 0; i < signed_of(self->slot_count); ++i) self->slot_flags[i] = 0u;
    }
    // Key to slot table, -1 = none.
    if (self->slot_map == 0u) {
        self->slot_map = static_cast<u32>(operator_new_array(game, self->slot_count * 2u));
        for (s32 i = 0; i < signed_of(self->slot_count); ++i) {
            self->slot_map[i] = 0xFFFFu;
        }
    }
    if (self->source_object == 0u) {
        const Ptr<Object_088AF0B0> created = static_cast<u32>(operator_new(game, 8u));
        func_088AFAF0(game, created);
        self->source_object = created;
        self->has_built = 1u;
    }
    if (self->observer == 0u) {
        const Ptr<Object_088AF0F8> created = static_cast<u32>(operator_new(game, 0x24u));
        Class_08CC2F18_construct_2(game, created);
        self->observer = created;
        call_virtual(game, created, 8u, {created, self->slot_count});
        func_088AF2A4(game, self->observer, 0x088A1444u, self);
    }
    if (self->record_map == 0u) {
        const Ptr<Object_088A11F8> created = static_cast<u32>(operator_new(game, 0x10u));
        Class_08CC27E8_construct_2(game, created, self->slot_count);
        self->record_map = created;
    }
    if (self->world == 0u) {
        const Ptr<World> created = static_cast<u32>(operator_new(game, 0x3ECu));
        Class_08CC6818_construct(game, created);
        const u32 capacity = self->slot_count;
        self->world = created;
        create_element_array(game, created, capacity);
        const Ptr<Object_088A11F8> field_3C = self->record_map;
        self->world->handler = field_3C;
    }
}

// When `flag` is set, reads four floats from the sub-object at object+0x18 and updates the parts at +0x270 and +0x318
// with them; `value` is passed on to 0x088A82F8 when 0x088A3844 says no.
GT_FUNCTION(0x088A386Cu, update_spawned_car_parts, Void, (Game &game, Ptr<Object_088A3654> object, Ptr<Object_088A386C_1> flag, u32 value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08955290_1, local_0, 0u);
    if (flag == 0u) return;
    const Ptr<Object_088AA698> part = object + 0x270u;
    const Ptr<Object_088A7C14> other_part = object + 0x318u;
    get_negated_swizzled_vector(game, object->car, &local_0);
    const float x = func_08955260(game, object->car);
    const float y = func_08955284(game, object->car);
    const float z = func_0895526C(game, object->car);
    const float w = func_08955284(game, object->car);
    func_088AAAE0(game, part, address_of(local_0), x, y, z, w);
    release_loaded_model(game, pointer_cast<Object_088A8420>(other_part));
    const u32 state = get_other_nested_word(game, part);
    func_088A7C14(game, other_part, flag, state);
    if (is_car_state_flag_set(game, object) == 0u) {
        const Ptr<Object_088A82F8_2> result = func_088AA744(game, part);
        spawn_body_from_source_pose(game, other_part, address_of(object->sub_object), result, value);
    }
}

// Reads the state of the object at self+0x18 into `floats_out` (12 floats) and `words_out` (11 words), either may be null.
// Returns 1 (also in v1) when there is an object, else 0.
GT_FUNCTION(0x088A3BD0u, get_car_state_values, Void, (Game &game, Ptr<Object_088A3BD0> self, Ptr<Object_088A3BD0_1> floats_out, Ptr<Object_088A3BD0_2> words_out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0893C320_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_0893C320_4, local_C, 0xCu);
    const Ptr<Car> source = self->car;
    if (source == 0u) {
        return;
    }
    get_scaled_record_values(game, source, &local_0, &local_4, &local_8, &local_C);
    if (floats_out != 0u) {
        const s32 head = signed_of(get_truncated_value_with_jitter(game, self->car));
        const s32 third = s32_at(game, address_of(local_C));
        const s32 second = s32_at(game, address_of(local_8));
        floats_out->head = static_cast<float>(head);
        floats_out->f4 = static_cast<float>(second);
        floats_out->f8 = static_cast<float>(third);
        const float field_0C = func_08955334(game, self->car);
        const s32 first = s32_at(game, address_of(local_4));
        floats_out->fC = field_0C;
        floats_out->f10 = static_cast<float>(first);
        floats_out->f14 = func_0895596C(game, self->car);
        floats_out->f18 = func_08955960(game, self->car);
        floats_out->f1C = func_08955978(game, self->car);
        floats_out->input_value = get_input_value(game, self->car, 0u);
        floats_out->progress_value = blend_fourth_progress_value(game, self->car, 0.0f);
        floats_out->f28 = func_089564FC(game, self->car);
        floats_out->f2C = func_08955984(game, self->car);
    }
    if (words_out != 0u) {
        const u32 head = local_0.f0;
        words_out->head = head;
        // The getter of each word, in the order of the words.
        static constexpr u32 getters[] = {0x0895534Cu, 0x08955540u, 0x089554C8u, 0x08955760u, 0x0895541Cu,
                                          0x0895589Cu, 0x0895587Cu, 0x08955888u, 0x08955894u, 0x08955208u};
        u32 slot = words_out;
        for (const u32 getter : getters) {
            put(game, slot, call_address(game, getter, {self->car}).v0);
            slot += 4u;
        }
    }
}

// Destructor of self: frees the two buffers at +0x338 and +0x32C, releases the listener at +0x274, destroys the two arrays
// of four members and leaves the base vtables behind.
GT_FUNCTION(0x088A5160u, Class_08CC29A8_destroy, Word, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x30u);
    self->method_table[0u] = methods_08CC29A8;
    Class_08CC29A8_reset_and_detach_car(game, self);
    self->sub_object.f190.matrix.fC8[40u] = float_of(methods_08CC2C30);
    self->sub_object.f190.matrix.fC8[41u] = float_of(methods_08CC2C4C);
    release_loaded_model(game, self + 0x318u);
    func_08BAE078(game, word(game, self + 0x338u), word(game, self + 0x33Cu));
    const u32 buffer = word(game, self + 0x338u);
    if (buffer != 0u) gt_libc_free(game, buffer);
    func_08BAC238(game, word(game, self + 0x32Cu), word(game, self + 0x330u));
    const u32 other_buffer = word(game, self + 0x32Cu);
    if (other_buffer != 0u) gt_libc_free(game, other_buffer);
    self->sub_object.f190.matrix.fC8[41u] = float_of(methods_08CC2A98);
    self->sub_object.f190.matrix.fC8[40u] = float_of(methods_08CC2AB0);
    const Ptr<Object_088A48C8_owned> listener = bits(self->sub_object.f190.matrix.fB8[3u]);
    if (listener != 0u) {
        call_virtual(game, listener, 0u, {listener, bits(self->sub_object.f190.matrix.fB8[2u])});
        self->sub_object.f190.matrix.fB8[3u] = 0.0f;
        self->sub_object.f190.matrix.fB8[2u] = 0.0f;
    }
    self->sub_object.method_table = pointer_cast<Object_08899D84_0>(methods_08CC2CB8);
    self->sub_object.secondary_method_table = methods_08CC2DDC;
    // Members of 12 bytes at +0x134 and of 28 bytes at +0xC4, last first.
    for (u32 i = 4u; i != 0u; --i) {
        const Ptr<Object_088A9858> member = self + 0x134u + (i - 1u) * 0xCu;
        call_virtual(game, member, 0u, {member});
    }
    for (u32 i = 4u; i != 0u; --i) {
        const Ptr<Object_088A95A4> member = self + 0xC4u + (i - 1u) * 0x1Cu;
        call_virtual(game, member, 0u, {member});
    }
    self->sub_object.method_table = pointer_cast<Object_08899D84_0>(methods_08CBF428);
    self->sub_object.secondary_method_table = methods_08CC16A0;
    self->secondary_method_table = methods_08CC2AD8;
    release_info_and_object(game, address_of(self->car_parameter));
    self->method_table[0u] = methods_08CC2AE8;
    return methods_08CC2AE8;
}

// Copies the record at `source` into `destination` (the three 0x180-byte rows at +0x38 through 0x08932450).
// Returns the word at +0x4D0.
GT_FUNCTION(0x088A5450u, copy_from_3, Word, (Game &game, Ptr<Object_088A5450> destination, Ptr<Object_088A5450_1> source)) {
    GT_FRAME(0x20u);
    const u32 field_04 = source->f4;
    u32 head[4];
    for (u32 i = 0u; i < 4u; ++i) head[i] = source->f8[i];
    destination->level_records.f0 = field_04;
    for (u32 i = 0u; i < 4u; ++i) destination->level_records.f4[i] = head[i];
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = 0x38u + row * 0x180u;
        copy_record_bytes(game, destination + offset, source + offset);
    }
    u32 words[8];
    for (u32 i = 0u; i < 8u; ++i) words[i] = source->fC[i];
    const u32 half_4BA = source->f4BA;
    const u32 half_4BC = source->f4BC;
    u32 flags[4];
    for (u32 i = 0u; i < 4u; ++i) flags[i] = source->f2C[i];
    const u32 field_30 = source->f30;
    const u32 half_4B8 = source->f4B8;
    const u32 half_4BE = source->f4BE;
    destination->level_records.f8[0u] = words[0];
    destination->f4BA = half_4BA;
    destination->f4BC = half_4BC;
    for (u32 i = 1u; i < 8u; ++i) destination->level_records.f8[i] = words[i];
    for (u32 i = 0u; i < 4u; ++i) put8(game, destination + 0x2Cu + i, flags[i]);
    put(game, destination + 0x30u, field_30);
    destination->f4B8 = half_4B8;
    destination->f4BE = half_4BE;
    const u32 field_4D0 = source->f4D0;
    destination->f4D0 = field_4D0;
    return field_4D0;
}

// Clears the 12 entries of three halfword columns at `table`, then fills it from the data of `object`: the count, a float
// column scaled by 3.6 and two halfword columns. Returns count + 1 when that is not positive, else 0.
GT_FUNCTION(0x088A5C18u, get_gear_ratio_info, Void, (Game &game, Ptr<Object_088A5C18> object, Ptr<Object_088A5C18_1> table)) {
    const Ptr<Object_088A5C18_data> data = address_of(object->f0->f4C8->f1C30);
    for (u32 i = 0u; i < 12u; ++i) {
        table->f4[i] = 0u;
        table->f1C[i] = 0u;
        table->f34[i] = 0u;
    }
    table->f0 = data->f0;
    s32 end = signed_of(data->f0 + 1u);
    if (end <= 0) {
        return;
    }
    s32 index = 0;
    do {
        const u32 step = static_cast<u32>(index);
        const float speed = data->speed[step];
        table->f4[step] = static_cast<u32>(gt::trunc_word(speed * 3.6f));
        table->f1C[step] = data->f4[step];
        table->f34[step] = data->f18[step];
        end = signed_of(data->f0 + 1u);
        ++index;
    } while (index < end);
}

} // namespace gt::game
