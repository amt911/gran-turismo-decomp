// Structured rewrites of functions from 08915970 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08915970 {

using namespace gt::game::structured;

} // namespace st_08915970
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08915970;

// Runs 0x089164E8(object, object + 0x60, float at object + 0x18), then copies object + 0x18 into object + 0xA0; returns
// that float in f0.
GT_FUNCTION(0x089167B4u, rebuild_oriented_quads, Void, (Game &game, Ptr<Object_089164E8> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    build_oriented_quads(game, self, address_of(self->f60), self->previous_value);
    const float value = self->previous_value;
    self->fA0 = value;
}

// Returns 0.0f; when the holder's object (word at self + 4) is set, tail-calls its virtual at vtable + 0x48 with the object.
GT_FUNCTION(0x0891768Cu, Class_08CC58A8_get_inner_float_or_zero, Float, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    const Ptr<Object_089175C0_inner> object = bits(self->m01);
    if (object == 0u) return 0.0f;
    float_before(game, 0.0f);
    return call_slot(game, object, 0x48u, {object}).f0;
}

// Fills the three floats at a0 from the holder's object (word at a1 + 4) through its virtual at vtable + 0x58, which
// writes them to the stack buffer passed as a1 (a2 forwarded); zeroes them when there is no object. Returns a0.
GT_FUNCTION(0x089176ECu, Class_08CC58A8_get_inner_vector_or_zero, Word, (Game &game, Ptr<Object_0886CBE8_1> destination, Ptr<Object_089176EC_1> holder)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = holder->f4;
    if (object != 0u) {
        call_virtual(game, object, 0x58u, {object, frame.at(0u)});
        const float first = float_at(game, frame.at(4u));
        const float second = float_at(game, frame.at(8u));
        const float third = float_at(game, frame.at(0u));
        destination->m01 = first;
        destination->m00 = third;
        destination->m02 = second;
    } else {
        destination->m00 = 0.0f;
        destination->m01 = 0.0f;
        destination->m02 = 0.0f;
    }
    return destination;
}

// Calls 0x08928194(a0, word at a1 + a2 * 4 + 8); returns a0.
GT_FUNCTION(0x08917F78u, get_indexed_three_floats, Void, (Game &game, Ptr<Object_08917F78> self, Ptr<Object_08917F78_1> table, u32 index)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    get_three_floats(game, self, table->f8[index]);
}

// Tears the object at a0 down: vtable 0x08CC58E0, and when the sub-object at +8 is set, resets its vtables and slots and
// calls their teardown routines, drops the sub-object and clears +8; then sets vtable 0x08CC5A98, slot +0x1C and clears
// +0xC. Tail-calls 0x08B64654(object).
GT_FUNCTION(0x089185DCu, Class_08CC58E0_destroy_and_free, Void, (Game &game, Ptr<Object_0888E77C_2> object)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = pointer_cast<Object_0888E77C_2_0>(methods_08CC58E0);
        const Ptr<Object_0891FC34_3> sub = object->element_refs[0u];
        if (sub != 0u) {
            sub->secondary_records.f0 = methods_08CC5950;
            sub->f216C = methods_08CC2760;
            sub->records.method_table = methods_08CC5978;
            sub->records.f0 = methods_08CBF428;
            sub->alternate_record.method_table = methods_08CC5990;
            func_08925AE4(game, address_of(sub->alternate_record));
            Class_08CC6078_destroy(game, address_of(sub->state_record));
            Class_08CC5D70_destroy(game, address_of(sub->f1D30));
            Class_08CC5C48_destroy(game, address_of(sub->state_machine));
            sub->f1920.method_table = methods_08CC5B40;
            func_08925FF8(game, address_of(sub->f1920.method_table));
            sub->f1720 = methods_08CC6020;
            func_08925FF8(game, address_of(sub->f1720));
            sub->f1520 = methods_08CC59D0;
            func_08925FF8(game, address_of(sub->f1520));
            sub->f1320 = methods_08CC5A28;
            func_08925FF8(game, address_of(sub->f1320));
            Class_08CC5AE8_destroy(game, address_of(sub->second_tables));
            sub->fD00.method_table = methods_08CC5D18;
            func_08925FF8(game, address_of(sub->fD00.method_table));
            Class_08CC5BF0_destroy(game, address_of(sub->fB00));
            Class_08CC5B98_destroy(game, address_of(sub->f900));
            Class_08CC5AE8_destroy(game, address_of(sub->first_tables));
            Class_08CC5CC0_destroy(game, address_of(sub->f290));
            Class_08CC5DC8_destroy(game, sub);
            operator_delete(game, sub);
            object->element_refs[0u] = 0u;
        }
        object->name.holder = pointer_cast<Object_08867DE8_2_0>(methods_08CC5A80);
        object->method_table = pointer_cast<Object_0888E77C_2_0>(methods_08CC5A98);
        object->element_refs[1u] = 0u;
    }
    operator_delete(game, object);
}

