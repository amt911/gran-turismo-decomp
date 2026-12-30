// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Constructor of `self`: base class, vtable, a new 0xC0-byte member at +0xC and, at +0x10, the address of a lazily initialised static.
GT_FUNCTION(0x088710DCu, func_088710DC, Void, (Game &game, Ptr<Object_08870210> self)) {
    GT_FRAME(0x10u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->method_table = methods_08CBF948;

    const Ptr<Object_0886CBE8_1> member = static_cast<u32>(operator_new(game, 0xC0u));
    const u32 empty_string = table_shared_text;
    member->child = 0u;
    member->f84 = 0u;
    member->text = empty_string;
    member->f8C = 0u;
    member->angle = 0.0f;
    member->rate = 0.0f;
    for (u32 i = 0u; i < 3u; ++i) member->pending_items[i].f8 = empty_string;
    func_08B4E648(game, member);
    func_08B4E648(game, member + 0x40u);
    for (u32 i = 0u; i < 3u; ++i) member->pending_items[i].f0 = 0u;
    self->owner = member;

    const Ptr<s8> guard = pointer_cast<s8>(&g_static_object_is_ready);
    const Ptr<u32> instance = &g_static_object_methods;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *instance = methods_08CBF970;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    self->f10 = instance;
}

static u32 forward_to_object_605(Game &game, u32 holder, u32 value, u32 slot, u32 last) {
    if (holder == 0u) return 0u;
    const u32 object = word(game, holder);
    if (object == 0u) return 0u;
    const u32 table = word(game, object);
    low_word_before(game, table);  // what a method that returns nothing hands back
    high_word_before(game, value);
    return call_address(game, word(game, table + slot), {object, holder, value, last}).v0;
}

// Forwards to virtual +0x60 of the object *a0 as (object, a0, a1, a2).
GT_FUNCTION(0x08ABB7B8u, func_08ABB7B8, Void, (Game &game, u32 holder, u32 value, u32 last)) {
    forward_to_object_605(game, holder, value, 0x60u, last);
}

// Forwards to virtual +0x64 of the object *a0 as (object, a0, a1, a2).
GT_FUNCTION(0x08ABB7F0u, func_08ABB7F0, Void, (Game &game, u32 holder, u32 value, u32 last)) {
    forward_to_object_605(game, holder, value, 0x64u, last);
}

// Forwards to virtual +0x68 of the object *a0 as (object, a0, a1, a2).
GT_FUNCTION(0x08ABB828u, func_08ABB828, Void, (Game &game, u32 holder, u32 value, u32 last)) {
    forward_to_object_605(game, holder, value, 0x68u, last);
}

// Forwards to virtual +0x5C of the object *a0 as (object, a0, a1, a2).
GT_FUNCTION(0x08ABC064u, func_08ABC064, Void, (Game &game, u32 holder, u32 value, u32 last)) {
    forward_to_object_605(game, holder, value, 0x5Cu, last);
}

// Forwards to virtual +0x60 of the object *a0 as (object, a0, a1, a2).
GT_FUNCTION(0x08ABC09Cu, func_08ABC09C, Void, (Game &game, u32 holder, u32 value, u32 last)) {
    forward_to_object_605(game, holder, value, 0x60u, last);
}

// Forwards to virtual +0x64 of the object *a0 as (object, a0, a1, a2).
GT_FUNCTION(0x08ABC0D4u, func_08ABC0D4, Void, (Game &game, u32 holder, u32 value, u32 last)) {
    forward_to_object_605(game, holder, value, 0x64u, last);
}

// Forwards to virtual +0x1C of the object *a0 as (object, a0, a1, the low byte of a2).
// Returns 0 when a0 or the object is null.
GT_FUNCTION(0x08ABC958u, forward_value_and_flag, Word, (Game &game, u32 holder, u32 value, u32 flags, float)) {
    if (holder == 0u) return 0u;
    return forward_to_object_605(game, holder, value, 0x1Cu, flags & 0xFFu);
}

// Forwards to virtual +0x34 of the object *a0 as (object, a0, a1, the low byte of a2).
// Returns 0 when a0 or the object is null.
GT_FUNCTION(0x08ABCA10u, forward_value_and_flag_2, Word, (Game &game, u32 holder, u32 value, u32 flags, float, float)) {
    if (holder == 0u) return 0u;
    return forward_to_object_605(game, holder, value, 0x34u, flags & 0xFFu);
}

// Forwards to virtual +0x20 of the object *a0 as (object, a0, a1, a2).
GT_FUNCTION(0x08ABCBB4u, pass_count_and_data_to_link, Void, (Game &game, u32 holder, u32 value, u32 last)) {
    forward_to_object_605(game, holder, value, 0x20u, last);
}

// 0x08BF9DBC (first1 = a0, last1 = a1, first2 = a2, last2 = a3, out = t0): merges two sorted ranges of 8-byte elements
// (a pointer and a word); the element whose pointed-to object has the smaller signed word at +0x134 goes first, equal
// keys compare their second words (signed), and the rest of each range is copied. v0 = the end of the output.
GT_FUNCTION(0x08BF9DBCu, merge_sorted_ranges, Void, (Game &game, Ptr<Object_08BF93C8_4> first1, Ptr<Object_08BF9C34_1> last1, Ptr<Object_08BF8FC0_1> first2, u32 last2, Ptr<Object_08BF8FC0_1> out)) {
    Ptr<Object_08BF93C8_4> left = first1;
    u32 right = first2;
    u32 write = out;
    if (left != last1 && right != last2) {
        for (;;) {
            const Ptr<Object_08BF9DBC_right_value> right_value = word(game, right);
            const Ptr<Object_08BF9DBC_left_value> left_value = left->elements[0u].f0;
            const u32 right_key = right_value->f134;
            const u32 left_key = left_value->f134;
            bool take_right;
            if (static_cast<s32>(right_key) < static_cast<s32>(left_key)) {
                take_right = true;
            } else if (static_cast<s32>(left_key) < static_cast<s32>(right_key)) {
                take_right = false;
            } else {
                take_right = static_cast<s32>(word(game, right + 4u)) < static_cast<s32>(left->elements[0u].f4);
            }
            if (take_right) {
                put(game, write, right_value);
                put(game, write + 4u, word(game, right + 4u));
                right += 8u;
            } else {
                put(game, write, left_value);
                put(game, write + 4u, left->elements[0u].f4);
                ++left;
            }
            write += 8u;
            if (left == last1) break;
            if (right == last2) break;
        }
    }
    s32 count = static_cast<s32>(last1 - left) >> 3;
    while (count > 0) {
        const u32 value = left->elements[0u].f0;
        const u32 second = left->elements[0u].f4;
        put(game, write, value);
        put(game, write + 4u, second);
        ++left;
        write += 8u;
        --count;
    }
    count = static_cast<s32>(last2 - right) >> 3;
    while (count > 0) {
        const u32 value = word(game, right);
        const u32 second = word(game, right + 4u);
        put(game, write, value);
        put(game, write + 4u, second);
        right += 8u;
        write += 8u;
        --count;
    }
}

} // namespace gt::game
