// Structured rewrites of functions from 08895AC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/visibility.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets up the record (argument 0) for owner (argument 1) and count (argument 2), starts the two halves of its buffer at +0x1C
// and fills the header 0x08894B60 returns for the owner's first word: the "MNPL" tag, a big-endian 100 and zeros.
GT_FUNCTION(0x08895AC4u, initialize_mnpl_buffer, Void, (Game &game, Ptr<Object_08894B70> self, Ptr<Object_08894B60> owner, u32 count)) {
    GT_FRAME(0x10u);
    const Ptr<u8> link = address_of(owner->buffer);
    const Ptr<Object_08894E24_sub> buffer = self->f1C;
    self->capacity = count;
    self->header = owner;
    self->record_count = 0u;
    self->buffer_offset = 0u;
    clear_input_state(game, pointer_cast<Object_0892B440>(buffer));
    clear_input_state(game, address_of(buffer->input_state));
    buffer->f40 = 0u;
    const Ptr<Object_08894B60> first_word = self->header;
    self->repeat_count = 0u;
    self->is_done = 0u;
    const Ptr<Object_08894EC4_header> header = func_08894B60(game, first_word);
    header->f1C = 0u;
    header->magic = 0x4C504E4Du;
    header->f4 = 0x64000000u;
    header->f8 = 0u;
    header->fC = 0u;
    header->f10 = 0u;
    header->f18 = 0u;
    self->bit_stream.f0 = link;
    self->bit_stream.cursor = link;
    self->bit_stream.bit_count = 0u;
    self->bit_stream.current_byte = 0u;
}

// Copies the 0x24-byte object at argument 1 to argument 0 (two words, four interleaved rows of bytes, the tail) and returns the target.
GT_FUNCTION(0x08896E38u, copy_from_2, Word, (Game &game, Ptr<Object_08896D94> target, Ptr<Object_08896E38_1> source)) {
    const u32 head = source->head;
    const u32 next_head = source->next_head;
    target->head = head;
    target->next_head = next_head;
    for (u32 row = 0u; row < 4u; ++row) {
        const u32 byte_c = source->fC[row];
        const u32 byte_10 = source->f10[row];
        const u32 byte_14 = source->f14[row];
        const u32 byte_18 = source->f18[row];
        const u32 byte_8 = source->f8[row];
        target->fC[row] = byte_c;
        target->f10[row] = byte_10;
        target->f14[row] = byte_14;
        target->f18[row] = byte_18;
        target->f8[row] = byte_8;
    }
    const u32 byte_1c = source->f1C;
    const u32 byte_1f = source->f1F;
    const u32 byte_1d = source->f1D;
    const u32 field_20 = source->f20;
    const u32 byte_1e = source->f1E;
    target->f1C = byte_1c;
    target->f1D = byte_1d;
    target->f20.f0 = field_20;
    target->f1E = byte_1e;
    target->f1F = byte_1f;
    return target;
}

// Looks up (arguments 2 and 3) with a scratch reader; when found, writes three of its bytes into the record at *argument 0
// (+0xA8, +0xAB, +0xAE) and clears the bytes between them.
GT_FUNCTION(0x08897190u, load_driver_ai_values, Void, (Game &game, Ptr<Object_088970EC> holder, u32 leftover, u32 key, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08838DA8, scratch, 0u);
    Class_08CC67A8_construct(game, &scratch);
    // Argument 1 is whatever the first call left there.
    if (update_pair_state_for_key(game, &scratch, leftover, key, extra) != 0u) {
        const Ptr<Object_088970EC_target> record = holder->target;
        const u32 first = func_089317A8(game, pointer_cast<Object_089317A8>(&scratch));
        record->cell.f0 = first;
        const u32 second = func_089317CC(game, pointer_cast<Object_089317CC>(&scratch));
        const Ptr<Object_08897190_cell> cell = address_of(record->cell);
        cell->f3 = second;
        const u32 third = func_0893179C(game, pointer_cast<Object_0893179C>(&scratch));
        cell->f6 = third;
        cell->f4 = 0u;
        cell->f5 = 0u;
        cell->f7 = 0u;
        cell->f1 = 0u;
        cell->f2 = 0u;
    }
    Class_08CC67A8_destroy(game, &scratch);
}

