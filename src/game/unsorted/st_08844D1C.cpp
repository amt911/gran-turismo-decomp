// Structured rewrites of functions from 08844D1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08844D1C {

using namespace gt::game::structured;

namespace {

// The temporary handle built from `self_handle` by `lookup` is turned into the native object by `convert`, then destroyed.
static u32 self_object_015(Runtime &rt, AllegrexContext &ctx, u32 temporary, u32 self_handle, u32 lookup, u32 convert,
                           u32 class_name) {
    call(rt, ctx, lookup, {temporary, self_handle});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    const u32 converted = call(rt, ctx, convert, {object});
    call(rt, ctx, guest::holder_destroy, {temporary});
    return converted;
}
// The value (virtual +0x3C) of the object held by `holder`.
static u32 held_value_015(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 class_name) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}
// Boxes `value` into a new integer object at `temporary` and gives it to the handle `output`.
static void give_integer_015(Runtime &rt, AllegrexContext &ctx, u32 output, u32 temporary, u32 value) {
    call(rt, ctx, guest::new_integer_object, {temporary, value});
    if (output != temporary) call(rt, ctx, guest::holder_reset, {output, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

// With count (a2) > 0, gives `output` (a0) a pair: the vector of the three floats and the byte at +0xC of the record that
// the object of `self_handle` (a1) has for the value held by `holder` (a3).
void func_08844D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 vector = frame.at(0x14u), result = frame.at(0x18u), boxed = frame.at(0u);
    const u32 self = self_object_015(rt, ctx, frame.at(0x10u), self_handle, 0x088447E8u, 0x08844634u, 0x08C9C948u);
    const u32 key = held_value_015(rt, ctx, holder, 0x08C9C908u);
    const u32 record = call(rt, ctx, 0x08893D38u, {self, key});
    call(rt, ctx, 0x08A98C1Cu, {vector, 3u});
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 temporary = frame.at(0xCu - i * 4u);
        const u32 data = word(rt, word(rt, vector) + 0x14u);
        const float value = float_at(rt, record + i * 4u);
        const u32 element = data + i * 4u;
        call(rt, ctx, guest::new_float_object, {temporary}, {value});
        if (element != temporary) call(rt, ctx, guest::holder_reset, {element, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
    }
    call(rt, ctx, 0x08A98C1Cu, {result, 2u});
    const u32 first = word(rt, word(rt, result) + 0x14u);
    if (first != vector) call(rt, ctx, guest::holder_reset, {first, word(rt, vector)});
    const u32 second = word(rt, word(rt, result) + 0x14u) + 4u;
    call(rt, ctx, guest::new_integer_object, {boxed, static_cast<u32>(s8_at(rt, record + 0xCu))});
    if (second != boxed) call(rt, ctx, guest::holder_reset, {second, word(rt, boxed)});
    call(rt, ctx, guest::holder_destroy, {boxed});
    if (output != result) call(rt, ctx, guest::holder_reset, {output, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {vector});
}

// Allocates 0x1C bytes (alignment 4), builds an object there from a1 with 0x088455D4 and passes it to 0x08A76AB4 for the
// output handle (a0).
void func_08845694(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x088455D4u, {object, source});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {output, frame.at(0u)});
}

// Attribute handler of the object of `self_handle` (a1): with count (a2) zero it gives the integer attribute to `output`
// (a0), otherwise it sets it from the value held by `holder` (a3).
void func_08845BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), count = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x088458D0u, 0x08845798u, 0x08C9CA90u);
        const u32 attribute = call(rt, ctx, 0x088940E4u, {self});
        give_integer_015(rt, ctx, output, frame.at(4u), word(rt, attribute));
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(0u), self_handle, 0x088458D0u, 0x08845798u, 0x08C9CA90u);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CA54u);
        call(rt, ctx, 0x088940F4u, {self, value});
    }
}

// Attribute race_limit_minute of the object of `self_handle` (a1): with count (a2) > 0 sets it from the value held by
// `holder` (a3), otherwise gives it to `output` (a0).
void func_08849408(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, guest::set_race_limit_minute, {self, value});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, guest::race_limit_minute, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

