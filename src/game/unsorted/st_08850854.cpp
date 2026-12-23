// Structured rewrites of functions from 08850854 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08850854 {

using namespace gt::game::structured;

namespace {

// The script value made from `source`: 0x088547C4 puts it in the holder at `slot`, 0x08854678 takes what the caller needs
// from it, and the holder is destroyed again.
static u32 converted_value_017(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 source) {
    call(rt, ctx, 0x088547C4u, {slot, source});
    const u32 holder = word(rt, slot);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 converted = call(rt, ctx, 0x08854678u, {holder});
    call(rt, ctx, guest::holder_destroy, {slot});
    return converted;
}

// Script accessor of one integer field of a block, `field` bytes into it and 1 or 2 bytes wide. Arguments: the output
// holder, the source of the block, a flag (> 0 writes) and the holder of the new value.
static void block_attribute_017(Runtime &rt, AllegrexContext &ctx, u32 field, bool halfword) {
    const u32 output = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const bool writing = signed_of(argument(ctx, 2)) > 0;
    const u32 new_value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (writing) {
        const u32 converted = converted_value_017(rt, ctx, frame.at(8u), source);
        const u32 block = call(rt, ctx, guest::selected_block_address, {converted});
        const u32 new_value = word(rt, new_value_holder);
        if (new_value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, new_value, 0x3Cu, {new_value});
        if (halfword) {
            put16(rt, block + field, value);
        } else {
            put8(rt, block + field, value);
        }
        return;
    }
    const u32 converted = converted_value_017(rt, ctx, frame.at(4u), source);
    const u32 block = call(rt, ctx, 0x088A65E8u, {converted});
    const u32 value = halfword ? u16_at(rt, block + field) : u8_at(rt, block + field);
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, value});
    const u32 object = word(rt, result);
    if (output != result) call(rt, ctx, guest::holder_reset, {output, object});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace

// When the third argument is positive, feeds the block made from a1 and two values of the object held at a3 (virtual
// +0xDC and +0xD8) to 0x088A6ABC, and stores the integer result in the holder at a0.
void func_08850854(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 converted = converted_value_017(rt, ctx, frame.at(4u), source);
    const u32 first_object = word(rt, object_holder);
    if (first_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
    const u32 first = call_virtual(rt, ctx, first_object, 0xDCu, {first_object, 0u});
    const u32 second_object = word(rt, object_holder);
    if (second_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
    const u32 second = call_virtual(rt, ctx, second_object, 0xD8u, {second_object});
    const u32 number = call(rt, ctx, 0x088A6ABCu, {converted, first, second});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, number});
    const u32 value = word(rt, result);
    if (output != result) call(rt, ctx, guest::holder_reset, {output, value});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Lets 0x088A5B3C list float pairs of the block made from a1, copies the count and the pairs into a 0x804-byte buffer,
// formats it with 0x08A44D9C and assigns the result to the holder at a0.
void func_08850B84(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x430u);
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {0x804u});
    const u32 converted = converted_value_017(rt, ctx, frame.at(4u), source);
    const u32 list = frame.at(8u);  // the count, then the pairs
    call(rt, ctx, 0x088A5B3Cu, {converted, list});
    const u32 count = word(rt, list);
    put(rt, buffer, count);
    if (signed_of(count) > 0) {
        u32 from = list + 4u;
        u32 to = buffer;
        for (u32 index = 0u; index != count; ++index) {
            put_float(rt, to + 4u, float_at(rt, from));
            put_float(rt, to + 8u, float_at(rt, from + 4u));
            from += 8u;
            to += 8u;
        }
        give(ctx, to);
    }
    const u32 result = frame.at(0u);
    call(rt, ctx, 0x08A44D9Cu, {result, buffer, 0x804u, 1u});
    const u32 text = word(rt, result);
    if (output != result) call(rt, ctx, guest::holder_reset, {output, text});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Takes five floats of the block made from a1 (0x088A5CC0), boxes each one into an element of a new five-element array and
