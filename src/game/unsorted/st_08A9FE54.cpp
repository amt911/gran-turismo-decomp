// Structured rewrites of functions from 08A9FE54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB2.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a1 = destination pair: calls 0x08AA1DE8 with the frame as a1 (self kept), then stores the resulting two words at *a1.
GT_FUNCTION(0x08AA1EACu, read_word_pair_big_endian, Void, (Game &game, Ptr<Object_08AA1DE8> self, Ptr<Object_08AA1EAC_1> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AA1DE8_1, local_0, 0u);
    read_uint64_big_endian(game, self, &local_0);
    const u32 low = local_0.low;
    const u32 high = local_0.high;
    out->f0 = low;
    out->f4 = high;
}

// self = a0, holder = holder: calls (*holder)->vtable[0xC](self, *holder) and returns self; a null *holder is reported first.
GT_FUNCTION(0x08AA27A4u, get_held_string, Void, (Game &game, u32 self, Ptr<Object_08AA27A4_1> holder)) {
    GT_FRAME(0x10u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {self, object});
}

// self = holder: calls (*self)->vtable[0x48](*self) and leaves its result; a null object is reported first.
GT_FUNCTION(0x08AA2964u, func_08AA2964, Word, (Game &game, Ptr<Object_08AA2964> self)) {
    const u32 object = self->f0;
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x48u, {object}).v0;
}

// self = a0: registers getters and named values on self's object at +0 and returns self.
GT_FUNCTION(0x08AA5944u, build_module_with_members, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {31u, 0x3Cu}});
    Symbol_from_text(game, &local_0, text_08CB2E2C);
    const Ptr<hModule> block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, block, &local_0.symbol);
    local_4 = block;
    Holder_copy(game, self, address_of(local_4));
    Symbol_release(game, &local_0.symbol);
    const auto object_of_self = [&]() {
        const Ptr<Object_08A8220C> object = *self;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const auto getter = [&](u32 address) {
        const Ptr<Object_08808D54> object = pointer_cast<Object_08808D54>(object_of_self());
        const Ptr<Object_08808D54> value = call_address(game, address, {}).v0;
        define_object_by_name(game, object, value);
    };
    const auto built = [&](u32 builder, Ptr<u32> temporary) {
        const Ptr<Object_08808D54> object = pointer_cast<Object_08808D54>(object_of_self());
        call_address(game, builder, {temporary});
        define_holder_by_name(game, object, pointer_cast<Object_08A7CE50_1>(temporary));
        gt_core_holder_destroy(game, temporary);
    };
    const auto named = [&](Ptr<u32> temporary, u32 number, u32 name) {
        const Ptr<Object_08808D54> object = pointer_cast<Object_08808D54>(object_of_self());
        adhoc_new_integer_object(game, temporary, number);
        call_named_method_with_argument(game, object, name, temporary);
        gt_core_holder_destroy(game, temporary);
    };
    getter(0x08A88C04u);
    getter(0x08A6ACA8u);
    built(0x08AA4468u, &local_28);
    built(0x08AB6AD0u, &local_24);
    named(&local_20, 1u, text_08CB2E38);
    named(&local_1C, 2u, text_08CB2E40);
    named(&local_18, 6u, text_08CB2E48);
    named(&local_14, 0u, text_08CB2E50);
    named(&local_10, 4u, text_08CB2E58);
    named(&local_C, 2u, text_08CB2E5C);
    named(&local_8, 1u, text_08CB2E64);
    getter(0x08AB2AA4u);
    getter(0x08A68CD4u);
    getter(0x08AB5E50u);
    getter(0x08AB5454u);
    const Ptr<Object_08808D54> object = pointer_cast<Object_08808D54>(object_of_self());
    register_named_method_object(game, object, text_08CB2E68, 0x08AA593Cu, 0x08AA593Cu);
}

// holder, argument1 = byte value: calls 0x08AA5D2C(holder, &byte, 1) and returns its result.
GT_FUNCTION(0x08AA5D90u, func_08AA5D90, Void, (Game &game, Ptr<Object_08AA5D2C> holder, u32 argument1)) {
    GT_FRAME(0x20u);
    put8(game, frame.at(0u), argument1);
    write_bytes_via_held_object(game, holder, frame.at(0u), 1u);
}

// self = a0, half = a1: calls 0x08AA5DB4(self, half & 0xFFFF) and returns self.
GT_FUNCTION(0x08AA602Cu, write_uint16_2, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 a1)) {
    GT_FRAME(0x10u);
    write_uint16(game, self, a1 & 0xFFFFu);
    return self;
}

// kind = a0 (format letter), holder = a1 (pointer to object), destination = a2: converts the object's value to the type
// named by kind and passes it to 0x08BEED1C(destination, bytes, size); returns that call's result.
GT_FUNCTION(0x08AA72CCu, append_packed_value, Void, (Game &game, u32 kind, Ptr<u32> holder, u32 destination)) {
    GT_FRAME(0x20u);
    u32 low = 0u;
    u32 high = 0u;
    const Ptr<Object_0897783C_object> object = *holder;
    if (object != 0u) {
        const GuestResult both = call_virtual(game, object, 0x50u, {object});
        low = both.v0;
        high = both.v1;
    }
    u32 size = 0u;
    if (kind - 'B' < 0x32u) {
        switch (kind) {
        case 'B':
        case 'b':
            size = 1u;
            break;
        case 'S':
        case 's':
            size = 2u;
            break;
        case 'I':
        case 'i':
            size = 4u;
            break;
        case 'L':
        case 'l':
            size = 8u;
            break;
        case 'F':
        case 'f': {
            size = 4u;
            u32 bits = 0u;
            const Ptr<Object_0897783C_object> floating = *holder;
            if (floating != 0u) bits = bits_of(call_pointer(game, floating->method_table->f54, {floating}).f0);
            low = bits;
            high = 0u;
            break;
        }
        case 'D':
        case 'd': {
            size = 8u;
            u32 value_low = 0u;
            u32 value_high = 0u;
            const Ptr<Object_0897783C_object> wide = *holder;
            if (wide != 0u) {
                const u32 target = wide->method_table->f58;
                const GuestResult both_2 = call_pointer(game, target, {wide, target});
                value_low = both_2.v0;
                value_high = both_2.v1;
            }
            low = value_low;
            high = value_high;
            break;
        }
        default:
            break;
        }
    }
    for (u32 index = 0u; index != size; ++index) {
        const u32 shift = (kind >= 'a' ? index : size - 1u - index) * 8u;
        const u32 byte = shift >= 32u ? high >> (shift - 32u)
                                      : (low >> shift) | (shift == 0u ? 0u : high << (32u - shift));
        put8(game, frame.at(index), byte);
    }
    String_append_text(game, destination, frame.at(0u), size);
}

// No arguments: tail-calls 0x08AA8E00(1, 0xFFFF).
GT_FUNCTION(0x08AA8F10u, func_08AA8F10, Word, (Game &game)) {
    return initialize_static_table(game, 1u, 0xFFFFu);
}

} // namespace gt::game
