// Structured rewrites of functions from 088D0DC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D0DC4 {

using namespace gt::game::structured;

namespace {

// Copies the three words of a vector.
static void copy_vector_322(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, to + offset, word(game, from + offset));
}

} // namespace

} // namespace st_088D0DC4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D0DC4;

// Passes the three words of source (a1) as a1-a3 to 0x088D1DCC, keeping a0; v0 is source.
GT_FUNCTION(0x088D26A0u, func_088D26A0, Word, (Game &game, Ptr<Object_088D1D90> self, Ptr<Object_088D1D90> source)) {
    const u32 third = source->f8;
    const u32 second = source->f4;
    const u32 first = source->key;
    return store_if_key_greater(game, self, first, second, third);
}

// Returns self's vtable entry +8 (table at *(self+4)) unless the object 0x088B1330 answers exists and its virtual +8(0) is non-zero;
// then the virtual +8(0) of that object, asked for again, is tail-called.
GT_FUNCTION(0x088D2B34u, get_value_with_override, Word, (Game &game, Ptr<Object_088D2A74> self)) {
    Ptr<Object_088D2B34_object> object = 0u;
    u32 method = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088D2B34_result> fallback = self->f4->f0->f8;
        const u32 found = func_088B1330(game);
        if (found == 0u) return fallback;
        const u32 probe = func_088B1330(game);
        const u32 answer = call_virtual(game, probe, 8u, {probe, 0u}).v0;
        if (answer == 0u) return fallback;
        object = func_088B1330(game);
        method = object->method_table->f8;
    }
    return call_pointer(game, method, {object, 0u}).v0;
}

// Calls 0x088FB5D8(self, 0x088DB5C4(*source), pair) with the pair {f13, f12} on the stack; returns self.
GT_FUNCTION(0x088D2D2Cu, get_point_beside_course, Word, (Game &game, Ptr<Object_088D2D2C> self, Ptr<Object_088D2D2C_1> source, float first, float second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088FB5D8_2, local_0, 0u);
    const Ptr<Object_088FB5D8_1> value = func_088DB5C4(game, source->course);
    local_0.lateral = second;
    local_0.position = first;
    get_point_beside_track_3(game, self, value, &local_0);
    return self;
}

