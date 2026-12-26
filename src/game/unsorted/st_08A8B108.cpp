// Structured rewrites of functions from 08A8B108 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08A8B108
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A8B108;

// Asks the helper held at *holder (virtual slot 0x58) for an answer, builds a temporary from `other` and that answer with
// 0x08A8B098, copies it into `out` and releases the temporary. Returns out.
GT_FUNCTION(0x08A8B108u, func_08A8B108, Word, (Game &game, u32 out, u32, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 helper = word(game, holder);
    if (helper == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, helper);
    const u32 method = word(game, table + 0x58u);
    low_word_before(game, table);
    const GuestResult both = call_address(game, method, {helper, method});
    const u32 answer = both.v0;
    func_08A8B098(game, frame.at(0u), 0u, answer, both.v1);
    func_08A76ABC(game, out, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

// Follows the link at +0x30 twice from `object` and returns the number of words between the pointers at +0x1C and +0x20.
GT_FUNCTION(0x08A8C688u, func_08A8C688, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 parent = word(game, object + 0x30u);
    if (parent == 0u) gt_core_null_object_check(game);
    const u32 grandparent = word(game, parent + 0x30u);
    if (grandparent == 0u) gt_core_null_object_check(game);
}

// Builds a temporary from `source` (0x08A75BDC), hands it to 0x08A8DAB4(self, temporary, 1) and destroys it.
GT_FUNCTION(0x08A8DB4Cu, func_08A8DB4C, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    func_08A75BDC(game, frame.at(0u), source);
    func_08A8DAB4(game, self, frame.at(0u), 1u);
    func_08A75A88(game, frame.at(0u));
}

// Calls 0x08A8D308(self, base, base + 0x20, third, fourth) and returns self.
GT_FUNCTION(0x08A8DB94u, func_08A8DB94, Void, (Game &game, u32 self, u32 base, u32 third, u32 fourth)) {
    Frame frame(game, 0x10u);
    func_08A8D308(game, self, base, base + 0x20u, third, fourth);
}

// Allocates a 0x24-byte record with key byte `key`, copying two fields from the record at self + 0x50, appends it to the
// pointer list at self + 0x44 (growing it with 0x08C2ABE4 when full) and makes it the new self + 0x50.
GT_FUNCTION(0x08A8E0E8u, func_08A8E0E8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 key = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 record = static_cast<u32>(func_08B62344(game, 0x24u));
    const u32 source = word(game, self + 0x50u);
    const u32 node = record + 4u;
    put8(game, record + 0x20u, key);
    const u32 list = self + 0x44u;
    const u32 field_1c = word(game, source + 0x1Cu);
    const u32 field_18 = word(game, source + 0x18u);
    put8(game, record + 0x21u, 0u);
    put(game, record + 0x1Cu, field_1c);
    put(game, record + 0x10u, node);
    put(game, record + 0x18u, field_18);
    put(game, record + 0x14u, 0u);
    put(game, record + 4u, 0u);
    put(game, record + 8u, 0u);
    put(game, record + 0xCu, node);
    const u32 end = word(game, list + 4u);
    const u32 capacity = word(game, list + 8u);
    put(game, frame.at(0u), record);
    if (end == capacity) {
        func_08C2ABE4(game, list, end, frame.at(0u));
    } else if (end == 0u) {
        put(game, list + 4u, 4u);
    } else {
        put(game, end, record);
        put(game, list + 4u, word(game, list + 4u) + 4u);
    }
    const u32 last = word(game, word(game, list + 4u) - 4u);
    put(game, self + 0x50u, last);
}

// Looks up `key` in self's table and applies `value` to the item found: removes-and-notifies the matching entry, or every
// entry when value is the word at 0x08CF6FA0. `quiet` suppresses 0x08A8FA4C; `reference` names the key string unless it
// holds the marker at 0x08CF6FDC.
GT_FUNCTION(0x08A90034u, func_08A90034, Void, (Game &game, u32 self, u32 a1, u32 key, u32 value, u32 reference)) {
    const u32 quiet = a1 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 name_slot = frame.at(0u);
    const u32 held_slot = frame.at(4u);
    const u32 item_slot = frame.at(8u);
    const u32 marker = word(game, 0x08CF6FDCu);
    const u32 chosen = word(game, reference) != marker ? reference : value;
    func_08A6972C(game, name_slot, chosen);
    func_08A8CE2C(game, held_slot, self, key);
    const u32 held = word(game, held_slot);
    if (held == 0u) {
        const u32 settings = word(game, self + 0x70u);
        if (u8_at(game, settings + 8u) != 0u) {
        } else {
            const u32 text = word(game, value);
            if (text != word(game, 0x08CF6FA0u) && quiet == 0u) func_08A8FA4C(game, self, name_slot, 8u);
        }
    } else {
        call_virtual(game, held, 0x18u, {item_slot, held});
        const u32 item = word(game, item_slot);
        if (item != 0u) {
            const u32 all_marker = word(game, 0x08CF6FA0u);
            if (word(game, value) != all_marker) {
                const u32 found = func_08C2B010(game, item + 0x24u, value);
                const u32 current = word(game, item_slot);
                if (current == 0u) gt_core_null_object_check(game);
                if (current + 0x28u == found) {
                    const u32 settings = word(game, self + 0x70u);
                    if (u8_at(game, settings + 8u) == 0u && quiet == 0u) func_08A8FA4C(game, self, name_slot, 8u);
                } else {
                    const u32 owner = word(game, self + 0x20u);
                    if (owner == 0u) gt_core_null_object_check(game);
                    func_08AAE678(game, owner, name_slot, found + 0x14u);
                    if (quiet == 0u) notify_entry_598(game.rt, game.ctx, self, found, name_slot);
                }
            } else {
                const u32 end = item + 0x28u;
                for (u32 node = word(game, item + 0x30u); node != end; node = func_08B5F100(game, node)) {
                    const u32 owner = word(game, self + 0x20u);
                    if (owner == 0u) gt_core_null_object_check(game);
                    const u32 node_key = node + 0x10u;
                    func_08AAE678(game, owner, node_key, node + 0x14u);
                    if (quiet == 0u) notify_entry_598(game.rt, game.ctx, self, node, node_key);
                }
            }
        }
        gt_core_holder_destroy(game, item_slot);
    }
    gt_core_holder_destroy(game, held_slot);
    func_08A69D68(game, name_slot);
}

// Forwards to 0x08A90034 with `quiet` set: (self, key, value, reference) become (self, 1, key, value, reference).
GT_FUNCTION(0x08A9032Cu, func_08A9032C, Void, (Game &game, u32 self, u32 key, u32 value, u32 reference)) {
    func_08A90034(game, self, 1u, key, value, reference);
}

// Destructor of a container: sets its vtable, releases the members at +0x30, +0x24, +0x18 (word buffers) and +0x14, then
// runs the base destructor 0x08A780B0.
GT_FUNCTION(0x08A90A3Cu, func_08A90A3C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CB6C98u);
    func_08A90888(game, object);
    gt_core_holder_destroy(game, object + 0x30u);
    drop_word_buffer_598(game.rt, game.ctx, object + 0x24u, frame.at(1u));
    drop_word_buffer_598(game.rt, game.ctx, object + 0x18u, frame.at(0u));
    const u32 handle = word(game, object + 0x14u);
    if (handle != 0u) gt_core_object_release_weak(game, handle);
    return func_08A780B0(game, object);
}

// Stores the second, fourth, fifth and sixth arguments at +0..+0xC of `self`, clears +0x10 and continues in 0x08A920E0.
GT_FUNCTION(0x08A920FCu, func_08A920FC, Word, (Game &game, u32 self, u32 a1, u32, u32 a3, u32 a4, u32 a5)) {
    put(game, self, a1);
    put(game, self + 4u, a3);
    put(game, self + 8u, a4);
    put(game, self + 0xCu, a5);
    put(game, self + 0x10u, 0u);
    return func_08A920E0(game, self);
}

// Stores the second, fourth, fifth and sixth arguments at +0..+0xC of `self`, clears +0x10 and continues in 0x08A920E0.
GT_FUNCTION(0x08A92114u, func_08A92114, Word, (Game &game, u32 self, u32 a1, u32, u32 a3, u32 a4, u32 a5)) {
    put(game, self, a1);
    put(game, self + 4u, a3);
    put(game, self + 8u, a4);
    put(game, self + 0xCu, a5);
    put(game, self + 0x10u, 0u);
    return func_08A920E0(game, self);
}

// Returns the word at +0x30 of the object linked at +0x30 from the one at object + 4.
GT_FUNCTION(0x08A934C4u, func_08A934C4, Word, (Game &game, u32 object)) {
    u32 member;
    {
        Frame frame(game, 0x10u);
        member = word(game, word(game, object + 4u) + 0x30u);
        if (member == 0u) gt_core_null_object_check(game);
    }
    return word(game, member + 0x30u);
}

// Fills `self` (a string-like object) from the member +0x28 of the object linked through holder; when the result is empty
// (length at data - 0xC is 0), 0x08B8A4C0 assigns the 9 characters at 0x08CB2074. Returns self.
GT_FUNCTION(0x08A93500u, func_08A93500, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, word(game, holder + 4u) + 0x30u);
    if (object == 0u) gt_core_null_object_check(game);
    func_08B88F44(game, self, object + 0x28u);
    if (word(game, word(game, self) - 0xCu) == 0u) func_08B8A4C0(game, self, 0x08CB2074u, 9u);
}

} // namespace gt::game