// Destructor: sets the table 0x08CC20A8, destroys the owned objects at +0x38 and +0x30 (virtual +4) and goes on in 0x088F897C.
GT_FUNCTION(0x088983DCu, Class_08CC20A8_destroy, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088C4D5C> first = word(game, self + 0x38u);
        self->replay = pointer_cast<Object_088910E4>(methods_08CC20A8);
        if (first != 0u) {
            const Ptr<Object_088983DC_table_v2> table = first->method_table;
            low_word_before(game, table);
            call_address(game, table->f4, {first});
        }
        const Ptr<Object_08898FF8> second = word(game, self + 0x30u);
        put(game, self + 0x38u, 0u);
        if (second != 0u) {
            const Ptr<Object_088983DC_table> table = second->method_table;
            low_word_before(game, table);
            call_address(game, table->f4, {second});
        }
        put(game, self + 0x30u, 0u);
    }
    return func_088F897C(game, pointer_cast<u32>(self));
}

// Asks the object (virtual +0x10) for its position and tests the box of half-size 8 around it with 0x08B54474; returns 0 or 1.
GT_FUNCTION(0x08899B38u, is_object_box_visible, Word, (Game &game, u32 object)) {
    GT_FRAME(0x40u);
    const u32 position = frame.at(0u);
    call_virtual(game, object, 0x10u, {object, position});
    const float x = float_at(game, position);
    const float y = float_at(game, position + 4u);
    const float z = float_at(game, position + 8u);
    const u32 low = frame.at(0xCu);
    const u32 high = frame.at(0x1Cu);
    put_float(game, low, x - 8.0f);
    put_float(game, low + 4u, y - 8.0f);
    put_float(game, low + 8u, z - 8.0f);
    put_float(game, high, x + 8.0f);
    put_float(game, high + 4u, y + 8.0f);
    put_float(game, high + 8u, z + 8.0f);
    const u32 hit = render::box_visible(game, low, high);
    return hit != 0u ? 1u : 0u;
}

// Calls virtual +0x6C of the object held at owner+0xB04 (owner is argument 1) and stores the float it returns at argument 0.
GT_FUNCTION(0x0889A01Cu, get_holder_float_e, Float, (Game &game, Ptr<float> out, Ptr<Object_0889A01C_1> owner)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0889A01C_object> object = owner->fB04;
    const Ptr<Object_0889A01C_table> table = object->table;
    const u32 method = table->method;
    low_word_before(game, method);
    const float value = call_pointer(game, method, {object, table}).f0;
    *out = value;
    return value;
}

// Attaches the entry of the node at self+0x68 to self+0xB0C; a node without a +0x48 value takes it from the first node of
// self's chain and goes on in 0x08AF8EB4.
GT_FUNCTION(0x0889A100u, attach_node_entry, Void, (Game &game, Ptr<Object_0889A100> self)) {
    u32 node;
    {
        GT_FRAME(0x10u);
        node = self->node;
        if (node == 0u) return;
        const Ptr<Object_08AF7FF8_1> entry = Ptr<Object_088853F0_1>(node)->track;
        initialize_playback_state(game, entry->header, entry, &g_playback_state, 0xEu);
        entry->bytecode = address_of(self->bytecode);
        const Ptr<Object_0890153C> current = Ptr<Object_088853F0_1>(node)->textures;
        if (current != 0u) return;
        const Ptr<Object_0889A100_link> link = self->link;
        const Ptr<Object_0889A100_head> head = link != 0u ? Ptr<Object_0889A100_head>(link->owner) : nullptr;
        const Ptr<Object_0890153C> inherited = head->inherited;
        Ptr<Object_088853F0_1>(node)->textures = inherited;
    }
    set_animation_frame(game, node, 0u);
}

// When the request (argument 1) has a value at +0x10: hands it to the list at self+0x4C, sets up the list's next 0xAD8-byte
// slot with argument 2, and goes on in 0x08B1C104 with the list and the old count.
GT_FUNCTION(0x0889DE44u, Class_08CC2460_append_requested_slot, Word, (Game &game, Ptr<Object_0889DD7C> self, Ptr<Object_0889DE44_1> request, Ptr<Object_0889DE44_2> key)) {
    const Ptr<Object_08B1BE30> list = address_of(self->requested_slot_list);
    u32 count;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08B1BE28> value = request->f10;
        if (value == 0u) return value;
        update_second_word_if_given(game, list, value);
        count = list->count;
        capture_values_from_source(game, address_of(self->slots[count]), key, 0u);
    }
    return set_bit_2(game, list, count);
}

