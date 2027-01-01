// Structured rewrites of functions from 08C1A70C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C19CEC) from the word at a0+0xC and the byte at
// a0+0x18; returns the new object.
GT_FUNCTION(0x08C1A70Cu, Class_08CD1DE8_clone, Word, (Game &game, Ptr<Object_08C1A348> self)) {
    GT_FRAME(0x10u);
    const u32 owner = self->owner;
    const Ptr<Object_08C19CEC> object = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CD0E30_construct(game, object, owner, self->f18);
    return object;
}

// Writes into the 0x100-byte ring buffer of the record (a0, buffer at +0x10, write offset at +4, fill count at +0xC) at
// most a2 bytes from a1, limited by the free space and wrapping at 0x100; returns the number of bytes written.
GT_FUNCTION(0x08C1B60Cu, write_to_ring_buffer, Void, (Game &game, Ptr<Object_08C1B60C> record, Ptr<u8> source, u32 requested)) {
    const u32 space = 0x100u - record->used_count;
    const u32 limit = requested < space ? requested : space;
    if (limit != 0u) {
        const u32 offset = record->offset;
        u32 remaining = limit + offset;
        Ptr<u8> write = record + 0x10u + offset;
        if (remaining >= 0x100u) {
            const u32 to_end = 0x100u - offset;
            for (u32 i = 0u; i != to_end; ++i) {
                *write = *source;
                ++source;
                ++write;
            }
            remaining -= 0x100u;
            write = address_of(record->write_buffer);
            if (remaining != 0u) {
                for (u32 i = 0u; i != remaining; ++i) {
                    *write = *source;
                    ++source;
                    ++write;
                }
            }
        } else {
            for (u32 i = 0u; i != limit; ++i) {
                *write = *source;
                ++source;
                ++write;
            }
        }
        record->offset = remaining;
        record->used_count += limit;
    }
}

// Tail-calls the virtual method at vtable offset 0xC of the object at *a0.
GT_FUNCTION(0x08C1F5E8u, func_08C1F5E8, Word, (Game &game, Ptr<Object_08C1F5E8> object)) {
    const Ptr<Object_08C1F5E8_table> table = object->table;
    const u32 method = table->method;
    low_word_before(game, table);
    return call_address(game, method, {object}).v0;
}

// Looks up the holder for a1 (0x08A61594); if the object at *holder is not null, tail-calls its virtual method at vtable
// offset 0xC0 with (object, holder); otherwise returns the holder in v0.
GT_FUNCTION(0x08C2016Cu, Class_08CD29D0_forward_value_to_object, Word, (Game &game, u32, Ptr<Object_08A61584> value)) {
    u32 holder;
    {
        GT_FRAME(0x10u);
        holder = func_08A61594(game, value);
    }
    const Ptr<Object_08C2016C_object> object = Ptr<Object_08C2016C_result>(holder)->f0;
    if (object == 0u) {
        return holder;
    }
    const u32 method = object->method_table->fC0;
    low_word_before(game, object->method_table);
    return call_address(game, method, {object, holder}).v0;
}

// With value = a1: calls 0x08A6158C twice (the first answer is kept); the object at the second answer's word 0 is
// reported when null (0x08A5BB7C), runs its virtual method at offset 0xC4 with the first answer, then tail-calls
// 0x08A61584(value, first answer).
GT_FUNCTION(0x08C201ACu, Class_08CD28B8_apply_value_and_push_it, Word, (Game &game, u32, Ptr<Object_08A61584> value)) {
    u32 first;
    u32 holder;
    {
        GT_FRAME(0x10u);
        first = func_08A6158C(game, value);
        holder = func_08A6158C(game, value);
        const u32 object = Ptr<Object_08C201AC_holder>(holder)->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xC4u, {object, first});
    }
    return func_08A61584(game, value, first);
}

// Takes the object at *object_holder (reported when null through 0x08A5BB7C(0x08CB06B8)), calls its virtual method at offset 0x48
// and stores the low half of the answer at a0+0x14; returns the answer.
GT_FUNCTION(0x08C24790u, hUShort_set_value_from_object, Word, (Game &game, Ptr<hUShort> self, Ptr<Object_08C24790_1> object_holder)) {
    const u32 object = object_holder->f0;
    GT_FRAME(0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x48u, {object}).v0;
    self->f14 = value;
    return value;
}

// Builds a string local at the frame from t0 (0x08A76ABC), calls the member pointer at self+0x14 (offset at self+0x18,
// low bit = virtual) on the object *a2, then the member pointer at self+0x1C (offset at self+0x20) on the first result
// with the string, and destroys the string (0x08A5B9EC).
GT_FUNCTION(0x08C2626Cu, Class_08CD4038_call_member_chain_with_string, Word, (Game &game, Ptr<Object_08C2626C> self, u32, Ptr<Object_08C2626C_2> object_holder, u32, Ptr<u32> text)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_copy_3(game, address_of(local_0), text);
    const u32 object = object_holder->f0;
    const u32 pointer = self->f14;
    const u32 adjust = self->f18;
    const Ptr<Object_08C2626C_target> target = object + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = pointer;
    if ((adjust & 1u) != 0u) {
        const u32 entry = target->f0 + pointer;
        function = word(game, entry);
        low_word_before(game, entry);
    }
    const u32 result = call_address(game, function, {target, adjust, pointer, function}).v0;
    const u32 adjust2 = self->f20;
    const Ptr<Object_08C2626C_target2> target2 = result + static_cast<u32>(signed_of(adjust2) >> 1);
    const u32 pointer2 = self->f1C;
    const u32 function2 = (adjust2 & 1u) != 0u ? word(game, target2->base + pointer2) : pointer2;
    call_pointer(game, function2, {target2, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

// Resets the object a0: sets its vtable to 0x08CD4108, resets the part at +0xC (0x08C00860), destroys the part at +8
// (0x08A5B9EC), sets the vtable to 0x08CD1F30 and tail-calls 0x08A5B9EC on the part at +4.
GT_FUNCTION(0x08C2815Cu, Class_08CD4108_destroy, Word, (Game &game, Ptr<Object_08C27D08> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD4108;
        erase_subtree(game, self + 0xCu, word(game, self + 0x14u));
        gt_core_holder_destroy(game, self + 8u);
        self->method_table = methods_08CD1F30;
    }
    return gt_core_holder_destroy(game, address_of(self->child_holder));
}

} // namespace gt::game
