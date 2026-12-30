// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- lookups through a vtable that answer a float ----------------------------------------------------------------
// 0x089DA558 and 0x089DA768 (a0 = this, a1 = an index): the member at +0x8C may first correct the index through the
// virtual at vtable +0x1C8 (answer - index - 1), then the virtual at +0x1D0(this, index) names an object whose float at
// +0x14 (0x089DA558) or +0x18 (0x089DA768) is the answer, in f0.
float lookup_float(Game &game, u32 self, u32 index, u32 offset) {
    GT_FRAME(0x10u);
    const u32 vtable = word(game, self);
    const u32 second_slot = word(game, vtable + 0x1D0u);
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 corrected = call_pointer(game, word(game, vtable + 0x1C8u), {self, index}).v0;
        index = corrected - index - 1u;
    }
    const u32 object = call_pointer(game, second_slot, {self, index}).v0;
    return float_at(game, object + offset);
}

// --- functions that pass a five-byte record to one of two variants of a call ------------------------------------
// 0x08C66D44 and 0x08C6843C (a0 = this, a1 = a five-byte record, a2 = ..., a3 = a signed byte, t0 = the fifth argument
// moved to t2, t1 = moved to t3): the record {word at a1, byte at a1 + 4} is copied to the stack and handed to the callee
// as (this, copy, a2, sext(a3), fifth, t1, t0, t1) — fifth is 0x4C for 0x08C66D44 and 0 for 0x08C6843C. Afterwards the
// callee's v1 goes to sp + 0x14, its low byte to sp + 4, and v0/v1 come back as the result and the word at sp + 4 (which
// reloads the low byte just written over the three bytes already there).
u64 struct_copy_call(Game &game, u32 self, u32 record, u32 third, u32 a3, u32 a4, u32 sixth, u32 callee, u32 fifth) {
    GT_FRAME(0x30u);
    const u32 fourth = static_cast<u32>(static_cast<s32>(static_cast<s8>((a3))));
    put(game, frame.at(8u), word(game, record));
    put8(game, frame.at(0xCu), u8_at(game, record + 4u));
    const GuestResult result = call_address(game, callee, {self, frame.at(8u), third, fourth, fifth, sixth, a4, sixth});
    put(game, frame.at(0x14u), result.v1);
    put8(game, frame.at(4u), u8_at(game, frame.at(0x14u)));
    const u32 low_word = word(game, frame.at(4u));
    return pair(result.v0, low_word);
}

// --- a pointer with a new object behind it, or the answer of a construction call ---------------------------------
// 0x088152F8, 0x0897E8DC, 0x08989764 and 0x08989824 (a0 unused, holder = a holder, a2 = first, a3 = second): the construction
// `construct(holder)` writes a new object to the stack (null is an error: the string `text`); then either the word at
// object + `member` (088152F8: its owned member at +0xE8) or the object's sub-object at `member` takes (first, second)
// through `use`, and the record is released (0x08A5B9EC(sp)). v0 = that last release's result.
u32 construct_through_holder(Game &game, u32 holder, u32 first, u32 second, u32 construct, u32 text, u32 use, u32 member, bool dereference) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    call_address(game, construct, {address_of(local_0), holder});
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    if (dereference) {
        call_address(game, use, {word(game, object + member), first, second});
    } else {
        call_address(game, use, {object + member, first, second});
    }
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x0897E8DCu, MToolTipFace_Transient, Word, (Game &game, u32, u32 holder, u32 first, u32 second)) {
    return construct_through_holder(game, holder, first, second, 0x0897E844u, text_08CA3400, 0x089833D0u, 0xF0u, false);
}

GT_FUNCTION(0x08989824u, MTextFace_Transient, Word, (Game &game, u32, u32 holder, u32 first, u32 second)) {
    return construct_through_holder(game, holder, first, second, 0x089896CCu, text_08CA39F0, 0x089833D0u, 0xF0u, false);
}

GT_FUNCTION(0x089DA558u, mInterpolator_getInterpolationPeriod, Float, (Game &game, Ptr<Object_089D83F4> self, Ptr<Object_089DA370_1> index)) {
    return lookup_float(game, self, index, 0x14u);
}

GT_FUNCTION(0x08C66D44u, NumPut_do_put_long_double, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, Ptr<Object_08C66D44_1> record, u32 third, u32 a3, u32 a4, u32 sixth)) {
    return struct_copy_call(game, self, record, third, a3, a4, sixth, 0x08C66844u, 0x4Cu);
}

} // namespace gt::game