// Constructor of a blend of two sources (arguments 1 and 2, each standing in for the other when null) with weight f12: builds
// four 0x1C-byte entries from 0x088A8B14 and four 0x14-byte pairs of addresses with the weights 1 - f12 and f12.
GT_FUNCTION(0x088A0BD8u, reset_blend_from_source, Void, (Game &game, Ptr<Object_0889FC80> self, u32 source_a, Ptr<Object_0888233C_1> source_b, float weight)) {
    const float rest = 1.0f - weight;
    GT_FRAME(0x70u);
    self->method_table = methods_08CC2590;
    self->secondary_method_table = methods_08CC26B4;
    self->right_object = source_b != 0u ? pointer_cast<Object_088A09DC_1>(source_b) : Ptr<Object_088A09DC_1>(source_a);
    self->left_object = source_a != 0u ? Ptr<Object_088A09DC_1>(source_a) : pointer_cast<Object_088A09DC_1>(source_b);
    self->left_weight = rest;
    self->right_weight = weight;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_088A8568> entry = address_of(self->f18[i]);
        entry->method_table = methods_08CC2C68;
        entry->secondary_method_table = methods_08CC4110;
        entry->f18 = 0u;
    }
    for (u32 i = 0u; i < 4u; ++i) self->f88[i].method_table = methods_08CC3630;
    const u32 pair_record = frame.at(0u);
    const u32 built = frame.at(0x14u);
    const u32 extra_record = frame.at(0x28u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 part = 0x170u + i * 0xB8u;
        const Ptr<Object_088A09DC_1> base_a = self->left_object;
        const Ptr<Object_088A09DC_1> base_b = self->right_object;
        construct_blend_2(game, built, base_a + part + 8u, base_b + part + 8u, weight);
        const Ptr<Object_088A8568> entry = address_of(self->f18[i]);
        const Ptr<Object_088A8AC4_1> field_4 = word(game, built + 4u);
        entry->left_value = field_4;
        const Ptr<Object_088A8AC4_1> field_8 = word(game, built + 8u);
        const float field_c = float_at(game, built + 0xCu);
        entry->left_weight = field_c;
        entry->right_value = field_8;
        const float field_10 = float_at(game, built + 0x10u);
        const u32 field_18 = word(game, built + 0x18u);
        entry->right_weight = field_10;
        entry->f18 = field_18;

        const u32 slot = 0x450u + i * 0x24u;
        const Ptr<Object_088A09DC_1> now_a = self->left_object;
        const Ptr<Object_088A09DC_1> now_b = self->right_object;
        put(game, extra_record, methods_08CC2760);
        const u32 address_a = now_a + slot + 8u;
        const u32 address_b = now_b + slot + 8u;
        const u32 first = address_a != 0u ? address_a : address_b;
        const u32 second = address_b != 0u ? address_b : address_a;
        const Ptr<Object_088A09DC_small> pair = address_of(self->f88[i]);
        pair->f4 = first;
        pair->f8 = second;
        put(game, built, methods_08CBF428);
        put(game, pair_record, methods_08CC2790);
        pair->rest_weight = rest;
        pair->weight = weight;
        put(game, pair_record + 4u, first);
        put(game, pair_record + 8u, second);
        put_float(game, pair_record + 0xCu, rest);
        put_float(game, pair_record + 0x10u, weight);
    }
}

// For element index (argument 1) of self: when its virtual +0x7C agrees, plays the effect of its pool at the position
// (argument 2, distance in f12) and goes on in the element's virtual +0x30.
GT_FUNCTION(0x088A1854u, place_active_element_car, Void, (Game &game, Ptr<Object_08891080_2> self, u32 index, Ptr<Vector3> position, float distance)) {
    u32 element;
    u32 method;
    {
        GT_FRAME(0x30u);
        const Ptr<s16> ids = self->slot_map;
        const Ptr<Object_088A1324_array> elements = self->entries;
        const s32 id = ids[index];
        element = elements + static_cast<u32>(id) * 0x430u;
        if (call_virtual(game, element, 0x7Cu, {element}).v0 == 0u) return;
        const Ptr<Car> pool = get_entry_member_2010(game, self->world, index);
        const float z = position->z;
        const float x = position->x;
        const float y = position->y;
        // Argument 1 is whatever 0x0894CFF8 left there.
        place_at_pose(game, pool, index, 0xFFFFFFFFu, 0xFFFFFFFFu, 1u, x, y, z, distance);
        method = Ptr<Object_088A1854_element>(element)->f0->f30;
    }
    call_address(game, method, {element, 0u});
}

