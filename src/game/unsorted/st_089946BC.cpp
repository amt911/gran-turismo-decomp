// Structured rewrites of functions from 089946BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089946BC {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_089946BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089946BC;

// The shared body of 0x0899C884 and 0x0899C900: base constructor, vtable, weak-retained object at +0x20, then the members at +0x24 and +0x28.
static u32 construct_linked_object_566(Game &game, u32 self, u32 a1, u32 target, u32 source, u32 last_source) {
    {
        GT_FRAME(0x20u);
        mNodeEvent_construct(game, self, a1);
        put(game, self, methods_of_mScriptEvent);
        put(game, self + 0x20u, target);
        if (target != 0u) gt_core_object_retain_weak(game, target);
        Holder_copy_3(game, self + 0x24u, source);
    }
    return func_08A983E8(game, self + 0x28u, last_source);
}

// Constructor of the object in a0: base constructor, its two vtables, then the members at +0x118 and +0x11C from 0x08CF6ED8.
GT_FUNCTION(0x089946BCu, mScrollable_construct_2, Void, (Game &game, Ptr<mScrollable> self)) {
    {
        GT_FRAME(0x10u);
        mComposite_construct_2(game, pointer_cast<mComposite>(self));
        self->method_table = methods_of_mScrollable;
        self->second_method_table = methods_08CC9118;
        func_08A0EB5C(game, address_of(self->holder), &g_empty_holder);
    }
    func_08A0EB5C(game, self + 0x11Cu, &g_empty_holder);
}

// Destructor of the object in a0: its two vtables, the holders at +0x11C and +0x118, then the base destructor.
GT_FUNCTION(0x08994DC4u, mScrollable_destroy, Word, (Game &game, Ptr<mScrollable> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mScrollable;
        self->second_method_table = methods_08CC9118;
        gt_core_holder_destroy(game, self + 0x11Cu);
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    return mComposite_destroy_2(game, pointer_cast<mComposite>(self));
}

// Constructor of the object in a0: base 0x089946BC, its two vtables, and the words at +0x120..+0x128 cleared.
GT_FUNCTION(0x0899501Cu, mScrollRange_construct_2, Word, (Game &game, Ptr<mScrollRange> self)) {
    GT_FRAME(0x10u);
    mScrollable_construct_2(game, pointer_cast<mScrollable>(self));
    self->method_table = methods_of_mScrollRange;
    self->method_table_2 = methods_08CC9D40;
    self->maximum = 0.0f;
    self->f120 = 0u;
    self->minimum = 0.0f;
    return methods_of_mScrollRange;
}

// Sets up the object in a0: passes a temporary string (0x08CA4294) to its virtual +0x108, replaces the weak-held object at +0x38
// with the one from 0x08994488, and registers two callback pairs.
GT_FUNCTION(0x08995794u, mScrollRange_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 string = frame.at(0x4u);
    const Ptr<Object_0880FA20_table> vtable = self->method_table;
    const u32 method = vtable->registration_method;
    String_from_text(game, string, text_08CA4294, frame.at(0x1u));
    call_address(game, method, {self, string});

    // Release the temporary: its reference-counted header sits 0xC bytes before the text.
    const u32 text = word(game, string);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 count = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (count <= 0) String_free_block(game, header);
    }

    const Ptr<Object_08808D54> fresh = mScrollable_the_class(game);
    if (fresh != 0u) gt_core_object_retain_weak(game, fresh);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, fresh);

    register_attribute(game, self, text_08CA42A4, 0x089955D4u, 0x089955D4u);
    return register_attribute(game, self, text_08CA423C, 0x089954A0u, 0x089954A0u);
}

// Waits until 0x0899639C(a0) returns 2, running 0x08B1A844 and 0x089C4558(1) between polls.
GT_FUNCTION(0x089963ECu, mScrollClip_syncFollowPath, Word, (Game &game, Ptr<Object_0899639C> object)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    while ((result = get_mode_bits(game, object)) != 2u) {
        query_exit_game_flag(game);
        func_089C4558(game, 1u);
    }
    return result;
}

