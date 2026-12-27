// Structured rewrites of functions from 08A781D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Wraps the object at `source` (asserted non-null): formats it via virtual +0x5C into a frame string, builds a 0x18-byte
// block (0x08A5BC20) with vtable 0x08CB6B88 and +0x14 built from that string (0x08A6972C), wraps the block at frame+8
// (0x08A76AB4), assigns it into `owner` (0x08A5BAD8) unless it is the wrapper, then releases both.
GT_FUNCTION(0x08A79354u, Object_toSymbol, Void, (Game &game, u32 owner, Ptr<Object_08A79354_1> source)) {
    Frame frame(game, 0x30u);
    const u32 out = frame.at(4u);
    const u32 wrapper = frame.at(8u);
    const Ptr<Object_08A79354_object> object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A79354_table> table = object->f0;
    const u32 method = table->f5C;
    call_pointer(game, method, {out, object});
    const Ptr<Object_08A695FC> block = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(block));
    block->f0 = 0x08CB6B88u;
    func_08A6972C(game, address_of(block->f14), out);
    put(game, frame.at(0u), block);
    func_08A76AB4(game, wrapper, frame.at(0u));
    if (owner != wrapper) gt_core_holder_reset(game, owner, word(game, wrapper));
    gt_core_holder_destroy(game, wrapper);
    func_08A69D68(game, out);
}

// Builds a text in the frame slot out (0x08A5D438), fills a second holder (0x08A7D710), releases it, calls the object's
// virtual +0x118(self, out, arg2), releases out and returns whether out's word was non-zero.
GT_FUNCTION(0x08A7DC44u, func_08A7DC44, Word, (Game &game, Ptr<Object_08808D54> self, u32 first, u32 second)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0u);
    const u32 out = frame.at(4u);
    func_08A5D438(game, out);
    func_08A7D710(game, holder, self, out, first);
    gt_core_holder_destroy(game, holder);
    call_virtual(game, self, 0x118u, {self, out, second});
    const u32 flag = word(game, frame.at(4u));
    gt_core_holder_destroy(game, out);
    return flag != 0u ? 1u : 0u;
}

// Under the global lock 0x08CFF450: looks up `key` in self's table at +0x20 (0x08BFE7D0). When the entry is the end
// marker (self+0x24) or its word +0x10 differs from key's word, builds a temporary pair (0x08A6972C/0x08A5D424) and inserts
// it (0x08BFEBAC), then releases it. Ends with 0x08AAD93C(0x08CF705C, self, key, extra) and unlocks.
GT_FUNCTION(0x08A7E360u, func_08A7E360, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08808608> key, u32 extra)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089BA6E8_2> table = self + 0x20u;
    gt_libc_page_heap_heap_lock(game, 0x08CFF450u);
    const Ptr<Object_08A7E360_item> item = func_08BFE7D0(game, table, key);
    if (item == self + 0x24u || item->f10 != key->f0[0u]) {
        func_08A6972C(game, frame.at(0u), key);
        func_08A5D424(game, frame.at(4u), extra);
        func_08BFEBAC(game, table, pointer_cast<Object_08B5F174>(item), frame.at(0u));
        gt_core_holder_destroy(game, frame.at(4u));
        func_08A69D68(game, frame.at(0u));
    }
    func_08AAD93C(game, 0x08CF705Cu, self, pointer_cast<Object_08A6A23C_1>(key), extra);
    gt_libc_page_heap_heap_unlock(game, 0x08CFF450u);
}

// Under the global lock 0x08CFF450: looks up `key` in self's table at +0x20; on a hit with equal key word, refreshes the
// payload at entry+0x14 with `value`'s word (0x08A5BAD8) unless it is that payload; otherwise inserts a new entry built
// from the frame temporaries (0x08A6972C/0x08A5D424/0x08BFEBAC) and releases them. Ends with 0x08AAD93C and unlock.
GT_FUNCTION(0x08A7E6E0u, func_08A7E6E0, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08808608> key, Ptr<Object_08A7E6E0_2> value)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_089BA6E8_2> table = self + 0x20u;
    gt_libc_page_heap_heap_lock(game, 0x08CFF450u);
    const Ptr<Object_08A7E6E0_found> found = func_08BFE7D0(game, table, key);
    if (found != self + 0x24u && found->f10 == key->f0[0u]) {
        const u32 payload = found + 0x14u;
        if (value != payload) gt_core_holder_reset(game, payload, value->f0);
    } else {
        func_08A6972C(game, frame.at(0u), key);
        func_08A5D424(game, frame.at(4u), value);
        func_08BFEBAC(game, table, pointer_cast<Object_08B5F174>(found), frame.at(0u));
        gt_core_holder_destroy(game, frame.at(4u));
        func_08A69D68(game, frame.at(0u));
    }
    func_08AAD93C(game, 0x08CF705Cu, self, pointer_cast<Object_08A6A23C_1>(key), pointer_cast<Object_08AAD93C_3>(value));
    gt_libc_page_heap_heap_unlock(game, 0x08CFF450u);
}

