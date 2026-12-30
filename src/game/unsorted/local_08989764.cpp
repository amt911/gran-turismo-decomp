// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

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

GT_FUNCTION(0x08989764u, MTextFace_Reflect, Word, (Game &game, u32, u32 holder, u32 first, u32 second)) {
    return construct_through_holder(game, holder, first, second, 0x089896CCu, text_08CA39F0, 0x08983A18u, 0xF0u, false);
}

GT_FUNCTION(0x08C6843Cu, NumPut_do_put_double, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, Ptr<Object_08C6843C_1> record, u32 third, u32 a3, u32 a4, u32 sixth)) {
    return struct_copy_call(game, self, record, third, a3, a4, sixth, 0x08C67F3Cu, 0u);
}

} // namespace gt::game
