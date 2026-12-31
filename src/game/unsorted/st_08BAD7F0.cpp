// Structured rewrites of functions from 08BAD7F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destructor: sets the vtable at +0 to 0x08CC2F78, releases the shared pointers at +0x28, +0x20, +0x14 and +0xC, then
// tail-calls the base destructor 0x08B64654(self).
GT_FUNCTION(0x08BB017Cu, Class_08CC2F78_destroy_and_free, Void, (Game &game, Ptr<Object_088AFB34> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08BA3C50_answer>(methods_08CC2F78);
        release_block(game, self->f28);
        release_block(game, self->f20);
        release_block(game, self->f14);
        release_block(game, self->fC);
    }
    operator_delete(game, self);
}

// Destructor: sets the vtable at +0 to 0x08CC2FC0, disposes the member at +0x58 (unless it is 0x08D75298, through
// 0x08B60804(holder - 4, -1) and 0x08B93554(holder - 0xC, sp)), releases the shared pointers at +0x54, +0x4C, +0x3C and
// +0x2C, releases the second count of the one at +0x24, sets vtable 0x08CC3000 and calls 0x08B64654(self) for the result.
GT_FUNCTION(0x08BB0860u, Class_08CC2FC0_destroy_and_free, Void, (Game &game, Ptr<Object_088B0418> self)) {
    GT_FRAME(0x20u);
    const u32 holder = self->text;
    const u32 object = holder - 0xCu;
    self->method_table = pointer_cast<Object_08B97770_answer>(methods_08CC2FC0);
    if (object != data_shared_empty_cell) {
        if (signed_of(exchange_and_add(game, holder - 4u, 0xFFFFFFFFu)) <= 0)
            free_memory_3(game, object);
    }
    release_block(game, self->additional_block);
    release_block(game, self->second_block);
    release_block(game, self->first_block);
    self->method_table = pointer_cast<Object_08B97770_answer>(methods_08CC2FE0);
    release_block(game, self->block);
    const u32 last = self->weak_count;
    if (last != 0u && count_down(game, last + 8u)) call_virtual(game, last, 0xCu, {last});
    self->method_table = pointer_cast<Object_08B97770_answer>(methods_08CC3000);
    operator_delete(game, self);
}

// Inserts the item *value at at in the array self {begin +0, end +4, capacity +8}: when full or at is not the end calls
// 0x08BB35FC(self, at, value), else appends in place. Returns the address of the item at the original index.
GT_FUNCTION(0x08BB3AE4u, insert_word_returning_slot, Word, (Game &game, Ptr<Object_08BB35FC> self, Ptr<Object_08BB35FC_1> at, Ptr<Object_08BB35FC_2> value)) {
    GT_FRAME(0x10u);
    Ptr<Object_08BB3AE4_result> begin = self->begin;
    const Ptr<Object_08BB3AE4_end> end = self->end;
    const u32 capacity = self->capacity;
    const s32 index = signed_of(at - begin) >> 2;
    if (end == capacity || end != at) {
        insert_pooled_element_into_array(game, self, at, value);
        begin = self->begin;
    } else {
        Ptr<Object_08BB3AE4_end> next = end + 4u;
        if (end != 0u) {
            end->f0 = value->f0;
            begin = self->begin;
            next = self->end + 4u;
        }
        self->end = next;
    }
    return begin + static_cast<u32>(index) * 4u;
}

// Allocates an 8-byte object (0x08B62344) with vtable 0x08CC3CC8 and a copy of the float at +4 of self; returns it.
GT_FUNCTION(0x08BB9AA8u, Class_08CC3CC8_clone, Word, (Game &game, Ptr<Object_08BB9AA8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BB9AA8> object = static_cast<u32>(operator_new(game, 8u));
    object->method_table = pointer_cast<Object_08BB9BB0_table>(methods_08CC3CC8);
    bits(object->f4) = bits_of(self->f4);
    return object;
}

} // namespace gt::game
