// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Compares the string held by the object with the one the member's virtual function yields, and stores the bool object
// for "difference OP" in result. Common to 08A6DD60 (less than 1) and 08A6DA50 (greater than 0).
void compare_member_string(Game &game, u32 object, u32 result, u32 passed_on, u32 member_pointer, bool greater) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 member = word(game, member_pointer);
    if (member == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, member) + 0xCu), {address_of(local_4), member, passed_on, member_pointer});
    const u32 other = local_4;
    const u32 own = word(game, object + 0x14u);
    const u32 own_length = word(game, own - 0xCu);
    put(game, frame.at(0xCu), own_length);
    const u32 other_length = word(game, other - 0xCu);
    const u32 shorter = other_length < own_length ? frame.at(0x10u) : frame.at(0xCu);
    put(game, frame.at(0x10u), other_length);
    u32 difference = own_length - other_length;
    const u32 order = gt_libc_memcmp(game, own, other, word(game, shorter));
    if (order != 0u) difference = order;
    const s32 signed_difference = static_cast<s32>(difference);
    const bool flag = greater ? signed_difference > 0 : signed_difference < 1;
    adhoc_new_bool_object(game, address_of(local_8), flag ? 1u : 0u);
    if (result != address_of(local_8)) gt_core_holder_reset(game, result, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 header = local_4;
    if (header - 0xCu != &g_empty_string_sentinel) {
        const u32 released = exchange_and_add(game, header - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(released) <= 0) String_free_block(game, header - 0xCu);
    }
}

} // namespace

// Stores in result the bool "object's string compares greater than the member's string".
GT_FUNCTION(0x08A6DA50u, compare_string_greater_than_member, Void, (Game &game, Ptr<Object_08A6DA50> object, u32 result, u32 passed_on, u32 member_pointer)) {
    compare_member_string(game, object, result, passed_on, member_pointer, true);
}

// Stores in result the bool "object's string compares less than or equal to the member's string".
GT_FUNCTION(0x08A6DD60u, compare_string_less_equal_member, Void, (Game &game, Ptr<Object_08A6DA50> object, u32 result, u32 passed_on, u32 member_pointer)) {
    compare_member_string(game, object, result, passed_on, member_pointer, false);
}

// Reentrant strtok: the next token of text (null: go on from the saved position), with the state at +0x5C of libc_reent()'s block.
// The original jumps into 08B7DCE4 with "skip leading delimiters" set; its code runs as part of this function.
GT_FUNCTION(0x08B7DCA4u, get_next_token_2, Word, (Game &game, Ptr<Object_08B7DCA4> text, u32 delimiters)) {
    u32 state;
    {
        GT_FRAME(0x10u);
        state = libc_reent(game) + 0x5Cu;
    }
    Ptr<Object_08B7DCA4> token = text;
    if (token == 0u) {
        token = Ptr<Object_08B7DCA4_state>(state)->f0;
        if (token == 0u) return 0u;
    }
    s32 first;
    u32 position;
    bool is_delimiter;
    do {
        first = s8(token->f0);
        position = token + 1u;
        is_delimiter = false;
        u32 entry = delimiters;
        for (s32 delimiter = s8_at(game, entry++); delimiter != 0; delimiter = s8_at(game, entry++)) {
            if (first == delimiter) {
                is_delimiter = true;
                token = pointer_cast<Object_08B7DCA4>(Ptr<s8>(position));
                break;
            }
        }
    } while (is_delimiter);
    if (first == 0) {
        Ptr<Object_08B7DCA4_state>(state)->f0 = 0u;
        return 0u;
    }
    while (true) {
        const s32 current = *Ptr<s8>{position};
        u32 entry = delimiters;
        s32 delimiter = s8_at(game, entry++);
        while (current != delimiter && delimiter != 0) delimiter = s8_at(game, entry++);
        if (current == delimiter) {
            Ptr<Object_08B7DCA4> rest = 0u;
            if (delimiter != 0) {
                *Ptr<s8>{position} = 0u;
                rest = position + 1u;
            }
            Ptr<Object_08B7DCA4_state>(state)->f0 = rest;
            return token;
        }
        ++position;
    }
}

} // namespace gt::game
