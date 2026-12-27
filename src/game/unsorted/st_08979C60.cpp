// Structured rewrites of functions from 08979C60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08979C60 {

using namespace gt::game::structured;

namespace {

static void release_key_text_r509(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);  // the shared empty string
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08979C60
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08979C60;

// When the flag at self + 0x198 is set, calls virtual +0xCC of each non-null object of the four at +0x19C
// with (name, 1, value), where value is taken from the view 0x08977260 gives.
GT_FUNCTION(0x08979C60u, func_08979C60, Void, (Game &game, Ptr<Object_089771F4> self)) {
    Frame frame(game, 0x30u);
    const u32 enabled = self->f198;
    if (enabled == 0u) return;
    const u32 view_slot = frame.at(0u);
    const u32 converted = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 value = frame.at(0xCu);
    func_08A76AAC(game, name, 0x08CF6ED8u);
    func_08A76AA0(game, value);
    put(game, view_slot, func_08977260(game, pointer_cast<Object_08977260>(self)));
    func_089AB244(game, converted, view_slot);
    gt_core_holder_reset(game, value, word(game, converted));
    gt_core_holder_destroy(game, converted);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_08979C60_object> object = self->f19C[i];
        if (object == 0u) continue;
        const Ptr<Object_08979C60_table> table = object->f0;
        low_word_before(game, table);
        call_address(game, table->fCC, {object, name, 1u, value});
    }
    gt_core_holder_destroy(game, value);
    gt_core_holder_destroy(game, name);
}

// List owner, index: an index below the count (virtual +0x1C8) erases that 40-byte element of the list at +0xA8.
// Any other index appends a new item, built on the stack, at the end of the list.
GT_FUNCTION(0x089A1F58u, func_089A1F58, Word, (Game &game, Ptr<Object_089A0710> self, u32 index)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_08BE5A78> list = address_of(self->fA8);
    if (signed_of(index) >= 0) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self, index}).v0;
        if (signed_of(index) < signed_of(count)) {
            const Ptr<Object_089A0774> element = list->f0 + index * 40u;
            return func_08BF5450(game, list, element, element);
        }
    }
    const u32 item = frame.at(0u);
    func_089D76A8(game, item);
    const Ptr<Object_089A0774> end = pointer_cast<Object_089A0774>(list->f4);
    const Ptr<Object_089A0774> capacity = pointer_cast<Object_089A0774>(list->f8);
    put(game, item, 0x08CCE6E0u);
    put(game, item + 0x20u, 0u);
    put(game, item + 0x24u, 0u);
    if (end == capacity) {
        func_08BF5120(game, list, end, item);
    } else {
        Ptr<Object_089A0774> last = end;
        if (end != 0u) {
            const u32 field_0c = word(game, item + 0xCu);
            const u32 field_10 = word(game, item + 0x10u);
            const u32 field_04 = word(game, item + 4u);
            bits(end->fC) = field_0c;
            const u32 field_14 = word(game, item + 0x14u);
            bits(end->f10) = field_10;
            bits(end->f14) = field_14;
            const u32 field_18 = word(game, item + 0x18u);
            const u32 field_1c = word(game, item + 0x1Cu);
            const u32 field_08 = word(game, item + 8u);
            end->f4[0u] = field_04;
            end->f4[1u] = field_08;
            bits(end->f18) = field_18;
            bits(end->f1C) = field_1c;
            const u32 field_24 = word(game, item + 0x24u);
            const u32 field_20 = word(game, item + 0x20u);
            end->f0 = 0x08CCE6E0u;
            bits(end->f24) = field_24;
            bits(end->f20) = field_20;
            last = pointer_cast<Object_089A0774>(list->f4);
        }
        list->f4 = last + 40u;
    }
    put(game, item, 0x08CCE6E0u);
    return func_089D6684(game, item);
}

