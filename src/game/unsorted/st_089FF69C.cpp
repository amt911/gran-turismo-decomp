// Structured rewrites of functions from 089FF69C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089FF69C {

using namespace gt::game::structured;

namespace {

// Converts the script values at a3 (two or three of them, a2 says how many) into holders, calls virtual `slot` of the target that
// `make_target` builds from a1, then destroys the holders. `class_name` goes to the null check of the target.
static void call_setter_081(Runtime &rt, AllegrexContext &ctx, u32 make_target, u32 convert, u32 slot, u32 class_name) {
    const u32 script = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count == 2u) {
        const u32 target = frame.at(8u), first = frame.at(4u), second = frame.at(0u);
        give(ctx, 2u);
        call(rt, ctx, make_target, {target, script, count, values});
        call(rt, ctx, convert, {first, values});
        call(rt, ctx, convert, {second, values + 4u});
        const u32 object = word(rt, target);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + slot);
        give_pair(ctx, table, method);
        call(rt, ctx, method, {object, 0u, word(rt, first), word(rt, second)});
        call(rt, ctx, guest::holder_destroy, {second});
        call(rt, ctx, guest::holder_destroy, {first});
        call(rt, ctx, guest::holder_destroy, {target});
        return;
    }
    give(ctx, 3u);
    if (count != 3u) return;
    const u32 target = frame.at(0u), first = frame.at(4u), second = frame.at(8u), third = frame.at(0xCu);
    call(rt, ctx, make_target, {target, script, count, values});
    call(rt, ctx, 0x089AB370u, {first, values});
    call(rt, ctx, convert, {second, values + 4u});
    call(rt, ctx, convert, {third, values + 8u});
    const u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, table, method);
    call(rt, ctx, method, {object, word(rt, first), word(rt, second), word(rt, third)});
    call(rt, ctx, guest::holder_destroy, {third});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, guest::holder_destroy, {first});
    call(rt, ctx, guest::holder_destroy, {target});
}

// The float that virtual `slot` of the object pointed to by `holder` returns.
static float member_value_081(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B0Cu});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, method, table);
    return call_float(rt, ctx, method, {object});
}

// With three or more values at a3: reads an integer and two floats from their objects and passes them, with `flag`, to
// 0x08A01C8C on the target that 0x08A01338 builds from a1.
static void apply_three_values_081(Runtime &rt, AllegrexContext &ctx, u32 flag) {
    const u32 script = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count < 3) return;
    u32 object = word(rt, values);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B0Cu});
    const u32 first = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const float second = member_value_081(rt, ctx, values + 4u, 0x54u);
    const float third = member_value_081(rt, ctx, values + 8u, 0x54u);
    call(rt, ctx, 0x08A01338u, {frame.at(0u), script});
    object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B14u});
    call(rt, ctx, 0x08A01C8Cu, {object, flag, first}, {second, third});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x1D0.
void func_089FF69C(Runtime &rt, AllegrexContext &ctx) {
    call_setter_081(rt, ctx, 0x089FF65Cu, 0x08A0FD80u, 0x1D0u, 0x08CA8A30u);
}

// Script binding: sets one or two values (a3, count a2) on the object of script a1 through virtual slot 0x1CC.
void func_089FF904(Runtime &rt, AllegrexContext &ctx) {
    const u32 script = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count == 1u) {
        const u32 target = frame.at(4u), value = frame.at(0u);
        give(ctx, 1u);
        call(rt, ctx, 0x089FF65Cu, {target, script, count, values});
        call(rt, ctx, 0x08A0FD80u, {value, values});
        const u32 object = word(rt, target);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8A30u});
        call_virtual(rt, ctx, object, 0x1CCu, {object, 0u, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
        call(rt, ctx, guest::holder_destroy, {target});
        return;
    }
    give(ctx, 2u);
    if (count != 2u) return;
    const u32 target = frame.at(0u), first = frame.at(4u), second = frame.at(8u);
    call(rt, ctx, 0x089FF65Cu, {target, script, count, values});
    call(rt, ctx, 0x089AB370u, {first, values});
    call(rt, ctx, 0x08A0FD80u, {second, values + 4u});
    const u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8A30u});
    call_virtual(rt, ctx, object, 0x1CCu, {object, word(rt, first), word(rt, second)});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, guest::holder_destroy, {first});
    call(rt, ctx, guest::holder_destroy, {target});
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x1C4.
void func_089FFA1C(Runtime &rt, AllegrexContext &ctx) {
    call_setter_081(rt, ctx, 0x089FF65Cu, 0x08A0FD80u, 0x1C4u, 0x08CA8A30u);
}

