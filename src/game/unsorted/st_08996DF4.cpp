// Structured rewrites of functions from 08996DF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996DF4 {

using namespace gt::game::structured;

namespace {

// Registers a method on `self` with one 8-byte value copied from `source` into the frame at `slot`.
static void bind_value_062(Runtime &rt, AllegrexContext &ctx, u32 binder, u32 self, u32 name, u32 slot, u32 source) {
    const u32 high = word(rt, source + 4u);
    const u32 low = word(rt, source);
    put(rt, slot, low);
    put(rt, slot + 4u, high);
    give(ctx, source);
    call(rt, ctx, binder, {self, name, slot, low, high});
}

// Registers a property on `self` with two 8-byte values copied from the sources into the two frame slots.
static void bind_values_062(Runtime &rt, AllegrexContext &ctx, u32 binder, u32 self, u32 name, u32 first_slot,
                            u32 first_source, u32 second_slot, u32 second_source) {
    const u32 first_high = word(rt, first_source + 4u);
    const u32 second_high = word(rt, second_source + 4u);
    const u32 first_low = word(rt, first_source);
    const u32 second_low = word(rt, second_source);
    put(rt, first_slot, first_low);
    put(rt, first_slot + 4u, first_high);
    put(rt, second_slot, second_low);
    put(rt, second_slot + 4u, second_high);
    give(ctx, first_low);
    call(rt, ctx, binder, {self, name, first_slot, second_slot, first_high, second_high});
}

// True when the key of the node (the word 0x08A7BCC0 points at) is the name held at `name`.
static bool key_is_062(Runtime &rt, AllegrexContext &ctx, u32 node, u32 name) {
    const u32 key = word(rt, call(rt, ctx, 0x08A7BCC0u, {node}));
    return key == word(rt, name);
}

} // namespace

// Script method (self = holder pointer, source, argument count, block). With exactly one argument it rebuilds the object in
// `self` from it, then calls the object's method +0x88 twice with a new number object (index 0 and 1).
void func_08996DF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 block = argument(ctx, 3);
    give(ctx, 1u);
    GuestFrame frame(ctx, 0x40u);
    if (count != 1u) return;

    const u32 values = frame.at(0x10u);
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x08969244u, {values, block});
    call(rt, ctx, 0x08996570u, {holder, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA43BCu});
    call(rt, ctx, 0x089966DCu, {object, word(rt, values), frame.at(0x14u), frame.at(0x18u)});

    const u32 replacement = frame.at(0x8u);
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, 0x08A98C1Cu, {replacement, 2u});
    const u32 replacement_object = word(rt, replacement);
    if (self != replacement) call(rt, ctx, guest::holder_reset, {self, replacement_object});
    call(rt, ctx, guest::holder_destroy, {replacement});

    const u32 first = word(rt, self);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA42E0u});
    const u32 first_table = word(rt, first);
    const float first_number = float_at(rt, frame.at(0x14u));
    const u32 first_holder = frame.at(0x4u);
    const u32 first_method = word(rt, first_table + 0x88u);
    give(ctx, first_table);
    call(rt, ctx, guest::new_float_object, {first_holder}, {first_number});
    call(rt, ctx, first_method, {first, 0u, first_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});

    const u32 second = word(rt, self);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA42E0u});
    const u32 second_table = word(rt, second);
    const float second_number = float_at(rt, frame.at(0x14u));
    const u32 second_holder = frame.at(0u);
    const u32 second_method = word(rt, second_table + 0x88u);
    give(ctx, second_table);
    call(rt, ctx, guest::new_float_object, {second_holder}, {second_number});
    call(rt, ctx, second_method, {second, 1u, second_holder});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {values});
}

