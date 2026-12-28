// Structured rewrites of functions from 08969F64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08969F64 {

using namespace gt::game::structured;

namespace {

// Puts the holder's object into *element (retaining it) unless they are the same, then destroys the holder.
static void move_into_054(Runtime &rt, AllegrexContext &ctx, u32 element, u32 holder) {
    if (element != holder) call(rt, ctx, guest::holder_reset, {element, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Calls the empty null check with the class name when the object is null; gives the object back.
static u32 checked_054(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

} // namespace

} // namespace st_08969F64
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08969F64;

// The body of 0x08969F64 and 0x0896A09C, which differ in the kind that is left alone / handed to 0x08966040.
static void refresh_tree_054(Game &game, u32 self, u32 a1, u32 done_kind, u32 recurse) {
    const bool recursive = (a1 & 0xFFu) != 0u;
    Frame frame(game, 0x30u);
    if (func_08965BD4(game, self) != done_kind) {
        func_08969B98(game, self, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
        func_08966040(game, self, done_kind);
        put(game, frame.at(0x1Cu), word(game, frame.at(0u)));
        put(game, frame.at(0x18u), word(game, frame.at(4u)));
        put(game, frame.at(0x14u), word(game, frame.at(8u)));
        put(game, frame.at(0x10u), word(game, frame.at(0xCu)));
        func_08969D2C(game, self, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u));
    }
    if (!recursive || call_virtual(game, self, 0x19Cu, {self}).v0 == 0u) return;
    for (u32 node = word(game, self + 0xF4u); node != 0u; node = func_08968A38(game, node)) {
        call_address(game, recurse, {node, 1u});
    }
}

// Unless the object's kind is already 3: takes its four floats, sets kind 3 and puts them back. With the flag (a1 low byte)
// and virtual +0x19C true, does the same for every node from self+0xF4 on.
GT_FUNCTION(0x08969F64u, func_08969F64, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1)) {
    refresh_tree_054(game, self, a1, 3u, 0x08969F64u);
}

// Unless the object's kind is already 1: takes its four floats, sets kind 1 and puts them back. With the flag (a1 low byte)
// and virtual +0x19C true, does the same for every node from self+0xF4 on.
GT_FUNCTION(0x0896A09Cu, func_0896A09C, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1)) {
    refresh_tree_054(game, self, a1, 1u, 0x0896A09Cu);
}

// Rebuilds the matrix held at self+0xA0 (made if missing) from the object's translation, pivot, scale, shear and rotation
// fields, skipping the parts that are identity. a0 = the object.
GT_FUNCTION(0x0896AD58u, func_0896AD58, Void, (Game &game, Ptr<Object_08808D54> self)) {
    constexpr u32 matrix_name = 0x08CA28B4u;
    const Ptr<Object_0896AD58_slot> slot = address_of(self->fA0);
    Frame frame(game, 0x60u);
    const u32 flags = self->fE0;
    const Ptr<Object_0897D738> current = slot->f0;
    self->fE0 = with_bit_field(flags, 0u, 20u, 1u);
    if (current != 0u) func_0897D738(game, current);

    const float epsilon = float_of(0x34000000u);
    const float x = self->fBC;
    const float y = self->fC0;
    const float scale_x = self->fB4;
    const float scale_y = self->fB8;
    const float shear_first = self->fAC;
    const float shear_second = self->fB0;
    const float angle = self->fC4;
    const bool translated = epsilon <= std::fabs(x) || epsilon <= std::fabs(y);
    const bool rotated = epsilon <= std::fabs(angle);
    const bool scaled = epsilon <= std::fabs(scale_x - 1.0f) || epsilon <= std::fabs(scale_y - 1.0f);
    const bool has_shear_first = epsilon <= std::fabs(shear_first);
    const bool has_shear_second = epsilon <= std::fabs(shear_second);
    const bool around_pivot = rotated || scaled || has_shear_first || has_shear_second;
    if (!translated && !around_pivot) return;

    if (slot->f0 == 0u) {
        func_0897DFBC(game, frame.at(0u));
        move_into_054(game.rt, game.ctx, slot, frame.at(0u));
    }
    if (translated) {
        const u32 matrix = checked_054(game.rt, game.ctx, slot->f0, matrix_name);
        func_0897D7F4(game, matrix, x, y);
    }
    if (!around_pivot) return;

    func_0896A35C(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, frame.at(4u), frame.at(8u));
    const float pivot_x = psp_mul(self->fA4, float_at(game, frame.at(4u)));
    const float pivot_y = psp_mul(self->fA8, float_at(game, frame.at(8u)));
    u32 matrix = checked_054(game.rt, game.ctx, slot->f0, matrix_name);
    func_0897D7F4(game, matrix, pivot_x, pivot_y);
    if (rotated) {
        matrix = checked_054(game.rt, game.ctx, slot->f0, matrix_name);
        func_0897D7FC(game, matrix, angle);
    }
    if (scaled) {
        matrix = checked_054(game.rt, game.ctx, slot->f0, matrix_name);
        func_0897D704(game, matrix, scale_x, scale_y);
    }
    if (has_shear_second) {
        matrix = checked_054(game.rt, game.ctx, slot->f0, matrix_name);
        func_0897D80C(game, matrix, shear_second);
    }
    if (has_shear_first) {
        matrix = checked_054(game.rt, game.ctx, slot->f0, matrix_name);
        func_0897D804(game, matrix, shear_first);
    }
    matrix = checked_054(game.rt, game.ctx, slot->f0, matrix_name);
    func_0897D7F4(game, matrix, -pivot_x, -pivot_y);
}

// Counts the timer at object+0x20 down by 0x089A8E8C(a1); when it runs out and object+0x24 is set, builds an event from a2
// and object+0x24 and hands it to the object at a1+0x14.
GT_FUNCTION(0x0896D72Cu, func_0896D72C, Void, (Game &game, Ptr<Object_08965B24> object, Ptr<Object_08809BB0_1> context, Ptr<Object_08808D54> value)) {
    Frame frame(game, 0x40u);
    const float timer = object->f20;
    if (!(0.0f < timer)) return;
    const float remaining = timer - func_089A8E8C(game, context);
    object->f20 = remaining;
    if (0.0f < remaining) return;

    const u32 handler = object->f24.f0[0u];
    if (handler == 0u) return;
    const u32 argument_slot = frame.at(0u);
    const u32 boxed = frame.at(4u);
    const u32 array = frame.at(8u);
    const u32 event = frame.at(0xCu);
    func_08A98C1C(game, array, 1u);
    const u32 element = word(game, word(game, array) + 0x14u);
    put(game, argument_slot, value);
    func_08A76AAC(game, boxed, argument_slot);
    move_into_054(game.rt, game.ctx, element, boxed);
    func_0899C97C(game, event, context, value, address_of(object->f24), array);
    func_0897783C(game, context->f14, event);
    gt_core_holder_destroy(game, event);
    gt_core_holder_destroy(game, array);
}

// Mode (a2) 0: stores into the holder a0 an object made from field +0x90 of the current object. Mode 1: resets the current
// object's part at +0x84 and, when *a3 is set, applies the value made from a3 to it. a1 goes on to 0x08969244.
GT_FUNCTION(0x0896DFCCu, func_0896DFCC, Word, (Game &game, u32 out, Ptr<Object_0880B184_2> handed, u32 mode, Ptr<Object_08969500_3> source)) {
    constexpr u32 object_name = 0x08CA2880u;
    Frame frame(game, 0x40u);
    if (mode == 0u) {
        const u32 current = frame.at(0u);
        const u32 field = frame.at(4u);
        const u32 made = frame.at(8u);
        func_08969244(game, current, handed);
        const Ptr<Object_0896DFCC_object> object = checked_054(game.rt, game.ctx, word(game, current), object_name);
        const u32 value = object->f90;
        put(game, field, value);
        func_08A0FD28(game, made, field);
        move_into_054(game.rt, game.ctx, out, made);
        return gt_core_holder_destroy(game, current);
    }
    if (mode != 1u) return 1u;
    const u32 current = frame.at(0xCu);
    const u32 made = frame.at(0x10u);
    func_08969244(game, current, handed);
    Ptr<Object_0896DFCC_object_v2> object = checked_054(game.rt, game.ctx, word(game, current), object_name);
    func_089B8BA0(game, address_of(object->f84));
    const u32 armed = source->f0;
    if (armed != 0u) {
        func_08A0FD80(game, made, source);
        object = checked_054(game.rt, game.ctx, word(game, current), object_name);
        func_089B8F30(game, address_of(object->f84), word(game, made));
        gt_core_holder_destroy(game, made);
    }
    return gt_core_holder_destroy(game, current);
}

// Property accessor on the current object (from a1). Mode (a2) 0: stores into the holder a0 an array of its four numbers.
// Mode 1: reads an array from a3 and, if it has four elements, sets the four numbers from them.
GT_FUNCTION(0x0896E614u, func_0896E614, Word, (Game &game, u32 out, Ptr<Object_0880B184_2> handed, u32 mode, Ptr<Object_0881E0AC_3> source)) {
    constexpr u32 object_name = 0x08CA2880u;
    Frame frame(game, 0x50u);
    const u32 current = frame.at(0x10u);
    const u32 array = frame.at(0x24u);
    func_08969244(game, current, handed);
    if (mode == 0u) {
        const Ptr<Object_08808D54> object = checked_054(game.rt, game.ctx, word(game, current), object_name);
        func_08966B20(game, object, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u));
        func_08A98C1C(game, array, 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 number = frame.at(0xCu - i * 4u);
            const u32 value = word(game, frame.at(0x14u + i * 4u));
            const u32 element = word(game, word(game, array) + 0x14u) + i * 4u;
            adhoc_new_integer_object(game, number, value);
            move_into_054(game.rt, game.ctx, element, number);
        }
        if (out != array) gt_core_holder_reset(game, out, word(game, array));
        gt_core_holder_destroy(game, array);
    } else if (mode == 1u) {
        func_08A98674(game, array, source);
        const Ptr<Object_0896E614_vector> vector = checked_054(game.rt, game.ctx, word(game, array), 0x08CA2ADCu);
        const u32 begin = vector->f14;
        const u32 end = vector->f18;
        if ((signed_of(end - begin) >> 2) == 4) {
            const Ptr<Object_08808D54> object = checked_054(game.rt, game.ctx, word(game, current), object_name);
            u32 numbers[4];
            for (u32 i = 0u; i < 4u; ++i) {
                const Ptr<u32> data = word(game, word(game, array) + 0x14u);
                const u32 element = checked_054(game.rt, game.ctx, data[i], 0x08CA2878u);
                numbers[i] = call_virtual(game, element, 0x3Cu, {element}).v0;
            }
            func_089668D8(game, object, numbers[0], numbers[1], numbers[2], numbers[3]);
        }
        gt_core_holder_destroy(game, array);
    }
    return gt_core_holder_destroy(game, current);
}