// Builds a 0xC-byte node: vtable 0x08CD1F30, initialises node+4 (0x08A76AA0), stamps vtable 0x08CD4168, creates its
// member at node+8 (0x08A62AB8, asserted non-null), fills it (0x08A641F4(member, holder, second, third)), registers the node
// with `object` (0x08A851CC), releases the holder and returns `object`.
GT_FUNCTION(0x08A80840u, func_08A80840, Word, (Game &game, Ptr<Object_08A80468> object, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    put(game, frame.at(0u), first);
    func_08A76AAC(game, holder, frame.at(0u));
    const Ptr<Object_08C2822C> node = static_cast<u32>(func_08B62344(game, 0xCu));
    node->f0 = 0x08CD1F30u;
    func_08A76AA0(game, node + 4u);
    node->f0 = 0x08CD4168u;
    func_08A62AB8(game, node + 8u);
    const Ptr<Object_08A61584> member = node->f4.f0[1u];
    if (member == 0u) gt_core_null_object_check(game);
    func_08A641F4(game, member, holder, second, third);
    func_08A851CC(game, pointer_cast<Object_08808608>(object), node);
    gt_core_holder_destroy(game, holder);
    return object;
}

// Replaces self's vtable with 0x08CB8798, destroys self+0x30 and self+0x2C (0x08A5B9EC), clears the list at self+0x14
// (0x08C28648(list, word(list+8))) and tail-calls 0x08A780B0(self).
GT_FUNCTION(0x08A81288u, func_08A81288, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CB8798u;
        gt_core_holder_destroy(game, self + 0x30u);
        gt_core_holder_destroy(game, self + 0x2Cu);
        const Ptr<Object_08C28648> list = address_of(self->f14);
        func_08C28648(game, list, list->f4.f4);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// Gives `self` the text held at `holder`, assigning it from `source` first: source+0x28 clear assigns it to source+0x30
// (0x08A5BAD8 unless already there); otherwise source+0x30's object is asked virtual +0x24 and 0x08A76F20(text, answer)
// decides whether the text is taken as it is or whether the object's virtual +0x68(sp, object, holder) produces a new
// holder for it. A non-empty holder is assigned to self (0x08A76ABC); an empty one gets 0x08A76AA0(self). Returns self.
GT_FUNCTION(0x08A818A0u, func_08A818A0, Void, (Game &game, u32 self, Ptr<Object_08A80F84> source, Ptr<Object_08808608> holder)) {
    Frame frame(game, 0x30u);
    const u32 local = frame.at(0u);
    const Ptr<Object_08A8220C> text = holder->f0[0u];
    if (text == 0u) {
        func_08A76AA0(game, self);
        return;
    }
    if (source->f14.f4.f10.f0[0u] == 0u) {
        const Ptr<Object_08808608> slot = source + 0x30u;
        if (holder != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), text);
        func_08A76ABC(game, self, holder);
        return;
    }
    const Ptr<Object_08A818A0_next> object = source->f14.f4.f10.f8;
    if (object == 0u) {
        func_08A76AA0(game, self);
        return;
    }
    const Ptr<Object_08A818A0_next_table> table = object->f0;
    const u32 method = table->f24;
    const u32 answer = call_pointer(game, method, {object}).v0;
    if (gt_game_isInstanceOf(game, text, answer) != 0u) {
        func_08A76ABC(game, self, holder);
        return;
    }
    const Ptr<Object_08A818A0_next> next = source->f14.f4.f10.f8;
    if (next == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A818A0_next_table> next_table = next->f0;
    const u32 write = next_table->f68;
    call_address(game, write, {local, next, holder});
    if (word(game, local) != 0u) {
        func_08A76ABC(game, self, local);
        gt_core_holder_destroy(game, local);
    } else {
        gt_core_holder_destroy(game, local);
        func_08A76AA0(game, self);
    }
}

// Calls 0x08A818A0(holder, self, arg1) into a frame holder; when the holder is non-empty, asks 0x08C29370(self+0x14,
// holder) for a pointer and returns whether it differs from self+0x18 (0 when the holder is empty). Releases the holder.
GT_FUNCTION(0x08A81BF4u, func_08A81BF4, Word, (Game &game, Ptr<Object_08A80F84> self, u32 arg1)) {
    Frame frame(game, 0x20u);
    func_08A818A0(game, frame.at(0u), self, arg1);
    u32 result = 0u;
    if (word(game, frame.at(0u)) != 0u) {
        const u32 found = func_08C29370(game, address_of(self->f14), frame.at(0u));
        result = found != self + 0x18u ? 1u : 0u;
    }
    gt_core_holder_destroy(game, frame.at(0u));
    return result;
}

} // namespace gt::game
