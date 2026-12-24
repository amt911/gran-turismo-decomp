// Structured rewrites of functions from 08979C60 on, in address order (each was a register-style body before; same address, same behaviour).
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

// When the flag at self + 0x198 is set, calls virtual +0xCC of each non-null object of the four at +0x19C
// with (name, 1, value), where value is taken from the view 0x08977260 gives.
void func_08979C60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 enabled = u8_at(rt, self + 0x198u);
    give(ctx, enabled);
    if (enabled == 0u) return;
    const u32 view_slot = frame.at(0u), converted = frame.at(4u), name = frame.at(8u), value = frame.at(0xCu);
    call(rt, ctx, 0x08A76AACu, {name, 0x08CF6ED8u});
    call(rt, ctx, 0x08A76AA0u, {value});
    put(rt, view_slot, call(rt, ctx, 0x08977260u, {self}));
    call(rt, ctx, 0x089AB244u, {converted, view_slot});
    call(rt, ctx, guest::holder_reset, {value, word(rt, converted)});
    call(rt, ctx, guest::holder_destroy, {converted});
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 object = word(rt, self + 0x19Cu + i * 4u);
        give(ctx, object);
        if (object == 0u) continue;
        const u32 table = word(rt, object);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0xCCu), {object, name, 1u, value});
    }
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {name});
}

// List owner, index: an index below the count (virtual +0x1C8) erases that 40-byte element of the list at +0xA8.
// Any other index appends a new item, built on the stack, at the end of the list.
void func_089A1F58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = self + 0xA8u;
    if (signed_of(index) >= 0) {
        const u32 count = call_virtual(rt, ctx, self, 0x1C8u, {self, index});
        if (signed_of(index) < signed_of(count)) {
            const u32 element = word(rt, list) + index * 40u;
            give(ctx, index * 40u);
            call(rt, ctx, 0x08BF5450u, {list, element, element});
            return;
        }
    }
    const u32 item = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {item});
    const u32 end = word(rt, list + 4u);
    const u32 capacity = word(rt, list + 8u);
    put(rt, item, 0x08CCE6E0u);
    put(rt, item + 0x20u, 0u);
    put(rt, item + 0x24u, 0u);
    if (end == capacity) {
        give(ctx, capacity);
        call(rt, ctx, 0x08BF5120u, {list, end, item});
    } else {
        u32 last = end;
        if (end != 0u) {
            const u32 field_0c = word(rt, item + 0xCu), field_10 = word(rt, item + 0x10u);
            const u32 field_04 = word(rt, item + 4u);
            put(rt, end + 0xCu, field_0c);
            const u32 field_14 = word(rt, item + 0x14u);
            put(rt, end + 0x10u, field_10);
            put(rt, end + 0x14u, field_14);
            const u32 field_18 = word(rt, item + 0x18u), field_1c = word(rt, item + 0x1Cu);
            const u32 field_08 = word(rt, item + 8u);
            put(rt, end + 4u, field_04);
            put(rt, end + 8u, field_08);
            put(rt, end + 0x18u, field_18);
            put(rt, end + 0x1Cu, field_1c);
            const u32 field_24 = word(rt, item + 0x24u), field_20 = word(rt, item + 0x20u);
            put(rt, end, 0x08CCE6E0u);
            put(rt, end + 0x24u, field_24);
            put(rt, end + 0x20u, field_20);
            last = word(rt, list + 4u);
        }
        put(rt, list + 4u, last + 40u);
    }
    give(ctx, 0x08CCE6E0u);
    put(rt, item, 0x08CCE6E0u);
    call(rt, ctx, 0x089D6684u, {item});
}

// Stores the shared value *value_at (weak reference) under the string key in the map at owner + 0x154, inserting
// the key if it is missing. A key that already holds a live value is left alone.
void func_089A4EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value_at = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 offered = word(rt, value_at);
    give(ctx, offered);
    if (offered == 0u) return;
    const u32 map = owner + 0x154u;
    const u32 found = call(rt, ctx, 0x08BF6204u, {map, key});
    const u32 end = owner + 0x158u;
    u32 slot;
    if (found != end) {
        slot = found + 0x14u;
        const u32 held = word(rt, found + 0x14u);
        if (held != 0u) {
            const u32 uses = word(rt, held + 4u);
            give(ctx, uses);
            if (uses != 0u) return;
        }
    } else {
        u32 node = call(rt, ctx, 0x08BF6164u, {map, key});
        bool insert = node == end;
        if (!insert) {
            const u32 text = word(rt, key);
            const u32 length = word(rt, text - 0xCu);
            put(rt, frame.at(4u), length);
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 shorter_at = node_length < length ? frame.at(8u) : frame.at(4u);
            put(rt, frame.at(8u), node_length);
            const u32 shorter = word(rt, shorter_at);
            give(ctx, frame.at(4u));
            s32 order = signed_of(call(rt, ctx, guest::memcmp, {text, word(rt, node + 0x10u), shorter}));
            if (order == 0) order = signed_of(length - node_length);
            insert = order < 0;
        }
        if (insert) {
            const u32 entry = frame.at(0xCu);  // {key string, weak pointer}
            call(rt, ctx, 0x08B88F44u, {entry, key});
            put(rt, entry + 4u, 0u);
            node = call(rt, ctx, 0x08BF70B4u, {map, node, entry});
            const u32 pending = word(rt, entry + 4u);
            if (pending != 0u) call(rt, ctx, guest::object_release_weak, {pending});
            release_key_text_r509(rt, ctx, word(rt, entry), frame.at(0u));
        }
        slot = node + 0x14u;
    }
    const u32 value = word(rt, value_at);
    give(ctx, value);
    if (value != 0u) call(rt, ctx, guest::object_retain_weak, {value});
    const u32 old = word(rt, slot);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, slot, value);
}

