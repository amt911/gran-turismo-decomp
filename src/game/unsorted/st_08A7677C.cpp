// Structured rewrites of functions from 08A7677C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7677C {

using namespace gt::game::structured;

// (self, arg): when the object at self + 8 exists, tail-calls its virtual +0x108(owner, arg, strlen(arg)).
// Without one it returns with the registers unchanged.
void func_08A7677C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 8u);
    if (owner == 0u) return;
    const u32 length = call(rt, ctx, guest::strlen, {arg});
    tail_call(ctx, word(rt, word(rt, owner) + 0x108u), {owner, arg, length});
}

// Copies the tree/list at `src` into `dst`: releases dst's old +0x10 block, copies the +0xC field, and when src has a +0x10
// node builds a new 0x240-byte block for dst whose +8 chain (0x08C2605C) gets its leftmost/rightmost links rebuilt.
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
    put(rt, dst + 0xCu, word(rt, src + 0xCu));
    const u32 old = word(rt, dst + 0x10u);
    if (old != 0u) {
        call(rt, ctx, 0x08C25BFCu, {old, word(rt, old + 8u)});
        call(rt, ctx, 0x08A5BC54u, {old, 0x240u, 4u});
    }
    const u32 src_root = word(rt, src + 0x10u);
    if (src_root == 0u) {
        put(rt, dst + 0x10u, 0u);
        give(ctx, dst);
        return;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
    const u32 links = node + 4u;
    put(rt, node + 8u, 0u);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 0xCu, links);
    put(rt, node + 0x10u, links);
    const u32 subtree = word(rt, src_root + 8u);
    if (subtree != 0u) {
        const u32 copy = call(rt, ctx, 0x08C2605Cu, {node, subtree, links});
        put(rt, node + 8u, copy);
        u32 left = copy;
        while (word(rt, left + 8u) != 0u) left = word(rt, left + 8u);
        put(rt, node + 0xCu, left);
        u32 right = copy;
        while (word(rt, right + 0xCu) != 0u) right = word(rt, right + 0xCu);
        put(rt, node + 0x10u, right);
        put(rt, node + 0x14u, word(rt, src_root + 0x14u));
    }
    put(rt, dst + 0x10u, node);
    give(ctx, dst);
}

// Copies the element array of `holder`'s object (virtual +0x7C count, +0x84 get) into a fresh array and passes it to
// `table`'s object virtual +0xCC(owner, count, begin) after a 0x08B856B0 pass; frees the array. Mode 0 (or a count of 0)
// only calls +0xCC(owner, 0, 0); any other mode returns 1.
void func_08A7951C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 array = frame.at(4u);
    const u32 spare = frame.at(8u);
    if (mode == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 count = call_virtual(rt, ctx, source, 0x7Cu, {source});
    if (count == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    const u32 bytes = count << 2;
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 base = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, frame.at(0x14u), base + bytes);
    put(rt, frame.at(0xCu), base);
    put(rt, frame.at(0x10u), base);
    call(rt, ctx, 0x08A76AA0u, {array});
    call(rt, ctx, 0x08B85AF4u, {base, count, array, frame.at(1u)});
    call(rt, ctx, 0x08A5B9ECu, {array});
    const u32 begin = word(rt, frame.at(0xCu));
    put(rt, frame.at(0x10u), begin + bytes);
    for (u32 index = 0u; index != count; ++index) {
        const u32 element = begin + index * 4u;
        u32 current = word(rt, holder);
        if (current == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            current = word(rt, holder);
        }
        call_virtual(rt, ctx, current, 0x84u, {spare, current, index});
        if (element != spare) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, spare)});
        call(rt, ctx, 0x08A5B9ECu, {spare});
    }
    u32 target = word(rt, table);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    call_virtual(rt, ctx, target, 0xCCu, {target, owner, count, begin});
    call(rt, ctx, 0x08B856B0u, {word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)), frame.at(0u)});
    const u32 start = word(rt, frame.at(0xCu));
    const s32 elements = signed_of(word(rt, frame.at(0x14u)) - start) >> 2;
    if (start == 0u) return;
    call(rt, ctx, 0x08A5BC54u, {start, static_cast<u32>(elements) << 2, 4u});
}