// Updates entry index (argument 1) of the table at self+0x60 from the signed bytes at +1 and +2 of argument 2 (-1 is none),
// telling the grid at self+0x54 each new piece.
GT_FUNCTION(0x088A1CB8u, Class_08CC2800_apply_entry_tyre_codes, Word, (Game &game, Ptr<Object_08891080_2> self, u32 index, Ptr<Object_088A1CB8_2> codes)) {
    const u32 offset = index * 20u;
    u32 grid;
    u32 piece;
    {
        GT_FRAME(0x20u);
        const s32 first = codes->first_tyre_code;
        if (first != -1) {
            const u32 code = static_cast<u32>(first);
            const Ptr<Object_0892C778> entry = self->slot_entries + offset;
            const Ptr<Object_08941D74_1> made = func_0892C778(game, entry, code);
            apply_tyre_parameters_to_entry(game, self->world, index, 0u, made);
        }
        const s32 second = codes->second_tyre_code;
        if (second == -1) return offset;
        piece = func_0892C790(game, self->slot_entries + offset, static_cast<u32>(second));
        grid = self->world;
    }
    return apply_tyre_parameters_to_entry(game, grid, index, 1u, piece);
}

// Spawns element index (argument 1) of self: arguments 2 and 3 are passed on as its placement, 4 and 5 are two flags, 6 an
// optional source object and 7 a last setting. Sets up its grid cell, layer and record, then goes on in 0x088A3718.
GT_FUNCTION(0x088A1D84u, Class_08CC2800_spawn_car_at_pose, Word,
            (Game &game, Ptr<Object_08891080_2> self, u32 index, u32 place, Ptr<Object_088A1D84_3> heading, u32 boosted_word, u32 kind_word, Ptr<Object_088A1D84_6> source, u32 setting)) {
    const u32 boosted = boosted_word & 0xFFu;
    const u32 kind = kind_word & 0xFFu;
    u32 object;
    {
        GT_FRAME(0x50u);
        GT_LOCAL(u32, place_slot, 0u);
        GT_LOCAL(u32, setting_slot, 4u);
        const Ptr<s16> ids = self->slot_map;
        const Ptr<Object_088A1324_array> elements = self->entries;
        const u32 id = static_cast<u32>(ids[index]);
        place_slot = place;
        object = elements + id * 0x430u;
        setting_slot = setting;
        if (call_virtual(game, object, 0x7Cu, {object}).v0 == 0u) {
            return id * 16u;
        }
        const Ptr<Object_088A6068_1> entry = self->records + id * 0x690u;
        u32 mode = 0u;
        Ptr<u8> extra = 0u;
        if (boosted != 0u) {
            mode = 4u;
            if (source != 0u) {
                extra = func_088970D4(game, address_of(source->f20));
            }
        } else if (source != 0u) {
            mode = call_virtual(game, source, 0x60u, {source}).v0 != 0u ? 2u : 0u;
            extra = func_088970D4(game, address_of(source->f20));
        }
        const Ptr<u32> states = self->word_array;
        const Ptr<World> grid = self->world;
        const Ptr<Object_0894D2E0_6> state = states[index];
        load_car_into_world(game, grid, index, mode, kind, entry, extra, state);
        const Ptr<Vector3> placed = place_slot;
        place_entry_at_pose(game, self->world, index, placed, heading, 0u);
        const Ptr<Car> cell = get_entry_member_2010(game, self->world, index);
        const Ptr<Object_088AF0F8> layer = self->observer;
        const float value_a = func_0895523C(game, cell);
        const float value_b = func_08955248(game, cell);
        const float value_c = func_08955254(game, cell);
        const float value_d = func_08955260(game, cell);
        const float value_e = func_0895526C(game, cell);
        func_088AF2C8(game, layer, index, value_a, value_b, value_c, float_of(0x3E4CCCCDu), value_d, value_e);
        const Ptr<Object_088AF0F8> current_layer = self->observer;
        call_virtual(game, current_layer, 0x10u, {current_layer, index});
        call_virtual(game, object, 0xDCu, {object, place_slot, heading});
        call_virtual(game, object, 0x30u, {object, 0u});
        const Ptr<Object_088AF28C_result> record = func_088AF28C(game, self->observer, index);
        Ptr<Object_088A3654>(object)->sub_object.f190.matrix.state.f0 = record;
        record->f3FC = cell;
        record->f3F8 = kind;
        if (kind == 1u) record->f3F8 = index;
        mark_car_slot(game, self->world, index);
        func_088AF2E0(game, self->observer, index);
        update_spawned_car_parts(game, object, setting_slot, index);
        func_088A3980(game, object, index, self + 4u);
    }
    return call_virtual_and_set_flag(game, object);
}

} // namespace gt::game