// Value for self: the answer of 0x088D4E34(settings, -rolling_player_grid) when non-zero, else a byte of the found object
// (+0x1A times 5 for start type 3, +0x24 otherwise), else 0x50.
GT_FUNCTION(0x088D30B0u, get_start_type_dependent_value, Word, (Game &game, Ptr<Object_088D2A74> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08861CB0_1> settings = address_of(self->header->course_codes[0u]);
    get_value_with_override(game, self);
    Ptr<Object_088D2B34_result> found = self->f4->f0->f8;
    if (func_088B1330(game) != 0u) {
        u32 object = func_088B1330(game);
        if (call_virtual(game, object, 8u, {object, 0u}).v0 != 0u) {
            object = func_088B1330(game);
            found = call_virtual(game, object, 8u, {object, 0u}).v0;
        }
    }
    u32 value = 0u;
    if (found != 0u) {
        if (RaceParameter_start_type(game, settings) == 3u) {
            value = found->f1A * 5u;
        } else {
            value = found->f24;
        }
    }
    u32 offset = 0u;
    if (signed_of(RaceParameter_rolling_player_grid(game, settings)) >= 0) {
        offset = 0u - RaceParameter_rolling_player_grid(game, settings);
    }
    const u32 answer = func_088D4E34(game, pointer_cast<u32>(settings), offset);
    if (answer != 0u) {
        value = answer;
    } else if (value == 0u) {
        value = 0x50u;
    }
    return value;
}

// Sets up the object 0x088DA588(*self) from row `row` of the 24-byte table at 0x08CDD244: two virtual switches chosen by the row's
// word +4, and, unless the row's word +0xC or the race type is set, the value 0x088D30B0(self) at object +0x10.
GT_FUNCTION(0x088D31B0u, set_up_slot_from_table, Void, (Game &game, Ptr<Object_088D2A74> self, u32 index, u32 row)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088D31B0_object> object = get_slot_selected_object(game, self->header, index);
    if (object == 0u) return;
    const Ptr<Object_088D31B0_entry> entry = data_event_table + row * 24u;
    object->f10 = 0u;
    const u32 kind = entry->f4;
    if (kind == 1u) {
        call_virtual(game, object, 0x10u, {object, 0u});
        call_virtual(game, object, 0x1Cu, {object, 1u});
    } else if (kind == 2u) {
        call_virtual(game, object, 0x10u, {object, 0u});
        call_virtual(game, object, 0x1Cu, {object, 0u});
    } else if (kind == 0u) {
        call_virtual(game, object, 0x10u, {object, 1u});
        call_virtual(game, object, 0x1Cu, {object, 0u});
    }
    if (entry->fC != 0u) return;
    if (RaceParameter_race_type(game, self->header + 4u) != 0u) return;
    const u32 value = get_start_type_dependent_value(game, self);
    object->f10 = value;
}

// Places a view from two points around `source` at parameters (ahead + 2 + extra) and (ahead - 2): self (a1) gets the first point,
// out (a2) three angles; both are cleared first and left so when 0x088DB5C4(*source) fails. `mode` goes to 0x088D32E0.
GT_FUNCTION(0x088D390Cu, compute_view_from_track, Void, (Game &game, Ptr<Object_088C9544_1> source, Ptr<Object_088D2F9C> position, Ptr<Vector3> angles, u32 mode, float ahead, float extra)) {
    GT_FRAME(0x140u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_24, 0x24u);
    GT_LOCAL(float, local_3C, 0x3Cu);
    GT_LOCAL(Object_088D32E0, local_48, 0x48u);
    GT_LOCAL(Object_088D32E0, local_54, 0x54u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, position + offset, 0u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, angles + offset, 0u);
    if (func_088DB5C4(game, source->course) == 0u) return;

    const float front_at = wrap_by_selected_period(game, source, (ahead + 2.0f) + extra);
    const float back_at = wrap_by_selected_period(game, source, ahead - 2.0f);
    get_node_floor_position(game, &local_54, source, mode, front_at);
    copy_vector_322(game, frame.at(0x90u), address_of(local_54));
    get_node_floor_position(game, &local_48, source, mode, back_at);
    copy_vector_322(game, address_of(local_3C), address_of(local_48));
    copy_vector_322(game, frame.at(0x9Cu), address_of(local_48));

    // direction between the two points, normalised
    GT_LOCAL(Vector3, direction, 0x84u);
    subtract_vector3(game, &local_3C, &local_3C, frame.at(0x90u));
    copy_vector_322(game, address_of(direction), address_of(local_3C));
    const float direction_length = std::sqrt(get_squared_length_vector3(game, &direction));
    scale_vector3(game, &direction.x, 1.0f / direction_length);
    const float first_angle = compute_arcsine_checked(game, -direction.y);
    const float heading_x = direction.x;
    const float heading_z = direction.z;
    angles->x = first_angle;
    const float second_angle = compute_arctangent2_checked(game, heading_x, heading_z);
    angles->y = second_angle;

    const u32 up = frame.at(0x6Cu);
    GT_LOCAL(Vector3, side, 0x60u);
    put(game, up, 0u);
    put_float(game, up + 4u, 1.0f);
    put(game, up + 8u, 0u);
    cross_vector3_interleaved(game, &side, up, &direction);
    copy_vector_322(game, address_of(local_24), address_of(side));
    copy_vector_322(game, up, address_of(side));
    scale_vector3(game, &local_24, 1.0f);

    copy_vector_322(game, frame.at(0x30u), frame.at(0x90u));
    subtract_vector3(game, frame.at(0x30u), frame.at(0x30u), &local_24);
    GT_LOCAL(Vector3, left, 0xA8u);
    copy_vector_322(game, address_of(left), frame.at(0x30u));
    left.y = float_at(game, frame.at(0x34u)) + 5.0f;
    copy_vector_322(game, address_of(local_C), up);
    scale_vector3(game, &local_C, 1.0f);

    copy_vector_322(game, frame.at(0x18u), frame.at(0x90u));
    add_vector3(game, frame.at(0x18u), frame.at(0x18u), &local_C);
    GT_LOCAL(Vector3, right, 0xB4u);
    copy_vector_322(game, address_of(right), frame.at(0x18u));
    right.y = float_at(game, frame.at(0x1Cu)) + 5.0f;

    GT_LOCAL(Object_088D2D10_1, projected, 0xC0u);
    projected.f34 = 0xFFFFFFFFu;
    projected.f30 = 0u;
    const Ptr<Object_08898918_1> left_course = func_088DB5C4(game, source->course);
    cast_down_to_floor(game, left_course, &projected, &left);
    copy_vector_322(game, address_of(left), address_of(projected));
    const Ptr<Object_08898918_1> right_course = func_088DB5C4(game, source->course);
    cast_down_to_floor(game, right_course, &projected, &right);
    copy_vector_322(game, address_of(local_0), address_of(projected));
    copy_vector_322(game, address_of(right), address_of(projected));

    subtract_vector3(game, &local_0, &local_0, &left.x);
    copy_vector_322(game, up, address_of(local_0));
    const float across_length = std::sqrt(get_squared_length_vector3(game, up));
    scale_vector3(game, up, 1.0f / across_length);
    cross_vector3_interleaved(game, &side, &direction, up);

    const float x = side.x;
    const float y = side.y;
    const float z = side.z;
    put_float(game, frame.at(0x7Cu), y);
    put_float(game, frame.at(0x80u), z);
    put_float(game, frame.at(0x78u), x);
    const float third_angle = compute_arctangent2_checked(game, std::sqrt(x * x + z * z), y);

    const u32 point_y = word(game, frame.at(0x94u));
    const u32 point_z = word(game, frame.at(0x98u));
    const u32 point_x = word(game, frame.at(0x90u));
    angles->z = third_angle;
    position->z = point_z;
    position->x = point_x;
    position->y = point_y;
}

// Updates self from *holder for `second`, unless `kind` is not 10/13/14 and 0x088D4E08 rejects it: +0x18 the value of 0x088D61E0,
// the view (self, self+0xC) from 0x088D390C, +0x1C the word of 0x088D4E34 and the flag +0x20. Returns self.
GT_FUNCTION(0x088D3DA0u, set_pose_from_table_entry, Void, (Game &game, Ptr<Object_088D2F9C> self, Ptr<Object_088D2A74> holder, u32 second, u32 kind)) {
    GT_FRAME(0x20u);
    clear_contact_record(game, self);
    const Ptr<Object_08865F04_2> object = holder->header;
    const Ptr<Object_088C9544_1> course = pointer_cast<Object_088C9544_1>(object->race_session.channel.tail);
    const Ptr<Object_08861CB0_1> settings = address_of(object->course_codes[0u]);
    if (kind != 10u && kind != 13u && kind != 14u && func_088D4E08(game, settings) == 0u) {
        return;
    }
    const float distance = get_table_entry_as_float(game, settings, second);
    self->distance = distance;
    const float along = wrap_by_selected_period(game, course, distance);
    u32 mode = 6u;
    if (kind == 13u) {
        mode = 2u;
    } else if (kind == 14u) {
        mode = 1u;
    }
    compute_view_from_track(game, course, self, address_of(self->fC), mode, along, 0.0f);
    const u32 value = func_088D4E34(game, pointer_cast<u32>(settings), second);
    self->f20 = 1u;
    self->f1C = value;
}

// Runs 0x08B09F98 on the three 0x28-byte blocks of object and 0x088D43E4 on it, then tail-calls 0x088D44BC(object, second).
GT_FUNCTION(0x088D4508u, reset_and_copy_record_block, Void, (Game &game, Ptr<Object_088D43A8> object, Ptr<Object_08844478_1> second)) {
    {
        GT_FRAME(0x20u);
        for (u32 index = 0u; index < 3u; ++index) func_08B09F98(game, address_of(object->records[index]));
        reset_record_and_fields(game, object);
    }
    copy_record_block(game, object, second);
}

// Clears the byte +0x4E of the object *self and sets its four halfwords from +0x40 to 0xFFFF; v0 is the last one's address.
GT_FUNCTION(0x088D59B8u, clear_grid_list, Word, (Game &game, Ptr<Object_088D59B8> self)) {
    self->grid_list->f4E = 0u;
    Ptr<u16> address = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        address = address_of(self->grid_list->f40[index]);
        *address = 0xFFFFu;
    }
    return address;
}

// Tail-calls 0x088D5ED0(object, -, value, 0) with the 64-bit value 0x08931014 makes of `text`.
GT_FUNCTION(0x088D5FA4u, set_course_code_from_string, Void, (Game &game, Ptr<Object_08861CB0_1> object, Ptr<Object_08838DA8_1> text)) {
    u64 value = 0u;
    {
        GT_FRAME(0x10u);
        value = get_specdb_slot_34_value(game, text);
    }
    set_course_code(game, object, text, static_cast<u32>(value), static_cast<u32>(value >> 32), 0u);
}

// Stores the low byte of byte_word at +0xC of what 0x088F8D58 finds from self's word +0x14C, if anything.
GT_FUNCTION(0x088D6928u, set_getting_pilot_flag, Void, (Game &game, Ptr<Object_088D6928> self, u32 value, u32 byte_word)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_088D6928_found> found = get_selected_slot_object(game, self->slot_list, value);
    if (found != 0u) found->getting_pilot_flag = byte;
}

} // namespace gt::game