// Returns the float at +0x18 of what 0x089952D8 gives for the word at a0+0x124, or 0 when the word or that result is null.
GT_FUNCTION(0x089996B8u, get_adjustment_value, Float, (Game &game, Ptr<Object_089996B8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08808D54> handle = self->f124;
    if (handle == 0u || get_oriented_adjustment(game, handle) == 0u) {
        return 0.0f;
    }
    const Ptr<Object_089996B8_entry> entry = get_oriented_adjustment(game, self->f124);
    return entry->f18;
}

// Under the lock at 0x08CF45FC, returns the node at a0+0x138 if it exists and its word +4 is set, else 0.
GT_FUNCTION(0x089999CCu, get_live_held_object, Word, (Game &game, Ptr<Object_089999CC> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_scroll_box_object_mutex);
    const Ptr<Object_089999CC_result> node = self->node;
    const Ptr<Object_089999CC_result> found = node != 0u && node->f4 != 0u ? node : nullptr;
    gt_libc_page_heap_heap_unlock(game, &g_scroll_box_object_mutex);
    return found;
}

// Constructor of the object in a0: base 0x089946BC, its two vtables, and the six halfwords at +0x120..+0x12A cleared.
GT_FUNCTION(0x0899A984u, mScrollArea_construct_2, Word, (Game &game, Ptr<mScrollArea> self)) {
    GT_FRAME(0x10u);
    mScrollable_construct_2(game, pointer_cast<mScrollable>(self));
    self->method_table = methods_of_mScrollArea;
    self->second_method_table = methods_08CC9390;
    self->v_scacing = 0u;
    self->inner_pad_left = 0u;
    self->inner_pad_right = 0u;
    self->inner_pad_top = 0u;
    self->inner_pad_bottom = 0u;
    self->h_scacing = 0u;
    return methods_of_mScrollArea;
}

// Static initialiser (initialize = 1, priority = 0xFFFF): sets up two static objects and registers six named values, copied from the
// 8-byte entries at 0x08C8C380, last entry first.
GT_FUNCTION(0x0899AAD0u, mScrollArea_enlist_class, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) {
        return 0xFFFFu;
    }
    GT_FRAME(0x40u);
    ClassRecord_enlist(game, &g_scroll_area_class_record, text_08CA45F4, 0x130u, 0x0899A900u, 0x0899B490u, 0x0899A924u);
    u32 result = func_0897D534(game, &g_scroll_area_class_info, text_08CA45F4, 0x0899B204u, 0x0899B1C0u);

    static constexpr u32 names[6] = {text_08CA4650, text_08CA4644, text_08CA4630, text_08CA4620, text_08CA4610, text_08CA4600};
    for (s32 index = 5; index >= 0; --index) {
        const Ptr<Object_0899AAD0_entry> entry = method_08C8C380 + static_cast<u32>(index) * 8u;
        const u32 copy = frame.at(static_cast<u32>(index) * 8u);
        const u32 low = entry->low;
        const u32 high = entry->high;
        put(game, copy, low);
        put(game, copy + 4u, high);
        const Ptr<Object_08BF346C> slot = data_scroll_area_slots + static_cast<u32>(index) * 0x10u;
        result = initialize_global_node_2(game, slot, names[index], copy);
    }
    return result;
}

// Constructor of the object in a0: a1-a3 go to the base constructor, a2 is weak-held at +0x20, a3 builds +0x24, t0 builds +0x28.
GT_FUNCTION(0x0899C884u, construct_linked_script_event, Word, (Game &game, Ptr<mScriptEvent> self, u32 a1, u32 target, Ptr<u32> source, u32 last_source)) {
    return construct_linked_object_566(game, self, a1, target, source, last_source);
}

// The same constructor as 0x0899C884: a1-a3 go to the base, a2 is weak-held at +0x20, a3 builds +0x24, t0 builds +0x28.
GT_FUNCTION(0x0899C900u, mScriptEvent_construct_2, Void, (Game &game, Ptr<mScriptEvent> self, u32 a1, u32 target, Ptr<u32> source, u32 last_source)) {
    construct_linked_object_566(game, self, a1, target, source, last_source);
}

} // namespace gt::game

