// Structured rewrites of functions from 08C1CA2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C1CA2C {

using namespace gt::game::structured;

namespace {

// The 6-bit value of a Base64 character (signed table; -1 when it is not in the alphabet).
static s32 base64_digit_888(Runtime &rt, s32 character) {
    return s8_at(rt, data_base64_decode_table + static_cast<u32>(character));
}

} // namespace

} // namespace st_08C1CA2C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C1CA2C;

// String compare of the string at argument 0 (length at data - 0xC) with the C string in argument 1: the memcmp of the
// common part, or the difference of the lengths when that is equal.
GT_FUNCTION(0x08C1CDCCu, compare_with_c_string, Word, (Game &game, Ptr<Object_08A4F76C> string, Ptr<Object_08838DA8_1> other)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    const Ptr<Object_08838DA8_1> data = string->string_data;
    const u32 length = word(game, data - 0xCu);
    put(game, frame.at(0u), length);
    const u32 other_length = gt_libc_strlen(game, other);
    put(game, frame.at(4u), other_length);
    const u32 shorter = word(game, other_length < length ? frame.at(4u) : frame.at(0u));
    const u32 difference = length - other_length;
    if ((result = gt_libc_memcmp(game, data, other, shorter)) == 0u) return difference;
    return result;
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
GT_FUNCTION(0x08C1DD08u, Class_08CD1F18_destroy, Word, (Game &game, Ptr<Object_08C1D198> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD1F18;
        gt_core_holder_destroy(game, object + 8u);
        object->method_table = methods_08CD1F30;
    }
    return gt_core_holder_destroy(game, address_of(object->holder));
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
GT_FUNCTION(0x08C1EB1Cu, Class_08CD22B8_destroy, Word, (Game &game, Ptr<Object_08C1E594> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD22B8;
        gt_core_holder_destroy(game, object + 8u);
        object->method_table = methods_08CD1F30;
    }
    return gt_core_holder_destroy(game, address_of(object->element));
}

// Lower bound of the signed key at argument 1 in the binary tree of argument 0 (root at +8; nodes: left +8, right +0xC,
// key +0x10). Gives the node, or the header (tree + 4) when every key is smaller.
GT_FUNCTION(0x08C1ED14u, lower_bound_current_thread_map, Word, (Game &game, Ptr<Object_089BA6E8_2> tree, Ptr<s32> search_key)) {
    Ptr<Object_08B5F174> node = tree->member_list.f4;
    Ptr<Object_08B5F174> bound = tree + 4u;
    if (node != 0u) {
        const s32 key = *search_key;
        do {
            if (signed_of(node->entry.f0) < key) {
                node = node->rightmost.f0;
            } else {
                bound = node;
                node = node->leftmost.leftmost;
            }
        } while (node != 0u);
    }
    return bound;
}

// Sets up the stack in argument 1 for the object in argument 0, then releases and pops entries while it holds more than
// object[+8] + stack[+0x48] of them. Gives 0.
GT_FUNCTION(0x08C1FB10u, Class_08CD3038_pop_excess_stack_entries, Word, (Game &game, Ptr<Object_08A618AC> object, Ptr<Object_08A615B4> stack)) {
    GT_FRAME(0x20u);
    func_08A615B4(game, stack, 0u);
    func_08A615BC(game, stack, object->fC.count);
    const u32 kept = object->kept_count.count;
    for (;;) {
        const u32 top = stack->stack_top;
        const s32 entries = signed_of(top - stack->stack_base) >> 2;
        const u32 limit = kept + stack->entry_limit;
        if (!(limit < static_cast<u32>(entries))) break;
        const u32 entry = word(game, top - 4u);
        call_virtual(game, entry, 0x10u, {entry, stack});
        call_virtual(game, entry, 4u, {entry});
        stack->stack_top -= 4u;
    }
    return 0u;
}

// Builds two temporary holders from argument 1 and object + 8 (argument 0), hands them to the virtual slots 0xC0 / 0xC4
// of the first one's object, stores the second through 0x08A61584 and destroys both.
GT_FUNCTION(0x08C20224u, Class_08CD2930_execute_compound_assignment, Word, (Game &game, Ptr<Object_08A623B8> object, Ptr<Object_08A61584> context)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, source, 0u);
    GT_LOCAL(Object_08A61584_1, result, 4u);
    const Ptr<u32> found = func_08A6159C(game, context, 2u);
    Holder_copy_3(game, address_of(source), found);
    u32 target = source;
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0xC0u, {target, found});
    Holder_make_empty(game, address_of(result));
    apply_binary_operator(game, address_of(result), address_of(object->symbol), 2u, pointer_cast<Object_08A7858C_3>(found));
    target = source;
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0xC4u, {target, address_of(result)});
    func_08A61584(game, context, &result);
    gt_core_holder_destroy(game, &result.holder);
    return gt_core_holder_destroy(game, &source);
}