// Attribute time_to_finish of the object of `self_handle` (a1): with count (a2) > 0 sets it from the value held by
// `holder` (a3), otherwise gives it to `output` (a0).
void func_08849628(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, guest::set_time_to_finish, {self, value});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, guest::time_to_finish, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

// Attribute over_entry_max of the object of `self_handle` (a1): with count (a2) > 0 sets it from the value held by
// `holder` (a3), otherwise gives it to `output` (a0).
void func_08849738(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, guest::set_over_entry_max, {self, value});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, guest::over_entry_max, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

// Attribute class_id of the object of `self_handle` (a1): with count (a2) > 0 sets it from the value held by `holder`
// (a3), otherwise gives it to `output` (a0).
void func_08849A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, guest::set_class_id, {self, value});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, guest::class_id, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

// Attribute lucky_slot_id of the object of `self_handle` (a1): with count (a2) > 0 sets it from the value held by
// `holder` (a3), otherwise gives it to `output` (a0).
void func_08849E5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, guest::set_lucky_slot_id, {self, value});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, guest::lucky_slot_id, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

// Attribute auto_start_with_session (a flag) of the object of `self_handle` (a1): with count (a2) > 0 sets it from the
// value held by `holder` (a3), otherwise gives it to `output` (a0).
void func_08849F6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, guest::set_auto_start_with_session, {self, value != 0u ? 1u : 0u});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, guest::auto_start_with_session, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

// Flag attribute (getter 0x088D47D4, setter 0x088D47DC) of the object of `self_handle` (a1): with count (a2) > 0 sets it
// from the value held by `holder` (a3), otherwise gives it to `output` (a0).
void func_0884A4BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, 0x088D47DCu, {self, value != 0u ? 1u : 0u});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, 0x088D47D4u, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

// Attribute complete_laps of the object of `self_handle` (a1): with count (a2) > 0 sets it from the value held by
// `holder` (a3), otherwise gives it to `output` (a0).
void func_0884AB1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0), self_handle = argument(ctx, 1), holder = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 self = self_object_015(rt, ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = held_value_015(rt, ctx, holder, 0x08C9CB80u);
        call(rt, ctx, guest::set_complete_laps, {self, value});
    } else {
        const u32 self = self_object_015(rt, ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, 0x08C9CBBCu);
        const u32 value = call(rt, ctx, guest::complete_laps, {self});
        give_integer_015(rt, ctx, output, frame.at(0u), value);
    }
}

} // namespace st_08844D1C
} // namespace gt::game

GT_DECOMP(0x08844D1Cu, gt::game::st_08844D1C::func_08844D1C, gt::ReturnKind::Word);
GT_DECOMP(0x08845694u, gt::game::st_08844D1C::func_08845694, gt::ReturnKind::Word);
GT_DECOMP(0x08845BA8u, gt::game::st_08844D1C::func_08845BA8, gt::ReturnKind::Word);
GT_DECOMP(0x08849408u, gt::game::st_08844D1C::func_08849408, gt::ReturnKind::Word);
GT_DECOMP(0x08849628u, gt::game::st_08844D1C::func_08849628, gt::ReturnKind::Word);
GT_DECOMP(0x08849738u, gt::game::st_08844D1C::func_08849738, gt::ReturnKind::Word);
GT_DECOMP(0x08849A7Cu, gt::game::st_08844D1C::func_08849A7C, gt::ReturnKind::Word);
GT_DECOMP(0x08849E5Cu, gt::game::st_08844D1C::func_08849E5C, gt::ReturnKind::Word);
GT_DECOMP(0x08849F6Cu, gt::game::st_08844D1C::func_08849F6C, gt::ReturnKind::Word);
GT_DECOMP(0x0884A4BCu, gt::game::st_08844D1C::func_0884A4BC, gt::ReturnKind::Word);
GT_DECOMP(0x0884AB1Cu, gt::game::st_08844D1C::func_0884AB1C, gt::ReturnKind::Word);
