// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases the members of the object at a1: the handles at +0xB8, +0xBC, +0xC0 and +0xB4 through their virtual slot +4, the
// ones at +0x104, +0x108, +0x10C through 0x08B64654, then 0x08B44818(+0x9770), 0x08B2FF20(+0x120), 0x08B088AC(+0x100), and
// finishes by tail-calling 0x08B64654(object). A null object returns untouched.
GT_FUNCTION(0x08C4C6A4u, Class_08CD7B20_destroy, Void, (Game &game, Ptr<u32>, Ptr<Object_08C4C6A4_1> object)) {
    {
        GT_FRAME(0x10u);
        if (object == 0u) return;
        for (const u32 offset : {0xB8u, 0xBCu, 0xC0u, 0xB4u}) {
            const u32 handle = word(game, object + offset);
            if (handle == 0u) continue;
            call_virtual(game, handle, 4u, {handle});
            put(game, object + offset, 0u);
        }
        for (const u32 offset : {0x104u, 0x108u, 0x10Cu}) {
            const u32 handle = word(game, object + offset);
            if (handle == 0u) continue;
            operator_delete(game, handle);
            put(game, object + offset, 0u);
        }
        Class_08CDA9A0_destroy(game, address_of(object->f9770));
        Class_08CDA720_destroy(game, address_of(object->f120));
        delete_held_object(game, address_of(object->held_object));
    }
    operator_delete(game, object);
}

// Reinitialises the object at a0: stores the 0x08CD93D8 vtable, calls 0x08C4F124(+8, +0xC, sp), frees +8 with guest::free
// when set, then stores the 0x08CD9428 vtable and returns it.
GT_FUNCTION(0x08C4F9A8u, Class_08CD93D8_destroy, Word, (Game &game, Ptr<Object_08C4F1B4> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08C4F1B4_0>(methods_08CD93D8);
    func_08C4F124(game, word(game, self + 8u), self->f8.f4);
    const u32 owned = word(game, self + 8u);
    if (owned != 0u) gt_libc_free(game, owned);
    self->method_table = pointer_cast<Object_08C4F1B4_0>(methods_08CD9428);
    return methods_08CD9428;
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
GT_FUNCTION(0x08C5068Cu, Class_08CDA8F8_destroy_and_free, Void, (Game &game, Ptr<Object_08C5068C> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B379E0_owner> owner = self->owner;
        self->method_table = methods_08CDA8F8;
        if (owner != 0u) {
            const u32 count = owner->use_count - 1u;
            owner->use_count = count;
            if (count == 0u) call_virtual(game, owner, 4u, {owner});
        }
    }
    operator_delete(game, self);
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
GT_FUNCTION(0x08C506E8u, Class_08CDA8E8_destroy_and_free, Void, (Game &game, Ptr<Object_08C5060C> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B380C4_object> owner = self->f4;
        self->method_table = methods_08CDA8F8;
        if (owner != 0u) {
            const u32 count = owner->reference_count - 1u;
            owner->reference_count = count;
            if (count == 0u) call_virtual(game, owner, 4u, {owner});
        }
    }
    operator_delete(game, self);
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
GT_FUNCTION(0x08C50C70u, Class_08CDA908_destroy_and_free, Void, (Game &game, Ptr<Object_08B39804> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B38C00> owner = self->owner;
        self->method_table = methods_08CDA8F8;
        if (owner != 0u) {
            const u32 count = owner->reference_count - 1u;
            owner->reference_count = count;
            if (count == 0u) call_virtual(game, owner, 4u, {owner});
        }
    }
    operator_delete(game, self);
}

// Stores the vtable 0x08CDA8F8 at a0; when the +4 owner of a0 is set, decrements the owner's count at +4 and, if it reaches
// zero, tail-calls the owner's virtual slot +4 with the owner. v0 = 0x08CDA8F8 or the new count.
GT_FUNCTION(0x08C50CCCu, Class_08CDA908_destroy, Word, (Game &game, Ptr<Object_08B39804> self)) {
    const Ptr<Object_08B38C00> owner = self->owner;
    self->method_table = methods_08CDA8F8;
    if (owner == 0u) return methods_08CDA8F8;
    const u32 count = owner->reference_count - 1u;
    owner->reference_count = count;
    if (count != 0u) return count;
    const u32 destructor = owner->method_table->f4;
    low_word_before(game, owner->method_table);
    return call_address(game, destructor, {owner}).v0;
}

// Stores the vtable 0x08CDA8F8 at a0; when the +4 owner of a0 is set, decrements the owner's count at +4 and, if it reaches
// zero, tail-calls the owner's virtual slot +4 with the owner. v0 = 0x08CDA8F8 or the new count.
GT_FUNCTION(0x08C50D0Cu, Class_08CDA908_destroy_2, Word, (Game &game, Ptr<Object_08C5068C> self)) {
    const Ptr<Object_08B379E0_owner> owner = self->owner;
    self->method_table = methods_08CDA8F8;
    if (owner == 0u) return methods_08CDA8F8;
    const u32 count = owner->use_count - 1u;
    owner->use_count = count;
    if (count != 0u) return count;
    const u32 destructor = owner->f0->f4;
    low_word_before(game, owner->f0);
    return call_address(game, destructor, {owner}).v0;
}

// Sets the vtable 0x08CDA8F8 on the object at a0; when its +4 owner is set, drops the owner's count at +4 by one and, if
// that reaches zero, calls the owner's virtual slot +4. Tail-calls 0x08B64654(a0).
GT_FUNCTION(0x08C50D4Cu, Class_08CDA908_destroy_and_free_2, Void, (Game &game, Ptr<Object_08C5068C> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B379E0_owner> owner = self->owner;
        self->method_table = methods_08CDA8F8;
        if (owner != 0u) {
            const u32 count = owner->use_count - 1u;
            owner->use_count = count;
            if (count == 0u) call_virtual(game, owner, 4u, {owner});
        }
    }
    operator_delete(game, self);
}

} // namespace gt::game
