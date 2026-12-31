// Structured rewrites of functions from 08B973E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the value cached at +0x48 of `self`, or else tail-calls the virtual method at slot +0x20.
GT_FUNCTION(0x08B973E0u, Class_08CBFAF0_get_cached_or_virtual_value, Word, (Game &game, Ptr<Object_08B973D0> self)) {
    const u32 cached = self->cached_value;
    if (cached != 0u) return cached;
    const Ptr<Object_08B973E0_table> table = self->method_table;
    const u32 method = table->cached_method;
    return call_pointer(game, method, {self}).v0;
}

// Destructor of an object holding four refcounted handles (+0x28, +0x20, +0x14, +0xC): sets vtable 0x08CC2F78, releases
// them, then tail-calls the base destructor 0x08B64654(self).
GT_FUNCTION(0x08B989A8u, Class_08CBFCA8_destroy_2, Void, (Game &game, Ptr<Object_08B97610> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08B9774C_answer>(methods_08CC2F78);
        release_block(game, self->f28);
        release_block(game, self->f20);
        release_block(game, self->f14);
        release_block(game, self->fC);
    }
    operator_delete(game, self);
}

// Builds a 0x68-byte object from two shared handles stored at self+0 and self+4: allocates an inner 0x2C-byte object,
// two small holders, a copied pair of handles and a callback holder; destroys the temporaries at the end.
GT_FUNCTION(0x08B99268u, create_object_from_member_handles, Void, (Game &game, Ptr<Object_08B99268> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_08B975B8> inner = static_cast<u32>(operator_new(game, 0x2Cu));
    Class_08CC2F78_construct(game, pointer_cast<Object_088AFB34>(inner));
    inner->method_table = pointer_cast<Object_08B97794_answer>(methods_08CBFBC8);
    put(game, frame.at(8u), inner);
    const Ptr<Object_08B97794> first = static_cast<u32>(operator_new(game, 0x10u));
    first->method_table = methods_08CBFBE0;
    first->f4 = 1u;
    first->f8 = 1u;
    first->child = inner;
    local_C = first;
    ignore_variadic_arguments(game, address_of(local_C), inner, inner, 1u);
    const u32 holder = self->holder;
    const Ptr<Object_08874C04_entry> pointer = self->entry;
    put(game, frame.at(0x14u), holder);
    put(game, frame.at(0x10u), pointer);
    retain_block(game, holder);
    const Ptr<Object_088B0418> second = static_cast<u32>(operator_new(game, 0x68u));
    Class_08CC2FC0_construct(game, second, frame.at(0x10u), frame.at(8u));
    local_0 = second;
    const Ptr<Object_08B97770> third = static_cast<u32>(operator_new(game, 0x10u));
    third->f4 = 1u;
    third->child = second;
    third->method_table = methods_08CBFBF8;
    third->f8 = 1u;
    put(game, frame.at(4u), third);
    replace_refcounted_slot(game, frame.at(4u), second == 0u ? 0u : second + 0x20u, second);
    load_next_listed_entry(game, local_0);
    release_block(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(0x14u)));
    release_block(game, local_C);
}

// Destructor of an object holding four refcounted handles (+0x28, +0x20, +0x14, +0xC): sets vtable 0x08CC2F78, releases
// them, then tail-calls the base destructor 0x08B64654(self).
GT_FUNCTION(0x08B99618u, Class_08CBFCE0_destroy, Void, (Game &game, Ptr<Object_088759BC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08B995D0_answer>(methods_08CC2F78);
        release_block(game, self->f28);
        release_block(game, self->f20);
        release_block(game, self->f14);
        release_block(game, self->block);
    }
    operator_delete(game, self);
}