// Initialises `object`: formats a text (0x08B85EB8) into the frame, calls the object's virtual +0x108(object, text), drops
// the text (release string 0x08D74FD0 skipped), creates a handle (0x08A76A94), retains it, releases the old +0x38 and stores
// it, registers a handler (0x08B878E8) and two 8-byte pairs from 0x08C8F1B8 / 0x08C8F1B0 via 0x08C28510.
void func_08A80D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB1574u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB1584u, 0x08A80BECu, 0x08A80BECu});
    const u32 pair_hi = word(rt, 0x08C8F1B8u + 4u);
    const u32 pair_lo = word(rt, 0x08C8F1B8u);
    put(rt, frame.at(0x10u), pair_lo);
    put(rt, frame.at(0x14u), pair_hi);
    call(rt, ctx, 0x08C28510u, {object, 0x08CF6FC0u, frame.at(0x10u)});
    const u32 second_hi = word(rt, 0x08C8F1B0u + 4u);
    const u32 second_lo = word(rt, 0x08C8F1B0u);
    put(rt, frame.at(8u), second_lo);
    put(rt, frame.at(0xCu), second_hi);
    call(rt, ctx, 0x08C28510u, {object, 0x08CF6F9Cu, frame.at(8u)});
}

// With a2 == 1: 0x08A82F70 fills the frame slot with a handle; the object *a3 gets its vtable +0x40 method called and
// 0x08A82C24(handle, -, result, vtable) follows; the slot is released. Otherwise v0 = 1.
void func_08A82FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A82F70u, {scratch});
        const u32 handle = word(rt, scratch);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB16C0u});
        const u32 inner = word(rt, cell);
        if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
        const u32 vtable = word(rt, inner);
        const u32 result = call(rt, ctx, word(rt, vtable + 0x40u), {inner});
        call(rt, ctx, 0x08A82C24u, {handle, 0u, result, vtable});
        call(rt, ctx, guest::holder_destroy, {scratch});
    }
}

// Builds a node at frame+4 through 0x08B85EB8, runs the virtual +0x108(self, frame+4), releases the node (0x08B60804
// and maybe 0x08B8542C) unless it is the empty marker, calls 0x08A719AC, keeps the result in self+0x38 after
// 0x08A5BA08 on it and 0x08A5B930 on the old one, then registers two callbacks (0x08B8850C, 0x08B87108).
void func_08A8964C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 node = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {node, 0x08CB1A40u, frame.at(0x1Cu)});
    call_virtual(rt, ctx, self, 0x108u, {self, node});
    const u32 head = word(rt, node);
    const u32 base = head - 0xCu;
    if (base != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {base, frame.at(0u)});
    }
    const u32 result = call(rt, ctx, 0x08A719ACu);
    if (result != 0u) call(rt, ctx, guest::object_retain_weak, {result});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, result);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A89528u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB1A4Cu, 0x08A89750u});
}

} // namespace st_08A7677C
} // namespace gt::game

GT_DECOMP(0x08A7677Cu, gt::game::st_08A7677C::func_08A7677C, gt::ReturnKind::Word);
GT_DECOMP(0x08A781D4u, gt::game::st_08A7677C::func_08A781D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A7951Cu, gt::game::st_08A7677C::func_08A7951C, gt::ReturnKind::Word);
GT_DECOMP(0x08A80D88u, gt::game::st_08A7677C::func_08A80D88, gt::ReturnKind::Word);
GT_DECOMP(0x08A82FB0u, gt::game::st_08A7677C::func_08A82FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A8964Cu, gt::game::st_08A7677C::func_08A8964C, gt::ReturnKind::Word);