// Stores the shared value *value_at (weak reference) under the string key in the map at owner + 0x154, inserting
// the key if it is missing. A key that already holds a live value is left alone.
GT_FUNCTION(0x089A4EFCu, func_089A4EFC, Void, (Game &game, Ptr<Object_089A41A8> owner, Ptr<Object_08808608> key, Ptr<Object_08808608> value_at)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_0897783C_object> offered = value_at->f0[0u];
    if (offered == 0u) return;
    const Ptr<Object_0896BF44> map = address_of(owner->f154);
    const Ptr<Object_089A4EFC_found> found = func_08BF6204(game, map, key);
    const u32 end = owner + 0x158u;
    u32 slot;
    if (found != end) {
        slot = found + 0x14u;
        const Ptr<Object_089A4EFC_held> held = found->f14.f0[0u];
        if (held != 0u) {
            const u32 uses = held->f4;
            if (uses != 0u) return;
        }
    } else {
        Ptr<Object_08B5F174> node = func_08BF6164(game, map, key);
        bool insert = node == end;
        if (!insert) {
            const Ptr<Object_08838DA8_1> text = key->f0[0u];
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(4u), length);
            const u32 node_length = word(game, node->f10.f0 - 0xCu);
            const Ptr<Object_089A4EFC_shorter_at_> shorter_at = node_length < length ? frame.at(8u) : frame.at(4u);
            put(game, frame.at(8u), node_length);
            const u32 shorter = shorter_at->f0;
            s32 order = signed_of(gt_libc_memcmp(game, text, node->f10.f0, shorter));
            if (order == 0) order = signed_of(length - node_length);
            insert = order < 0;
        }
        if (insert) {
            const u32 entry = frame.at(0xCu);  // {key string, weak pointer}
            func_08B88F44(game, entry, key);
            put(game, entry + 4u, 0u);
            node = func_08BF70B4(game, map, node, entry);
            const u32 pending = word(game, entry + 4u);
            if (pending != 0u) gt_core_object_release_weak(game, pending);
            release_key_text_r509(game.rt, game.ctx, word(game, entry), frame.at(0u));
        }
        slot = node + 0x14u;
    }
    const Ptr<Object_0897783C_object> value = value_at->f0[0u];
    if (value != 0u) gt_core_object_retain_weak(game, value);
    const Ptr<Object_0897783C_object> old = Ptr<Object_08808608>(slot)->f0[0u];
    if (old != 0u) gt_core_object_release_weak(game, old);
    Ptr<Object_08808608>(slot)->f0[0u] = value;
}

// Re-points the weak reference at self + 0x50 to what 0x089A95D0 finds for source (only if 0x089BD4DC and 0x089AAC8C
// agree). With no source, or nothing at word(self + 0x40) + 4, the reference is released and cleared.
GT_FUNCTION(0x089AFE84u, func_089AFE84, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> source)) {
    Frame frame(game, 0x10u);
    bool linked = false;
    if (source != 0u) {
        const Ptr<Object_08808D54> link = self->f18.f28;
        if (link != 0u) {
            const u32 target = link->f4;
            linked = target != 0u;
        }
    }
    if (!linked) {
        const Ptr<Object_08808D54> held = self->f18.f38;
        if (held != 0u) gt_core_object_release_weak(game, held);
        self->f18.f38 = 0u;
        return;
    }
    const u32 wanted = func_089BD4DC(game, pointer_cast<Object_089BD4DC>(source));
    if (func_089AAC8C(game, self) != wanted) return;
    const Ptr<Object_08808D54> found = func_089A95D0(game, source);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const Ptr<Object_08808D54> held = self->f18.f38;
    if (held != 0u) gt_core_object_release_weak(game, held);
    self->f18.f38 = found;
}

// Under the lock at 0x08CF4A04 (nothing if it is not taken): takes two handles of the owner. A handle is live when its
// +4 is set; if the live ones differ, the first is reported, 0x089B0044 gets the second, and the second is reported.
GT_FUNCTION(0x089B00BCu, func_089B00BC, Void, (Game &game, Ptr<Object_08809BB0_1> owner)) {
    Frame frame(game, 0x30u);
    if (func_08B3453C(game, 0x08CF4A04u) == 0u) return;
    const Ptr<Object_089F5948_2> first = func_089AA48C(game, pointer_cast<Object_089AA48C>(owner));
    if (first != 0u) gt_core_object_retain_weak(game, first);
    const Ptr<Object_08808D54> second = func_089AB068(game, owner);
    if (second != 0u) gt_core_object_retain_weak(game, second);

    const Ptr<Object_089F5948_2> live_first = first != 0u && first->f4 != 0u ? first : nullptr;
    const Ptr<Object_08808D54> live_second = second != 0u && second->f4 != 0u ? second : nullptr;
    if (live_first != live_second) {
        if (first != 0u && first->f4 != 0u) {
            const Ptr<Object_089771F4> listener = owner->f14;
            const u32 event = frame.at(4u);
            func_089F5948(game, event, owner, first);
            func_0897783C(game, listener, event);
            gt_core_holder_destroy(game, event);
        }
        const Ptr<Object_08808D54> current = second != 0u && second->f4 != 0u ? second : nullptr;
        func_089B0044(game, owner, current);
        if (second != 0u && second->f4 != 0u) {
            const Ptr<Object_089771F4> listener = owner->f14;
            const u32 event = frame.at(0u);
            func_089F5F9C(game, event, owner, second);
            func_0897783C(game, listener, event);
            gt_core_holder_destroy(game, event);
        }
    }
    if (second != 0u) gt_core_object_release_weak(game, second);
    if (first != 0u) gt_core_object_release_weak(game, first);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4A04u);
}

} // namespace gt::game