// Allocates a 0x14-byte object (0x08B62344) with vtable 0x08CC0DF8, copies words +8, +4, +0xC and the byte at +0x10 of
// `source` into it and returns it.
GT_FUNCTION(0x08B9EB34u, Class_08CC0DF8_clone_object, Word, (Game &game, Ptr<Object_08B9C6A8> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9C6A8> object = static_cast<u32>(operator_new(game, 0x14u));
    object->method_table = methods_08CC0DF8;
    const u32 word8 = source->f8;
    const u32 word4 = source->f4;
    const u32 wordC = source->fC;
    object->f8 = word8;
    object->f4 = word4;
    object->fC = wordC;
    object->f10 = source->f10;
    return object;
}

// Allocates a 0x14-byte object (0x08B62344) with vtable 0x08CC0C28, copies words +0x10, +4, +8 and +0xC of `source`
// into it and returns it.
GT_FUNCTION(0x08B9EC60u, Class_08CC0C28_clone_object, Word, (Game &game, Ptr<Object_08B9C518> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9C518> object = static_cast<u32>(operator_new(game, 0x14u));
    object->method_table = methods_08CC0C28;
    const u32 word10 = source->f10;
    const u32 word4 = source->f4;
    const u32 word8 = source->f8;
    const u32 wordC = source->fC;
    object->f10 = word10;
    object->f4 = word4;
    object->f8 = word8;
    object->fC = wordC;
    return object;
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC0DF8 for the three words and byte at +0xC of `source`,
// swaps it into *slot and tail-calls the vtable +4 destructor of the old holder if there was one.
GT_FUNCTION(0x08B9EFE8u, Class_08CC0DC8_set_boxed_three_words_and_byte, Word, (Game &game, u32, Ptr<Object_08B9EFE8_1> slot, Ptr<Object_08B9EFE8_2> source)) {
    Ptr<Object_08B9C6A8> result = 0u;
    Ptr<Object_08B9C6A8> old = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C6A8> object = static_cast<u32>(operator_new(game, 0x14u)); result = object;
        object->method_table = methods_08CC0DF8;
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 third = source->f8;
        object->f4 = first;
        object->f8 = second;
        object->fC = third;
        object->f10 = source->fC;
        old = slot->f0;
        slot->f0 = object;
    }
    if (old != 0u) return call_slot(game, old, 4u, {old}).v0;
    return result;
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC0C28 for the four words at `source`, swaps it into *slot
// and tail-calls the vtable +4 destructor of the old holder if there was one.
GT_FUNCTION(0x08B9F138u, Class_08CC0BF8_set_boxed_four_words, Word, (Game &game, u32, Ptr<Object_08B9F138_1> slot, Ptr<Object_08B9F138_2> source)) {
    Ptr<Object_08B9C518> result = 0u;
    Ptr<Object_08B9C518> old = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C518> object = static_cast<u32>(operator_new(game, 0x14u)); result = object;
        object->method_table = methods_08CC0C28;
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 fourth = source->fC;
        const u32 third = source->f8;
        object->f8 = second;
        object->f4 = first;
        object->fC = third;
        object->f10 = fourth;
        old = slot->f0;
        slot->f0 = object;
    }
    if (old != 0u) return call_slot(game, old, 4u, {old}).v0;
    return result;
}

// Sets the vtable of `self` to 0x08CC1488, calls 0x08B9A574(self+0x50, self+0x54, stack buffer), frees the word at +0x50
// if nonzero (0x08B35254) and finally sets vtable 0x08CC1238, also returned in v0.
GT_FUNCTION(0x08BA56ECu, Class_08CC1488_destroy, Word, (Game &game, Ptr<Object_08BA5388> self)) {
    GT_FRAME(0x20u);
    const Ptr<u8> first = pointer_cast<u8>(self->point_list.begin);
    const u32 second = self->point_list.end;
    self->method_table = pointer_cast<Object_08BA53E8_table>(methods_08CC1488);
    func_08B9A574(game, first, second);
    const Ptr<u8> owned = pointer_cast<u8>(self->point_list.begin);
    if (owned != 0u) gt_libc_free(game, owned);
    self->method_table = pointer_cast<Object_08BA53E8_table>(methods_08CC1238);
    return methods_08CC1238;
}

} // namespace gt::game
