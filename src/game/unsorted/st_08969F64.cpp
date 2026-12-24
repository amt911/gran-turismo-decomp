// Structured rewrites of functions from 08969F64 on, in address order (each was a register-style body before; same address, same behaviour).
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

// The body of 0x08969F64 and 0x0896A09C, which differ in the kind that is left alone / handed to 0x08966040.
static void refresh_tree_054(Runtime &rt, AllegrexContext &ctx, u32 done_kind, u32 recurse) {
    const u32 self = argument(ctx, 0);
    const bool recursive = (argument(ctx, 1) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08965BD4u, {self}) != done_kind) {
        call(rt, ctx, 0x08969B98u, {self, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
        call(rt, ctx, 0x08966040u, {self, done_kind});
        put(rt, frame.at(0x1Cu), word(rt, frame.at(0u)));
        put(rt, frame.at(0x18u), word(rt, frame.at(4u)));
        put(rt, frame.at(0x14u), word(rt, frame.at(8u)));
        put(rt, frame.at(0x10u), word(rt, frame.at(0xCu)));
        call(rt, ctx, 0x08969D2Cu, {self, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u)});
    }
    if (!recursive || call_virtual(rt, ctx, self, 0x19Cu, {self}) == 0u) return;
    for (u32 node = word(rt, self + 0xF4u); node != 0u; node = call(rt, ctx, 0x08968A38u, {node})) {
        call(rt, ctx, recurse, {node, 1u});
    }
}

} // namespace

// Unless the object's kind is already 3: takes its four floats, sets kind 3 and puts them back. With the flag (a1 low byte)
// and virtual +0x19C true, does the same for every node from self+0xF4 on.
void func_08969F64(Runtime &rt, AllegrexContext &ctx) {
    refresh_tree_054(rt, ctx, 3u, 0x08969F64u);
}

// Unless the object's kind is already 1: takes its four floats, sets kind 1 and puts them back. With the flag (a1 low byte)
// and virtual +0x19C true, does the same for every node from self+0xF4 on.
void func_0896A09C(Runtime &rt, AllegrexContext &ctx) {
    refresh_tree_054(rt, ctx, 1u, 0x0896A09Cu);
}

// Rebuilds the matrix held at self+0xA0 (made if missing) from the object's translation, pivot, scale, shear and rotation
// fields, skipping the parts that are identity. a0 = the object.
void func_0896AD58(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 matrix_name = 0x08CA28B4u;
    const u32 self = argument(ctx, 0);
    const u32 slot = self + 0xA0u;
    GuestFrame frame(ctx, 0x60u);
    const u32 flags = word(rt, self + 0xE0u);
    const u32 current = word(rt, slot);
    put(rt, self + 0xE0u, with_bit_field(flags, 0u, 20u, 1u));
    if (current != 0u) call(rt, ctx, 0x0897D738u, {current});

    const float epsilon = float_of(0x34000000u);
    const float x = float_at(rt, self + 0xBCu);
    const float y = float_at(rt, self + 0xC0u);
    const float scale_x = float_at(rt, self + 0xB4u);
    const float scale_y = float_at(rt, self + 0xB8u);
    const float shear_first = float_at(rt, self + 0xACu);
    const float shear_second = float_at(rt, self + 0xB0u);
    const float angle = float_at(rt, self + 0xC4u);
    const bool translated = epsilon <= std::fabs(x) || epsilon <= std::fabs(y);
    const bool rotated = epsilon <= std::fabs(angle);
    const bool scaled = epsilon <= std::fabs(scale_x - 1.0f) || epsilon <= std::fabs(scale_y - 1.0f);
    const bool has_shear_first = epsilon <= std::fabs(shear_first);
    const bool has_shear_second = epsilon <= std::fabs(shear_second);
    const bool around_pivot = rotated || scaled || has_shear_first || has_shear_second;
    if (!translated && !around_pivot) return;

    if (word(rt, slot) == 0u) {
        call(rt, ctx, 0x0897DFBCu, {frame.at(0u)});
        move_into_054(rt, ctx, slot, frame.at(0u));
    }
    if (translated) {
        const u32 matrix = checked_054(rt, ctx, word(rt, slot), matrix_name);
        call(rt, ctx, 0x0897D7F4u, {matrix}, {x, y});
    }
    if (!around_pivot) return;

    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(4u), frame.at(8u)});
    const float pivot_x = psp_mul(float_at(rt, self + 0xA4u), float_at(rt, frame.at(4u)));
    const float pivot_y = psp_mul(float_at(rt, self + 0xA8u), float_at(rt, frame.at(8u)));
    u32 matrix = checked_054(rt, ctx, word(rt, slot), matrix_name);
    call(rt, ctx, 0x0897D7F4u, {matrix}, {pivot_x, pivot_y});
    if (rotated) {
        matrix = checked_054(rt, ctx, word(rt, slot), matrix_name);
        call(rt, ctx, 0x0897D7FCu, {matrix}, {angle});
    }
    if (scaled) {
        matrix = checked_054(rt, ctx, word(rt, slot), matrix_name);
        call(rt, ctx, 0x0897D704u, {matrix}, {scale_x, scale_y});
    }
    if (has_shear_second) {
        matrix = checked_054(rt, ctx, word(rt, slot), matrix_name);
        call(rt, ctx, 0x0897D80Cu, {matrix}, {shear_second});
    }
    if (has_shear_first) {
        matrix = checked_054(rt, ctx, word(rt, slot), matrix_name);
        call(rt, ctx, 0x0897D804u, {matrix}, {shear_first});
    }
    matrix = checked_054(rt, ctx, word(rt, slot), matrix_name);
    call(rt, ctx, 0x0897D7F4u, {matrix}, {-pivot_x, -pivot_y});
}