// Script accessor (self = holder pointer, -, mode, value). Mode 0 copies the object that 0x08995DA8 gives into `self`;
// mode 1 hands `value`, converted by 0x08A76ABC, to 0x08996F50 on the object. Other modes do nothing.
void func_08996F6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    if (mode == 0u) {
        call(rt, ctx, 0x08996570u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA43BCu});
        const u32 result = call(rt, ctx, 0x08995DA8u, {object});
        if (result != self) call(rt, ctx, guest::holder_reset, {self, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 converted = frame.at(4u);
    call(rt, ctx, 0x08996570u, {holder});
    call(rt, ctx, 0x08A76ABCu, {converted, value});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA43BCu});
    call(rt, ctx, 0x08996F50u, {object, converted});
    call(rt, ctx, guest::holder_destroy, {converted});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Picks the node held at self+0x154 and runs 0x089966DC(self, node, first, second) on it; returns 1 if it ran, else 0.
// When 0x08969330 says so, the node is first replaced by the first one of the list that 0x08968C84 accepts.
void func_08997C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08969330u) == 0u) {
        const u32 head = word(rt, self + 0x154u);
        if (head == 0u || word(rt, head + 4u) == 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x089966DCu, {self, head, first, second});
        give(ctx, 1u);
        return;
    }
    const u32 list = call(rt, ctx, 0x089BD4DCu, {self});
    if (list == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 node = call(rt, ctx, 0x089A3130u, {list});
    while (node != 0u && call(rt, ctx, 0x08968C84u, {node}) == 0u) {
        node = call(rt, ctx, 0x08965CE0u, {node});
    }
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::object_retain_weak, {node});
    const u32 old = word(rt, self + 0x154u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x154u, node);
    call(rt, ctx, 0x089966DCu, {self, node, first, second});
    give(ctx, 1u);
}

// Resets the object: releases the node at +0x154, frees the two vectors at +0x158 and +0x164, resets the flags at +0x12C
// and the value at +0x178, and replaces the holders at +0x180 and +0x184 with ones made from 0x08CF6ED8.
void func_08998B70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08994B6Cu, {self});
    const u32 node = word(rt, self + 0x154u);
    if (node != 0u) call(rt, ctx, guest::object_release_weak, {node});
    put(rt, self + 0x154u, 0u);
    put(rt, self + 0x130u, 0u);

    const u32 taken = frame.at(0xCu);  // the begin, end and capacity of the vector being freed
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 vector = self + 0x150u + i * 0xCu;
        const u32 begin = word(rt, vector + 8u);
        const u32 end = word(rt, vector + 0xCu);
        const u32 capacity = word(rt, vector + 0x10u);
        put(rt, taken, begin);
        put(rt, taken + 4u, end);
        put(rt, vector + 8u, 0u);
        put(rt, vector + 0xCu, 0u);
        put(rt, vector + 0x10u, 0u);
        put(rt, taken + 8u, capacity);
        call(rt, ctx, 0x08BF0F4Cu, {begin, end, frame.at(0u), capacity});
        const u32 storage = word(rt, taken);
        const s32 elements = signed_of(word(rt, taken + 8u) - storage) >> 2;
        give(ctx, storage);
        if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, static_cast<u32>(elements) * 4u, 4u});
        put(rt, self + 0x170u + i * 4u, 0u);
    }

    const u32 flags = with_bit_field(with_bit_field(word(rt, self + 0x12Cu), 0u, 2u, 1u), 2u, 3u, 2u);
    put_float(rt, self + 0x178u, 1.0f);
    put(rt, self + 0x12Cu, flags);
    put(rt, self + 0x17Cu, 0u);

    const u32 first_holder = frame.at(8u);
    give(ctx, flags);
    call(rt, ctx, 0x08A76AACu, {first_holder, 0x08CF6ED8u});
    const u32 first_object = word(rt, first_holder);
    if (self + 0x180u != first_holder) call(rt, ctx, guest::holder_reset, {self + 0x180u, first_object});
    call(rt, ctx, guest::holder_destroy, {first_holder});

    const u32 target = word(rt, self + 0x184u);
    if (target != 0u) call(rt, ctx, 0x089D87E0u, {target}, {float_at(rt, self + 0x188u)});

    const u32 second_holder = frame.at(4u);
    call(rt, ctx, 0x089D8A68u, {second_holder, 0x08CF6ED8u});
    const u32 second_object = word(rt, second_holder);
    if (self + 0x184u != second_holder) call(rt, ctx, guest::holder_reset, {self + 0x184u, second_object});
    call(rt, ctx, guest::holder_destroy, {second_holder});
}

