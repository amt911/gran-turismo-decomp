// Functions from 08920000 on, in address order.
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Class_08CC5DC8_get_state_category(this): a table indexed by this[0x7F] (0x1FC) answers 0..3; indexes of 0x22 and above answer 3. The jump table at 0x08C8A6D0 (read from
// the ELF) selects among four constant returns.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an index of 0x22 or more (the `beqz` lands on `jr ra` with v0 = 3 from its delay slot).
GT_FUNCTION(0x08920018u, Class_08CC5DC8_get_state_category, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    static constexpr u8 kAnswers[34] = {0, 2, 3, 3, 3, 2, 3, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 1, 3, 3, 3, 3, 3, 3, 2};
    const u32 index = self->state;
    return index < 0x22u ? kAnswers[index] : 3u;
}

GT_FUNCTION(0x089200CCu, set_target_vehicle, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> object, u32 index)) {
    GT_FRAME(0x10u);
    self->target_vehicle = get_vehicle_if_type_one(game, self, object, index);
}

// Passes on the member at +0xC with 0.0.
GT_FUNCTION(0x089201B4u, func_089201B4, Void, (Game &game, Ptr<Object_089201B4> self)) {
    const float zero_value = 0.0f;
    const Ptr<Object_08926398> member = address_of(self->smoother);
    func_08926384(game, pointer_cast<Object_08926384>(member), zero_value);
}

// Class_08CC5F00_construct with other constants:
GT_FUNCTION(0x089201C0u, Class_08CC5F00_construct_2, Void, (Game &game, Ptr<Object_0891FC94> self, u32 value, Ptr<Object_0891FC34_3> b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    }
    self->f8 = b;
    self->method_table = methods_08CC5F00;
    self->fC = 0u;
}

GT_FUNCTION(0x08920204u, func_08920204, Void, (Game &game, Ptr<Object_0891FC94> self)) {
    self->fC = 0u;
}

// Initialisers: func_0892020C (the byte at +0x10 and the word at +0xC cleared), init_module_entry(this, a,
// b) (a, flag, 0, b, -1), set_buffer(this, a, b, c) (a, b, c at +0x10, three cleared words),
// reset_to_unit_y (1.0 at +0x4, cleared elsewhere).
GT_FUNCTION(0x0892020Cu, func_0892020C, Void, (Game &game, Ptr<Object_0892020C> self)) {
    self->f10 = 0u;
    self->camera_roll = 0.0f;
}

// Class_08CC5F60_construct(this, a, v): func_08925FE4(this, a), vtable 0x08CC5F60, +0x8 = v, then func_0892020C(this) (tail call).
GT_FUNCTION(0x08920218u, Class_08CC5F60_construct, Void, (Game &game, Ptr<Object_0892020C> self, u32 a1, Ptr<Object_0891FC34_3> value)) {
    {
        GT_FRAME(0x10u);
        (void)func_08925FE4(game, pointer_cast<Object_08925FE4>(self), a1);
    }
    self->method_table = methods_08CC5F60;
    self->f8 = value;
    func_0892020C(game, self);
}

GT_FUNCTION(0x0892025Cu, Class_08CC5F60_construct_2, Void, (Game &game, Ptr<Object_0892020C> self, u32 a1, Ptr<Object_0891FC34_3> value)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0891FC34_3> extra = value;
        func_08925FE4(game, pointer_cast<Object_08925FE4>(self), a1);
        self->method_table = methods_08CC5F60;
        self->f8 = extra;
    }
    func_0892020C(game, self);
}

// Class_08CC5FE0_construct_2 (a0 = object, a2 -> +0xC, a3 -> +8): func_08925FE4(object, a1) stores the vtable and the inherited a1,
// then 0x08CC5FE0 replaces the vtable; v0 ends as that vtable.
GT_FUNCTION(0x08920418u, Class_08CC5FE0_construct_2, Word, (Game &game, Ptr<Object_0891FCD8> self, u32 inherited, Ptr<Object_0891FC34_2> at_0c, Ptr<Object_0891FC34_3> at_08)) {
    GT_FRAME(0x10u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), inherited);
    self->f8 = at_08;
    self->method_table = methods_08CC5FE0;
    self->fC = at_0c;
    return methods_08CC5FE0;
}

GT_FUNCTION(0x08920468u, func_08920468, Void, (Game &)) {
}

// is_slot_usable(this, i) -> whether slot i (0..34) is usable: slots 30..34 only need is_slot_kind_allowed_by_object(this, i); below 30 the virtual +0xC4 of the object
// +0x244 (when set) must agree first.
GT_FUNCTION(0x0892074Cu, is_slot_usable, Word, (Game &game, Ptr<Object_0891FC34_3> self, u32 index)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    if (static_cast<s32>(index) < 0 || !(static_cast<s32>(index) < 35)) return 0u;
    const Ptr<Object_08920064_result> object = self->target_vehicle;
    if (object == 0u) {
        return 1u;
    }
    if (static_cast<s32>(index) < 30) {
        if ((result = call_pointer(game, object->method_table->fC4, {object, index}).v0) == 0u) return result;
    }
    return is_slot_kind_allowed_by_object(game, self, index) != 0u ? 1u : 0u;
}

// Class_08CC5F80_smooth_and_apply_yaw(this, x): smooths the value at +0xC towards the virtual +0x14 (this, x) by 12 * the factor
// at 0x08CDDD68, then rotate_about_y(x, it) — unless the owner's flag +0x24C is set.
GT_FUNCTION(0x089207D4u, Class_08CC5F80_smooth_and_apply_yaw, Void, (Game &game, Ptr<Object_0892063C> self, u32 x)) {
    float target;
    {
        GT_FRAME(0x10u);
        target = call_pointer(game, self->method_table->f14, {self, x}).f0;
    }
    float_before(game, target);
    if (self->f8->f24C != 0u) return;
    const float current = self->yaw;
    const float delta = hot::psp_mul(target - current, hot::psp_mul(g_frame_step, 12.0f));
    const float next = current + delta;
    self->yaw = next;
    float_before(game, delta);  // the original returns with the step still in f0
    rotate_about_y(game, x, next);
}

// Class_08CC5FE0_initialize_object_and_three_regions(_, object): func_08B4E648(object), then func_08B4E9D4(object, object + 0xC0 / + 0x100 /
// + 0x140).
GT_FUNCTION(0x0892085Cu, Class_08CC5FE0_initialize_object_and_three_regions, Void, (Game &game, Ptr<Object_0891FCD8>, u32 object)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B4E648(game, object);
        (void)func_08B4E9D4(game, object, object + 0xC0u);
        func_08B4E9D4(game, object, object + 0x100u);
    }
    func_08B4E9D4(game, object, object + 0x140u);
}

// Class_08CC5EA0_apply_lateral_acceleration_roll(this, out): the camera roll (rotate_about_x) from the car's lateral acceleration (+0x8's
// +0x244 object, virtual +0x24): a log-like curve (compute_natural_log_checked of |a / 9.81| + 1) signed, scaled per side
// and clamped to ±0.1745, smoothed by step_toward_target_3(+0xC).
GT_FUNCTION(0x089208A4u, Class_08CC5EA0_apply_lateral_acceleration_roll, Void, (Game &game, Ptr<Object_089201B4> self, u32 out)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08920064_result> source = self->owner->target_vehicle;
    call_pointer(game, source->method_table->f24, {frame.at(0u), source});
    const float lateral = float_at(game, frame.at(8u));
    const float magnitude = std::bit_cast<float>(std::bit_cast<u32>(lateral / std::bit_cast<float>(0x411CF5C3u)) & 0x7FFFFFFFu) + 1.0f;
    float curve = compute_natural_log_checked(game, magnitude);
    if (lateral < 0.0f) curve = -curve;
    float roll = hot::psp_mul(curve, std::bit_cast<float>(0x3D0EFA35u));
    if (!(0.0f <= curve)) roll = hot::psp_mul(curve, std::bit_cast<float>(0x3D8EFA35u));
    const float low = std::bit_cast<float>(0xBE32B8C2u), high = std::bit_cast<float>(0x3E32B8C2u);
    if (roll < low) roll = low;
    else if (high < roll) roll = high;
    const float smoothed = step_toward_target_3(game, address_of(self->smoother), roll);
    rotate_about_x(game, out, smoothed);
}