// Re-points the weak reference at self + 0x50 to what 0x089A95D0 finds for source (only if 0x089BD4DC and 0x089AAC8C
// agree). With no source, or nothing at word(self + 0x40) + 4, the reference is released and cleared.
void func_089AFE84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    bool linked = false;
    if (source != 0u) {
        const u32 link = word(rt, self + 0x40u);
        give(ctx, link);
        if (link != 0u) {
            const u32 target = word(rt, link + 4u);
            give(ctx, target);
            linked = target != 0u;
        }
    }
    if (!linked) {
        const u32 held = word(rt, self + 0x50u);
        if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
        put(rt, self + 0x50u, 0u);
        return;
    }
    const u32 wanted = call(rt, ctx, 0x089BD4DCu, {source, source});
    if (call(rt, ctx, 0x089AAC8Cu, {self}) != wanted) return;
    const u32 found = call(rt, ctx, 0x089A95D0u, {source});
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 held = word(rt, self + 0x50u);
    if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
    put(rt, self + 0x50u, found);
}

// Under the lock at 0x08CF4A04 (nothing if it is not taken): takes two handles of the owner. A handle is live when its
// +4 is set; if the live ones differ, the first is reported, 0x089B0044 gets the second, and the second is reported.
void func_089B00BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08B3453Cu, {0x08CF4A04u}) == 0u) return;
    const u32 first = call(rt, ctx, 0x089AA48Cu, {owner});
    if (first != 0u) call(rt, ctx, guest::object_retain_weak, {first});
    const u32 second = call(rt, ctx, 0x089AB068u, {owner});
    if (second != 0u) call(rt, ctx, guest::object_retain_weak, {second});

    const u32 live_first = first != 0u && word(rt, first + 4u) != 0u ? first : 0u;
    const u32 live_second = second != 0u && word(rt, second + 4u) != 0u ? second : 0u;
    if (live_first != live_second) {
        if (first != 0u && word(rt, first + 4u) != 0u) {
            const u32 listener = word(rt, owner + 0x14u);
            const u32 event = frame.at(4u);
            call(rt, ctx, 0x089F5948u, {event, owner, first});
            call(rt, ctx, 0x0897783Cu, {listener, event});
            call(rt, ctx, guest::holder_destroy, {event});
        }
        const u32 current = second != 0u && word(rt, second + 4u) != 0u ? second : 0u;
        call(rt, ctx, 0x089B0044u, {owner, current});
        if (second != 0u && word(rt, second + 4u) != 0u) {
            const u32 listener = word(rt, owner + 0x14u);
            const u32 event = frame.at(0u);
            call(rt, ctx, 0x089F5F9Cu, {event, owner, second});
            call(rt, ctx, 0x0897783Cu, {listener, event});
            call(rt, ctx, guest::holder_destroy, {event});
        }
    }
    if (second != 0u) call(rt, ctx, guest::object_release_weak, {second});
    if (first != 0u) call(rt, ctx, guest::object_release_weak, {first});
    call(rt, ctx, guest::heap_unlock, {0x08CF4A04u});
}

} // namespace st_08979C60
} // namespace gt::game

GT_DECOMP(0x08979C60u, gt::game::st_08979C60::func_08979C60, gt::ReturnKind::Word);
GT_DECOMP(0x089A1F58u, gt::game::st_08979C60::func_089A1F58, gt::ReturnKind::Word);
GT_DECOMP(0x089A4EFCu, gt::game::st_08979C60::func_089A4EFC, gt::ReturnKind::Word);
GT_DECOMP(0x089AFE84u, gt::game::st_08979C60::func_089AFE84, gt::ReturnKind::Word);
GT_DECOMP(0x089B00BCu, gt::game::st_08979C60::func_089B00BC, gt::ReturnKind::Word);
