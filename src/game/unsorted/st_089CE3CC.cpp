// Structured rewrites of functions from 089CE3CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089CE3CC {

using namespace gt::game::structured;

namespace {

// Drops one reference to the counted string whose characters are at `text` (header 0xC before them), except the shared empty
// one; `marker` is the stack byte handed to the free routine.
static void release_string_072(Runtime &rt, AllegrexContext &ctx, u32 text, u32 marker) {
    constexpr u32 empty_block = &g_empty_string_sentinel;
    const u32 block = text - 0xCu;
    give(ctx, empty_block);
    if (block == empty_block) return;
    const u32 remaining = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
    if (signed_of(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {block, marker});
}

} // namespace

} // namespace st_089CE3CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089CE3CC;

// Under the lock, if 089CE170 accepts the current index (+0x198), hands the cell of every other index in [+0x1B0, +0x1B4]
// to 08A01B7C (a0 = object, a1 = the target passed on), and the current one's last.
GT_FUNCTION(0x089CE3CCu, mListBox_draw_visible_items, Word, (Game &game, Ptr<Object_0896E9F4_1> object, Ptr<Object_08809BB0_1> target)) {
    u32 result = 0u;
    constexpr u32 lock = &g_m_list_box_selection_mutex;
    {
        GT_FRAME(0x20u);
        mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(object), target);
        if ((result = mWidget_get_visible(game, pointer_cast<mWidget>(object))) == 0u) return result;
        gt_libc_page_heap_heap_lock(game, lock);
        s32 current = signed_of(object->style.fA8);
        if (signed_of(normalize_entry_index(game, object, static_cast<u32>(current))) >= 0) {
            s32 low = signed_of(object->style.fC0);
            s32 high = signed_of(object->style.fC4);
            if (high >= low) {
                s32 index = low;
                do {
                    if (index != current) {
                        const Ptr<Object_08965BE0> cell = apply_record_to_target_2(game, object, static_cast<u32>(index));
                        if (cell != 0u) apply_layout_to_child(game, pointer_cast<Object_08965BE0>(object), target, cell);
                        current = signed_of(object->style.fA8);
                        high = signed_of(object->style.fC4);
                    }
                    index = signed_of(static_cast<u32>(index) + 1u);
                } while (high >= index);
                low = signed_of(object->style.fC0);
            }
            if (current < low || high < current) {
            } else {
                const Ptr<Object_08965BE0> cell = apply_record_to_target_2(game, object, static_cast<u32>(current));
                if (cell != 0u) apply_layout_to_child(game, pointer_cast<Object_08965BE0>(object), target, cell);
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Changes the object's current index (+0x198) to a1, clamped to the count of 089CE0F8 unless flag 4 of +0x14C is set, and
// marks +0x1C0. 089CE694 is run for the old and the new index when 089CE03C accepts it and +0x1A0 is negative.
GT_FUNCTION(0x089CE820u, set_current_item_index, Void, (Game &game, Ptr<Object_0896E9F4_1> object, u32 requested)) {
    u32 flags = 0u;
    u32 index = 0u;
    {
        GT_FRAME(0x10u);
        const u32 previous = object->style.fA8;
        if (is_item_index_valid(game, object, previous) != 0u) {
            const u32 pending = object->style.fB0;
            if (signed_of(pending) < 0) set_item_flag_bit19_2(game, object, previous, 0u);
        }
        flags = object->style.f5C;
        object->style.fA8 = requested;
        if ((flags & 4u) == 0u) {
            const u32 count = count_entries_with_extra(game, object);
            if (signed_of(requested) < 0) {
                if (signed_of(count) > 0) object->style.fA8 = 0u;
            } else if (signed_of(requested) >= signed_of(count)) {
                object->style.fA8 = count - 1u;
            }
        }
        index = object->style.fA8;
        object->style.fCC.end = 1u;
        if (is_item_index_valid(game, object, index) == 0u) return;
        const u32 pending = object->style.fB0;
        if (signed_of(pending) >= 0) return;
    }
    set_item_flag_bit19_2(game, object, index, flags & 1u);
}

// Fills the holder a0 (returned) with the text held for the pair (a1, a2); if it stays empty and the flag a3 is set, builds
// the text from a1 and passes it to 089CF330.
GT_FUNCTION(0x089CF584u, get_or_create_item_widget_2, Void, (Game &game, Ptr<u32> object, Ptr<Object_0896E9F4_1> first, u32 second, Ptr<Object_08809BB0_1> flag)) {
    constexpr u32 lock = &g_m_list_box_selection_mutex;
    GT_FRAME(0x30u);
    const u32 made = is_item_index_valid_locked(game, first, second);
    func_08969188(game, object, &g_empty_holder);
    if (made != 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_089CF584_entry> entry = get_active_array_element(game, first, second);
        if (object != entry + 0xCu) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(object), entry->fC);
        gt_libc_page_heap_heap_unlock(game, lock);
        if (flag != 0u && *object == 0u) {
            GT_LOCAL(u32, source, 0u);
            copy_member_under_lock(game, address_of(source), first);
            const u32 node = source;
            GT_LOCAL(Object_0880B184_2, name, 4u);
            if (node == 0u) gt_core_null_object_check(game);
            clone_object(game, pointer_cast<Object_08A77444>(&name), node);
            GT_LOCAL(u32, built, 8u);
            mWidget_holder_from(game, address_of(built), &name);
            if (object != address_of(built)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(object), built);
            gt_core_holder_destroy(game, &built);
            gt_core_holder_destroy(game, &name.f0);
            gt_core_holder_destroy(game, &source);
            set_item_widget_2(game, first, second, flag, object);
        }
    }
}

// Takes the object of the local holder 089CD62C fills. Kind (a2) 0: assigns a text made from it to the holder a0. Kind 1:
// the object behind *a3 writes a string (virtual +0xC) that 089CD344 stores in it. Other kinds do nothing.
GT_FUNCTION(0x089D0BE0u, mListBox_magnify_type_name, Word, (Game &game, u32 out, u32 target_handle, u32 kind, Ptr<Object_089D0BE0_3> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, holder, 0x10u);
    mListBox_holder_from(game, address_of(holder), target_handle);
    if (kind == 0u) {
        const Ptr<Object_089CD884_1> object = holder;
        GT_LOCAL(u32, string, 8u);
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 0xCu);
        construct_name_from_flag(game, &string, object);
        StringObject_make(game, &text, &string);
        if (out != address_of(text)) gt_core_holder_reset(game, out, text);
        gt_core_holder_destroy(game, &text);
        release_string_072(game.rt, game.ctx, string, frame.at(0x1u));
    } else if (kind == 1u) {
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 writer = source->writer;
        if (writer == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, string, 4u);
        call_virtual(game, writer, 0xCu, {address_of(string), writer});
        set_magnify_type_from_name(game, object, address_of(string));
        release_string_072(game.rt, game.ctx, string, frame.at(0x0u));
    }
    return gt_core_holder_destroy(game, &holder);
}

// Property accessor on the object 089CD62C supplies. Mode (a2) 0: reads it into the holder a0. Mode 1: stores the value
// built from a3. Other modes only answer 1.
GT_FUNCTION(0x089D30D4u, mListBox_focus_notify, Word, (Game &game, u32 out, u32 target_handle, u32 mode, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 4u);
    if (mode == 0u) {
        mListBox_holder_from(game, address_of(holder), target_handle);
        const Ptr<Object_089CC934_1> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, value, 0u);
        get_focus_notify(game, address_of(value), object);
        if (out != address_of(value)) gt_core_holder_reset(game, out, value);
        gt_core_holder_destroy(game, &value);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    mListBox_holder_from(game, address_of(holder), target_handle);
    GT_LOCAL(Object_089D30B8_1, value, 8u);
    Holder_copy_3(game, address_of(value), source);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    set_focus_notify(game, object, &value);
    gt_core_holder_destroy(game, &value.f0);
    return gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
