// Structured rewrites of functions from 08A8B108 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8B108 {

using namespace gt::game::structured;

namespace {

// Takes the word at node + 0x14 as an entry, clears its byte +0x20 while 0x08A8FA4C(self, key_slot, entry +0x14) runs, then
// puts the byte back.
static void notify_entry_598(Runtime &rt, AllegrexContext &ctx, u32 self, u32 node, u32 key_slot) {
    u32 entry = word(rt, node + 0x14u);
    const u32 first_entry = entry;
    if (entry == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
        entry = word(rt, node + 0x14u);
    }
    const u32 saved = u8_at(rt, first_entry + 0x20u);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
    put8(rt, entry + 0x20u, 0u);
    entry = word(rt, node + 0x14u);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
    call(rt, ctx, 0x08A8FA4Cu, {self, key_slot, word(rt, entry + 0x14u)});
    entry = word(rt, node + 0x14u);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
    put8(rt, entry + 0x20u, saved);
}

// Frees the word buffer {begin, used end, capacity end}: 0x08C2AE8C gets its used range, then 0x08A5BC54 gets the block.
static void drop_word_buffer_598(Runtime &rt, AllegrexContext &ctx, u32 buffer, u32 range_slot) {
    call(rt, ctx, 0x08C2AE8Cu, {word(rt, buffer), word(rt, buffer + 4u), range_slot});
    const u32 begin = word(rt, buffer);
    const s32 words = signed_of(word(rt, buffer + 8u) - begin) >> 2;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(words) * 4u, 4u});
}

} // namespace

// Asks the helper held at *holder (virtual slot 0x58) for an answer, builds a temporary from `other` and that answer with
// 0x08A8B098, copies it into `out` and releases the temporary. Returns out.
void func_08A8B108(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 helper = word(rt, holder);
    if (helper == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1BE8u});
    const u32 table = word(rt, helper);
    const u32 method = word(rt, table + 0x58u);
    give(ctx, table);
    const u32 answer = call(rt, ctx, method, {helper, method});
    call(rt, ctx, 0x08A8B098u, {frame.at(0u), 0u, answer, given_high(ctx)});
    call(rt, ctx, 0x08A76ABCu, {out, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    give(ctx, out);
}

// Follows the link at +0x30 twice from `object` and returns the number of words between the pointers at +0x1C and +0x20.
void func_08A8C688(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 parent = word(rt, object + 0x30u);
    if (parent == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC0u});
    const u32 grandparent = word(rt, parent + 0x30u);
    if (grandparent == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC8u});
    const u32 begin = word(rt, grandparent + 0x1Cu);
    const u32 end = word(rt, grandparent + 0x20u);
    give(ctx, static_cast<u32>(signed_of(end - begin) >> 2));
}

// Builds a temporary from `source` (0x08A75BDC), hands it to 0x08A8DAB4(self, temporary, 1) and destroys it.
void func_08A8DB4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A75BDCu, {frame.at(0u), source});
    call(rt, ctx, 0x08A8DAB4u, {self, frame.at(0u), 1u});
    call(rt, ctx, 0x08A75A88u, {frame.at(0u)});
}

// Calls 0x08A8D308(self, base, base + 0x20, third, fourth) and returns self.
void func_08A8DB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A8D308u, {self, base, base + 0x20u, third, fourth});
    give(ctx, self);
}