// Script-binding setup of the object `self`: names it, stores a retained object at +0x38, then registers its properties
// and methods.
void func_08998CF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xF0u);

    const u32 name = frame.at(4u);
    const u32 table = word(rt, self);
    const u32 set_name = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA43BCu, frame.at(1u)});
    call(rt, ctx, set_name, {self, name});

    // The temporary string is released unless it is the shared empty one.
    const u32 characters = word(rt, name);
    const u32 header = characters - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const s32 uses_before = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses_before <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }

    const u32 object = call(rt, ctx, 0x08994488u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, object);

    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x089987A8u});
    bind_value_062(rt, ctx, 0x08BF3104u, self, 0x08CA4444u, frame.at(0xD8u), 0x08C8C350u);
    bind_value_062(rt, ctx, 0x08BF2294u, self, 0x08CA4454u, frame.at(0xD0u), 0x08C8C348u);
    bind_values_062(rt, ctx, 0x08BF2130u, self, 0x08CA4300u, frame.at(0xC8u), 0x08C8C340u, frame.at(0xC0u), 0x08C8C338u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4314u, frame.at(0xB8u), 0x08C8C330u, frame.at(0xB0u), 0x08C8C328u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4328u, frame.at(0xA8u), 0x08C8C320u, frame.at(0xA0u), 0x08C8C318u);
    bind_values_062(rt, ctx, 0x08BF1FB4u, self, 0x08CA434Cu, frame.at(0x98u), 0x08C8C310u, frame.at(0x90u), 0x08C8C308u);
    bind_values_062(rt, ctx, 0x08BF1FB4u, self, 0x08CA435Cu, frame.at(0x88u), 0x08C8C300u, frame.at(0x80u), 0x08C8C2F8u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA445Cu, frame.at(0x78u), 0x08C8C2F0u, frame.at(0x70u), 0x08C8C2E8u);
    bind_value_062(rt, ctx, 0x08BF32A0u, self, 0x08CA4474u, frame.at(0x68u), 0x08C8C2E0u);
    bind_value_062(rt, ctx, 0x08BF32A0u, self, 0x08CA4488u, frame.at(0x60u), 0x08C8C2D8u);
    call(rt, ctx, 0x08B87108u, {self, 0x08CA449Cu, 0x08996DF4u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA44B0u, 0x089976ACu});
    bind_value_062(rt, ctx, 0x08BF3104u, self, 0x08CA44C0u, frame.at(0x58u), 0x08C8C2D0u);
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA44D0u, 0x08996F6Cu, 0x08996F6Cu});
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA44E4u, frame.at(0x50u), 0x08C8C2C8u, frame.at(0x48u), 0x08C8C2C0u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA44F4u, frame.at(0x40u), 0x08C8C2B8u, frame.at(0x38u), 0x08C8C2B0u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4504u, frame.at(0x30u), 0x08C8C2A8u, frame.at(0x28u), 0x08C8C2A0u);
    bind_values_062(rt, ctx, 0x08BF1E38u, self, 0x08CA4514u, frame.at(0x20u), 0x08C8C298u, frame.at(0x18u), 0x08C8C290u);
    bind_values_062(rt, ctx, 0x08BF1CBCu, self, 0x08CA42F4u, frame.at(0x10u), 0x08C8C288u, frame.at(0x08u), 0x08C8C280u);
}

