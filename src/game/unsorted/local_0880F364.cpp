// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"


namespace gt::game {

using namespace structured;

// Script native: with arguments, stores a new handle in the object's member at +0xE8, records which of its nodes carry the
// two known names (+0xCC, +0xC8), sets its flag at +0xE and stamps the 64-bit result of platform::rtc_get_accumulative_time at +0x18.
GT_FUNCTION(0x0880F364u, mRaceDisplayFace_startJackpot, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0880B184_2> args)) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0880F0C0, object_holder, 4u);
    mRaceDisplayFace_holder_from_2(game, &object_holder, source);
    const Ptr<Object_0880F364_object> object = object_holder.f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880F364_member> member = object->member;
    GT_LOCAL(u32, handle_holder, 0u);
    mWidget_holder_from(game, address_of(handle_holder), args);
    const Ptr<Object_08808D54> handle = handle_holder;
    member->handle = handle;
    low_word_before(game, handle);
    gt_core_holder_destroy(game, &handle_holder);
    Ptr<Object_08808D54> node = func_08968A38(game, member->handle);
    while (node != 0u) {
        const Ptr<u8> name = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node));
        if (static_cast<u32>(gt_libc_strcmp(game, name, text_08C98714)) == 0u) {
            member->node = node;
        } else {
            const Ptr<u8> other_name = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node));
            if (static_cast<u32>(gt_libc_strcmp(game, other_name, text_08C9871C)) == 0u) member->matched_node = node;
        }
        node = func_08968A38(game, node);
    }
    member->fE = 1u;
    low_word_before(game, 1u);
    const u64 stamp = platform::rtc_get_accumulative_time(game);
    member->stamp_low = static_cast<u32>(stamp);
    member->stamp_high = static_cast<u32>(stamp >> 32);
    gt_core_holder_destroy(game, &object_holder.f0);
}

// Event loop enter: first lookup at 0x08978000 into sp+8; with a positive count a lookup at 0x08A5D2D4 into sp+4 and a
// virtual +0xC4 call receiving a temporary string; then 0x0897BC08 on the first lookup and its release; returns that release.
GT_FUNCTION(0x0897BFECu, MUpdateContext_enterEventLoop, Word, (Game &game, u32, u32 source, u32 count, u32 argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local, 8u);
    GT_LOCAL(u32, second_local, 4u);
    mUpdateContext_holder_from(game, &local, source);
    if (static_cast<s32>(count) > 0) {
        hVariable_holder_from(game, &second_local, argument);
        const Ptr<Object_0897BFEC_holder> holder = second_local;
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 target = holder->method_table->fC4;
        const Ptr<Object_089788A8> inner = local;
        if (inner == 0u) gt_core_null_object_check(game);
        const u32 text = mUpdateContext_getEventLoopLevel(game, inner);
        const GuestResult created = call_address(game, 0x08A85B1Cu, {address_of(local_0), text});
        low_word_before(game, created.v0);
        high_word_before(game, created.v1);
        float_before(game, created.f0);
        call_address(game, target, {holder, address_of(local_0)});
        gt_core_holder_destroy(game, &local_0);
        gt_core_holder_destroy(game, &second_local);
    }
    const Ptr<Object_089771F4> inner = local;
    if (inner == 0u) gt_core_null_object_check(game);
    run_nested_event_loop(game, inner);
    return gt_core_holder_destroy(game, &local);
}

// Adhoc init GetFileSize: source->vtable[3](sp+4, source) fills sp+4, 0x08AB6A50 turns it into the result at sp+8,
// assigned to self when self is not sp+8; both temporaries drop their counts; returns nothing.
GT_FUNCTION(0x08AB6E80u, adhoc_init_2B2AD0_GetFileSize, Void, (Game &game, u32 self, u32, Ptr<Object_08AB6E80_2> source_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 source = source_pointer->source;
    if (source == 0u) gt_core_null_object_check(game);
    const GuestResult inner = call_virtual(game, source, 0xCu, {address_of(local_4), source});
    const GuestResult middle = call_address(game, 0x08AB6A50u, {address_of(local_4), inner.a1});
    new_long_holder_from_words(game, &local_8, middle.a1, middle.v0, middle.v1);
    if (self != address_of(local_8)) gt_core_holder_reset(game, self, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 temporary = local_4;
    const u32 head = temporary - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
}

} // namespace gt::game
