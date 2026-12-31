// Structured rewrites of functions from 08C21C38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C21C38 {

using namespace gt::game::structured;

namespace {

// A pointer to member function as the records keep it: the word at `record` is the function (or its vtable offset), the word
// after it is twice the `this` adjustment, odd for a virtual one.
struct Method_443 {
    u32 object;
    u32 function;
};
static Method_443 bound_method_443(Runtime &rt, u32 record, u32 object) {
    const u32 adjustment = word(rt, record + 4u);
    u32 function = word(rt, record);
    const u32 target = object + static_cast<u32>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) function = word(rt, word(rt, target) + function);
    return {target, function};
}
// The call of the getter held at self+0x14 on `object`; a virtual one leaves the address of its vtable entry in v0.
static u32 call_getter_443(Runtime &rt, AllegrexContext &ctx, u32 self, u32 object) {
    const u32 adjustment = word(rt, self + 0x18u);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 function = pointer;
    if ((adjustment & 1u) != 0u) {
        const u32 entry = word(rt, target) + pointer;
        give(ctx, entry);
        function = word(rt, entry);
    }
    return call(rt, ctx, function, {target, adjustment, pointer, function});
}

} // namespace

} // namespace st_08C21C38
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C21C38;

// Asks 0x08A6158C about the object (second argument) and hands the answer to 0x08A61E3C together with the object.
GT_FUNCTION(0x08C21C38u, Class_08CD2C50_hold_top_value, Word, (Game &game, u32, Ptr<Object_08A61584> object)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = func_08A6158C(game, object);
    }
    return assign_member_holder_from_argument(game, object, value);
}

