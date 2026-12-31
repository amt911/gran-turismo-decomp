// Structured rewrites of functions from 08875DB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08BA.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = holder): calls the virtual +0x14 and +0x18 (with f12 = 0x3C888889) of holder->field_0, then for
// each index below holder->+0xC whose bit in the mask at +0x28 is set calls holder->field_0's virtual +0x50 and the
// picked object's virtual +0xD8. Leaves v0 = 0.
GT_FUNCTION(0x0887AB44u, update_flagged_entries, Void, (Game &game, Ptr<Object_0887AA74> holder, u32 a1, float step)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08891080_2> object = word(game, holder);
    if (object == 0u) return;
    call_virtual(game, object, 0x14u, {object, a1, 0u, 0u}, {step});
    const Ptr<Object_08891080_2> again = word(game, holder);
    call_virtual(game, again, 0x18u, {again, 0u, 0u, 0u}, {float_of(0x3C888889u)});
    if (signed_of(word(game, holder + 0xCu)) <= 0) return;
    for (s32 index = 0; index < signed_of(word(game, holder + 0xCu)); ++index) {
        bool set = false;
        if (index >= 0 && index < 0x18) {
            const Ptr<u32> slot = address_of(holder->bitmap[static_cast<u32>(index) >> 5u]);
            set = ((*slot >> (static_cast<u32>(index) & 31u)) & 1u) != 0u;
        }
        if (set) {
            const Ptr<Object_08891080_2> owner = word(game, holder);
            const u32 pick = call_virtual(game, owner, 0x50u, {owner, static_cast<u32>(index)}).v0;
            if (pick != 0u) call_virtual(game, pick, 0xD8u, {pick});
        }
    }
}

// Constructor of a shared pointer: a new 0x60-byte block at +0 and its control block at +4, then stores in the block
// (+0x50) the 64-bit value 0x088854A8 gives for `value` on the owner's list. Returns the object.
GT_FUNCTION(0x0887FA54u, Class_08CC11C8_construct, Word, (Game &game, Ptr<Object_0887F704> object, Ptr<Object_0887FA54_1> owner, u32 value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    const Ptr<Object_08BA47E0> created = static_cast<u32>(operator_new(game, 0x60u));
    created->method_table = pointer_cast<Object_08BA49E4_table>(methods_08CC1218);
    object->method_table = created;
    const Ptr<Object_08BA49E4> control = static_cast<u32>(operator_new(game, 0x10u));
    control->f4 = 1u;
    control->f8 = 1u;
    control->child = created;
    control->method_table = methods_08CC1258;
    object->control = control;
    ignore_variadic_arguments(game, object + 0x4u, created, created, 1u);
    const Ptr<Object_08BA47E0> block = object->method_table;
    const u64 entry = get_nested_byte_word_pair(game, address_of(owner->f74->f4));
    const u32 low = static_cast<u32>(entry);
    const u32 high = static_cast<u32>(entry >> 32);
    local_0 = low;
    local_4 = high;
    local_10 = low;
    local_14 = high;
    block->low = low;
    block->high = high;
    func_08B4E648(game, block + 0x10u);
    return object;
}

} // namespace gt::game
