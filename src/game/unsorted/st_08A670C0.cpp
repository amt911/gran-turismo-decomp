// Structured rewrites of functions from 08A670C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A670C0 {

using namespace gt::game::structured;

// (self, -, source): when word(source) is zero, resets the slot self+0x14 with 0 unless source is that slot. Otherwise,
// if the child at self+0x14 exists and its virtual +0x28 is non-zero, tail-calls the child's virtual +0x64(child, source);
// else resets the slot with word(source) unless source is that slot.
void func_08A74758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 slot = self + 0x14u;
    u32 target = guest::holder_reset;
    u32 receiver = slot;
    u32 operand = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 value = word(rt, source);
        give(ctx, value);
        if (value != 0u) {
            const u32 child = word(rt, slot);
            if (child != 0u && call_virtual(rt, ctx, child, 0x28u, {child}) != 0u) {
                receiver = word(rt, slot);
                if (receiver == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0C20u});
                const u32 table = word(rt, receiver);
                give(ctx, table);
                target = word(rt, table + 0x64u);
                operand = source;
            } else {
                if (source == slot) return;
                operand = word(rt, source);
            }
        } else if (source == slot) {
            return;
        }
    }
    tail_call(ctx, target, {receiver, operand});
}

} // namespace st_08A670C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A670C0;

// Constructor: stores byte 0x26 at self+4 (clearing the other three bytes), sets vtable 0x08CD2E80, builds self+8 and clears self+0x14.
GT_FUNCTION(0x08A670C0u, func_08A670C0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    put8(game, self + 4u, 0x26u);
    const u32 flags = word(game, self + 4u);
    put(game, self, 0x08CD2E80u);
    put(game, self + 4u, flags & 0xFFu);
    func_08A75D04(game, self + 8u, a1);
    put(game, self + 0x14u, 0u);
}

// Initialises the object (argument 0): formats a text (0x08CB0A24) into the frame slot, passes it to virtual +0x108,
// releases the text, replaces the handle at +0x38 and registers five name/handler pairs and the four-argument pair 0x08CB0A58.
GT_FUNCTION(0x08A71844u, func_08A71844, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, text, 0x08CB0A24u, frame.at(1u));
    call_pointer(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, header);
    }
    const u32 handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    func_08B87108(game, object, 0x08CB0A34u, 0x08A71370u);
    func_08B87108(game, object, 0x08CB0A3Cu, 0x08A70F80u);
    func_08B87108(game, object, 0x08CB0A44u, 0x08A7150Cu);
    func_08B87108(game, object, 0x08CB0A48u, 0x08A70FD4u);
    func_08B87108(game, object, 0x08CB0A50u, 0x08A71594u);
    return func_08B878E8(game, object, 0x08CB0A58u, 0x08A71294u, 0x08A71294u);
}

// Constructor: formats 0x08CB0AC8 into the buffer at frame+4, calls the object's virtual +0x108 (object, text),
// sets the +0x38 handle from 0x08A76A94 and registers four name/handler pairs and 0x08B8D51C(object, 0x08CB0AF0, 0x08A724B4, 0).
GT_FUNCTION(0x08A72364u, func_08A72364, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, text, 0x08CB0AC8u, frame.at(1u));
    call_pointer(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, header);
    }
    const u32 handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    func_08B87108(game, object, 0x08CB0AD0u, 0x08A71F70u);
    func_08B87108(game, object, 0x08CB0AD8u, 0x08A7210Cu);
    func_08B87108(game, object, 0x08CB0AE0u, 0x08A71EC8u);
    func_08B87108(game, object, 0x08CB0AE8u, 0x08A71F1Cu);
    return func_08B8D51C(game, object, 0x08CB0AF0u, 0x08A724B4u, 0u);
}

// Copies the tree at `src` into `dst`: releases dst's old +0x10 block, copies the +0xC field, and when src has a +0x10
// block builds a new 0x240-byte one for dst, copies the root chain (0x08C2605C) and sets its leftmost/rightmost links.
// Returns dst.
GT_FUNCTION(0x08A781D4u, func_08A781D4, Void, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x10u);
    if (dst == src) {
        return;
    }
    func_08A5B8B0(game, dst);
    const u32 field_c = word(game, src + 0xCu);
    const u32 old = word(game, dst + 0x10u);
    put(game, dst + 0xCu, field_c);
    if (old != 0u) {
        func_08C25BFC(game, old, word(game, old + 8u));
        func_08A5BC54(game, old);
    }
    if (word(game, src + 0x10u) == 0u) {
        put(game, dst + 0x10u, 0u);
        return;
    }
    const u32 node = func_08A5BC20(game, 0x240u, 4u);
    const u32 src_block = word(game, src + 0x10u);
    const u32 links = node + 4u;
    put(game, node + 8u, 0u);
    const u32 subtree = word(game, src_block + 8u);
    put(game, node + 0x14u, 0u);
    put(game, node + 4u, 0u);
    put(game, node + 0xCu, links);
    put(game, node + 0x10u, links);
    if (subtree != 0u) {
        const u32 copy = func_08C2605C(game, node, subtree, links);
        put(game, node + 8u, copy);
        u32 left = copy;
        for (u32 next = word(game, left + 8u); next != 0u; next = word(game, left + 8u)) left = next;
        put(game, node + 0xCu, left);
        u32 right = word(game, node + 8u);
        for (u32 next = word(game, right + 0xCu); next != 0u; next = word(game, right + 0xCu)) right = next;
        put(game, node + 0x10u, right);
        put(game, node + 0x14u, word(game, src_block + 0x14u));
    }
    put(game, dst + 0x10u, node);
}

// Calls the virtual +0x40 of the helper at *helper_slot (asserted non-null), passes both result words of it to
// 0x08A83160(&temp, helper_slot, low, high), stores the temp into `self` unless it is the temp, then destroys it.
// Arguments: self, helper_slot.
GT_FUNCTION(0x08A78F54u, Object_toLong, Word, (Game &game, u32 self, u32 helper_slot)) {
    Frame frame(game, 0x20u);
    const u32 helper = word(game, helper_slot);
    if (helper == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, helper, 0x40u, {helper});
    const u32 answer = both.v0;
    func_08A83160(game, frame.at(0u), helper_slot, answer, both.v1);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x08A74758u, gt::game::st_08A670C0::func_08A74758, gt::ReturnKind::Word);