// Counts the timer at object+0x20 down by 0x089A8E8C(a1); when it runs out and object+0x24 is set, builds an event from a2
// and object+0x24 and hands it to the object at a1+0x14.
void func_0896D72C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const float timer = float_at(rt, object + 0x20u);
    if (!(0.0f < timer)) return;
    const float remaining = timer - call_float(rt, ctx, 0x089A8E8Cu, {context});
    put_float(rt, object + 0x20u, remaining);
    if (0.0f < remaining) return;

    const u32 handler = word(rt, object + 0x24u);
    give(ctx, handler);
    if (handler == 0u) return;
    const u32 argument_slot = frame.at(0u);
    const u32 boxed = frame.at(4u);
    const u32 array = frame.at(8u);
    const u32 event = frame.at(0xCu);
    call(rt, ctx, 0x08A98C1Cu, {array, 1u});
    const u32 element = word(rt, word(rt, array) + 0x14u);
    put(rt, argument_slot, value);
    call(rt, ctx, 0x08A76AACu, {boxed, argument_slot});
    move_into_054(rt, ctx, element, boxed);
    call(rt, ctx, 0x0899C97Cu, {event, context, value, object + 0x24u, array});
    call(rt, ctx, 0x0897783Cu, {word(rt, context + 0x14u), event});
    call(rt, ctx, guest::holder_destroy, {event});
    call(rt, ctx, guest::holder_destroy, {array});
}