// Writes to a0 the rectangle (x, y, width, height) that joins the origin-anchored zero box with the boxes of the node list at
// a1 + 0xF4. Returns a0.
void func_08A00D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 bounds = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, bounds, 0u);
    put(rt, bounds + 4u, 0u);
    put(rt, bounds + 8u, 0u);
    put(rt, bounds + 0xCu, 0u);
    for (u32 node = word(rt, owner + 0xF4u); node != 0u; node = call(rt, ctx, 0x08968A38u, {node})) {
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        call(rt, ctx, 0x0896A35Cu, {node, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
        const float x = float_at(rt, bounds);
        const float box_x = float_at(rt, frame.at(0u));
        const float box_y = float_at(rt, frame.at(4u));
        const float box_width = float_at(rt, frame.at(8u));
        const float box_height = float_at(rt, frame.at(0xCu));
        const float left = x < box_x ? x : box_x;
        const float box_right = box_x + box_width;
        const float box_bottom = box_y + box_height;
        const float y = float_at(rt, bounds + 4u);
        const float top = y < box_y ? y : box_y;
        float right = x + float_at(rt, bounds + 8u);
        if (right < box_right) right = box_right;
        float bottom = y + float_at(rt, bounds + 0xCu);
        if (bottom < box_bottom) bottom = box_bottom;
        put_float(rt, bounds, left);
        put_float(rt, bounds + 8u, right - left);
        put_float(rt, bounds + 4u, top);
        put_float(rt, bounds + 0xCu, bottom - top);
    }
    give(ctx, bounds);
}

// Script binding: when a2 > 0, passes the value at a3 to 0x08A003F8 on the object of script a1.
void func_08A014DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 script = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 target = frame.at(0u), value = frame.at(4u);
    call(rt, ctx, 0x08A01338u, {target, script, argument(ctx, 2), values});
    call(rt, ctx, 0x08969244u, {value, values});
    const u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B14u});
    call(rt, ctx, 0x08A003F8u, {object, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {target});
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x230.
void func_08A01780(Runtime &rt, AllegrexContext &ctx) {
    call_setter_081(rt, ctx, 0x08A01338u, 0x08969244u, 0x230u, 0x08CA8B14u);
}

// Script binding: with three or more values (a3, count a2) calls 0x08A01C8C with flag 0 on the object of script a1.
void func_08A01EE8(Runtime &rt, AllegrexContext &ctx) {
    apply_three_values_081(rt, ctx, 0u);
}

// Script binding: with three or more values (a3, count a2) calls 0x08A01C8C with flag 1 on the object of script a1.
void func_08A01FFC(Runtime &rt, AllegrexContext &ctx) {
    apply_three_values_081(rt, ctx, 1u);
}

// Stores into the string at a0 the text that 0x08A76AAC makes from the value of the object of script a1.
void func_08A0255C(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 target = frame.at(8u), text = frame.at(4u), value = frame.at(0u);
    call(rt, ctx, 0x08A01338u, {target, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    const u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B14u});
    put(rt, value, call(rt, ctx, 0x08A00B0Cu, {object}));
    call(rt, ctx, 0x08A76AACu, {text, value});
    if (string != text) call(rt, ctx, guest::holder_reset, {string, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {text});
    call(rt, ctx, guest::holder_destroy, {target});
}

// Assigns the string a1 points to (length at text - 0xC) to the one at a0 + 0x104, then calls 0x08A02110(a0, 1). An equal
// string is skipped if it is empty or the word at a0 + 0x108 is set; an empty new string releases the old block instead.
void func_08A0268C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 string = self + 0x104u;
    GuestFrame frame(ctx, 0x30u);
    const u32 incoming = word(rt, source);
    const u32 current = word(rt, string);
    const u32 incoming_length = word(rt, incoming - 0xCu);
    put(rt, frame.at(8u), incoming_length);
    const u32 current_length = word(rt, current - 0xCu);
    const u32 shorter = current_length < incoming_length ? frame.at(0xCu) : frame.at(8u);
    put(rt, frame.at(0xCu), current_length);
    const u32 difference = call(rt, ctx, guest::memcmp, {incoming, current, word(rt, shorter)});
    if (difference == 0u && incoming_length == current_length) {
        if (word(rt, current - 0xCu) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 field_108 = word(rt, self + 0x108u);
        if (field_108 != 0u) {
            give(ctx, field_108);
            return;
        }
    }
    const u32 length = word(rt, incoming - 0xCu);
    if (length != 0u) {
        give(ctx, length);
        call(rt, ctx, 0x08B855E0u, {string, source});
    } else {
        const u32 empty_block = 0x08D74FD0u;
        const u32 previous = frame.at(4u);
        put(rt, previous, empty_block + 0xCu);
        give(ctx, empty_block + 0xCu);
        call(rt, ctx, 0x08BEEF60u, {previous, string});
        const u32 text = word(rt, previous);
        const u32 block = text - 0xCu;
        if (block != empty_block && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x08A02110u, {self, 1u});
}

// Stores into the float array at a0 + 0x20, element a1, what virtual slot 0x54 of the object pointed to by a2 returns.
void func_08A03C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 table_base = argument(ctx, 0);
    const u32 offset = argument(ctx, 1) * 4u;
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    const u32 element = table_base + 0x20u + offset;
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D38u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x54u);
    give_pair(ctx, method, table);
    put_float(rt, element, call_float(rt, ctx, method, {object, offset}));
}

} // namespace st_089FF69C
} // namespace gt::game

GT_DECOMP(0x089FF69Cu, gt::game::st_089FF69C::func_089FF69C, gt::ReturnKind::Word);
GT_DECOMP(0x089FF904u, gt::game::st_089FF69C::func_089FF904, gt::ReturnKind::Word);
GT_DECOMP(0x089FFA1Cu, gt::game::st_089FF69C::func_089FFA1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A00D00u, gt::game::st_089FF69C::func_08A00D00, gt::ReturnKind::Word);
GT_DECOMP(0x08A014DCu, gt::game::st_089FF69C::func_08A014DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A01780u, gt::game::st_089FF69C::func_08A01780, gt::ReturnKind::Word);
GT_DECOMP(0x08A01EE8u, gt::game::st_089FF69C::func_08A01EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A01FFCu, gt::game::st_089FF69C::func_08A01FFC, gt::ReturnKind::Word);
GT_DECOMP(0x08A0255Cu, gt::game::st_089FF69C::func_08A0255C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0268Cu, gt::game::st_089FF69C::func_08A0268C, gt::ReturnKind::Word);
GT_DECOMP(0x08A03C80u, gt::game::st_089FF69C::func_08A03C80, gt::ReturnKind::Word);
