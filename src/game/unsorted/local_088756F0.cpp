// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// 0x088756F0 (a0 = a pointer to the owner, a1 = a name, a2 = a qualifier): a name whose first byte is zero counts as empty; an
// empty or absent qualifier makes the caller pass 0 and takes the owner's default through 0x0886B2F4(owner). Then a present
// name is matched with 0x0886A950(found, name); on a hit (or without a name) the tail call 0x0886B9A4(owner, name, qualifier)
// does the work, and when nothing matched v0 is the found pointer.
GT_FUNCTION(0x088756F0u, find_by_name_and_qualifier, Word, (Game &game, Ptr<Object_088756F0> owner, Ptr<u8> name_argument, Ptr<u8> qualifier_argument)) {
    GT_FRAME(0x20u);
    Ptr<u8> name = name_argument;
    Ptr<u8> qualifier = qualifier_argument;
    if (name != 0u && *name == 0u) name = 0u;
    u32 found;
    if (qualifier == 0u || *qualifier == 0u) {
        if (qualifier != 0u) qualifier = 0u;
        found = func_0886B2F4(game, pointer_cast<Object_0886B2F4>(owner->owner));
    } else {
        found = 0u;
    }
    if (name != 0u) {
        if (found == 0u) {
            frame.close();
            return func_0886B9A4(game, pointer_cast<Object_0886B920>(owner->owner), name, qualifier);
        }
        if (compare_object_tag_string(game, found, name) == 0u) {
            frame.close();
            return func_0886B9A4(game, pointer_cast<Object_0886B920>(owner->owner), name, qualifier);
        }
    }
    if (found != 0u) return found;
    frame.close();
    return func_0886B9A4(game, pointer_cast<Object_0886B920>(owner->owner), name, qualifier);
}

// Destructor of this: sets its vtable, frees the block at +0xC, calls vtable slot 4 of the object at +8, destroys the array
// at +4 from its last 0x7C-byte element to its first and frees its header, then tail-calls 0x08B64654(this).
GT_FUNCTION(0x088A11F8u, Class_08CC27E8_destroy_and_free, Void, (Game &game, Ptr<Object_088A11F8> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_089590A4_table>(methods_08CC27E8);
    const Ptr<s8> block = self->links;
    if (block != 0u) operator_delete_array(game, block);
    const Ptr<Object_088A10B4> object = self->table;
    if (object != 0u) call_virtual(game, object, 4u, {object});
    const Ptr<Object_088A0EB4> array = self->records;
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        const Ptr<Object_088A0EB4> end = array + count * 0x7Cu;
        Ptr<Object_088A0EB4> element = end;
        if (array != end) {
            for (u32 cursor = end - 0x7Cu; ; cursor -= 0x7Cu) {
                element = cursor;
                call_virtual(game, element, 0u, {element});
                if (self->records == element) break;
            }
        }
        operator_delete_array(game, element - 4u);
    }
    self->method_table = pointer_cast<Object_089590A4_table>(methods_08CC2990);
    frame.close();
    operator_delete(game, self);
}

// Initialises the object at `self`: sets its vtable and field pointers, constructs four entries and two holders, then clears +0x7C.
GT_FUNCTION(0x08A9DB10u, Class_08CD48C0_construct, Word, (Game &game, Ptr<Object_08A9CEFC> self)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    self->method_table = methods_08CD48C0;
    self->string_tree.sentinel = self + 0x10u;
    self->string_tree.f14 = 0u;
    self->string_tree.f4 = 0u;
    self->string_tree.subtree = 0u;
    self->string_tree.first_node = self + 0x10u;
    self->list_head.f4 = address_of(self->list_head);
    self->list_head.head = self + 0x24u;
    self->list_head.f8 = self + 0x2Cu;
    put(game, self + 0x30u, self + 0x2Cu);
    Holder_copy(game, address_of(self->core_holder), &g_empty_holder);
    Holder_copy(game, self + 0x38u, &g_empty_holder);
    Holder_copy(game, self + 0x3Cu, &g_empty_holder);
    Holder_copy(game, self + 0x40u, &g_empty_holder);
    const u32 marker = &g_empty_string_table;
    put(game, self + 0x48u, marker);
    put(game, self + 0x44u, marker);
    LightMutex_create(game, address_of(self->mutex));
    hArray_new_object(game, self + 0x74u);
    const u32 result = hArray_new_object(game, self + 0x78u);
    put8(game, self + 0x7Cu, 0u);
    return result;
}

} // namespace gt::game
