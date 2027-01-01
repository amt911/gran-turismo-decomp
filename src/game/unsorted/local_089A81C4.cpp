// Functions that share the helpers of this file.
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/089A.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 notify(Game &game, const Frame &frame, u32 self, u32 arg, u32 member) {
    const u32 args = frame.at(0x68u);
    const u32 second = frame.at(0x6Cu);
    const u32 third = frame.at(0x70u);
    const u32 temp_arg = frame.at(0x64u);
    const u32 temp_self = frame.at(0x5Cu);

    Holder_make_empty(game, args);
    for (u32 slot = second; slot != frame.at(0x74u); slot += 4u) (void)Holder_make_empty(game, slot);
    put(game, frame.at(0x60u), arg);
    Holder_copy_2(game, temp_arg, frame.at(0x60u));
    gt_core_holder_reset(game, second, word(game, temp_arg));
    gt_core_holder_destroy(game, temp_arg);
    put(game, frame.at(0x58u), self);
    Holder_copy_2(game, temp_self, frame.at(0x58u));
    gt_core_holder_reset(game, third, word(game, temp_self));
    gt_core_holder_destroy(game, temp_self);

    const u32 watcher = word(game, self + member);
    if (watcher == 0u) (void)gt_core_null_object_check(game);
    const u32 vptr = word(game, watcher);
    const u32 slot_target = word(game, vptr + 0xCCu);
    low_word_before(game, vptr);  // `lw v0, 0(s0); lw v1, 0xCC(v0); jalr v1`
    call_address(game, slot_target, {watcher, args, 2u, second});
    for (u32 slot = third;; slot -= 4u) {
        gt_core_holder_destroy(game, slot);
        if (slot == second) break;
    }
    return gt_core_holder_destroy(game, args);
}

void finish_member(Game &game, u32 self, u32 member) {
    const u32 object = word(game, self + member);
    if (object == 0u) return;
    const u32 vptr = word(game, object);
    const u32 slot_target = word(game, vptr + 0x1B8u);
    ;  // `lw v1, 0(a0); lw v0, 0x1B8(v1); jalr v0`
    call_pointer(game, slot_target, {object});
}

} // namespace

GT_FUNCTION(0x089A81C4u, finish_and_reset, Void, (Game &game, Ptr<mRootTransition> self, Ptr<Object_08809BB0_1> arg)) {
    constexpr u32 kMutex = data_root_transition_lock;
    constexpr u32 kEmptyRefGlobal = &g_empty_holder;
    Frame frame(game, 0xA0u);

    const Ptr<Object_089A81C4_target> target = mRootTransition_root_window(game, self);
    if (target == 0u) return;  // v0 = 0
    const u32 state = get_first_state(game, self);
    const u32 flag = get_second_state(game, self);
    set_first_state(game, self, 3u);
    set_second_state(game, self, 2u);

    if (state == 0u) {
        if (self->on_page_out_end != 0u) notify(game, frame, self, arg, 0x2Cu);
        if (self->on_page_in_start != 0u) notify(game, frame, self, arg, 0x30u);
    } else if (state == 1u) {
        if (flag == 0u && self->on_page_out_end != 0u) notify(game, frame, self, arg, 0x2Cu);
        if (self->on_page_in_start != 0u) notify(game, frame, self, arg, 0x30u);
    }
    if (self->on_page_in_end != 0u) notify(game, frame, self, arg, 0x34u);

    gt_libc_page_heap_heap_lock(game, kMutex);
    finish_member(game, self, 0x20u);
    finish_member(game, self, 0x24u);
    {
        u32 temp = frame.at(0x14u);
        func_08A0FD28(game, temp, kEmptyRefGlobal);
        gt_core_holder_reset(game, self + 0x20u, word(game, temp));
        gt_core_holder_destroy(game, temp);
    }
    {
        u32 temp = frame.at(0x10u);
        func_08A0FD28(game, temp, kEmptyRefGlobal);
        gt_core_holder_reset(game, self + 0x24u, word(game, temp));
        gt_core_holder_destroy(game, temp);
    }
    {
        u32 temp = frame.at(0x0Cu);
        Holder_copy_2(game, temp, kEmptyRefGlobal);
        gt_core_holder_reset(game, self + 0x28u, word(game, temp));
        gt_core_holder_destroy(game, temp);
    }
    {
        u32 temp = frame.at(0x08u);
        Holder_copy_2(game, temp, kEmptyRefGlobal);
        gt_core_holder_reset(game, self + 0x2Cu, word(game, temp));
        gt_core_holder_destroy(game, temp);
    }
    {
        u32 temp = frame.at(0x04u);
        Holder_copy_2(game, temp, kEmptyRefGlobal);
        gt_core_holder_reset(game, self + 0x30u, word(game, temp));
        gt_core_holder_destroy(game, temp);
    }
    {
        u32 temp = frame.at(0x00u);
        Holder_copy_2(game, temp, kEmptyRefGlobal);
        gt_core_holder_reset(game, self + 0x34u, word(game, temp));
        gt_core_holder_destroy(game, temp);
    }
    self->current_state = 3u;
    gt_libc_page_heap_heap_unlock(game, kMutex);

    const Ptr<Object_089A81C4_vptr> vptr = target->method_table;
    const u32 slot_target = vptr->slot_target;
    ;  // `lw v1, 0(s4); lw v0, 0x164(v1); jalr v0`
    call_address(game, slot_target, {target, arg});
}

} // namespace gt::game
