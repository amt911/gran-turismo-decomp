// Structured rewrites of functions from 08AA19C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB2.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail jump to the virtual slot 0x110 of the object `*a0` (a0 and a1 pass through, a2 = 1).
GT_FUNCTION(0x08AA19C8u, func_08AA19C8, Void, (Game &game, Ptr<Object_08A71B00> self, u32 other)) {
    const Ptr<Object_08AA19C8_object> object = self->f0;
    const u32 method = object->method;
    call_address(game, method, {self, other, 1u});
}

// Reads 2 bytes from the object at a0 (virtual 0x110 into a stack buffer) and stores at a1 the big-endian
// half-word with the high byte sign extended and the result truncated to 16 bits; returns that value.
GT_FUNCTION(0x08AA1A28u, read_int16_big_endian, Void, (Game &game, Ptr<Object_08AA1A28> self, Ptr<u16> destination)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 buffer = frame.at(0u);
    const u32 method = self->method_table->f110;
    call_pointer(game, method, {self, buffer, 2u});
    *destination = 0u;
    u32 value = 0u;
    for (u32 cursor = buffer; cursor != buffer + 2u; ++cursor) {
        const u32 byte = *Ptr<u8>{cursor};
        value = (static_cast<u32>(signed_of(value << 24) >> 24) << 8) | byte;
    }
    *destination = value;
}

// As 0x08AA1A28 but the high byte is shifted in unsigned; returns the 16-bit big-endian value.
GT_FUNCTION(0x08AA1AD8u, read_uint16_big_endian, Void, (Game &game, Ptr<Object_08AA1AD8> self, Ptr<u16> destination)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 buffer = frame.at(0u);
    const u32 method = self->f0->f110;
    call_pointer(game, method, {self, buffer, 2u});
    *destination = 0u;
    u32 value = 0u;
    for (u32 cursor = buffer; cursor != buffer + 2u; ++cursor) {
        const u32 byte = *Ptr<u8>{cursor};
        value = ((value << 8) & 0xFFFFu) | byte;
    }
    *destination = value;
}

// Reads 8 bytes from the object at a0 (virtual 0x110 into a stack buffer) and stores them at a1 as two
// big-endian words (low, high); returns low in v0 and high in v1.
GT_FUNCTION(0x08AA1DE8u, read_uint64_big_endian, Void, (Game &game, Ptr<Object_08AA1DE8> self, Ptr<Object_08AA1DE8_1> destination)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 buffer = frame.at(0u);
    const u32 method = self->method_table->f110;
    call_pointer(game, method, {self, buffer, 8u});
    destination->low = 0u;
    destination->high = 0u;
    u32 low = 0u;
    u32 high = 0u;
    for (u32 cursor = buffer; cursor != buffer + 8u; ++cursor) {
        const u32 byte = *Ptr<u8>{cursor};
        high = (high << 8) | (low >> 24);
        low = (low << 8) | byte;
    }
    destination->low = low;
    destination->high = high;
}

// Reads a string of n = 0x08A71C1C(stream) bytes into the holder *a1 (0x08B86674, made unique by 0x08B88FF8
// when its count is not negative), then tail-jumps to the stream's virtual 0x110(stream, body, n).
GT_FUNCTION(0x08AA1F40u, read_variable_length_string, Void, (Game &game, Ptr<Object_08A71B00> stream, Ptr<Object_08AA1F40_1> text)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 n = read_variable_length_number(game, stream);
    if (n == 0u) return;
    resize_byte_string_fill(game, address_of(text->string), n, 0u);
    u32 body = text->string;
    const u32 method = stream->f0->method;
    if (signed_of(word(game, body - 4u)) >= 0) {
        String_leak_hard(game, pointer_cast<u32>(text));
        body = text->string;
    }
    frame.close();
    call_address(game, method, {stream, body, n});
}

// Builds a temporary integer object from the signed byte integer_value (0x08A85B1C), assigns it to self (0x08A76ABC),
// destroys the temporary; returns self.
GT_FUNCTION(0x08AA2134u, assign_int8_object, Word, (Game &game, u32 self, u32 integer_value)) {
    const u32 byte_value = static_cast<u32>(signed_of(integer_value << 24) >> 24);
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_integer_object(game, address_of(temporary), byte_value);
    Holder_copy_3(game, self, &temporary);
    gt_core_holder_destroy(game, &temporary);
    return self;
}