// Builds a temporary string through 0x08A7C3A4 from what 0x08A6158C says about the object (second argument), passes it to
// 0x08A62C54 for the object and destroys it.
GT_FUNCTION(0x08C23038u, Class_08CD3610_push_object_scope_with_string, Word, (Game &game, u32, Ptr<Object_08A61584> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = func_08A6158C(game, object);
    hModule_holder_from(game, &local_0, value);
    push_scope_and_run(game, object, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// std::string::find_first_not_of(this, set, position, count): the first index from position on whose character is not among
// the count bytes at set, or -1.
GT_FUNCTION(0x08C24530u, find_first_not_of_2, Word, (Game &game, Ptr<Object_08C24530> self, Ptr<u8> set, u32 index, u32 count)) {
    GT_FRAME(0x20u);
    u32 characters = self->characters;
    if (index < word(game, characters - 0xCu)) {
        do {
            const s32 character = s8_at(game, index + characters);
            if (find_byte_in_memory(game, set, static_cast<u32>(character), count) == 0u) {
                return index;
            }
            characters = self->characters;
            ++index;
        } while (index < word(game, characters - 0xCu));
    }
    return 0xFFFFFFFFu;
}

// Stores at `out` what 0x08C19348 answers for (length, `character` as a signed byte, and the fourth argument).
GT_FUNCTION(0x08C24838u, construct_string_from_signed_byte, Void, (Game &game, Ptr<Object_08C24838> out, u32 length, u32 character, u32)) {
    GT_FRAME(0x10u);
    const u32 signed_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
    out->string_object = make_filled_string(game, length, signed_byte);
}

// Makes two temporary strings from the two words at t0, runs the getter of self (a0) on the object at *a2 and then the
// method at self+0x1C on its answer with both strings.
GT_FUNCTION(0x08C26328u, Class_08CD3F18_call_method_with_two_strings, Word, (Game &game, u32 self, u32, Ptr<u32> source, u32, Ptr<Object_08C26328_4> names)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Holder_copy_3(game, address_of(local_4), pointer_cast<u32>(names));
    Holder_copy_3(game, address_of(local_0), address_of(names->holder));
    const u32 value = call_getter_443(game.rt, game.ctx, self, *source);
    const Method_443 method = bound_method_443(game, self + 0x1Cu, value);
    call_pointer(game, method.function, {method.object, address_of(local_4), address_of(local_0)});
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

// Converts the two words at t0 (the second into a temporary string), runs the getter of self (a0) on the object at *a2 and
// then the method at self+0x1C on its answer with both.
GT_FUNCTION(0x08C26414u, Class_08CD3DF8_call_setter_with_two_arguments, Word, (Game &game, u32 self, u32, Ptr<u32> source, u32, Ptr<Object_08C26414_4> names)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 converted = get_held_uint(game, names);
    Holder_copy_3(game, address_of(local_0), address_of(names->f4));
    const u32 value = call_getter_443(game.rt, game.ctx, self, *source);
    const Method_443 method = bound_method_443(game, self + 0x1Cu, value);
    call_pointer(game, method.function, {method.object, converted, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

// Runs the getter of self (a0) on the object at *a2, has the method at self+0x1C return a temporary string for it and the
// converted t0, and assigns the string made from that by 0x08BF7C60 to text (a1).
GT_FUNCTION(0x08C26B8Cu, Class_08CD3DB0_call_string_method_with_uint, Word, (Game &game, u32 self, u32 text, Ptr<u32> source, u32, u32 method_argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 converted = get_held_uint(game, method_argument);
    const u32 value = call_getter_443(game.rt, game.ctx, self, *source);
    const Method_443 method = bound_method_443(game, self + 0x1Cu, value);
    call_pointer(game, method.function, {address_of(local_0), method.object, converted});
    copy_holder_via_temporary(game, address_of(local_4), &local_0);
    if (text != address_of(local_4)) gt_core_holder_reset(game, text, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Calls 0x08BFEBAC(owner, owner + 4, node + 0x10) for every node in [first, last); 0x08B5F16C gives the next node.
GT_FUNCTION(0x08C27DC8u, insert_node_range, Void, (Game &game, Ptr<Object_089BA6E8_2> owner, u32 node, u32 last)) {
    GT_FRAME(0x20u);
    if (last == node) return;
    do {
        insert_unsigned_key_with_hint(game, owner, owner + 4u, node + 0x10u);
        node = func_08B5F16C(game, node);
    } while (last != node);
}

// Destructor of the object (a0): releases its members at +0xC and +8, then the base part at +4, and ends in 0x08B64654.
GT_FUNCTION(0x08C281ACu, Class_08CD4108_destroy_and_free, Void, (Game &game, Ptr<Object_08C27D08> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD4108;
        erase_subtree(game, self + 0xCu, word(game, self + 0x14u));
        gt_core_holder_destroy(game, self + 8u);
        self->method_table = methods_08CD1F30;
        gt_core_holder_destroy(game, address_of(self->child_holder));
    }
    operator_delete(game, self);
}

// Runs the getter of self (a0) on the object at *a2, then the method at self+0x1C on its answer with a temporary string made
// from t0, and assigns the string 0x08B8C564 makes of the result to destination (a1).
GT_FUNCTION(0x08C282B0u, Class_08CD4180_call_bool_chain_with_method_object, Word, (Game &game, Ptr<Object_08C28218> self, u32 destination, Ptr<u32> source, u32, u32 string_source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    hMethodObject_holder_from_2(game, &local_4, string_source);
    const u32 value = call_getter_443(game.rt, game.ctx, self, *source);
    const Method_443 method = bound_method_443(game, self + 0x1Cu, value);
    const u32 result = call_pointer(game, method.function, {method.object, address_of(local_4)}).v0;
    assign_bool_value(game, address_of(local_0), result);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

// Has 0x08A76AA0 fill a temporary string, lets 0x08A640EC work on it for the object at self+8 and copies it to self+4.
GT_FUNCTION(0x08C283A8u, Class_08CD4168_take_pending_result_into_member, Word, (Game &game, Ptr<Object_08C2822C> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_make_empty(game, address_of(local_0));
    const Ptr<Object_08A61584> object = self->member;
    if (object == 0u) gt_core_null_object_check(game);
    take_pending_result(game, object, address_of(local_0));
    if (self + 4u != address_of(local_0)) gt_core_holder_reset(game, self + 4u, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