// When bit 2 of self+0x60 is set, calls the method found under the name at 0x08CA2B3C with the arguments (a1, a2, self) and
// returns the number it gives (virtual +0x3C of the result), else 0.
GT_FUNCTION(0x0896FC0Cu, func_0896FC0C, Word, (Game &game, Ptr<Object_0896FC0C> self, u32 first, u32 second)) {
    Frame frame(game, 0x60u);
    if ((self->f60 & 0x4u) == 0u) {
        return 0u;
    }
    const u32 method = frame.at(0x1Cu);
    const u32 name = frame.at(0x18u);
    const u32 answer = frame.at(0x20u);
    const u32 arguments = frame.at(0x24u);
    func_08A76AA0(game, method);
    func_08A69B3C(game, name, 0x08CA2B3Cu);
    func_08A7BFD0(game, pointer_cast<Object_08A7BFD0>(self), method, name);
    func_08A69D68(game, name);
    if (word(game, method) == 0u) {
        gt_core_holder_destroy(game, method);
        return 0u;
    }
    func_08A76AA0(game, answer);
    for (u32 i = 0u; i < 3u; ++i) func_08A76AA0(game, arguments + i * 4u);

    put(game, frame.at(0x10u), first);
    func_08A76AAC(game, frame.at(0x14u), frame.at(0x10u));
    move_into_054(game.rt, game.ctx, arguments, frame.at(0x14u));
    put(game, frame.at(8u), second);
    func_08A76AAC(game, frame.at(0xCu), frame.at(8u));
    move_into_054(game.rt, game.ctx, arguments + 4u, frame.at(0xCu));
    put(game, frame.at(0u), self);
    func_08A76AAC(game, frame.at(4u), frame.at(0u));
    move_into_054(game.rt, game.ctx, arguments + 8u, frame.at(4u));

    const u32 callee = checked_054(game.rt, game.ctx, word(game, method), 0x08CA2878u);
    call_virtual(game, callee, 0xCCu, {callee, answer, 3u, arguments});
    const u32 returned = word(game, answer);
    u32 result = 0u;
    if (returned != 0u) result = call_virtual(game, returned, 0x3Cu, {returned}).v0;
    for (u32 i = 3u; i-- > 0u;) gt_core_holder_destroy(game, arguments + i * 4u);
    gt_core_holder_destroy(game, answer);
    gt_core_holder_destroy(game, method);
    return result;
}

} // namespace gt::game
