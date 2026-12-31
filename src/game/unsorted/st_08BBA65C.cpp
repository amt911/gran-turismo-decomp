// Structured rewrites of functions from 08BBA65C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls the virtual function at +8 of the object in a1 (argument 1), if there is one, with the object as a0 and a1.
GT_FUNCTION(0x08BBA65Cu, Class_08CC4060_call_virtual_with_self, Void, (Game &game, Ptr<Object_08BBA65C>, Ptr<Object_08BBA65C_1> object)) {
    if (object == 0u) return;
    const Ptr<Object_08BBA65C_vtable> vtable = object->f0;
    call_address(game, vtable->f8, {object, object});
}

// Tail-calls the virtual function at +8 of the object in a1 (argument 1), if there is one, with the object as a0 and a1.
GT_FUNCTION(0x08BBA67Cu, Class_08CC4090_call_virtual_with_self, Void, (Game &game, Ptr<u32>, Ptr<Object_08BBA67C_1> object)) {
    if (object == 0u) return;
    const Ptr<Object_08BBA67C_vtable> vtable = object->vtable;
    call_address(game, vtable->virtual_method, {object, object});
}

// Calls 0x08BBD2DC with `length` and the signed byte in `value`, and stores its answer at `out`.
GT_FUNCTION(0x08BBD380u, construct_signed_filled_string, Void, (Game &game, Ptr<Object_08BBD380> out, u32 length, u32 value, u32)) {
    GT_FRAME(0x10u);
    const u32 signed_byte = static_cast<u32>(static_cast<s8>(value));
    out->string = create_filled_string(game, length, signed_byte);
}

// Runs the member-function pointer at +0x30/+0x34 of the object (a0) while holding the shared block at +0x2C. Unless a flag
// (+0xD / +0xE, chosen by word +0xA8 of the state in a1) is set afterwards, it then lets go of the thing at +8.
GT_FUNCTION(0x08BC0190u, invoke_callback_then_release, Void, (Game &game, Ptr<Object_088AFBA4> self, Ptr<Object_08BC0190_1> state)) {
    u32 block;
    u32 vtable;
    {
        GT_FRAME(0x10u);
        block = self->block;
        retain_block(game, block);
        const u32 selector = self->selector;
        self->shutdown_flag = 1u;
        self->voice_active = 0u;
        const u32 base = self->base;
        const Ptr<Object_08BC0190_adjusted> adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 method;
        if ((selector & 1u) != 0u) {
            method = word(game, adjusted->f0 + self->method_offset);
        } else {
            method = self->method_offset;
        }
        call_address(game, method, {adjusted, selector, base});
        u32 flag;
        if (state->fA8 != 0u) {
            flag = self->voice_active;
        } else {
            flag = self->fD;
            if (flag == 0u) flag = self->voice_active;
        }
        if (flag == 0u) {
            const Ptr<Object_08AC0248_1> held = self->child;
            call_virtual(game, held, 0xCu, {held, 0u});
            clear_child_four_words(game, self);
            self->child = 0u;
        }
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        vtable = Ptr<Object_08BAF064_block>(block)->f0;
    }
    call_address(game, Ptr<Object_08BC0190_vtable>(vtable)->fC, {block});
}

// Drops one reference of the holder in a1 (count at +4). When the count reaches -1, calls the virtual function at +4 of the
// object it holds (first word) and hands the holder to 0x08B64654.
GT_FUNCTION(0x08BC11DCu, Class_08CC4EA8_release_holder_reference, Void, (Game &game, u32, Ptr<Object_08BC11DC_1> holder)) {
    {
        GT_FRAME(0x10u);
        const u32 count = holder->reference_count - 1u;
        holder->reference_count = count;
        if (count != 0xFFFFFFFFu) return;
        const Ptr<Object_08BC11DC_object> object = holder->f0;
        if (object != 0u) {
            const Ptr<Object_08BC11DC_vtable> vtable = object->method_table;
            low_word_before(game, vtable);
            call_address(game, vtable->f4, {object, holder});
        }
    }
    operator_delete(game, holder);
}