// Sorts the nodes of the owner's list (from +0xF4, skipping `skip`) into its five slots +0x124..+0x134 by their key
// name, then applies a freshly built value to the node at +0x124 and to the owner.
void func_08999CB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 skip = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 name_a = frame.at(0x4u);
    const u32 name_b = frame.at(0x8u);
    const u32 name_c = frame.at(0xCu);
    const u32 name_d = frame.at(0x10u);
    const u32 temporary = frame.at(0x14u);
    put(rt, self + 0x124u, 0u);
    put(rt, self + 0x128u, 0u);
    put(rt, self + 0x12Cu, 0u);
    put(rt, self + 0x134u, 0u);
    put(rt, self + 0x130u, 0u);
    call(rt, ctx, 0x08A69B3Cu, {name_a, 0x08CA45A4u});
    call(rt, ctx, 0x08A69B3Cu, {name_b, 0x08CA45B0u});
    call(rt, ctx, 0x08A69B3Cu, {name_c, 0x08CA45B8u});
    call(rt, ctx, 0x08A69B3Cu, {name_d, 0x08CA45C4u});

    for (u32 node = word(rt, self + 0xF4u); node != 0u; node = call(rt, ctx, 0x08968A38u, {node})) {
        if (node == skip) continue;
        if (word(rt, self + 0x128u) == 0u && key_is_062(rt, ctx, node, name_a)) {
            put(rt, self + 0x128u, node);
            put(rt, self + 0x12Cu, 0u);
            call(rt, ctx, 0x08969160u, {temporary});
            const u32 chosen = word(rt, self + 0x128u);
            const u32 field_name = frame.at(0u);
            call(rt, ctx, 0x08A69B3Cu, {field_name, 0x08CA45B0u});
            call(rt, ctx, 0x08A7BFD0u, {chosen, temporary, field_name});
            call(rt, ctx, 0x08A69D68u, {field_name});
            const u32 text = word(rt, temporary);
            if (text != 0u) put(rt, self + 0x12Cu, text);
            call(rt, ctx, guest::holder_destroy, {temporary});
        } else if (word(rt, self + 0x12Cu) == 0u && key_is_062(rt, ctx, node, name_b)) {
            put(rt, self + 0x12Cu, node);
        } else if (word(rt, self + 0x134u) == 0u && key_is_062(rt, ctx, node, name_c)) {
            put(rt, self + 0x134u, node);
        } else if (word(rt, self + 0x130u) == 0u && key_is_062(rt, ctx, node, name_d)) {
            put(rt, self + 0x130u, node);
        } else if (word(rt, self + 0x124u) == 0u) {
            const u32 wanted_class = call(rt, ctx, 0x08994F90u);
            if (call(rt, ctx, guest::isInstanceOf, {node, wanted_class}) != 0u) put(rt, self + 0x124u, node);
        }
    }

    const u32 target = word(rt, self + 0x124u);
    give(ctx, target);
    if (target != 0u) {
        call(rt, ctx, 0x08A0EE4Cu, {temporary});
        const u32 built = word(rt, temporary);
        call(rt, ctx, 0x089952F4u, {word(rt, self + 0x124u), built});
        call(rt, ctx, 0x08999898u, {self, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
    }
    call(rt, ctx, 0x08A69D68u, {name_d});
    call(rt, ctx, 0x08A69D68u, {name_c});
    call(rt, ctx, 0x08A69D68u, {name_b});
    call(rt, ctx, 0x08A69D68u, {name_a});
}

} // namespace st_08996DF4
} // namespace gt::game

GT_DECOMP(0x08996DF4u, gt::game::st_08996DF4::func_08996DF4, gt::ReturnKind::Word);
GT_DECOMP(0x08996F6Cu, gt::game::st_08996DF4::func_08996F6C, gt::ReturnKind::Word);
GT_DECOMP(0x08997C1Cu, gt::game::st_08996DF4::func_08997C1C, gt::ReturnKind::Word);
GT_DECOMP(0x08998B70u, gt::game::st_08996DF4::func_08998B70, gt::ReturnKind::Word);
GT_DECOMP(0x08998CF4u, gt::game::st_08996DF4::func_08998CF4, gt::ReturnKind::Word);
GT_DECOMP(0x08999CB4u, gt::game::st_08996DF4::func_08999CB4, gt::ReturnKind::Word);