// Allocates a 0x24-byte record with key byte `key`, copying two fields from the record at self + 0x50, appends it to the
// pointer list at self + 0x44 (growing it with 0x08C2ABE4 when full) and makes it the new self + 0x50.
void func_08A8E0E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call(rt, ctx, 0x08B62344u, {0x24u});
    const u32 source = word(rt, self + 0x50u);
    const u32 node = record + 4u;
    put8(rt, record + 0x20u, key);
    const u32 list = self + 0x44u;
    const u32 field_1c = word(rt, source + 0x1Cu);
    const u32 field_18 = word(rt, source + 0x18u);
    put8(rt, record + 0x21u, 0u);
    put(rt, record + 0x1Cu, field_1c);
    put(rt, record + 0x10u, node);
    put(rt, record + 0x18u, field_18);
    put(rt, record + 0x14u, 0u);
    put(rt, record + 4u, 0u);
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, node);
    const u32 end = word(rt, list + 4u);
    const u32 capacity = word(rt, list + 8u);
    put(rt, frame.at(0u), record);
    if (end == capacity) {
        call(rt, ctx, 0x08C2ABE4u, {list, end, frame.at(0u), node, record});
    } else if (end == 0u) {
        put(rt, list + 4u, 4u);
    } else {
        put(rt, end, record);
        put(rt, list + 4u, word(rt, list + 4u) + 4u);
    }
    const u32 last = word(rt, word(rt, list + 4u) - 4u);
    put(rt, self + 0x50u, last);
    give(ctx, last);
}

// Looks up `key` in self's table and applies `value` to the item found: removes-and-notifies the matching entry, or every
// entry when value is the word at 0x08CF6FA0. `quiet` suppresses 0x08A8FA4C; `reference` names the key string unless it
// holds the marker at 0x08CF6FDC.
void func_08A90034(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 quiet = argument(ctx, 1) & 0xFFu;
    const u32 key = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 reference = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 name_slot = frame.at(0u);
    const u32 held_slot = frame.at(4u);
    const u32 item_slot = frame.at(8u);
    const u32 marker = word(rt, 0x08CF6FDCu);
    const u32 chosen = word(rt, reference) != marker ? reference : value;
    call(rt, ctx, 0x08A6972Cu, {name_slot, chosen});
    call(rt, ctx, 0x08A8CE2Cu, {held_slot, self, key});
    const u32 held = word(rt, held_slot);
    if (held == 0u) {
        const u32 settings = word(rt, self + 0x70u);
        if (u8_at(rt, settings + 8u) != 0u) {
            give(ctx, settings);
        } else {
            const u32 text = word(rt, value);
            give(ctx, text);
            if (text != word(rt, 0x08CF6FA0u) && quiet == 0u) call(rt, ctx, 0x08A8FA4Cu, {self, name_slot, 8u});
        }
    } else {
        call_virtual(rt, ctx, held, 0x18u, {item_slot, held});
        const u32 item = word(rt, item_slot);
        if (item != 0u) {
            const u32 all_marker = word(rt, 0x08CF6FA0u);
            if (word(rt, value) != all_marker) {
                const u32 found = call(rt, ctx, 0x08C2B010u, {item + 0x24u, value});
                const u32 current = word(rt, item_slot);
                if (current == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
                if (current + 0x28u == found) {
                    const u32 settings = word(rt, self + 0x70u);
                    give(ctx, settings);
                    if (u8_at(rt, settings + 8u) == 0u && quiet == 0u) call(rt, ctx, 0x08A8FA4Cu, {self, name_slot, 8u});
                } else {
                    const u32 owner = word(rt, self + 0x20u);
                    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
                    call(rt, ctx, 0x08AAE678u, {owner, name_slot, found + 0x14u});
                    if (quiet == 0u) notify_entry_598(rt, ctx, self, found, name_slot);
                }
            } else {
                const u32 end = item + 0x28u;
                for (u32 node = word(rt, item + 0x30u); node != end; node = call(rt, ctx, 0x08B5F100u, {node})) {
                    const u32 owner = word(rt, self + 0x20u);
                    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
                    const u32 node_key = node + 0x10u;
                    call(rt, ctx, 0x08AAE678u, {owner, node_key, node + 0x14u});
                    if (quiet == 0u) notify_entry_598(rt, ctx, self, node, node_key);
                }
            }
        }
        call(rt, ctx, guest::holder_destroy, {item_slot});
    }
    call(rt, ctx, guest::holder_destroy, {held_slot});
    call(rt, ctx, 0x08A69D68u, {name_slot});
}

// Forwards to 0x08A90034 with `quiet` set: (self, key, value, reference) become (self, 1, key, value, reference).
void func_08A9032C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 reference = argument(ctx, 3);
    give(ctx, value);
    tail_call(ctx, 0x08A90034u, {self, 1u, key, value, reference});
}

