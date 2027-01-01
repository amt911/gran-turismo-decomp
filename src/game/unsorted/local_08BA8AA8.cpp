// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

// The pointer-to-member pair (this = a0, output = a1, holder = a2): a0 carries {fn-or-offset at +0x14, encoded
// adjustment at +0x18} and a second pair at +0x1C / +0x20; the low bit of an encoded word says its partner is a
// vtable slot rather than the function itself. word(a2) is the object both calls take (adjusted by the encoded
// halfword), the second call's object is the first call's answer, and the result goes through `finish` with the
// stack temporary as its source, the object at a1 as its destination (unless they are the same).
u32 member_call_pair(Game &game, u32 self, u32 out, u32 holder, u32 finish) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    const u32 object = word(game, holder);
    const u32 first = word(game, self + 0x14u);
    const u32 first_code = word(game, self + 0x18u);
    const u32 first_adjust = static_cast<u32>(static_cast<s32>(first_code) >> 1);
    u32 target = first;
    if ((first_code & 1u) != 0u) target = word(game, word(game, object + first_adjust) + first);
    const u32 answer = call_pointer(game, target, {object + first_adjust, first, object, first_code}).v0;
    const u32 second = word(game, self + 0x1Cu);
    const u32 second_code = word(game, self + 0x20u);
    const u32 base = answer + static_cast<u32>(static_cast<s32>(second_code) >> 1);
    u32 second_target = second;
    if ((second_code & 1u) != 0u) second_target = word(game, word(game, base) + second);
    const u32 picked = call_pointer(game, second_target, {base, answer, object, first_code}).v0;
    call_address(game, finish, {address_of(sp), picked, object, first_code});
    if (out != address_of(sp)) gt_core_holder_reset(game, out, sp);
    return gt_core_holder_destroy(game, &sp);
}

} // namespace

// 0x08BA8AA8 (a0 = object): teardown. Stores 0x08CC18E0 at +0, drops the reference at +0x1C (its +4, then its +8
// when the first drop emptied it), calling the control block's vtable +8 / +0xC on the last reference, passes
// word(+0x8) / word(+0xC) / sp to 0x08B8E5D8, frees word(+0x8) through 0x08B35254 and leaves 0x08CBF518 at +0.
GT_FUNCTION(0x08BA8AA8u, Class_08CC18E0_destroy, Word, (Game &game, Ptr<Object_088870B8> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088877DC_block> control = self->child_block.f0;
    self->method_table = methods_08CC18E0;
    if (control != 0u) {
        if (release(game, control + 4u) == 1u) {
            call_pointer(game, control->method_table->f8, {control});
            if (release(game, control + 8u) == 1u) {
                call_pointer(game, control->method_table->fC, {control});
            }
        }
    }
    release_object_block_range_2(game, pointer_cast<Object_088875CC>(self->element_list.begin), self->element_list.end, frame.at(0u));
    const Ptr<Object_08BA7AC8> owned = pointer_cast<Object_08BA7AC8>(self->element_list.begin);
    if (owned != 0u) gt_libc_free(game, owned);
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08BEE6ACu, Class_08CCE068_call_member_pair, Word, (Game &game, Ptr<Object_08BEE6AC> self, u32 out, u32 holder)) {
    return member_call_pair(game, self, out, holder, 0x08BE9040u);
}

GT_FUNCTION(0x08BFF2CCu, func_08BFF2CC, Word, (Game &game, Ptr<Object_08BEE6AC> self, u32 out, u32 holder)) {
    return member_call_pair(game, self, out, holder, 0x08B8C564u);
}

} // namespace gt::game