// Same teardown as 0x089185DC without the tail call: vtable 0x08CC58E0, the sub-object at +8 (if set) reset and dropped,
// then vtable 0x08CC5A98, slot +0x1C = 0x08CC5A80, +0xC = 0; v0 = 0x08CC5A98, v1 = 0x08CC5A80.
GT_FUNCTION(0x08918998u, Class_08CC58E0_destroy, Word, (Game &game, Ptr<Object_0888E77C_2> object)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    object->method_table = pointer_cast<Object_0888E77C_2_0>(methods_08CC58E0);
    const Ptr<Object_0891FC34_3> sub = object->element_refs[0u];
    if (sub != 0u) {
        sub->secondary_records.f0 = methods_08CC5950;
        sub->f216C = methods_08CC2760;
        sub->records.method_table = methods_08CC5978;
        sub->records.f0 = methods_08CBF428;
        sub->alternate_record.method_table = methods_08CC5990;
        func_08925AE4(game, address_of(sub->alternate_record));
        Class_08CC6078_destroy(game, address_of(sub->state_record));
        Class_08CC5D70_destroy(game, address_of(sub->f1D30));
        Class_08CC5C48_destroy(game, address_of(sub->state_machine));
        sub->f1920.method_table = methods_08CC5B40;
        func_08925FF8(game, address_of(sub->f1920.method_table));
        sub->f1720 = methods_08CC6020;
        func_08925FF8(game, address_of(sub->f1720));
        sub->f1520 = methods_08CC59D0;
        func_08925FF8(game, address_of(sub->f1520));
        sub->f1320 = methods_08CC5A28;
        func_08925FF8(game, address_of(sub->f1320));
        Class_08CC5AE8_destroy(game, address_of(sub->second_tables));
        sub->fD00.method_table = methods_08CC5D18;
        func_08925FF8(game, address_of(sub->fD00.method_table));
        Class_08CC5BF0_destroy(game, address_of(sub->fB00));
        Class_08CC5B98_destroy(game, address_of(sub->f900));
        Class_08CC5AE8_destroy(game, address_of(sub->first_tables));
        Class_08CC5CC0_destroy(game, address_of(sub->f290));
        Class_08CC5DC8_destroy(game, sub);
        operator_delete(game, sub);
        object->element_refs[0u] = 0u;
    }
    object->method_table = pointer_cast<Object_0888E77C_2_0>(methods_08CC5A98);
    object->name.holder = pointer_cast<Object_08867DE8_2_0>(methods_08CC5A80);
    object->element_refs[1u] = 0u;
    return methods_08CC5A98;
}

// Calls the object's virtual at vtable + 0x44, sets the byte at +0x3FC to 1 and clears the words at +0x404 and +0x40C;
// returns 1.
GT_FUNCTION(0x08918B48u, Class_08CC5AE8_reset_counters_and_set_active, Word, (Game &game, Ptr<Object_08918B40> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_virtual(game, self, 0x44u, {self});
    self->f3FC = 1u;
    self->f404 = 0u;
    self->elapsed_time = 0.0f;
    return 1u;
}

// Calls 0x08926384(part, 0.0f) on the object's parts at +0x20C, +0x268, +0x2C4, +0x2F0, +0x31C, +0x348 and +0x374, then
// tail-calls it, with 0.0f too, on the part at +0x3A0.
GT_FUNCTION(0x08918BB8u, reset_eight_filters, Void, (Game &game, Ptr<Object_08918B40> object)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        func_08926384(game, object + 0x20Cu, 0.0f);
        func_08926384(game, object + 0x268u, 0.0f);
        func_08926384(game, object + 0x2C4u, 0.0f);
        func_08926384(game, object + 0x2F0u, 0.0f);
        func_08926384(game, object + 0x31Cu, 0.0f);
        func_08926384(game, object + 0x348u, 0.0f);
        func_08926384(game, object + 0x374u, 0.0f);
    }
    func_08926384(game, object + 0x3A0u, 0.0f);
}

// Calls 0x08918C84(object, word at +0x1FC, float at +0x40C), then adds 1.0f to the float at +0x40C; returns it in f0.
GT_FUNCTION(0x08918F70u, find_entry_and_advance_position, Float, (Game &game, Ptr<Object_08918F70> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    find_entry_containing_position(game, self, self->f1FC, self->f40C);
    const float step = self->f40C + 1.0f;
    self->f40C = step;
    return step;
}

} // namespace gt::game

