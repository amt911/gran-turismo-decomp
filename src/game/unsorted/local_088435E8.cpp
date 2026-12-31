// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The scaled twin of a bound member call: the first {function +0x14, adjustment +0x18} pair is called on a1 (+ the adjustment; an
// odd one marks a virtual slot) with f12 untouched, its result is the object the second pair (+0x24 / +0x28) is resolved on and
// that one is tail called with (this', result) and f12 = the original scale.
u32 call_member_scaled_then_tail(Game &game, u32 self, u32 base, float scale) {
    u32 answer = 0u;
    u32 target = 0u;
    u32 second_this = 0u;
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        const u32 adjust = word(game, self + 0x18u);
        const u32 adjusted = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
        const u32 function = word(game, self + 0x14u);
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(game, word(game, adjusted) + function);
        result = call_pointer(game, callee, {adjusted, base, function}).v0;
        const u32 second_adjust = word(game, self + 0x28u);
        const u32 shifted = static_cast<u32>(static_cast<s32>(second_adjust) >> 1);
        second_this = result + shifted;
        if ((second_adjust & 1u) != 0u) {
            const u32 second_function = word(game, self + 0x24u);
            low_word_before(game, word(game, second_this) + second_function); answer = word(game, second_this) + second_function; low_word_before(game, answer);
            target = word(game, answer);
        } else {
            target = word(game, self + 0x24u);
            low_word_before(game, 0u);
        }
    }
    return call_address(game, target, {second_this, result}, {scale}).v0;
}

// Finds the record of 0xA4 bytes (count at +0x1480) whose name (the record's first bytes) equals a1 (0x08B35FD8 answers 0 for
// equal) and answers the address of its member at `field`; 0 when none matches.
u32 find_record_member(Game &game, u32 table, u32 key, u32 field) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(word(game, table + 0x1480u));
    result = 0u;
    // (the original also tests the index < 0, which cannot happen: it counts up from 0 and stops at `count`.)
    for (s32 index = 0; index < count; ++index) {
        const u32 offset = static_cast<u32>(index) * 0xA4u;
        if (gt_libc_strcmp(game, table + offset, key) == 0u) {
            return table + offset + field;
        }
        result = 0u;
    }
    return result;
}

// `a2 > 0`: 0x088435A8(frame +0, source) fills a scratch handle, 0x08843404(handle) finds a record, and the virtual `slot` of the object
// at *a3 (a null one is reported by 0x08A5BB7C, as the handle is) is stored in it at `offset` (a word, or a byte); scratch released.
void store_answer_in_record(Game &game, u32 source, u32 count, u32 list, u32 slot, u32 offset, bool as_byte) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    mRaceBuildParameter_holder_from(game, &local_0, source);
    const u32 handle = local_0;
    if (handle == 0u) {
                          gt_core_null_object_check(game);
                      }
    const u32 record = func_08843404(game, handle);
    const u32 object = word(game, list);
    if (object == 0u) {
                          gt_core_null_object_check(game);
                      }
    const u32 answer = call_pointer(game, word(game, word(game, object) + slot), {object}).v0;
    if (as_byte) put8(game, record + offset, static_cast<u8>(answer));
    else put(game, record + offset, answer);
    gt_core_holder_destroy(game, &local_0);
}

// Shared body of 0x08C5DCF8 and 0x08C5DDD8: a0 is an object whose flag (flag_input != 0) is stored at +4, its vtable is 0x08CDB7F0 and +8 is
// cleared; then 0x08B35F60(a2) gives n, 0x08B6461C(n + 1) gives the slot, 0x08B79A88(slot, a2, n + 1) and the slot at +0x10, and
// 0x08B610C0(object, a1) finishes it.
u32 build_chain(Game &game, u32 object, u32 first_arg, u32 second_arg, u32 flag_input) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const u32 flag = flag_input != 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    put(game, object + 4u, flag);
    put(game, object, methods_08CDB7F0);
    put(game, object + 8u, 0u);
    const OnException base([&] { func_08B5C280(game, object); });
    const OnException name([&] { if (word(game, object + 0x10u) != 0u) operator_delete_array(game, word(game, object + 0x10u)); });
    {
        const u32 result = gt_libc_strlen(game, second_arg);
        answer = result;
    }
    const u32 count = answer + 1u;
    {
        const u32 result = static_cast<u32>(operator_new_array(game, count));
        answer_2 = result;
    }
    const u32 slot = answer_2;
    {
        const u32 result = gt_libc_memcpy(game, slot, second_arg, count);
    }
    put(game, object + 0x10u, slot);
    {
        const u32 result = initialize_string_table(game, object);
        return result;
    }
}

} // namespace