// Builds a stack record (0x08A6D2D4), assigns it to self (0x08A76ABC), destroys it; returns self.
GT_FUNCTION(0x08AA2D10u, assign_string_object, Word, (Game &game, u32 self, u32 a1)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    GT_LOCAL(u32, record, 0u);
    StringObject_make(game, &record, a1);
    Holder_copy_3(game, self, &record);
    gt_core_holder_destroy(game, &record);
    return self;
}

// Builds a callback list in a stack record, allocates a 0x38-byte object (0x08A5BC20) into slot 4, stores it
// into self (0x08A76AB4), frees the record, then registers 18 name/callback pairs and a final 0x08C307DC
// entry on *self; returns self.
GT_FUNCTION(0x08AA30ECu, create_module_with_methods, Void, (Game &game, Ptr<u32> self)) {
    struct Handler {
        u32 name;
        u32 function;
    };
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    GT_LOCAL(Object_08A69B3C, list, 0u);
    const u32 slot = frame.at(4u);
    Symbol_from_text(game, &list, text_08CB2BCC);
    const Ptr<hModule> allocated = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, allocated, &list.symbol);
    put(game, slot, allocated);
    Holder_copy(game, self, slot);
    Symbol_release(game, &list.symbol);
    const Handler handlers[18] = {
        {text_08CB2BDC, 0x08AA34F0u}, {text_08CB2BE0, 0x08AA3568u}, {text_08CB2BE4, 0x08AA35E4u}, {text_08CB2BE8, 0x08AA3660u},
        {text_08CB2BEC, 0x08AA36DCu}, {text_08CB2BF4, 0x08AA3758u}, {text_08CB2BFC, 0x08AA37D4u}, {text_08CB2C04, 0x08AA3850u},
        {text_08CB2C08, 0x08AA3928u}, {text_08CB2C0C, 0x08AA39FCu}, {text_08CB2C14, 0x08AA3AF8u}, {text_08CB2C1C, 0x08AA3BE8u},
        {text_08CB2C24, 0x08AA3C5Cu}, {text_08CB2C28, 0x08AA3CD8u}, {text_08CB2C30, 0x08AA3D54u}, {text_08CB2C38, 0x08AA3DD0u},
        {text_08CB2C40, 0x08AA3E4Cu}, {text_08CB2C48, 0x08AA3EC8u},
    };
    for (const Handler &handler : handlers) {
        const Ptr<Object_08A8220C> target = *self;
        if (target == 0u) gt_core_null_object_check(game);
        register_named_method(game, pointer_cast<Object_08808D54>(target), handler.name, handler.function);
    }
    const Ptr<Object_08A8220C> target = *self;
    if (target == 0u) gt_core_null_object_check(game);
    register_function_member_2(game, target, text_08CB2C50, 0x08AA30A0u);
}

// Calls virtual 0x54 of the object held by *a2 (assert 0x08CB2BB8 when null), converts its float result with
// 0x08B663B4, wraps it in a new float object (0x08A87EEC) and assigns that to self unless it is the same slot;
// destroys the temporary. Returns v0 of the destructor call.
GT_FUNCTION(0x08AA3DD0u, Math_floor, Word, (Game &game, u32 self, u32, Ptr<Object_08AA3DD0_2> holder)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const Ptr<Object_08AA3DD0_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f54;
    const float value = call_pointer(game, method, {object}).f0;
    const float converted = floor_float_2(game, value);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_float_object(game, address_of(slot), converted);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Tail jump to virtual 0x10C of the object held by *a0 (assert 0x08CB2EB8 when null), with a0 = object, a1 and a2
// passed through; v0 holds the method address.
GT_FUNCTION(0x08AA5D2Cu, write_bytes_via_held_object, Word, (Game &game, Ptr<Object_08AA5D2C> holder, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const Ptr<Object_08AA5D2C_object> object = holder->held_object;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f10C;
    frame.close();
    return call_pointer(game, method, {object, first, second}).v0;
}

} // namespace gt::game
