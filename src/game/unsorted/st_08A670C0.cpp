// Structured rewrites of functions from 08A670C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A670C0 {

using namespace gt::game::structured;

// Constructor: stores byte 0x26 at self+4 (clearing the other three bytes), sets vtable 0x08CD2E80, builds self+8 and clears self+0x14.
void func_08A670C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, self + 4u, 0x26u);
    const u32 flags = word(rt, self + 4u);
    put(rt, self, 0x08CD2E80u);
    give(ctx, 0x08CD2E80u);
    put(rt, self + 4u, flags & 0xFFu);
    call(rt, ctx, 0x08A75D04u, {self + 8u});
    put(rt, self + 0x14u, 0u);
}

// Initialises the object (argument 0): formats a text (0x08CB0A24) into the frame slot, passes it to virtual +0x108,
// releases the text, replaces the handle at +0x38 and registers five name/handler pairs and the four-argument pair 0x08CB0A58.
void func_08A71844(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB0A24u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A34u, 0x08A71370u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A3Cu, 0x08A70F80u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A44u, 0x08A7150Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A48u, 0x08A70FD4u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A50u, 0x08A71594u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB0A58u, 0x08A71294u, 0x08A71294u});
}

// Constructor: formats 0x08CB0AC8 into the buffer at frame+4, calls the object's virtual +0x108 (object, text),
// sets the +0x38 handle from 0x08A76A94 and registers four name/handler pairs and 0x08B8D51C(object, 0x08CB0AF0, 0x08A724B4, 0).
void func_08A72364(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB0AC8u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AD0u, 0x08A71F70u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AD8u, 0x08A7210Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AE0u, 0x08A71EC8u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AE8u, 0x08A71F1Cu});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB0AF0u, 0x08A724B4u, 0u});
}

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

// Copies the tree at `src` into `dst`: releases dst's old +0x10 block, copies the +0xC field, and when src has a +0x10
// block builds a new 0x240-byte one for dst, copies the root chain (0x08C2605C) and sets its leftmost/rightmost links.
// Returns dst.
void func_08A781D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (dst == src) {
        give(ctx, dst);
        return;
    }
    call(rt, ctx, 0x08A5B8B0u, {dst});
    const u32 field_c = word(rt, src + 0xCu);
    const u32 old = word(rt, dst + 0x10u);
    put(rt, dst + 0xCu, field_c);
    if (old != 0u) {
        call(rt, ctx, 0x08C25BFCu, {old, word(rt, old + 8u)});
        call(rt, ctx, 0x08A5BC54u, {old, 0x240u, 4u});
    }
    if (word(rt, src + 0x10u) == 0u) {
        put(rt, dst + 0x10u, 0u);
        give(ctx, dst);
        return;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
    const u32 src_block = word(rt, src + 0x10u);
    const u32 links = node + 4u;
    put(rt, node + 8u, 0u);
    const u32 subtree = word(rt, src_block + 8u);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 0xCu, links);
    put(rt, node + 0x10u, links);
    if (subtree != 0u) {
        const u32 copy = call(rt, ctx, 0x08C2605Cu, {node, subtree, links});
        put(rt, node + 8u, copy);
        u32 left = copy;
        for (u32 next = word(rt, left + 8u); next != 0u; next = word(rt, left + 8u)) left = next;
        put(rt, node + 0xCu, left);
        u32 right = word(rt, node + 8u);
        for (u32 next = word(rt, right + 0xCu); next != 0u; next = word(rt, right + 0xCu)) right = next;
        put(rt, node + 0x10u, right);
        put(rt, node + 0x14u, word(rt, src_block + 0x14u));
    }
    put(rt, dst + 0x10u, node);
    give(ctx, dst);
}

// Calls the virtual +0x40 of the helper at *helper_slot (asserted non-null), passes both result words of it to
// 0x08A83160(&temp, helper_slot, low, high), stores the temp into `self` unless it is the temp, then destroys it.
// Arguments: self, helper_slot.
void func_08A78F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 helper_slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 helper = word(rt, helper_slot);
    if (helper == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    const u32 answer = call_virtual(rt, ctx, helper, 0x40u, {helper});
    call(rt, ctx, 0x08A83160u, {frame.at(0u), helper_slot, answer, given_high(ctx)});
    if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A670C0
} // namespace gt::game

GT_DECOMP(0x08A670C0u, gt::game::st_08A670C0::func_08A670C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A71844u, gt::game::st_08A670C0::func_08A71844, gt::ReturnKind::Word);
GT_DECOMP(0x08A72364u, gt::game::st_08A670C0::func_08A72364, gt::ReturnKind::Word);
GT_DECOMP(0x08A74758u, gt::game::st_08A670C0::func_08A74758, gt::ReturnKind::Word);
GT_DECOMP(0x08A781D4u, gt::game::st_08A670C0::func_08A781D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A78F54u, gt::game::st_08A670C0::func_08A78F54, gt::ReturnKind::Word);