// Class_08CC5DC8_reset_camera_state(this): the 13 handles +0x250.. released (call_method_along_chain) and the camera state reset — two
// vectors +0x200 / +0x20C cleared, the distance +0x218 = 50, +0x21C and the flag +0x24E cleared.
GT_FUNCTION(0x089209A8u, Class_08CC5DC8_reset_camera_state, Void, (Game &game, Ptr<Object_0891FC34_3> self)) {
    {
        GT_FRAME(0x20u);
        for (u32 k = 0u; k < 13u; ++k) (void)call_method_along_chain(game, pointer_cast<Object_089262EC>(self->slots[k].f0));
    }
    for (const u32 at : {512u, 516u, 520u, 524u, 532u, 528u}) put(game, self + at, 0u);
    self->camera_state.f18 = 50.0f;
    self->camera_state.f1C = 0u;
    self->f24C[2u] = 0u;
}

// Class_08CC5EC0_reset_vector_and_filters(this): the 4 floats at +0xC..+0x1B come from the virtual +0x24 of the object at +0x8's +0x244
// (zeros without one); then func_08926384(member, 0.0) on the members +0x1C, +0x48, +0x74, +0xA0, +0xCC.
GT_FUNCTION(0x08920BA8u, Class_08CC5EC0_reset_vector_and_filters, Void, (Game &game, Ptr<Object_08920BA8> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08920064_result> source = self->owner->target_vehicle;
    if (source != 0u) {
        (void)call_slot(game, source, 36u, {frame.at(0u), source});
        const u32 y = word(game, frame.at(4u));
        const u32 z = word(game, frame.at(8u));
        const u32 w = word(game, frame.at(12u));
        bits(self->turn.f0) = word(game, frame.at(0u));
        self->turn.fC = w;
        self->turn.f4 = y;
        self->turn.f8 = z;
    } else {
        self->turn.f0 = 0.0f;
        self->turn.fC = 0u;
        self->turn.f4 = 0u;
        self->turn.f8 = 0u;
    }
    for (const u32 offset : {28u, 72u, 116u, 160u, 204u}) (void)func_08926384(game, self + offset, 0.0f);
}

// Constructor. Runs the sub-object constructors, stores the vtables and the fields, calls the vtable slot +8 of nine sub-objects, and returns 5.
GT_FUNCTION(0x08920C68u, Class_08CC5EE0_construct, Word, (Game &game, Ptr<Object_08920C68> obj, u32 base_argument, Ptr<Object_0891FC34_3> value_c, u32 value_8)) {
    GT_FRAME(0x30u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(obj), base_argument);
    obj->method_table = methods_08CC5EE0;
    for (u32 i = 0; i < 3; ++i) Class_08CC6130_construct(game, address_of(obj->f40[i]));
    for (u32 i = 0; i < 3; ++i) Class_08CC6130_construct(game, address_of(obj->f40[i + 3u]));
    for (u32 i = 0; i < 3; ++i) Class_08CC6130_construct(game, address_of(obj->f40[i + 6u]));

    obj->f8 = value_8;
    obj->owner = value_c;
    obj->f10 = 0.0f;
    obj->f18 = 0u;
    obj->f1C = 0u;
    obj->f14 = 0u;
    obj->f20 = 0.0f;
    obj->f2C = 0u;
    obj->f24 = 0u;
    obj->f28 = 0u;
    obj->f30[0u] = 0u;
    obj->f30[3u] = 0u;
    obj->f30[1u] = 0u;
    obj->f30[2u] = 0u;

    const u32 words_at_30 = obj + 0x30u;
    call_address(game, obj->f40[0u].method_table->f8, {obj + 0x40u, data_08CDDCC0, 1u, words_at_30});
    call_pointer(game, obj->f40[1u].method_table->f8, {obj + 0x6Cu, data_08CDDCC0, 1u, words_at_30});
    call_pointer(game, obj->f40[2u].method_table->f8, {obj + 0x98u, data_08CDDCC0, 1u, words_at_30});
    call_pointer(game, obj->f40[3u].method_table->f8, {obj + 0xC4u, data_08CDDCA8, 1u, words_at_30});
    call_pointer(game, obj->f40[4u].method_table->f8, {obj + 0xF0u, data_08CDDCA8, 1u, words_at_30});
    call_pointer(game, obj->f40[5u].method_table->f8, {obj + 0x11Cu, data_08CDDCA8, 1u, words_at_30});
    call_pointer(game, obj->f40[6u].method_table->f8, {obj + 0x148u, data_08CDDC90, 1u, words_at_30});
    call_pointer(game, obj->f40[7u].method_table->f8, {obj + 0x174u, data_08CDDC90, 1u, words_at_30});
    const u32 last_method = obj->f40[8u].method_table->f8;
    call_address(game, last_method, {obj + 0x1A0u, data_08CDDC78, 1u, last_method});

    obj->countdown = 5u;
    return 5u;
}

// Class_08CC5EE0_construct_2(this, value, a2, a3): a constructor. func_08925FE4(this); this[0] = D_08CC5EE0; Class_08CC6130_construct builds the nine sub-objects of 0x2C bytes at this + 0x40, 0x6C, 0x98, 0xC4, 0xF0, 0x11C, 0x148, 0x174 and 0x1A0; this[8] = a3, this[0xC] = a2, the words this[0x10..0x3C) are zero; the virtual slot 8 of each sub-object runs with (sub, name, 1): D_08CDDCC0 for the first three,
// D_08CDDCA8 for the next three, D_08CDDC90 for the next two and D_08CDDC78 for the last; this[0x1CC] = 5. v0 = 5.
GT_FUNCTION(0x08920E78u, Class_08CC5EE0_construct_2, Void, (Game &game, Ptr<Object_08920C68> self, Ptr<Object_08920E78_1> value, Ptr<Object_0891FC34_3> third, u32 fourth)) {
    GT_FRAME(0x30u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    self->method_table = methods_08CC5EE0;
    for (const u32 offset : {0x40u, 0x6Cu, 0x98u, 0xC4u, 0xF0u, 0x11Cu, 0x148u, 0x174u, 0x1A0u}) (void)Class_08CC6130_construct(game, self + offset);
    self->f8 = fourth;
    self->owner = third;
    self->f10 = 0.0f;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f14 = 0u;
    self->f20 = 0.0f;
    self->f2C = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f30[0u] = 0u;
    self->f30[3u] = 0u;
    self->f30[1u] = 0u;
    self->f30[2u] = 0u;
    const auto announce = [&](u32 offset, u32 name) {
        const Ptr<Object_08920E78_sub> sub = self + offset;
        call_address(game, sub->table_pointer->f8, {sub, name, 1u});
    };
    announce(0x40u, data_08CDDCC0);
    announce(0x6Cu, data_08CDDCC0);
    announce(0x98u, data_08CDDCC0);
    announce(0xC4u, data_08CDDCA8);
    announce(0xF0u, data_08CDDCA8);
    announce(0x11Cu, data_08CDDCA8);
    announce(0x148u, data_08CDDC90);
    announce(0x174u, data_08CDDC90);
    announce(0x1A0u, data_08CDDC78);
    self->countdown = 5u;
}

// Class_08CC5EE0_reset_vectors_and_filters(this): clears the three vectors +0x10..+0x3C unless the car (+0xC) is in replay (+0x244),
// resets the nine filters (three rows of three, 44 bytes apart, from +0x40 / +0xC4 / +0x148; virtual +0x10
// with 0) and sets +0x1D0 = 1, +0x1CC = 5.
GT_FUNCTION(0x08921088u, Class_08CC5EE0_reset_vectors_and_filters, Void, (Game &game, Ptr<Object_08920C68> self)) {
    if (self->owner->target_vehicle == 0u) {
        for (u32 at = 16u; at <= 60u; at += 4u) put(game, self + at, 0u);
    }
    {
        GT_FRAME(0x20u);
        for (u32 i = 0u; i < 3u; ++i) {
            for (const u32 base : {64u, 196u, 328u}) {
                const Ptr<Object_08921088_filter> filter = self + base + i * 44u;
                (void)call_address(game, filter->table_pointer->f10, {filter}, {0.0f});
            }
        }
    }
    self->f1D0 = 1u;
    self->countdown = 5u;
}

// Class_08CC5F20_clear_blocks_and_set_flag(this): clears the two 16-byte blocks at +0xC and +0x1C and sets the byte at +0x2C.
GT_FUNCTION(0x089211A0u, Class_08CC5F20_clear_blocks_and_set_flag, Word, (Game &game, Ptr<Object_089211A0> self)) {
    for (u32 offset = 0xCu; offset < 0x2Cu; offset += 0x4u) put(game, self + offset, 0u);
    self->f2C = 1u;
    return 1u;
}

// Class_08CC5F20_construct(this, a, b): func_08925FE4(this, a), vtable 0x08CC5F20, +0x8 = b, Class_08CC5F20_clear_blocks_and_set_flag(this) (tail call).
GT_FUNCTION(0x089211D4u, Class_08CC5F20_construct, Void, (Game &game, Ptr<Object_089211A0> self, u32 value, Ptr<Object_0891FC34_3> b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    }
    self->method_table = methods_08CC5F20;
    self->f8 = b;
    Class_08CC5F20_clear_blocks_and_set_flag(game, self);
}

GT_FUNCTION(0x0892125Cu, Class_08CC5F40_initialize_default_object_fields, Word, (Game &game, Ptr<Object_0892125C> self)) {
    for (u32 offset = 0xCu; offset < 0x2Cu; offset += 4u) put(game, self + offset, 0u);
    self->f2C = 1u;
    return 1u;
}

// Resets the object's parts, reads a vector from the target (or zeroes it) and resets two arrays of three items.
GT_FUNCTION(0x08921318u, Class_08CC5FC0_reset_parts_and_copy_vector, Void, (Game &game, Ptr<Object_08920E78_1> self)) {
    GT_FRAME(0x30u);
    func_08926440(game, address_of(self->ground_x), 0.0f, 0.0f);
    func_08926440(game, address_of(self->ground_y), 0.0f, 0.0f);
    func_08926440(game, address_of(self->pitch_slip), 0.0f, 0.0f);
    func_08926440(game, address_of(self->yaw_slip), 0.0f, 0.0f);
    func_08926384(game, self + 0x118u, 0.0f);
    func_08926384(game, self + 0x174u, 0.0f);
    const Ptr<Object_08920064_result> target = self->f8->target_vehicle;
    const Ptr<Object_089248A8_result> out = address_of(self->f1D0);
    if (target != 0u) {
        call_pointer(game, target->method_table->f24, {frame.at(0u), target});
        const u32 y = word(game, frame.at(0x4u));
        const u32 z = word(game, frame.at(0x8u));
        const u32 w = word(game, frame.at(0xCu));
        const u32 x = word(game, frame.at(0x0u));
        self->f1D0.f0 = x;
        out->w = w;
        out->y = y;
        out->z = z;
    } else {
        self->f1D0.f0 = 0u;
        out->w = 0u;
        out->y = 0u;
        out->z = 0u;
    }
    u32 item = self;
    Ptr<Object_08926398> first = address_of(self->filters[0u]);
    Ptr<Object_08926398> second = address_of(self->filters[3u]);
    for (u32 i = 0; i < 3u; ++i) {
        call_pointer(game, word(game, word(game, item + 0x1E0u) + 0x10u), {first}, {0.0f});
        ++first;
        call_pointer(game, word(game, word(game, item + 0x264u) + 0x10u), {second}, {0.0f});
        ++second;
        item += 0x2Cu;
    }
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08921584 (state = the object): the virtual queries and the two clamps described at the top of the file.
GT_FUNCTION(0x08921584u, update_from_input, Void, (Game &game, Ptr<Object_08920468> state)) {
    const Ptr<Object_08920468> self = state;   // s1
    GT_FRAME(0x20u);
    // 0x089260EC answers the object the eight virtual queries go to (state+8 holds it).
    Ptr<Object_08921584_object> object = func_089260EC(game, pointer_cast<Object_089260EC>(self->f8));  // s0
    // Slot 0x30: two rate queries; each answer arrives in f0 and is moved into f23/f22 in the *next* call's delay slot,
    // so f23 holds the first answer and f22 the second.
    const float answer_5 = call_pointer(game, object->table_pointer->f30, {object, 0u}).f0;
    const float answer_first = answer_5;   // f23
    const float answer_6 = call_pointer(game, object->table_pointer->f30, {object, 4u}).f0;
    const float answer_second = answer_6;  // f22
    // Slot 0x1C: the four signs (1, 2, 3, 4) become +-0.5 or 0 into f21/f20, then the two flags at 0x13/0x12.
    float scale_x = float_of(0xBF000000u);  // f21 = -0.5
    const u32 answer = call_pointer(game, object->table_pointer->f1C, {object, 1u}).v0;
    if (answer == 0u) scale_x = 0.0f;
    const u32 answer_2 = call_pointer(game, object->table_pointer->f1C, {object, 2u}).v0;
    if (answer_2 != 0u) scale_x = float_of(0x3F000000u);
    float scale_y = float_of(0xBF000000u);  // f20 = -0.5, set before the query below
    const u32 answer_3 = call_pointer(game, object->table_pointer->f1C, {object, 3u}).v0;
    if (answer_3 == 0u) scale_y = 0.0f;
    const u32 answer_4 = call_pointer(game, object->table_pointer->f1C, {object, 4u}).v0;
    if (answer_4 != 0u) scale_y = float_of(0x3F000000u);
    const u32 flag_13 = call_pointer(game, object->table_pointer->f1C, {object, 0x13u}).v0;  // s2
    const u32 flag_12 = call_pointer(game, object->table_pointer->f1C, {object, 0x12u}).v0;  // v1
    if (self->f34 == 0u) {
        if (flag_13 != 0u) {
            // 0x089216B4: the height at +0x30 follows the rate, clamped into [1e-6, 180]; +0x14 drifts by 0.01 * scale_y.
            const float drift = hot::psp_mul(scale_y, float_of(0xBC23D70Au));  // f20 * -0.01
            const float step = scale_x / float_of(0x40400000u);            // f21 / 3
            self->drift += drift;
            float value = self->f30 + step;
            const float low = float_of(0x358637BDu);   // 1e-6
            const float high = float_of(0x43340000u);  // 180
            if (value < low) value = low;
            if (high < value) value = high;
            self->f30 = value;
        } else if (flag_12 != 0u) {
            // 0x0892172C: the two rates move the position at +0x1C/+0x20.
            const float move_x = hot::psp_mul(scale_y + answer_first, float_of(0x3CA3D70Au));   // (f20 + f23) * 0.02
            const float move_y = hot::psp_mul(scale_x + answer_second, float_of(0xBCA3D70Au));  // (f21 + f22) * -0.02
            self->translation_x += move_x;
            self->translation_y += move_y;
        } else {
            // 0x08921770: the idling path: +0x2C drifts and stops at 0, then the two angles wrap into [-pi, pi].
            float speed = self->speed + hot::psp_mul(scale_x, float_of(0x3DCCCCCDu));  // f21 * 0.1
            if (speed < 0.0f) speed = 0.0f;
            self->speed = speed;
            const float pi = float_of(0x40490FDBu);
            const float two_pi = float_of(0x40C90FDBu);
            float yaw = self->yaw + hot::psp_mul(answer_second, float_of(0x3CA3D70Au));
            if (pi < yaw) yaw = yaw - two_pi;
            else if (yaw < -pi) yaw = yaw + two_pi;
            self->yaw = yaw;
            float pitch = self->pitch + hot::psp_mul(answer_first, float_of(0x3CA3D70Au));
            if (pi < pitch) pitch = pitch - two_pi;
            else if (pitch < -pi) pitch = pitch + two_pi;
            self->pitch = pitch;
        }
    }
    // 0x0892189C: slot 0x28 with 0x1C toggles the flag at +0x34; with 0x1B it resets both vectors, the angles and the flag.
    if (call_pointer(game, object->table_pointer->f28, {object, 0x1Cu}).v0 != 0u) {
        self->f34 = self->f34 ^ 1u;
    }
    if (call_pointer(game, object->table_pointer->f28, {object, 0x1Bu}).v0 != 0u) {
        for (u32 offset = 0xCu; offset < 0x2Cu; offset += 4u) put(game, self + offset, 0u);
        self->f30 = float_of(0x42480000u);  // 50
        self->speed = float_of(0x40A00000u);  // 5
        self->f34 = 0u;
    }
      // v0 = the object at +0xC (0x089218D8, the exit's delay slot)
}

GT_FUNCTION(0x08921944u, init_static_vector_constants, Word, (Game &game, u32 construct, u32 priority)) {
    // Static initialiser of five 4-float constants.
    if (construct != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    g_08CF287C = 0u;
    g_camera_shared_scale_50 = 50.0f;
    g_08CF286C = 0u;
    g_08CF2854 = 100.0f;
    g_08CF285C = 0u;
    g_camera_orientation_scale_20 = 10.0f;
    g_08CF2844 = 20.0f;
    g_08CF284C = 0u;
    g_camera_third_scale_30 = 20.0f;
    g_camera_orientation_value_58 = 100.0f;
    g_08CF2878 = 0u;
    g_camera_shared_scale_20 = 10.0f;
    g_08CF2868 = 0u;
    g_camera_orientation_scale_30 = 20.0f;
    g_08CF2858 = 0u;
    g_08CF2848 = 0u;
    return 0xFFFFu;
}

// Builds the state flag word from the object's mode and option bytes.
GT_FUNCTION(0x089219E8u, Class_08CC5DC8_build_state_flags, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    const u32 mode = self->state;
    u32 flags = self->camera_state.f1C;
    const auto byte = [&game, self](u32 offset) { return static_cast<u32>(u8_at(game, self + offset)); };
    u32 paused;
    if (mode == 0u) {
        flags &= ~1u;
        paused = byte(0x24Cu);
        if (paused != 0u) flags |= 4u;
        else if (byte(0x24Du) != 0u) flags |= 4u;
        else if (byte(0x24Fu) != 0u) flags |= 4u;
        else flags |= 0x14u;
    } else if (mode == 5u) {
        paused = byte(0x24Cu);
        flags &= ~1u;
    } else if (mode == 26u) {
        paused = byte(0x24Cu);
        if (paused != 0u) {
            flags &= ~1u;
        } else if (byte(0x24Du) != 0u) {
            flags = (flags | 0x20u) & ~1u;
        } else if (byte(0x24Fu) != 0u) {
            flags |= 0x20u;
        } else {
            flags |= 0x30u;
        }
        flags |= 0x20u;
    } else {
        if (mode == 28u || mode == 29u || mode == 31u || mode == 32u) flags |= 0x60u;
        paused = byte(0x24Cu);
        if (mode - 0x1Eu < 3u) flags |= 0x800u;
    }
    const u32 kind = self->kind;
    if (paused != 0u) flags |= 0x400u;
    if ((kind == 3u || kind == 5u) && byte(0x24Eu) != 0u) flags &= ~1u;
    return flags;
}

// Class_08CC5FA0_handle_view_buttons(this): the input object func_089260EC(+0x8) gives: buttons 8 / 16 (its virtual +0x8)
// trigger update_second_view_record(+0x8, 10 / 11) and set the owner's byte +0x24D.
GT_FUNCTION(0x08921D18u, Class_08CC5FA0_handle_view_buttons, Void, (Game &game, Ptr<Object_0891FD28> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08921D18_input> input = func_089260EC(game, pointer_cast<Object_089260EC>(self->f8));
    for (const auto [button, action] : {std::pair{8u, 10u}, std::pair{16u, 11u}}) {
        if (call_pointer(game, input->table_pointer->f8, {input, button}).v0 == 0u) continue;
        (void)update_second_view_record(game, self->f8, action);
        self->f8->f24C[1u] = 1u;
    }
}

// Class_08CC5F00_update_replay_view(this, camera): resets the camera's second matrix (+0x100, func_08B4E648) and, for a replay
// view (the object func_089260EC gives answers 2 or 4 to its virtual +0x8), sets up the car's (+0x8) view
// by its kind (+0x1FC: 7, 26 and 5 through update_first_view_record; 26 and others turn both matrices by pi); the flag
// +0xC follows, the camera's +0xB0 is set when it changed, the car's +0x24C while it is on.
GT_FUNCTION(0x08921E24u, Class_08CC5F00_update_replay_view, Void, (Game &game, Ptr<Object_0891FC94> self, Ptr<Object_08921E24_1> camera)) {
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    GT_FRAME(0x20u);
    const Ptr<Object_08921E24_view> view = func_089260EC(game, pointer_cast<Object_089260EC>(self->f8));
    const u32 before = self->fC;
    self->fC = 0u;
    (void)func_08B4E648(game, camera + 256u);
    if (call_pointer(game, view->f0->f8, {view, 2u}).v0 != 0u || call_pointer(game, view->f0->f8, {view, 4u}).v0 != 0u) {
        const Ptr<Object_0891FC34_3> car = self->f8;
        const u32 kind = car->state;
        if (kind == 7u) {
            (void)update_first_view_record(game, car, 8u);
        } else if (kind == 5u) {
            (void)update_first_view_record(game, car, 9u);
        } else {
            if (kind == 26u) (void)update_first_view_record(game, car, 0u);
            (void)rotate_about_y(game, camera + 256u, kPi);
            (void)rotate_about_y(game, camera, kPi);
        }
        self->fC = 1u;
    }
    if (self->fC != before) camera->view_changed_flag = 1u;
    if (self->fC != 0u) self->f8->f24C[0u] = 1u;
}

// One step of the camera shake applied to `target`: sums wheel slope/bump roughness, random ground kicks filtered at
// self+0x10 / +0x3C, mode-1 slip kicks (+0xC0 / +0xEC), mode-1/2 engine shake (+0x118 / +0x174), and mode-2 body sway
// slerped at 0x08CDDD68 through the filter pairs at +0x1E0 / +0x264; then feeds pitch (rotate_about_y) and yaw (rotate_about_x).
GT_FUNCTION(0x089223B8u, Class_08CC5FC0_apply_camera_shake, Word, (Game &game, Ptr<Object_08920E78_1> self, u32 target)) {
    GT_FRAME(0x110u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_38, 0x38u);
    GT_LOCAL(float, local_48, 0x48u);
    put(game, frame.at(0xA8u), target);
    const auto car = [&] { return u32(self->f8->target_vehicle); };
    const auto random = [&] {
        const u32 generator = step_random_state(game, &g_08CF28A8);
        return convert_bits_to_unit_float(game, generator);
    };
    const auto copy4 = [&](u32 to, u32 from) {
        for (u32 k = 0u; k < 16u; k += 4u) put(game, to + k, word(game, from + k));
    };
    const float weight = self->fC == 1u ? std::bit_cast<float>(0x3F333333u) : std::bit_cast<float>(0x3E99999Au);
    const float quarter_turn = std::bit_cast<float>(0x3FC90FDBu);
    float roughness = 0.0f;
    for (u32 index = 0u;; ++index) {
        const u32 count = call_virtual(game, car(), 0x8Cu, {car()}).v0;
        if (!(signed_of(index) < signed_of(count))) break;
        if (call_virtual(game, car(), 0x9Cu, {car(), index}).v0 == 0u) continue;
        float slope = std::fabs(call_virtual(game, car(), 0xA4u, {car(), index}).f0 / quarter_turn);
        if (1.0f < slope) slope = 2.0f - slope;
        slope = slope + roughness;
        const float bump = call_virtual(game, car(), 0xA8u, {car(), index}).f0;
        roughness = slope + std::fabs(psp_mul(weight, bump));
    }
    float kick_x = 0.0f;
    float kick_y = 0.0f;
    if (random() < 0.5f) {
        kick_x = psp_mul(psp_mul(roughness, random() - 0.5f), 250.0f);
        kick_y = psp_mul(psp_mul(roughness, random() - 0.5f), 250.0f);
    }
    const float ground_x = Class_08CC61C0_update_and_get_clamped(game, address_of(self->ground_x), kick_x);
    const float ground_y = Class_08CC61C0_update_and_get_clamped(game, address_of(self->ground_y), kick_y);
    const float speed = call_virtual(game, car(), 0x14u, {car()}).f0;
    float scale = std::bit_cast<float>(0x3DAAAAABu);
    if (!(speed < 10.0f)) scale = 120.0f < speed ? 1.0f : speed / 120.0f;
    const float yaw_ground = psp_mul(psp_mul(ground_y, 8.0f), scale);
    const float pitch_ground = psp_mul(ground_x + ground_x, scale);
    float pitch_slip = 0.0f;
    float yaw_slip = 0.0f;
    if (self->fC == 1u) {
        call_virtual(game, car(), 0xACu, {car(), address_of(local_0), address_of(local_4)});
        float ratio = 0.0f;
        if (!(local_4 == 0.0f)) ratio = local_0 / local_4;
        call_virtual(game, car(), 0xB0u, {car(), frame.at(8u), address_of(local_C), frame.at(0x10u), frame.at(0x14u), frame.at(0x18u)});
        const float product = psp_mul(local_C, float_at(game, frame.at(0x18u)));
        float slip = 0.0f;
        if (1.0f < call_virtual(game, car(), 0xB4u, {car()}).f0) {
            slip = psp_mul(ratio, std::fabs(product / call_virtual(game, car(), 0xB4u, {car()}).f0));
        }
        const float first = random();
        const float second = random();
        const float slip_x = psp_mul(slip, first - 0.5f);
        const float slip_y = psp_mul(slip, second - 0.5f);
        pitch_slip = psp_mul(Class_08CC61C0_update_and_get_clamped(game, address_of(self->pitch_slip), psp_mul(slip_x, 250.0f)),
                              std::bit_cast<float>(0x3CF5C28Fu));
        yaw_slip = psp_mul(Class_08CC61C0_update_and_get_clamped(game, address_of(self->yaw_slip), psp_mul(slip_y, 250.0f)),
                           std::bit_cast<float>(0x3DCCCCCDu));
    }
    float pitch_engine = 0.0f;
    float yaw_engine = 0.0f;
    if (self->fC != 0u) {
        float pitch_weight = std::bit_cast<float>(0x3F666666u);
        float yaw_weight = pitch_weight;
        const float engine = call_virtual(game, car(), 0xB8u, {car()}).f0;
        if (self->fC != 2u) {
            pitch_weight = 0.1f;
            yaw_weight = 0.1f;
        }
        const float first = random();
        const float second = random();
        const float shake_x = psp_mul(engine, first - 0.5f);
        const float shake_y = psp_mul(engine, second - 0.5f);
        pitch_engine = Class_08CC6198_step_angle_follower(game, address_of(self->pitch_engine), psp_mul(pitch_weight, shake_x), 1.0f);
        yaw_engine = Class_08CC6198_step_angle_follower(game, address_of(self->yaw_engine), psp_mul(yaw_weight, shake_y), 1.0f);
    }
    float pitch_sway = 0.0f;
    float yaw_sway = 0.0f;
    if (self->fC == 2u) {
        const u32 object = car();
        const Ptr<Object_089248A8_result> rest = address_of(self->f1D0);
        const u32 forces = frame.at(0x58u);
        put(game, frame.at(0xA0u), object);
        put(game, frame.at(0xA4u), rest);
        call_virtual(game, word(game, frame.at(0xA0u)), 0x24u, {forces, word(game, frame.at(0xA0u))});
        copy4(address_of(local_38), forces);
        subtract_vector4(game, &local_38, &local_38, word(game, frame.at(0xA4u)));
        copy4(address_of(local_48), address_of(local_38));
        divide_vector4_by_scalar(game, &local_48, g_frame_step);
        copy4(frame.at(0x78u), address_of(local_48));
        for (u32 axis = 0u; axis < 3u; ++axis) {
            const Ptr<float> force = forces + axis * 4u;
            const u32 turn = frame.at(0x78u) + axis * 4u;
            const u32 lean = frame.at(0x68u) + axis * 4u;
            const u32 twist = frame.at(0x88u) + axis * 4u;
            const float g = *force / std::bit_cast<float>(0x411CF5C3u);
            put_float(game, lean, g);
            const float lean_value = compute_natural_log_checked(game, std::fabs(g) + 1.0f);
            put_float(game, lean, lean_value);
            if (*force < 0.0f) put_float(game, lean, -lean_value);
            const float twist_value = compute_natural_log_checked(game, psp_mul(std::fabs(float_at(game, turn)), 0.5f) + 1.0f);
            put_float(game, twist, twist_value);
            if (float_at(game, turn) < 0.0f) put_float(game, twist, -twist_value);
            const Ptr<Object_08926398> first_filter = address_of(self->filters[axis]);
            const float sway = call_virtual(game, first_filter, 0x14u, {first_filter}, {psp_mul(float_at(game, lean), std::bit_cast<float>(0x3E32B8C2u))}).f0;
            const Ptr<Object_08926398> second_filter = address_of(self->filters[axis + 3u]);
            const float roll = call_virtual(game, second_filter, 0x14u, {second_filter}, {psp_mul(float_at(game, twist), std::bit_cast<float>(0x3CD67750u))}).f0;
            put_float(game, frame.at(0x1Cu) + axis * 4u, sway + roll);
        }
        pitch_sway = float_at(game, frame.at(0x1Cu));
        yaw_sway = float_at(game, frame.at(0x20u));
        call_virtual(game, word(game, frame.at(0xA0u)), 0x24u, {frame.at(0x28u), word(game, frame.at(0xA0u))});
        const Ptr<Vector4> end_rest = word(game, frame.at(0xA4u));
        end_rest->x = float_at(game, frame.at(0x28u));
        end_rest->w = float_at(game, frame.at(0x34u));
        end_rest->y = float_at(game, frame.at(0x2Cu));
        end_rest->z = float_at(game, frame.at(0x30u));
    }
    const float degree = std::bit_cast<float>(0x3C8EFA35u);
    rotate_about_y(game, word(game, frame.at(0xA8u)), psp_mul(pitch_sway + (pitch_engine + (pitch_slip + pitch_ground)), degree));
    return rotate_about_x(game, word(game, frame.at(0xA8u)), psp_mul(yaw_sway + (yaw_engine + (yaw_slip + yaw_ground)), degree));
}

// 0x08922AD4: 0x0892025C(a0) then the vtable 0x08CC5F80 at +0.
GT_FUNCTION(0x08922AD4u, Class_08CC5F80_construct, Word, (Game &game, Ptr<Object_0892063C> self, u32 a1, Ptr<Object_0891FC34_3> value)) {
    GT_FRAME(0x10u);
    Class_08CC5F60_construct_2(game, pointer_cast<Object_0892020C>(self), a1, value);
    self->method_table = pointer_cast<Object_0892063C_0>(methods_08CC5F80);
    return methods_08CC5F80;
}

// Runs Class_08CC5F60_construct_2 on the object, then sets its vtable to 0x08CC5F80.
GT_FUNCTION(0x08922B04u, Class_08CC5F80_construct_2, Void, (Game &game, Ptr<Object_0892063C> self, Ptr<Object_0891FC94> first, Ptr<Object_0891FC34_3> second)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC5F60_construct_2(game, pointer_cast<Object_0892020C>(self), first, second);
    }
    self->method_table = pointer_cast<Object_0892063C_0>(methods_08CC5F80);
}

// The parent takes this/value/a2/a3; the vtable at +0, a2 at +0x8, the member at +0xC rebuilt, and the object continues
// through 08926488 with (member, constant, 1).
GT_FUNCTION(0x08922B34u, Class_08CC5EA0_construct, Word, (Game &game, Ptr<Object_089201B4> self, u32 value, Ptr<Object_0891FC34_3> argument_value)) {
    GT_FRAME(0x10u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    self->method_table = methods_08CC5EA0;
    Class_08CC6130_construct(game, address_of(self->smoother));
    self->owner = argument_value;
    frame.close();
    return set_values_and_notify(game, self + 0xCu, &g_08CDDD20, 1u);
}

// Class_08CC5EA0_construct_2(this, a, b): func_08925FE4(this, a), vtable 0x08CC5EA0, Class_08CC6130_construct(this + 0xC), +0x8 = b, then
// set_values_and_notify(this + 0xC, 0x08CDDD20, 1) (tail call).
GT_FUNCTION(0x08922B98u, Class_08CC5EA0_construct_2, Void, (Game &game, Ptr<Object_089201B4> self, Ptr<Object_0891FC34> value, Ptr<Object_0891FC34_3> b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
        self->method_table = methods_08CC5EA0;
        (void)Class_08CC6130_construct(game, address_of(self->smoother));
    }
    self->owner = b;
    set_values_and_notify(game, self + 12u, &g_08CDDD20, 1u);
}

// 0x08922BFC: constructor — five sub-objects at +0x1C..+0xCC, each initialised then given a name constant; the last is a tail call.
GT_FUNCTION(0x08922BFCu, Class_08CC5EC0_construct, Word, (Game &game, Ptr<Object_08920BA8> self, u32 value, Ptr<Object_0891FC34_3> third)) {
    GT_FRAME(0x20u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    self->method_table = methods_08CC5EC0;
    for (const u32 offset : {0x1Cu, 0x48u, 0x74u, 0xA0u, 0xCCu}) {
        Class_08CC6130_construct(game, self + offset);
    }
    self->owner = third;
    set_values_and_notify(game, self + 0x1Cu, &g_08CDDD08, 1u);
    set_values_and_notify(game, self + 0x48u, &g_08CDDCD8, 1u);
    set_values_and_notify(game, self + 0x74u, &g_08CDDCF0, 1u);
    set_values_and_notify(game, self + 0xA0u, &g_08CDDCF0, 1u);
    frame.close();
    return set_values_and_notify(game, self + 0xCCu, &g_08CDDCF0, 1u);
}

GT_FUNCTION(0x08922EB8u, Class_08CC5E20_build_matrix_from_node_pose, Void, (Game &game, Ptr<u32>, Ptr<Object_08922EB8_1> node)) {
    // Builds a translation matrix from +0x40 of the node in a1, then applies the rotations at +0x50.
    GT_FRAME(0x50u);
    const u32 matrix = frame.at(0u);
    const Ptr<Object_08922EB8_position> position = address_of(node->position);
    const Ptr<Object_08922EB8_angles> angles = address_of(node->f50);
    const float x = node->position.f0;
    const float z = position->position_z;
    const float y = position->position_y;
    put_float(game, matrix + 0x30u, x);
    put_float(game, matrix + 0x34u, y);
    put_float(game, matrix + 0x38u, z);
    put_float(game, matrix + 0x3Cu, 1.0f);
    put_float(game, matrix, 1.0f);
    put_float(game, matrix + 0x14u, 1.0f);
    put_float(game, matrix + 0x28u, 1.0f);
    put(game, matrix + 0x10u, 0u);
    put(game, matrix + 0x20u, 0u);
    put(game, matrix + 4u, 0u);
    put(game, matrix + 0x24u, 0u);
    put(game, matrix + 8u, 0u);
    put(game, matrix + 0x18u, 0u);
    put(game, matrix + 0xCu, 0u);
    put(game, matrix + 0x1Cu, 0u);
    put(game, matrix + 0x2Cu, 0u);
    func_08B4E9D4(game, node, matrix);
    rotate_about_y(game, node, angles->rotation_y);
    rotate_about_x(game, node, node->f50.f0);
    rotate_about_z(game, node, -angles->rotation_z);
}

GT_FUNCTION(0x08922F70u, Class_08CC5E40_build_matrix_from_object_pose, Word, (Game &game, Ptr<u32>, Ptr<Object_0886CBE8_1> object)) {
    GT_FRAME(0x50u);
    {
        u32 at_given = frame.at(0u);
        float x = object->position.x;
        float y = object->position.y;
        float z = object->position.z;
        for (u32 i = 0; i < 16u; ++i) put(game, at_given + 4u * i, 0u);
        const u32 one = std::bit_cast<u32>(1.0f);
        put(game, at_given + 0x0u, one);
        put(game, at_given + 0x14u, one);
        put(game, at_given + 0x28u, one);
        put(game, at_given + 0x3Cu, one);
        put(game, at_given + 0x30u, std::bit_cast<u32>(x));
        put(game, at_given + 0x34u, std::bit_cast<u32>(y));
        put(game, at_given + 0x38u, std::bit_cast<u32>(z));
        (void)func_08B4E9D4(game, object, at_given);
    }
    (void)rotate_about_y(game, object, object->rotation_y);
    return rotate_about_x(game, object, object->rotation_x);
}

// Camera matrices: Class_08CC5E60_set_fixed_view_matrix(_, object) (translation (0, 4, 10), then
// rotate_about_x(object, -0.349)), Class_08CC5E40_build_matrix_from_object_pose(_, object) (translation object's +0x40, then
// rotate_about_y(+0x54) and rotate_about_x(+0x50)).
GT_FUNCTION(0x0892300Cu, Class_08CC5E60_set_fixed_view_matrix, Word, (Game &game, Ptr<u32>, u32 object)) {
    GT_FRAME(0x50u);
    {
        u32 at_given = frame.at(0u);
        for (u32 i = 0; i < 16u; ++i) put(game, at_given + 4u * i, 0u);
        const u32 one = std::bit_cast<u32>(1.0f);
        put(game, at_given + 0x0u, one);
        put(game, at_given + 0x14u, one);
        put(game, at_given + 0x28u, one);
        put(game, at_given + 0x3Cu, one);
        put(game, at_given + 0x30u, std::bit_cast<u32>(0.0f));
        put(game, at_given + 0x34u, std::bit_cast<u32>(4.0f));
        put(game, at_given + 0x38u, std::bit_cast<u32>(10.0f));
        (void)func_08B4E9D4(game, object, at_given);
    }
    return rotate_about_x(game, object, std::bit_cast<float>(0xBEB2B8C2u));
}

// Class_08CC5E80_build_camera_view_matrix(self, obj): builds the view of a camera. flags = self[0xC]; the position p = self[0x10] (words at +0, +4, +8: the sp[0], sp[4], sp[8] it is copied to when flags & 2 / flags & 1). An identity 4x4 matrix at sp + 0x20 gets the translation {sp[0], sp[4], sp[8], 1.0f} in its last row (sp + 0x50..0x5C) and is handed to func_08B4E9D4(obj + 0x140, matrix); when self[8][0x1FC] == 1 the matrix is rebuilt with the translation {0, 0x3E851EB8, 0x40266666, 1.0f} and handed again.
// The floats sp[0xC], sp[0x10], sp[0x14] = p[0xC], p[0x10], p[0x14] (sp[0xC] = 0xBD23D70A when self[8][0x1FC] == 1; negated when flags & 0x10 and the byte self[8][0x24C] is set). flags & 4 runs rotate_about_y(obj + 0x140, f12 = sp[0x10]), rotate_about_x(.., sp[0xC]) and rotate_about_z(.., sp[0x14]); flags & 8 rotate_about_x(.., sp[0xC]) (flags re-read after each group); flags & 0x20 sets obj[0x70] = 2 * compute_arctangent_2(f12 = 1.0f / p[0x18]) * 0x42652EE1. func_08B4E9D4(obj, obj + 0x140) ends: the result is its v0.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if ((flags & 1u) != 0u) {`; `if (word(rt, scene + 0x1FCu) == 1u) {`; `if (word(rt, scene + 0x1FCu) == 1u) put(rt, frame.at(0xCu), 0xBD23D70Au);`; `if ((flags & 0x10u) != 0u && byte_u(rt, scene + 0x24Cu) != 0u) put_float(rt, frame.at(0xCu), -float_at...`
GT_FUNCTION(0x089230A4u, Class_08CC5E80_build_camera_view_matrix, Void, (Game &game, Ptr<Object_0891FC34> self, Ptr<Object_089230A4_1> obj)) {
    const u32 view = obj + 0x140u;
    GT_FRAME(0x90u);
    u32 flags = self->flags;
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, frame.at(offset), 0u);
    if ((flags & 1u) != 0u) {
        const Ptr<Object_0891FC34_2> position = self->position;
        put(game, frame.at(4u), position->f4);
        put(game, frame.at(8u), position->f8);
    }
    if ((flags & 2u) != 0u) put(game, frame.at(0u), self->position->f0);
    const u32 matrix = frame.at(0x20u);
    const auto build = [&](u32 x, u32 y, u32 z) {
        put_float(game, frame.at(0x20u), 1.0f);
        put(game, frame.at(0x30u), 0u);
        put(game, frame.at(0x40u), 0u);
        put(game, frame.at(0x24u), 0u);
        put_float(game, frame.at(0x34u), 1.0f);
        put(game, frame.at(0x44u), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x38u), 0u);
        put_float(game, frame.at(0x48u), 1.0f);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x3Cu), 0u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x50u), x);
        put(game, frame.at(0x54u), y);
        put(game, frame.at(0x58u), z);
        put_float(game, frame.at(0x5Cu), 1.0f);
    };
    build(word(game, frame.at(0u)), word(game, frame.at(4u)), word(game, frame.at(8u)));
    func_08B4E9D4(game, view, matrix);
    Ptr<Object_0891FC34_3> scene = self->scene;
    if (scene->state == 1u) {
        build(0u, 0x3E851EB8u, 0x40266666u);
        func_08B4E9D4(game, view, matrix);
        scene = self->scene;
    }
    const Ptr<Object_0891FC34_2> position = self->position;
    put(game, frame.at(0xCu), position->fC);
    put(game, frame.at(0x14u), position->f14);
    put(game, frame.at(0x10u), position->f10);
    if (scene->state == 1u) put(game, frame.at(0xCu), 0xBD23D70Au);
    flags = self->flags;
    if ((flags & 0x10u) != 0u && scene->f24C[0u] != 0u) put_float(game, frame.at(0xCu), -float_at(game, frame.at(0xCu)));
    if ((flags & 4u) != 0u) {
        rotate_about_y(game, view, float_at(game, frame.at(0x10u)));
        rotate_about_x(game, view, float_at(game, frame.at(0xCu)));
        rotate_about_z(game, view, float_at(game, frame.at(0x14u)));
        flags = self->flags;
    }
    if ((flags & 8u) != 0u) {
        rotate_about_x(game, view, float_at(game, frame.at(0xCu)));
        flags = self->flags;
    }
    if ((flags & 0x20u) != 0u) {
        const float focal = 1.0f / self->position->f18;
        const float half_angle = compute_arctangent_2(game, focal);
        obj->view_angle_degrees = hot::psp_mul(half_angle + half_angle, std::bit_cast<float>(0x42652EE1u));
    } else {
          // the andi v0, v1, 0x20 of the asm: the last call sees v0 = 0
    }
    func_08B4E9D4(game, obj, view);
}

// Class_08CC5EC0_apply_body_tilt(self, matrix): the body-tilt matrix of a car view. The owner (self+8)->+0x244 gives its velocity
// (slot 0x24 into a 4-float vector) and speed (slot 0x14); set_values_and_notify(self+0x48, {0x08CF3668 x/y/z, 0x08CDDD38
// +0xC..+0x14}, 0) and the velocity turned by self+0xC (subtract_vector4) and scaled by 0x08CDDD68 (divide_vector4_by_scalar) give
// two vectors whose lanes are compressed by compute_natural_log_checked(|v| / 9.81 + 1) and compute_natural_log_checked(|v| x 0.5 + 1), sign
// kept. Those drive the filtered angles self+0x1C / +0x48 / +0x74 / +0xA0 / +0xCC (step_toward_target_3), faded in below
// speed 5 and boosted up to x4 above 100; the matrix gets the two roll offsets, the yaw (rotate_about_z) and pitch
// (rotate_about_x) and the offset back. Ends storing the slot-0x24 vector at self+0xC.
GT_FUNCTION(0x0892331Cu, Class_08CC5EC0_apply_body_tilt, Void, (Game &game, Ptr<Object_08920BA8> self, u32 matrix)) {
    GT_FRAME(0x130u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const auto copy4 = [&](u32 to, u32 from) {
        for (u32 i = 0u; i < 16u; i += 4u) put(game, at(to + i), word(game, at(from + i)));
    };
    const float gravity = std::bit_cast<float>(0x411CF5C3u);
    const Ptr<Object_08920064_result> owner = self->owner->target_vehicle;
    const Ptr<Object_0892331C_turn> turn = address_of(self->turn);
    put(game, at(0xD0u), self + 0x48u);
    call_virtual(game, owner, 0x24u, {at(0x30u), owner});
    const float speed = call_slot(game, owner, 0x14u, {owner}).f0;
    const Ptr<Object_0892331C_tuning> tuning = pointer_cast<Object_0892331C_tuning>(&g_tuning_parameters);
    const Ptr<Object_0892331C_table> table = &g_body_tilt_table;
    put(game, at(0x7Cu), table->fC);
    put(game, at(0x80u), table->f10);
    put(game, at(0x84u), table->f14);
    put(game, at(0x78u), tuning->f8);
    const float lift = tuning->lift;
    const float pitch_gain = tuning->pitch_gain;
    put(game, at(0x70u), tuning->f0);
    put(game, at(0x74u), tuning->f4);
    set_values_and_notify(game, word(game, at(0xD0u)), at(0x70u), 0u);
    copy4(0x10u, 0x30u);
    subtract_vector4(game, at(0x10u), at(0x10u), address_of(turn->f0));
    copy4(0x20u, 0x10u);
    divide_vector4_by_scalar(game, at(0x20u), g_frame_step);
    copy4(0x50u, 0x20u);
    for (u32 i = 0u; i < 3u; ++i) {
        const float a = float_at(game, at(0x30u + i * 4u));
        const float ratio = a / gravity;
        put_float(game, at(0x40u + i * 4u), ratio);
        const float answer_2 = compute_natural_log_checked(game, std::fabs(ratio) + 1.0f);
        put_float(game, at(0x40u + i * 4u), a < 0.0f ? -answer_2 : answer_2);
        const float b = float_at(game, at(0x50u + i * 4u));
        const float answer_3 = compute_natural_log_checked(game, hot::psp_mul(std::fabs(b), 0.5f) + 1.0f);
        put_float(game, at(0x60u + i * 4u), b < 0.0f ? -answer_3 : answer_3);
    }
    float slope = float_at(game, at(0x48u));
    slope = hot::psp_mul(slope, std::bit_cast<float>(0.0f <= slope ? 0x3D0EFA35u : 0x3D567750u));
    const float pitch_scale = hot::psp_mul(pitch_gain, std::bit_cast<float>(0x3C8EFA35u));
    const float forward = hot::psp_mul(float_at(game, at(0x40u)), pitch_scale);
    float pitch = step_toward_target_3(game, address_of(self->tilt_filters[0u]), slope);
    float yaw = step_toward_target_3(game, word(game, at(0xD0u)), forward);
    const float roll_input = hot::psp_mul(float_at(game, at(0x68u)), std::bit_cast<float>(0x3C0EFA35u));
    float side = hot::psp_mul(float_at(game, at(0x60u)), std::bit_cast<float>(0xBA83126Fu));
    float lean = hot::psp_mul(float_at(game, at(0x64u)), std::bit_cast<float>(0x3A83126Fu));
    if (100.0f < speed) {
        float boost = speed / 100.0f;
        if (boost < 0.0f) boost = 0.0f;
        else if (4.0f < boost) boost = 4.0f;
        lean = hot::psp_mul(lean, boost);
    }
    pitch = pitch + step_toward_target_3(game, address_of(self->tilt_filters[2u]), roll_input);
    if (speed < 5.0f) {
        float fade = speed / 5.0f;
        fade = hot::psp_mul(fade, fade);
        lean = hot::psp_mul(lean, fade);
        yaw = hot::psp_mul(yaw, fade);
        pitch = hot::psp_mul(pitch, fade);
        side = hot::psp_mul(side, fade);
    }
    call_virtual(game, owner, 0x24u, {at(0u), owner});
    turn->f4 = word(game, at(4u));
    turn->f8 = word(game, at(8u));
    turn->fC = word(game, at(0xCu));
    bits(turn->f0) = word(game, at(0u));
    const float side_angle = step_toward_target_3(game, address_of(self->tilt_filters[3u]), side);
    const float lean_angle = step_toward_target_3(game, address_of(self->tilt_filters[4u]), lean);
    const u32 local = at(0x90u);
    const auto identity_with = [&](u32 c0, u32 c4, u32 c8) {
        for (const u32 one : {0x90u, 0xA4u, 0xB8u, 0xCCu}) put_float(game, at(one), 1.0f);
        for (const u32 zero : {0xA0u, 0xB0u, 0x94u, 0xB4u, 0x98u, 0xA8u, 0x9Cu, 0xACu, 0xBCu}) put(game, at(zero), 0u);
        put(game, at(0xC0u), c0);
        put(game, at(0xC4u), c4);
        put(game, at(0xC8u), c8);
        func_08B4E9D4(game, matrix, local);
    };
    identity_with(std::bit_cast<u32>(side_angle), std::bit_cast<u32>(lean_angle), 0u);
    identity_with(0u, std::bit_cast<u32>(-lift), 0x3D75C28Fu);
    rotate_about_z(game, matrix, yaw);
    rotate_about_x(game, matrix, pitch);
    identity_with(0u, std::bit_cast<u32>(lift), 0xBD75C28Fu);
}

// Class_08CC5F20_update_camera_orientation(obj = a0, src = a1): a camera orientation pass. The three floats at 0x08CF3668 + 0x58 / 0x60 / 0x54 are copied to 0x08CF2874 / 0x08CF2864 +
// 0x08CF2860 / 0x08CF2870. (src[0x50], src[0x54]) go to sp[0x60..]; sp[0x68] / sp[0x6C] are read without ever being written by this function (stack garbage
// the original reads too: the harness gives both runs the same RAM, and the decompiled frame is at the same address).
// When obj[0x2C] == 1 the pair and sp[0x68..0x6C] become obj[0xC..0x18] and obj[0x2C] is cleared. Then subtract_vector4(sp + 0x50, sp + 0x50, obj + 0xC) and
// the two angles sp[0x50] / sp[0x54] are wrapped into [-pi, pi] (3.1415927f = 0x40490FDB, 2 pi = 0x40C90FDB), multiply_vector4_componentwise(sp + 0x30, ..., 0x08CF2870), the
// vector obj[0x1C..0x28] is copied to sp + 0x20 and multiply_vector4_componentwise / subtract_vector4 / scale_vector4(sp + 0x10; f12 = D_08CDDD68) / add_vector4 /
// scale_vector4(sp; ...) / add_vector4(obj + 0xC, ...) update both vectors; obj[0xC] and obj[0x10] are wrapped again; the matrix at src + 0xC0 is built
// from sp + 0x80 (identity-like: 1.0f at +0, +0x14, +0x28, the position src[0x40..0x48] at sp + 0xB0) with func_08B4E9D4(src + 0xC0, sp + 0x80),
// rotate_about_y(src + 0xC0; f12 = obj[0x10]), rotate_about_x(src + 0xC0; f12 = obj[0xC]).
GT_FUNCTION(0x08923E0Cu, Class_08CC5F20_update_camera_orientation, Word, (Game &game, Ptr<Object_089211A0> obj, Ptr<Object_08923E0C_1> src)) {
    GT_FRAME(0xF0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const float kPi = std::bit_cast<float>(0x40490FDBu);
    const float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
    const float kMinusPi = std::bit_cast<float>(0xC0490FDBu);
    constexpr u32 kBase = &g_tuning_parameters;
    g_camera_orientation_value_58 = float_at(game, kBase + 0x58u);
    const float shared_scale = float_at(game, kBase + 0x60u);
    const float third_scale = float_at(game, kBase + 0x54u);
    g_camera_shared_scale_50 = shared_scale;
    g_camera_third_scale_30 = third_scale;
    g_camera_shared_scale_20 = shared_scale;
    const float source_x = src->orientation_x;
    const float source_y = src->orientation_y;
    const u32 flag = obj->f2C;
    put_float(game, at(0x60u), source_x);
    put_float(game, at(0x64u), source_y);
    const Ptr<Vector4> angles = address_of(obj->angles);
    const float source_z = float_at(game, at(0x68u));
    const float source_w = float_at(game, at(0x6Cu));
    if (flag == 1u) {
        obj->angles.x = source_x;
        angles->y = source_y;
        angles->z = source_z;
        angles->w = source_w;
        obj->f2C = 0u;
    }
    const float target_x = float_at(game, at(0x60u));
    const float target_y = float_at(game, at(0x64u));
    put_float(game, at(0x50u), target_x);
    put_float(game, at(0x54u), target_y);
    put_float(game, at(0x5Cu), source_w);
    put_float(game, at(0x58u), source_z);
    subtract_vector4(game, at(0x50u), at(0x50u), address_of(angles->x));
    const float offset_x = float_at(game, at(0x50u));
    const float offset_y = float_at(game, at(0x54u));
    put_float(game, at(0x74u), offset_y);
    const float offset_z = float_at(game, at(0x58u));
    const float offset_w = float_at(game, at(0x5Cu));
    put_float(game, at(0x70u), offset_x);
    put_float(game, at(0x78u), offset_z);
    put_float(game, at(0x7Cu), offset_w);
    if (kPi < offset_x) {
        put_float(game, at(0x70u), offset_x - kTwoPi);
    } else if (offset_x < kMinusPi) {
        put_float(game, at(0x70u), offset_x + kTwoPi);
    }
    float wrapped_y = float_at(game, at(0x74u));
    if (kPi < wrapped_y) {
        wrapped_y = wrapped_y - kTwoPi;
        put_float(game, at(0x74u), wrapped_y);
    } else if (wrapped_y < kMinusPi) {
        wrapped_y = wrapped_y + kTwoPi;
        put_float(game, at(0x74u), wrapped_y);
    }
    const float wrapped_x = float_at(game, at(0x70u));
    put_float(game, at(0x34u), wrapped_y);
    const float wrapped_w = float_at(game, at(0x7Cu));
    put_float(game, at(0x30u), wrapped_x);
    const Ptr<Vector4> rate = address_of(obj->rate);
    const float wrapped_z = float_at(game, at(0x78u));
    put_float(game, at(0x3Cu), wrapped_w);
    put_float(game, at(0x38u), wrapped_z);
    multiply_vector4_componentwise(game, at(0x30u), at(0x30u), &g_camera_third_scale_30);
    const float rate_z = rate->z;
    const float rate_w = rate->w;
    const float rate_x = obj->rate.x;
    const float rate_y = rate->y;
    put_float(game, at(0x28u), rate_z);
    put_float(game, at(0x2Cu), rate_w);
    put_float(game, at(0x20u), rate_x);
    put_float(game, at(0x24u), rate_y);
    multiply_vector4_componentwise(game, at(0x20u), at(0x20u), &g_camera_shared_scale_20);
    const float first_x = float_at(game, at(0x30u));
    const float first_y = float_at(game, at(0x34u));
    put_float(game, at(0x40u), first_x);
    const float first_z = float_at(game, at(0x38u));
    put_float(game, at(0x44u), first_y);
    const float first_w = float_at(game, at(0x3Cu));
    put_float(game, at(0x48u), first_z);
    put_float(game, at(0x4Cu), first_w);
    subtract_vector4(game, at(0x40u), at(0x40u), at(0x20u));
    const float change_x = float_at(game, at(0x40u));
    const float change_y = float_at(game, at(0x44u));
    const float change_z = float_at(game, at(0x48u));
    const float change_w = float_at(game, at(0x4Cu));
    const float scale = g_frame_step;
    put_float(game, at(0x10u), change_x);
    put_float(game, at(0x14u), change_y);
    put_float(game, at(0x18u), change_z);
    put_float(game, at(0x1Cu), change_w);
    put_float(game, at(0x70u), change_x);
    put_float(game, at(0x74u), change_y);
    put_float(game, at(0x78u), change_z);
    put_float(game, at(0x7Cu), change_w);
    scale_vector4(game, at(0x10u), scale);
    add_vector4(game, address_of(rate->x), address_of(rate->x), at(0x10u));
    const float new_rate_y = rate->y;
    const float new_rate_z = rate->z;
    const float new_rate_x = obj->rate.x;
    const float new_rate_w = rate->w;
    const float step_scale = g_frame_step;
    put_float(game, at(4u), new_rate_y);
    put_float(game, at(8u), new_rate_z);
    put_float(game, at(0u), new_rate_x);
    put_float(game, at(0xCu), new_rate_w);
    scale_vector4(game, at(0u), step_scale);
    add_vector4(game, address_of(angles->x), address_of(angles->x), at(0u));
    const float angle_x = angles->x;
    if (kPi < angle_x) {
        angles->x = angle_x - kTwoPi;
    } else if (angle_x < kMinusPi) {
        angles->x = angle_x + kTwoPi;
    }
    const float angle_y = angles->y;
    const Ptr<float> angle_y_slot = address_of(angles->y);
    if (kPi < angle_y) {
        angles->y = angle_y - kTwoPi;
    } else if (angle_y < kMinusPi) {
        angles->y = angle_y + kTwoPi;
    }
    const Ptr<Object_08923E0C_v0> position = address_of(src->position);
    const float position_x = src->position.f0;
    const float position_z = position->position_z;
    const float position_y = position->position_y;
    const u32 matrix = src + 0xC0u;
    // an identity matrix with the position as its last row
    put_float(game, at(0xB0u), position_x);
    put_float(game, at(0xB4u), position_y);
    put_float(game, at(0xB8u), position_z);
    put_float(game, at(0xBCu), 1.0f);
    put_float(game, at(0x80u), 1.0f);
    put_float(game, at(0x94u), 1.0f);
    put_float(game, at(0xA8u), 1.0f);
    put(game, at(0x90u), 0u);
    put(game, at(0xA0u), 0u);
    put(game, at(0x84u), 0u);
    put(game, at(0xA4u), 0u);
    put(game, at(0x88u), 0u);
    put(game, at(0x98u), 0u);
    put(game, at(0x8Cu), 0u);
    put(game, at(0x9Cu), 0u);
    put(game, at(0xACu), 0u);
    func_08B4E9D4(game, matrix, at(0x80u));
    rotate_about_y(game, matrix, *angle_y_slot);
    return rotate_about_x(game, matrix, angles->x);
}

} // namespace gt::game
