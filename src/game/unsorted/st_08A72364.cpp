// Structured rewrites of functions from 08A72364 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A72364 {

using namespace gt::game::structured;

// Constructor: formats 0x08CB0AC8 into the buffer at frame+4, calls the object's virtual +0x108 (object, text),
// sets the +0x38 handle from 0x08A76A94 and registers four name/handler pairs and 0x08B8D51C(object, 0x08CB0AF0, 0x08A724B4, 0).
void func_08A72364(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB0AC8u, frame.at(1u)});
    call_virtual(rt, ctx, object, 0x108u, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, header);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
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
    const u32 value = word(rt, source);
    give(ctx, value);
    if (value != 0u) {
        const u32 child = word(rt, slot);
        if (child != 0u && call_virtual(rt, ctx, child, 0x28u, {child}) != 0u) {
            const u32 object = word(rt, slot);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0C20u});
            const u32 table = word(rt, object);
            give(ctx, table);
            const u32 target = word(rt, table + 0x64u);
            tail_call(ctx, target, {object, source});
            return;
        }
        if (source != slot) tail_call(ctx, guest::holder_reset, {slot, word(rt, source)});
        return;
    }
    if (source != slot) tail_call(ctx, guest::holder_reset, {slot, 0u});
}

// Fills a result (a0, a1, output at a2) with 0x08A77148 into sp+4; when it holds an object, 0x08A76AAC copies it to sp+8,
// its virtual slot 0x20 is called with (a2, sp+8), and both temporaries are destroyed. Returns 1 when the body ran, else 0.
void func_08A772E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A5D438u, {first});
    call(rt, ctx, 0x08A77148u, {self, first, input});
    u32 result = 0u;
    if (word(rt, first) != 0u) {
        put(rt, frame.at(0u), self);
        call(rt, ctx, 0x08A76AACu, {second, frame.at(0u)});
        const u32 object = word(rt, first);
        result = 1u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E6Cu});
        call_virtual(rt, ctx, object, 0x20u, {object, second, output});
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {first});
    give(ctx, result);
}

// Like 0x08A772E4 but the output is a1 and the object's virtual slot 0x1C is called with (a1, sp+8).
void func_08A776F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A5D438u, {first});
    call(rt, ctx, 0x08A77148u, {self, first, input});
    u32 result = 0u;
    if (word(rt, first) != 0u) {
        put(rt, frame.at(0u), self);
        call(rt, ctx, 0x08A76AACu, {second, frame.at(0u)});
        const u32 object = word(rt, first);
        result = 1u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E6Cu});
        call_virtual(rt, ctx, object, 0x1Cu, {object, output, second});
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {first});
    give(ctx, result);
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

// Calls the virtual +0x40 of the helper at *helper_slot (asserted non-null), passes the answer with the helper's vtable
// to 0x08A83160(&temp, helper_slot, answer, table), stores the temp into `self` unless it is the temp, then destroys it.
// Arguments: self, helper_slot.
void func_08A78F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 helper_slot = argument(ctx, 1);
    const u32 helper = word(rt, helper_slot);
    GuestFrame frame(ctx, 0x20u);
    if (helper == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    const u32 table = word(rt, helper);
    const u32 answer = call_pointer(rt, ctx, word(rt, table + 0x40u), {helper});
    call(rt, ctx, 0x08A83160u, {frame.at(0u), helper_slot, answer, table});
    if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A72364
} // namespace gt::game

GT_DECOMP(0x08A72364u, gt::game::st_08A72364::func_08A72364, gt::ReturnKind::Word);
GT_DECOMP(0x08A74758u, gt::game::st_08A72364::func_08A74758, gt::ReturnKind::Word);
GT_DECOMP(0x08A772E4u, gt::game::st_08A72364::func_08A772E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A776F8u, gt::game::st_08A72364::func_08A776F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A781D4u, gt::game::st_08A72364::func_08A781D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A78F54u, gt::game::st_08A72364::func_08A78F54, gt::ReturnKind::Word);