GT_FUNCTION(0x088435E8u, func_088435E8, Void, (Game &game, u32, u32 source, u32 count, u32 list)) {
    store_answer_in_record(game, source, count, list, 0x3Cu, 0x84u, false);
}

GT_FUNCTION(0x08843708u, func_08843708, Void, (Game &game, u32, u32 source, u32 count, u32 list)) {
    store_answer_in_record(game, source, count, list, 0x30u, 0x81u, true);
}

GT_FUNCTION(0x088437A0u, func_088437A0, Void, (Game &game, u32, u32 source, u32 count, u32 list)) {
    store_answer_in_record(game, source, count, list, 0x30u, 0x80u, true);
}

GT_FUNCTION(0x08843838u, func_08843838, Void, (Game &game, u32, u32 source, u32 count, u32 list)) {
    store_answer_in_record(game, source, count, list, 0x3Cu, 0x7Cu, false);
}

GT_FUNCTION(0x08AB7EC4u, find_entry_record_by_key, Word, (Game &game, Ptr<Object_08AB7EC4> table, Ptr<u8> key)) {
    return find_record_member(game, table, key, 0x80u);
}

GT_FUNCTION(0x08AB7F5Cu, find_entry_tag_by_key, Word, (Game &game, Ptr<Object_08AB7EC4> table, Ptr<u8> key)) {
    return find_record_member(game, table, key, 0xA0u);
}

GT_FUNCTION(0x08B8C4A8u, Class_08CBE938_call_member_scaled, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

// Class_08CBE938_call_member_scaled with other constants:
GT_FUNCTION(0x08BEB1D0u, Class_08CCDCD8_call_member_scaled, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08BF0418u, Class_08CCE258_call_member_with_scaled_value, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08BF2794u, Class_08CCE408_call_member_with_scaled_value, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

// Class_08CBE938_call_member_scaled with other constants:
GT_FUNCTION(0x08BFC708u, Class_08CCEBB8_call_member_with_scale, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

// Scaled member call then tail call (see call_member_scaled_then_tail).
GT_FUNCTION(0x08BFFE28u, Class_08CCF080_call_scaled_member, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08C03D38u, Class_08CCF3B0_call_member_with_scale, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08C05A68u, Class_08CCF538_call_member_with_scale, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08C0780Cu, Class_08CCF6E8_call_member_chain_scaled, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08C08A9Cu, Class_08CCF868_call_member_chain_scaled, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08C0A2FCu, Class_08CCF9A0_call_member_with_scale, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

// Scaled member call then tail call, as 0x08BFFE28 (see call_member_scaled_then_tail).
GT_FUNCTION(0x08C0B5DCu, Class_08CCFBB8_call_member_with_scale, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08C1015Cu, Class_08CCFEF8_call_members_with_scale, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

GT_FUNCTION(0x08C13590u, Class_08CD0110_call_member_with_scaled_value, Word, (Game &game, Ptr<Object_08B8C4A8> self, u32 base, float scale)) {
    return call_member_scaled_then_tail(game, self, base, scale);
}

// Builds the chain of objects at a0 (see build_chain).
GT_FUNCTION(0x08C5DCF8u, build_object_chain, Word, (Game &game, Ptr<Object_08B610C0> object, u32 first_arg, u32 second_arg, u32 flag_input)) {
    return build_chain(game, object, first_arg, second_arg, flag_input);
}

// As 0x08C5DCF8 (same code, another copy in the binary).
GT_FUNCTION(0x08C5DDD8u, build_object_chain_2, Word, (Game &game, Ptr<Object_08B610C0> object, u32 first_arg, u32 second_arg, u32 flag_input)) {
    return build_chain(game, object, first_arg, second_arg, flag_input);
}

} // namespace gt::game