// Builds temporaries from the key at object + 8 (argument 0) and the table of argument 1, stores the last one through
// 0x08A61584 and destroys them.
GT_FUNCTION(0x08C20838u, Class_08CD2908_define_module_variable, Word, (Game &game, Ptr<Object_08A622CC> self, Ptr<Object_08A61584> context)) {
    const Ptr<u32> key = address_of(self->symbol);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, lookup, 0u);
    GT_LOCAL(Object_08A61584_1, result, 4u);
    GT_LOCAL(Object_08A77148_1, holder, 8u);
    const Ptr<Object_08A7B0E8_2> table = func_08A6158C(game, context);
    func_08A5D438(game, pointer_cast<u32>(&holder));
    const u32 owner = table->f0;
    if (owner == 0u) gt_core_null_object_check(game);
    resolve_member_chain(game, owner, &holder, key);
    copy_symbol_at_index(game, &lookup, pointer_cast<Object_08A759E0_1>(key), 0u);
    create_module_variable(game, address_of(result), address_of(lookup), table, address_of(holder));
    func_08A61584(game, context, &result);
    gt_core_holder_destroy(game, &result.holder);
    Symbol_release(game, &lookup);
    return gt_core_holder_destroy(game, pointer_cast<u32>(&holder));
}

// When the owner's virtual slot 0xC (table offset 0x30) answers non-zero for argument 1, tail-calls 0x08A61DD4 with
// object[+8] (argument 0); otherwise gives 0.
GT_FUNCTION(0x08C217F4u, Class_08CD2AC0_jump_if_true, Word, (Game &game, Ptr<Object_08A6168C> object, Ptr<Object_08A61584> context)) {
    u32 result = 0u;
    u32 value;
    {
        GT_FRAME(0x10u);
        const u32 owner = Ptr<Object_08C217F4_given>(func_08A6158C(game, context))->f0;
        if (owner == 0u) gt_core_null_object_check(game);
        if ((result = call_virtual(game, owner, 0x30u, {owner}).v0) == 0u) return result;
        value = object->f8.f0;
    }
    return set_cursor_to_index(game, context, value);
}

// Fills a temporary holder (refreshed from the table of argument 1 when the owner's state +0x34 is 7 or more) and hands a
// copy of it, with object + 8 (argument 0), to 0x08C203C8.
GT_FUNCTION(0x08C21C84u, Class_08CD28E0_create_and_add_from_context, Word, (Game &game, Ptr<Object_08A64AEC> object, Ptr<Object_08A61584> context)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, copy, 0u);
    GT_LOCAL(Object_08A5BAD8, holder, 4u);
    Holder_make_empty(game, address_of(holder));
    const Ptr<Object_08A61DD4_object> owner = context->holder->code_object;
    if (owner == 0u) gt_core_null_object_check(game);
    if (signed_of(owner->f34) >= 7) {
        const Ptr<Object_08C21C84_table> table = func_08A6158C(game, context);
        if (table != address_of(holder)) gt_core_holder_reset(game, &holder, table->f0);
    }
    const Ptr<Object_08808D54> target = func_08A61624(game, context);
    Holder_copy_3(game, address_of(copy), &holder.core);
    create_and_add_from_source(game, target, object + 8u, &copy);
    gt_core_holder_destroy(game, &copy);
    return gt_core_holder_destroy(game, &holder.core);
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
GT_FUNCTION(0x08C28558u, Class_08CD4168_destroy, Word, (Game &game, Ptr<Object_08C2822C> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD4168;
        gt_core_holder_destroy(game, object + 8u);
        object->method_table = methods_08CD1F30;
    }
    return gt_core_holder_destroy(game, address_of(object->holder));
}

} // namespace gt::game