// Mode (a2) 0: stores into the holder a0 an object made from field +0x90 of the current object. Mode 1: resets the current
// object's part at +0x84 and, when *a3 is set, applies the value made from a3 to it. a1 goes on to 0x08969244.
void func_0896DFCC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 object_name = 0x08CA2880u;
    const u32 out = argument(ctx, 0);
    const u32 handed = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (mode == 0u) {
        const u32 current = frame.at(0u);
        const u32 field = frame.at(4u);
        const u32 made = frame.at(8u);
        call(rt, ctx, 0x08969244u, {current, handed});
        const u32 object = checked_054(rt, ctx, word(rt, current), object_name);
        const u32 value = word(rt, object + 0x90u);
        put(rt, field, value);
        give(ctx, value);
        call(rt, ctx, 0x08A0FD28u, {made, field});
        move_into_054(rt, ctx, out, made);
        call(rt, ctx, guest::holder_destroy, {current});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 current = frame.at(0xCu);
    const u32 made = frame.at(0x10u);
    call(rt, ctx, 0x08969244u, {current, handed});
    u32 object = checked_054(rt, ctx, word(rt, current), object_name);
    call(rt, ctx, 0x089B8BA0u, {object + 0x84u});
    const u32 armed = word(rt, source);
    give(ctx, armed);
    if (armed != 0u) {
        call(rt, ctx, 0x08A0FD80u, {made, source});
        object = checked_054(rt, ctx, word(rt, current), object_name);
        call(rt, ctx, 0x089B8F30u, {object + 0x84u, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
    }
    call(rt, ctx, guest::holder_destroy, {current});
}

// Property accessor on the current object (from a1). Mode (a2) 0: stores into the holder a0 an array of its four numbers.
// Mode 1: reads an array from a3 and, if it has four elements, sets the four numbers from them.
void func_0896E614(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 object_name = 0x08CA2880u;
    const u32 out = argument(ctx, 0);
    const u32 handed = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 current = frame.at(0x10u);
    const u32 array = frame.at(0x24u);
    call(rt, ctx, 0x08969244u, {current, handed});
    give(ctx, 1u);
    if (mode == 0u) {
        const u32 object = checked_054(rt, ctx, word(rt, current), object_name);
        call(rt, ctx, 0x08966B20u, {object, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
        call(rt, ctx, 0x08A98C1Cu, {array, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 number = frame.at(0xCu - i * 4u);
            const u32 value = word(rt, frame.at(0x14u + i * 4u));
            const u32 element = word(rt, word(rt, array) + 0x14u) + i * 4u;
            call(rt, ctx, guest::new_integer_object, {number, value});
            move_into_054(rt, ctx, element, number);
        }
        if (out != array) call(rt, ctx, guest::holder_reset, {out, word(rt, array)});
        call(rt, ctx, guest::holder_destroy, {array});
    } else if (mode == 1u) {
        call(rt, ctx, 0x08A98674u, {array, source});
        const u32 vector = checked_054(rt, ctx, word(rt, array), 0x08CA2ADCu);
        const u32 begin = word(rt, vector + 0x14u);
        const u32 end = word(rt, vector + 0x18u);
        give(ctx, 4u);
        if ((signed_of(end - begin) >> 2) == 4) {
            const u32 object = checked_054(rt, ctx, word(rt, current), object_name);
            u32 numbers[4];
            for (u32 i = 0u; i < 4u; ++i) {
                const u32 data = word(rt, word(rt, array) + 0x14u);
                const u32 element = checked_054(rt, ctx, word(rt, data + i * 4u), 0x08CA2878u);
                numbers[i] = call_virtual(rt, ctx, element, 0x3Cu, {element});
            }
            call(rt, ctx, 0x089668D8u, {object, numbers[0], numbers[1], numbers[2], numbers[3]});
        }
        call(rt, ctx, guest::holder_destroy, {array});
    }
    call(rt, ctx, guest::holder_destroy, {current});
}

// When bit 2 of self+0x60 is set, calls the method found under the name at 0x08CA2B3C with the arguments (a1, a2, self) and
// returns the number it gives (virtual +0x3C of the result), else 0.
void func_0896FC0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    if ((word(rt, self + 0x60u) & 0x4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 method = frame.at(0x1Cu);
    const u32 name = frame.at(0x18u);
    const u32 answer = frame.at(0x20u);
    const u32 arguments = frame.at(0x24u);
    call(rt, ctx, 0x08A76AA0u, {method});
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA2B3Cu});
    call(rt, ctx, 0x08A7BFD0u, {self, method, name});
    call(rt, ctx, 0x08A69D68u, {name});
    if (word(rt, method) == 0u) {
        call(rt, ctx, guest::holder_destroy, {method});
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08A76AA0u, {answer});
    for (u32 i = 0u; i < 3u; ++i) call(rt, ctx, 0x08A76AA0u, {arguments + i * 4u});

    put(rt, frame.at(0x10u), first);
    call(rt, ctx, 0x08A76AACu, {frame.at(0x14u), frame.at(0x10u)});
    move_into_054(rt, ctx, arguments, frame.at(0x14u));
    put(rt, frame.at(8u), second);
    call(rt, ctx, 0x08A76AACu, {frame.at(0xCu), frame.at(8u)});
    move_into_054(rt, ctx, arguments + 4u, frame.at(0xCu));
    put(rt, frame.at(0u), self);
    call(rt, ctx, 0x08A76AACu, {frame.at(4u), frame.at(0u)});
    move_into_054(rt, ctx, arguments + 8u, frame.at(4u));

    const u32 callee = checked_054(rt, ctx, word(rt, method), 0x08CA2878u);
    call_virtual(rt, ctx, callee, 0xCCu, {callee, answer, 3u, arguments});
    const u32 returned = word(rt, answer);
    u32 result = 0u;
    if (returned != 0u) result = call_virtual(rt, ctx, returned, 0x3Cu, {returned});
    for (u32 i = 3u; i-- > 0u;) call(rt, ctx, guest::holder_destroy, {arguments + i * 4u});
    call(rt, ctx, guest::holder_destroy, {answer});
    call(rt, ctx, guest::holder_destroy, {method});
    give(ctx, result);
}

} // namespace st_08969F64
} // namespace gt::game

GT_DECOMP(0x08969F64u, gt::game::st_08969F64::func_08969F64, gt::ReturnKind::Word);
GT_DECOMP(0x0896A09Cu, gt::game::st_08969F64::func_0896A09C, gt::ReturnKind::Word);
GT_DECOMP(0x0896AD58u, gt::game::st_08969F64::func_0896AD58, gt::ReturnKind::Void);
GT_DECOMP(0x0896D72Cu, gt::game::st_08969F64::func_0896D72C, gt::ReturnKind::Word);
GT_DECOMP(0x0896DFCCu, gt::game::st_08969F64::func_0896DFCC, gt::ReturnKind::Word);
GT_DECOMP(0x0896E614u, gt::game::st_08969F64::func_0896E614, gt::ReturnKind::Word);
GT_DECOMP(0x0896FC0Cu, gt::game::st_08969F64::func_0896FC0C, gt::ReturnKind::Word);