// Destructor of the object in a0: releases the shared blocks at +0xA0, +0x98, +0x8C, +0x84 and +0x2C, then one weak count of
// the block at +0x24, moving the vtable down to the base classes on the way.
GT_FUNCTION(0x08BC12ACu, Class_08CC5200_destroy, Word, (Game &game, Ptr<Object_08BC12AC> self)) {
    GT_FRAME(0x10u);
    const u32 first_block = self->first_block;
    self->method_table = methods_08CC5200;
    release_block(game, first_block);
    release_block(game, self->f98);
    release_block(game, self->f8C);
    release_block(game, self->f84);
    const u32 base_block = self->f2C;
    self->method_table = methods_08CC5220;
    release_block(game, base_block);
    const u32 weak_block = self->weak_block;
    if (weak_block != 0u && count_down(game, weak_block + 8u)) {
        call_virtual(game, weak_block, 0xCu, {weak_block, 1u});
    }
    self->method_table = methods_08CC3000;
    return methods_08CC3000;
}

// Clones the 0x18-byte object in a0: allocates a new one with vtable 0x08CC4970 and copies the words +4 to +0x14.
GT_FUNCTION(0x08BC31A0u, Class_08CC4970_clone, Word, (Game &game, Ptr<Object_08BBDDBC> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBDDBC> copy = static_cast<u32>(operator_new(game, 0x18u));
    copy->method_table = pointer_cast<Object_08BC3D94_vtable>(methods_08CC4970);
    const u32 field_14 = source->f14;
    const u32 field_4 = source->f4;
    const u32 field_8 = source->f8;
    const u32 field_C = source->fC;
    const u32 field_10 = source->f10;
    copy->f14 = field_14;
    copy->f4 = field_4;
    copy->f8 = field_8;
    copy->fC = field_C;
    copy->f10 = field_10;
    return copy;
}

// Clones the 0x14-byte object in a0: allocates a new one with vtable 0x08CC4458 and copies the words +4 to +0x10.
GT_FUNCTION(0x08BC31FCu, Class_08CC4458_clone, Word, (Game &game, Ptr<Object_08BBE628> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE628> copy = static_cast<u32>(operator_new(game, 0x14u));
    copy->method_table = pointer_cast<Object_08BC3F18_vtable>(methods_08CC4458);
    const u32 field_10 = source->f10;
    const u32 field_4 = source->f4;
    const u32 field_8 = source->f8;
    const u32 field_C = source->fC;
    copy->f10 = field_10;
    copy->f4 = field_4;
    copy->f8 = field_8;
    copy->fC = field_C;
    return copy;
}

// Clones the object in a0: allocates 0x14 bytes with vtable 0x08CC4D00 and copies the words +4, +8, +0xC and the byte +0x10.
GT_FUNCTION(0x08BC32D4u, Class_08CC4D00_clone, Word, (Game &game, Ptr<Object_08BBE560> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE560> copy = static_cast<u32>(operator_new(game, 0x14u));
    copy->method_table = pointer_cast<Object_08BC3CE8_vtable>(methods_08CC4D00);
    const u32 field_8 = source->f8;
    const u32 field_4 = source->f4;
    const u32 field_C = source->fC;
    copy->f8 = field_8;
    copy->f4 = field_4;
    copy->fC = field_C;
    copy->f10 = source->f10;
    return copy;
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC5070 and copies the halfword at +4.
GT_FUNCTION(0x08BC3428u, Class_08CC5070_clone, Word, (Game &game, Ptr<Object_08BBDF4C> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBDF4C> copy = static_cast<u32>(operator_new(game, 8u));
    copy->method_table = methods_08CC5070;
    copy->f4 = source->f4;
    return copy;
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC5028 and copies the byte at +4.
GT_FUNCTION(0x08BC3464u, Class_08CC5028_clone, Word, (Game &game, Ptr<Object_08BBDA9C> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBDA9C> copy = static_cast<u32>(operator_new(game, 8u));
    copy->method_table = pointer_cast<Object_08BC382C_table>(methods_08CC5028);
    copy->f4 = source->f4;
    return copy;
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC50B8 and copies the halfword at +4.
GT_FUNCTION(0x08BC34A0u, Class_08CC50B8_clone, Word, (Game &game, Ptr<Object_08BBE014> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE014> copy = static_cast<u32>(operator_new(game, 8u));
    copy->method_table = methods_08CC50B8;
    copy->f4 = source->f4;
    return copy;
}

} // namespace gt::game
