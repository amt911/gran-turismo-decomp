// Structured rewrites of functions from 08979C60 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08979C60u, func_08979C60, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 enabled = u8_at(game, self + 0x198u);
    if (enabled == 0u) return;
    const u32 view_slot = frame.at(0u), converted = frame.at(4u), name = frame.at(8u), value = frame.at(0xCu);
    func_08A76AAC(game, name, 0x08CF6ED8u);
    func_08A76AA0(game, value);
    put(game, view_slot, func_08977260(game, self));
    func_089AB244(game, converted, view_slot);
    gt_core_holder_reset(game, value, word(game, converted));
    gt_core_holder_destroy(game, converted);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 object = word(game, self + 0x19Cu + i * 4u);
        if (object == 0u) continue;
        const u32 table = word(game, object);
        low_word_before(game, table);
        call_address(game, word(game, table + 0xCCu), {object, name, 1u, value});
    }
    gt_core_holder_destroy(game, value);
    gt_core_holder_destroy(game, name);
}

// List owner, index: an index below the count (virtual +0x1C8) erases that 40-byte element of the list at +0xA8.
// Any other index appends a new item, built on the stack, at the end of the list.
GT_FUNCTION(0x089A1F58u, func_089A1F58, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x40u);
    const u32 list = self + 0xA8u;
    if (signed_of(index) >= 0) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self, index}).v0;
        if (signed_of(index) < signed_of(count)) {
            const u32 element = word(game, list) + index * 40u;
            return func_08BF5450(game, list, element, element);
        }
    }
    const u32 item = frame.at(0u);
    func_089D76A8(game, item);
    const u32 end = word(game, list + 4u);
    const u32 capacity = word(game, list + 8u);
    put(game, item, 0x08CCE6E0u);
    put(game, item + 0x20u, 0u);
    put(game, item + 0x24u, 0u);
    if (end == capacity) {
        func_08BF5120(game, list, end, item);
    } else {
        u32 last = end;
        if (end != 0u) {
            const u32 field_0c = word(game, item + 0xCu), field_10 = word(game, item + 0x10u);
            const u32 field_04 = word(game, item + 4u);
            put(game, end + 0xCu, field_0c);
            const u32 field_14 = word(game, item + 0x14u);
            put(game, end + 0x10u, field_10);
            put(game, end + 0x14u, field_14);
            const u32 field_18 = word(game, item + 0x18u), field_1c = word(game, item + 0x1Cu);
            const u32 field_08 = word(game, item + 8u);
            put(game, end + 4u, field_04);
            put(game, end + 8u, field_08);
            put(game, end + 0x18u, field_18);
            put(game, end + 0x1Cu, field_1c);
            const u32 field_24 = word(game, item + 0x24u), field_20 = word(game, item + 0x20u);
            put(game, end, 0x08CCE6E0u);
            put(game, end + 0x24u, field_24);
            put(game, end + 0x20u, field_20);
            last = word(game, list + 4u);
        }
        put(game, list + 4u, last + 40u);
    }
    put(game, item, 0x08CCE6E0u);
    return func_089D6684(game, item);
}

// Stores the shared value *value_at (weak reference) under the string key in the map at owner + 0x154, inserting
// the key if it is missing. A key that already holds a live value is left alone.
GT_FUNCTION(0x089A4EFCu, func_089A4EFC, Void, (Game &game, u32 owner, u32 key, u32 value_at)) {
    Frame frame(game, 0x40u);
    const u32 offered = word(game, value_at);
    if (offered == 0u) return;
    const u32 map = owner + 0x154u;
    const u32 found = func_08BF6204(game, map, key);
    const u32 end = owner + 0x158u;
    u32 slot;
    if (found != end) {
        slot = found + 0x14u;
        const u32 held = word(game, found + 0x14u);
        if (held != 0u) {
            const u32 uses = word(game, held + 4u);
            if (uses != 0u) return;
        }
    } else {
        u32 node = func_08BF6164(game, map, key);
        bool insert = node == end;
        if (!insert) {
            const u32 text = word(game, key);
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(4u), length);
            const u32 node_length = word(game, word(game, node + 0x10u) - 0xCu);
            const u32 shorter_at = node_length < length ? frame.at(8u) : frame.at(4u);
            put(game, frame.at(8u), node_length);
            const u32 shorter = word(game, shorter_at);
            s32 order = signed_of(gt_libc_memcmp(game, text, word(game, node + 0x10u), shorter));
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
    const u32 value = word(game, value_at);
    if (value != 0u) gt_core_object_retain_weak(game, value);
    const u32 old = word(game, slot);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, slot, value);
}

// Re-points the weak reference at self + 0x50 to what 0x089A95D0 finds for source (only if 0x089BD4DC and 0x089AAC8C
// agree). With no source, or nothing at word(self + 0x40) + 4, the reference is released and cleared.
GT_FUNCTION(0x089AFE84u, func_089AFE84, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    bool linked = false;
    if (source != 0u) {
        const u32 link = word(game, self + 0x40u);
        if (link != 0u) {
            const u32 target = word(game, link + 4u);
            linked = target != 0u;
        }
    }
    if (!linked) {
        const u32 held = word(game, self + 0x50u);
        if (held != 0u) gt_core_object_release_weak(game, held);
        put(game, self + 0x50u, 0u);
        return;
    }
    const u32 wanted = func_089BD4DC(game, source);
    if (func_089AAC8C(game, self) != wanted) return;
    const u32 found = func_089A95D0(game, source);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const u32 held = word(game, self + 0x50u);
    if (held != 0u) gt_core_object_release_weak(game, held);
    put(game, self + 0x50u, found);
}

// Under the lock at 0x08CF4A04 (nothing if it is not taken): takes two handles of the owner. A handle is live when its
// +4 is set; if the live ones differ, the first is reported, 0x089B0044 gets the second, and the second is reported.
GT_FUNCTION(0x089B00BCu, func_089B00BC, Void, (Game &game, u32 owner)) {
    Frame frame(game, 0x30u);
    if (func_08B3453C(game, 0x08CF4A04u) == 0u) return;
    const u32 first = func_089AA48C(game, owner);
    if (first != 0u) gt_core_object_retain_weak(game, first);
    const u32 second = func_089AB068(game, owner);
    if (second != 0u) gt_core_object_retain_weak(game, second);

    const u32 live_first = first != 0u && word(game, first + 4u) != 0u ? first : 0u;
    const u32 live_second = second != 0u && word(game, second + 4u) != 0u ? second : 0u;
    if (live_first != live_second) {
        if (first != 0u && word(game, first + 4u) != 0u) {
            const u32 listener = word(game, owner + 0x14u);
            const u32 event = frame.at(4u);
            func_089F5948(game, event, owner, first);
            func_0897783C(game, listener, event);
            gt_core_holder_destroy(game, event);
        }
        const u32 current = second != 0u && word(game, second + 4u) != 0u ? second : 0u;
        func_089B0044(game, owner, current);
        if (second != 0u && word(game, second + 4u) != 0u) {
            const u32 listener = word(game, owner + 0x14u);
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
