// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

u32 call_vtable(Game &game, u32 holder, u32 offset) {
    const u32 table = word(game, holder);
    const u32 function = word(game, table + offset);
    const u32 result = call_pointer(game, function, {holder}).v0;
    return result;
}

void release_holder(Game &game, u32 holder) {
    if (holder == 0u) return;
    if (!own_count_down(game, holder + 4u)) return;
    call_vtable(game, holder, 8u);
    if (!own_count_down(game, holder + 8u)) return;
    call_vtable(game, holder, 0xCu);
}

void release_string(Game &game, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == data_shared_empty_cell) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    free_memory_3(game, header);
}

// 0x08BE207C / 0x08BE241C (a0 = the object): destructor of a class holding a chain of shared holders: 0x84, 0x7C, 0x74, the
// string block at 0x50, 0x4C, 0x44, 0x3C and 0x2C are released, the vtable moves from 0x08CC6868 to 0x08CC6888 halfway and to
// 0x08CC3000 at the end, and the last holder at 0x24 only releases its +8 count through the +0xC virtual. v0 = 0x08CC3000.
u32 destroy_chain_08BE(Game &game, u32 self) {
    GT_FRAME(0x20u);
    put(game, self, methods_08CC6868);
    release_holder(game, word(game, self + 0x84u));
    release_holder(game, word(game, self + 0x7Cu));
    release_holder(game, word(game, self + 0x74u));
    release_string(game, word(game, self + 0x50u), frame.at(0u));
    release_holder(game, word(game, self + 0x4Cu));
    release_holder(game, word(game, self + 0x44u));
    release_holder(game, word(game, self + 0x3Cu));
    put(game, self, methods_08CC6888);
    release_holder(game, word(game, self + 0x2Cu));
    const u32 last = word(game, self + 0x24u);
    if (last != 0u && own_count_down(game, last + 8u)) call_vtable(game, last, 0xCu);
    put(game, self, methods_08CC3000);
    return methods_08CC3000;
}

// 0x08BD9C44 / 0x08BDA004 (a0 = the object): the same chain shape with 0x168, 0x160, 0x154, 0x14C, 0x144, the string block at
// 0x54, 0x50, 0x48 and 0x3C (the vtable 0x08CC5588 is installed first), then a call of 0x08BD6D84(this) and — for 0x08BDA004 only — 0x08B64654(this), whose result is v0.
void destroy_chain_08BD_void(Game &game, u32 self, bool trailing) {
    GT_FRAME(0x20u);
    put(game, self, methods_08CC5588);  // the class's vtable, before the members go
    release_holder(game, word(game, self + 0x168u));
    release_holder(game, word(game, self + 0x160u));
    release_holder(game, word(game, self + 0x154u));
    release_holder(game, word(game, self + 0x14Cu));
    release_holder(game, word(game, self + 0x144u));
    release_string(game, word(game, self + 0x54u), frame.at(0u));
    release_holder(game, word(game, self + 0x50u));
    release_holder(game, word(game, self + 0x48u));
    release_holder(game, word(game, self + 0x3Cu));
    release_held_members_2(game, self);
    if (trailing) operator_delete(game, self);
}

} // namespace

// 0x08BACB64 (self = an object holding a sub-object at +0xC): destructor of the sub-object — clears its owner's back-pointer at
// +0x48 when it still names the holder at +0x20/+8, installs the member vtables 0x08CC1730 at 0xB74, 0xB68, 0xB58, 0xB4C,
// 0xB40, 0xB30, 0xB20 (each destroyed by 0x08AF20E8), 0x08CC22B0 at 0xB14 and 0x08CC2288 at 0xB0C (0x08AF86DC), runs
// 0x08BAC238 over the pair at 0x8E0/0x8E4 and frees 0x8E0, destroys the blocks at 0x60, 0x48, 0x38, 0x28 with 0x08909D98,
// releases the holders at 0x5C, 0x24, 0x1C, 0x14, 0x0C and 0x04, and ends in 0x08B64654(sub). v0 = that last result; a null
// sub-object returns without touching v0.
GT_FUNCTION(0x08BACB64u, Class_08CC23B8_destroy_sub_object, Void, (Game &game, Ptr<Object_08BACAE8> self)) {
    const Ptr<Object_088737EC> sub = self->sub_object;
    if (sub == 0u) return;
    GT_FRAME(0x20u);
    const Ptr<Object_08AF8590> owner = sub->second_node.f8[0u];
    if (owner != 0u) {
        const Ptr<Object_0889A5BC_nested> holder = sub->nested_owner;
        if (holder != 0u) {
            const Ptr<Object_0889A5BC_inner> other = holder->inner;
            if (other != 0u && owner->group == other->f48) owner->group = 0u;
        }
    }
    for (const u32 offset : {0xB74u, 0xB68u, 0xB58u, 0xB4Cu, 0xB40u, 0xB30u, 0xB20u}) {
        put(game, sub + offset, methods_08CC1730);
        func_08AF20E8(game, sub + offset);
    }
    sub->fB14.method_table = methods_08CC22B0;
    func_08AF86DC(game, address_of(sub->fB14.method_table));
    sub->fB0C.method_table = methods_08CC2288;
    func_08AF86DC(game, address_of(sub->fB0C.method_table));
    func_08BAC238(game, sub->list.begin, sub->list.end);
    const u32 table = sub->list.begin;
    if (table != 0u) gt_libc_free(game, table);
    release_resources_2(game, address_of(sub->second_node));
    release_holder(game, word(game, sub + 0x5Cu));
    for (u32 block = sub + 0x48u;; block -= 0x10u) {
        release_resources_2(game, block);
        if (block == sub + 0x38u) break;
    }
    release_resources_2(game, address_of(sub->f28));
    release_holder(game, sub->f24);
    release_holder(game, word(game, sub + 0x1Cu));
    release_holder(game, sub->second_record.holder);
    release_holder(game, sub->first_record.holder);
    release_holder(game, sub->counted_node);
    operator_delete(game, sub);
}

GT_FUNCTION(0x08BDA004u, Class_08CC5588_destroy_and_free, Void, (Game &game, Ptr<Object_08BD0B30> self)) {
    destroy_chain_08BD_void(game, self, true);
}

GT_FUNCTION(0x08BE207Cu, Class_08CC6868_destroy, Word, (Game &game, Ptr<Object_08BE079C_2> self)) {
    return destroy_chain_08BE(game, self);
}

} // namespace gt::game
