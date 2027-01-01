// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void resolve_member(Game &game, u32 base, u32 adjust, u32 pointer, u32 &object, u32 &target) {
    object = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    target = (adjust & 1u) != 0u ? word(game, word(game, object) + pointer) : pointer;
}

// --- two-stage constructor: a0 = this, a1 = a string, flag_value = a flag; `base(this, 0, 0)` runs under the first vtable, the second
// vtable is stored and, when the string matches both keys (0x08CB57E4, 0x08CB57E8 through 0x08B35FD8), 0x08B61B90 parses it into
// a frame slot and `base(this, slot word, 0)` runs again; the slot is released with 0x08B61BC8.
void keyed_constructor_a(Game &game, u32 self, u32 text, u32 flag_value, u32 first_vtable, u32 second_vtable, u32 base) {
    const u32 flag = flag_value != 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, self + 4u, flag);
    put(game, self, first_vtable);
    put(game, self + 8u, 0u);
    call_pointer(game, base, {self, 0u, 0u});
    put(game, self, second_vtable);
    if (gt_libc_strcmp(game, text, table_byname_text) == 0u) return;
    if (gt_libc_strcmp(game, text, text_08CB57E8) == 0u) return;
    func_08B61B90(game, address_of(local_0), text);
    call_pointer(game, base, {self, local_0, 0u});
    func_08B61BC8(game, &local_0);
}

// The same with the member at +8 built by 0x08B5C230(this, text, flag) and released / refilled around the parse.
u32 keyed_constructor_b(Game &game, u32 self, u32 text, u32 flag_value) {
    u32 result = 0u;
    const u32 flag = flag_value != 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    put(game, self + 4u, flag);
    put(game, self, methods_08CDB7C0);
    const u32 member = get_or_init_global_word(game);
    put(game, self + 8u, member);
    put(game, self, methods_08CDBA98);
    if ((result = gt_libc_strcmp(game, text, table_byname_text)) == 0u) return result;
    if ((result = gt_libc_strcmp(game, text, text_08CB57E8)) == 0u) return result;
    func_08B61BC8(game, self + 8u);
    return func_08B61B90(game, self + 8u, text);
}

// --- the member-call pair: a0 = this, a1 = a result slot, a2 = pointer to a base pointer. The member pointer at this+0x14/+0x18
// is called on the base, the member pointer at this+0x1C/+0x20 on its result, `parse(sp, result)` turns that into a frame
// object, the slot is assigned from it when it is not the frame itself, and the frame object is released.
u32 member_pair_call(Game &game, u32 self, u32 slot, u32 base_pointer, u32 parse) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 base = word(game, base_pointer);
    const u32 pointer = word(game, self + 0x14u);
    u32 object = 0u;
    u32 target = 0u;
    resolve_member(game, base, adjust, pointer, object, target);
    const u32 first = call_pointer(game, target, {object, pointer, base, adjust}).v0;
    resolve_member(game, first, word(game, self + 0x20u), word(game, self + 0x1Cu), object, target);
    const u32 second = call_pointer(game, target, {object, first}).v0;
    call_address(game, parse, {address_of(local_0), second});
    if (slot != address_of(local_0)) gt_core_holder_reset(game, slot, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Class_08CCE0B0_call_member_pair with other constants:
GT_FUNCTION(0x08BEB268u, Class_08CCDC90_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08BEB514u, Class_08CCDC00_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BE9040u);
}

// Class_08CCDC90_call_member_pair with other constants:
GT_FUNCTION(0x08BEC0D8u, Class_08CCDA50_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08BEE5E0u, Class_08CCE0B0_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08BF35B0u, Class_08CCE4B0_call_through_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BE9040u);
}

GT_FUNCTION(0x08BF6598u, Class_08CCE880_call_through_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08BF6844u, Class_08CCE838_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BE9040u);
}

GT_FUNCTION(0x08BFC7A0u, Class_08CCEB70_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BF3BD0u);
}

GT_FUNCTION(0x08BFCA48u, Class_08CCEB28_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BF7C30u);
}

GT_FUNCTION(0x08C03DD0u, Class_08CCF368_call_getter_then_setter, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08C04110u, Class_08CCF2D8_call_getter_then_setter, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BE9040u);
}

GT_FUNCTION(0x08C043B8u, Class_08CCF290_call_getter_then_setter, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BE9040u);
}

GT_FUNCTION(0x08C05B00u, Class_08CCF4F0_call_getter_then_setter, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08C078A4u, Class_08CCF6A0_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08C0A394u, Class_08CCF958_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08C0A640u, Class_08CCF910_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BE9040u);
}

GT_FUNCTION(0x08C0BB54u, Class_08CCFC00_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08C0F10Cu, Class_08CCFDD8_call_member_by_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BF3BD0u);
}

GT_FUNCTION(0x08C14014u, Class_08CD01E8_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BF3BD0u);
}

GT_FUNCTION(0x08C15240u, Class_08CD0350_call_member_pointer_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08C26AC0u, Class_08CD3E40_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BF3BD0u);
}

GT_FUNCTION(0x08C2CE7Cu, Class_08CD4418_call_member_pair, Word, (Game &game, Ptr<Object_08BEB268> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08BF3BD0u);
}

GT_FUNCTION(0x08C5CC70u, func_08C5CC70, Void, (Game &game, Ptr<Object_08C5CC70> self, Ptr<u8> text, u32 flag)) {
    keyed_constructor_a(game, self, text, flag, methods_08CDB838, methods_08CDB890, 0x08B60910u);
}

GT_FUNCTION(0x08C5CF34u, func_08C5CF34, Void, (Game &game, Ptr<Object_08C5CC70> self, Ptr<u8> text, u32 flag)) {
    keyed_constructor_a(game, self, text, flag, methods_08CDB800, methods_08CDB8C8, 0x08B60C98u);
}

GT_FUNCTION(0x08C5F8A8u, func_08C5F8A8, Word, (Game &game, Ptr<Object_08C5F8A8> self, Ptr<u8> text, u32 flag)) {
    return keyed_constructor_b(game, self, text, flag);
}

} // namespace gt::game