// Destructor of a container: sets its vtable, releases the members at +0x30, +0x24, +0x18 (word buffers) and +0x14, then
// runs the base destructor 0x08A780B0.
void func_08A90A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CB6C98u);
    give(ctx, 0x08CB6C98u);
    call(rt, ctx, 0x08A90888u, {object});
    call(rt, ctx, guest::holder_destroy, {object + 0x30u});
    drop_word_buffer_598(rt, ctx, object + 0x24u, frame.at(1u));
    drop_word_buffer_598(rt, ctx, object + 0x18u, frame.at(0u));
    const u32 handle = word(rt, object + 0x14u);
    give(ctx, handle);
    if (handle != 0u) call(rt, ctx, guest::object_release_weak, {handle});
    call(rt, ctx, 0x08A780B0u, {object});
}

// Stores the second, fourth, fifth and sixth arguments at +0..+0xC of `self`, clears +0x10 and continues in 0x08A920E0.
void func_08A920FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, argument(ctx, 1));
    put(rt, self + 4u, argument(ctx, 3));
    put(rt, self + 8u, argument(ctx, 4));
    put(rt, self + 0xCu, argument(ctx, 5));
    put(rt, self + 0x10u, 0u);
    tail_call(ctx, 0x08A920E0u, {});
}

// Stores the second, fourth, fifth and sixth arguments at +0..+0xC of `self`, clears +0x10 and continues in 0x08A920E0.
void func_08A92114(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, argument(ctx, 1));
    put(rt, self + 4u, argument(ctx, 3));
    put(rt, self + 8u, argument(ctx, 4));
    put(rt, self + 0xCu, argument(ctx, 5));
    put(rt, self + 0x10u, 0u);
    tail_call(ctx, 0x08A920E0u, {});
}

// Returns the word at +0x30 of the object linked at +0x30 from the one at object + 4.
void func_08A934C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 member;
    {
        GuestFrame frame(ctx, 0x10u);
        member = word(rt, word(rt, object + 4u) + 0x30u);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CB204Cu});
    }
    give(ctx, word(rt, member + 0x30u));
}

// Fills `self` (a string-like object) from the member +0x28 of the object linked through holder; when the result is empty
// (length at data - 0xC is 0), 0x08B8A4C0 assigns the 9 characters at 0x08CB2074. Returns self.
void func_08A93500(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, word(rt, holder + 4u) + 0x30u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB204Cu});
    call(rt, ctx, 0x08B88F44u, {self, object + 0x28u});
    if (word(rt, word(rt, self) - 0xCu) == 0u) call(rt, ctx, 0x08B8A4C0u, {self, 0x08CB2074u, 9u});
    give(ctx, self);
}

} // namespace st_08A8B108
} // namespace gt::game

GT_DECOMP(0x08A8B108u, gt::game::st_08A8B108::func_08A8B108, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C688u, gt::game::st_08A8B108::func_08A8C688, gt::ReturnKind::Word);
GT_DECOMP(0x08A8DB4Cu, gt::game::st_08A8B108::func_08A8DB4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A8DB94u, gt::game::st_08A8B108::func_08A8DB94, gt::ReturnKind::Word);
GT_DECOMP(0x08A8E0E8u, gt::game::st_08A8B108::func_08A8E0E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A90034u, gt::game::st_08A8B108::func_08A90034, gt::ReturnKind::Word);
GT_DECOMP(0x08A9032Cu, gt::game::st_08A8B108::func_08A9032C, gt::ReturnKind::Word);
GT_DECOMP(0x08A90A3Cu, gt::game::st_08A8B108::func_08A90A3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A920FCu, gt::game::st_08A8B108::func_08A920FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A92114u, gt::game::st_08A8B108::func_08A92114, gt::ReturnKind::Word);
GT_DECOMP(0x08A934C4u, gt::game::st_08A8B108::func_08A934C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A93500u, gt::game::st_08A8B108::func_08A93500, gt::ReturnKind::Word);