// assigns the array to the holder at a0.
void func_088511E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 converted = converted_value_017(rt, ctx, frame.at(4u), source);
    const u32 values = frame.at(0xCu);
    const u32 array = frame.at(8u);
    call(rt, ctx, 0x088A5CC0u,
         {converted, values, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    call(rt, ctx, 0x08A98C1Cu, {array, 5u});
    const u32 boxed = frame.at(0u);
    for (u32 offset = 0u; offset != 0x14u; offset += 4u) {
        const u32 array_object = word(rt, array);
        const float value = float_at(rt, values + offset);
        const u32 elements = word(rt, array_object + 0x14u);
        call(rt, ctx, guest::new_float_object, {boxed}, {value});
        const u32 element = elements + offset;
        if (element != boxed) call(rt, ctx, guest::holder_reset, {element, word(rt, boxed)});
        call(rt, ctx, guest::holder_destroy, {boxed});
    }
    const u32 filled = word(rt, array);
    if (output != array) call(rt, ctx, guest::holder_reset, {output, filled});
    call(rt, ctx, guest::holder_destroy, {array});
}

// Combines the blocks made from a1 and a3 with 0x088A78B4 and stores the integer result in the holder at a0.
void func_08851670(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 first_source = argument(ctx, 1);
    const u32 second_source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = converted_value_017(rt, ctx, frame.at(8u), first_source);
    const u32 second = converted_value_017(rt, ctx, frame.at(4u), second_source);
    const u32 combined = call(rt, ctx, 0x088A78B4u, {first, second});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, combined});
    if (output != result) call(rt, ctx, guest::holder_reset, {output, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Reads or writes the byte at +0x142 of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_08852188(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x142u, false);
}

// Reads or writes the byte at +0x12A of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_08852DB8(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x12Au, false);
}

// Reads or writes the halfword at +0x10E of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_088531C8(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x10Eu, true);
}

// Reads or writes the halfword at +0x110 of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_088532CC(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x110u, true);
}

// Reads or writes the halfword at +0x112 of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_088533D0(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x112u, true);
}

// Reads or writes the halfword at +0x11E of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_088539E8(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x11Eu, true);
}

// Reads or writes the byte at +0x155 of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_08853BF0(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x155u, false);
}

// Reads or writes the byte at +0x161 of a block: a0 output, a1 block source, a2 > 0 writes, a3 new value's holder.
void func_08853CF4(Runtime &rt, AllegrexContext &ctx) {
    block_attribute_017(rt, ctx, 0x161u, false);
}

} // namespace st_08850854
} // namespace gt::game

GT_DECOMP(0x08850854u, gt::game::st_08850854::func_08850854, gt::ReturnKind::Word);
GT_DECOMP(0x08850B84u, gt::game::st_08850854::func_08850B84, gt::ReturnKind::Word);
GT_DECOMP(0x088511E0u, gt::game::st_08850854::func_088511E0, gt::ReturnKind::Word);
GT_DECOMP(0x08851670u, gt::game::st_08850854::func_08851670, gt::ReturnKind::Word);
GT_DECOMP(0x08852188u, gt::game::st_08850854::func_08852188, gt::ReturnKind::Word);
GT_DECOMP(0x08852DB8u, gt::game::st_08850854::func_08852DB8, gt::ReturnKind::Word);
GT_DECOMP(0x088531C8u, gt::game::st_08850854::func_088531C8, gt::ReturnKind::Word);
GT_DECOMP(0x088532CCu, gt::game::st_08850854::func_088532CC, gt::ReturnKind::Word);
GT_DECOMP(0x088533D0u, gt::game::st_08850854::func_088533D0, gt::ReturnKind::Word);
GT_DECOMP(0x088539E8u, gt::game::st_08850854::func_088539E8, gt::ReturnKind::Word);
GT_DECOMP(0x08853BF0u, gt::game::st_08850854::func_08853BF0, gt::ReturnKind::Word);
GT_DECOMP(0x08853CF4u, gt::game::st_08850854::func_08853CF4, gt::ReturnKind::Word);
