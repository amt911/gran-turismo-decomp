// Functions from 089C8000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x089C83A4(self): destroys the node at self + 0x2C (func_08C00FEC(node + 0x18, node->+0x20), func_08C012FC(node,
// node->+8), func_08B64654(node)), then when the list sentinel self + 0x30 is not empty takes its next node
// (self->+0x34), stores that node's +8 at self + 0x2C, runs func_08B5C094(node) and tail jumps to the free of the node
// (0xC bytes, alignment 4). The empty case stores 0 at self + 0x2C and answers v0 = self + 0x30.
GT_FUNCTION(0x089C83A4u, func_089C83A4, Void, (Game &game, u32 self)) {
    u32 next = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 node = word(game, self + 0x2Cu);
        if (node != 0u) {
            func_08C00FEC(game, node + 0x18u, word(game, node + 0x20u));
            func_08C012FC(game, node, word(game, node + 8u));
            func_08B64654(game, node);
        }
        const u32 sentinel = word(game, self + 0x30u);
        if (sentinel == self + 0x30u) {
            put(game, self + 0x2Cu, 0u);
            return;
        }
        next = word(game, self + 0x34u);
        put(game, self + 0x2Cu, word(game, next + 8u));  // the delay slot of the call
        func_08B5C094(game, next);
    }
    func_08A5BC54(game, next);
}

// func_089C87A8(this, owner, key) -> this: the vtable, then func_08B855E0(this, entry + 0x14) for the entry
// func_08C0080C(owner's +0x2C + 0x18, &key) finds (unless it is the end, +0x2C + 0x1C).
GT_FUNCTION(0x089C87A8u, func_089C87A8, Void, (Game &game, u32 self, u32 owner, u32 a2)) {
    put(game, self, 0x08D74FDCu);
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a2);
    const u32 entry = func_08C0080C(game, word(game, owner + 0x2Cu) + 0x18u, frame.at(0u));
    if (entry != word(game, owner + 0x2Cu) + 0x1Cu) (void)func_08B855E0(game, self, entry + 0x14u);
}

// Builds a string from the name 0x08CA6654, passes the argument to the object it names and hands the result to a0 (returned).
GT_FUNCTION(0x089C8A00u, func_089C8A00, Word, (Game &game, u32 out, u32 context, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 name = frame.at(4u);
    const u32 holder = frame.at(8u);
    func_08B85EB8(game, name, 0x08CA6654u, frame.at(1u));
    func_089C7234(game, holder, context, name);
    const u32 data = word(game, name);
    const u32 string = data - 0xCu;
    if (string != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, string);
    }
    u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x108u), {object, value});
    object = word(game, context + 0x3Cu);
    if (object == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, object, holder);
    func_089B3840(game, out, holder);
    gt_core_holder_destroy(game, holder);
    return out;
}

// 0x089C946C (a0 = object): the ring at +0x48 (its sentinel at +0x4C) is emptied under the global lock 0x08CF4E98: every node
// from the word at +0x54 releases its +0x14 through 0x089F0AFC (a null one reported through func_08A5BB7C(0x08CA638C)) and the
// next node comes from 0x08B5F100; then 0x08C01C34(ring, ring's +8), the ring reset to empty and the lock released by tail call.
GT_FUNCTION(0x089C946Cu, func_089C946C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 ring = self + 0x48u;
    const u32 sentinel = self + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, 0x08CF4E98u);
    u32 node = word(game, ring + 0xCu);
    while (node != sentinel) {
        const u32 item = word(game, node + 0x14u);
        if (item == 0u) gt_core_null_object_check(game);
        func_089F0AFC(game, item);
        node = func_08B5F100(game, node);
    }
    func_08C01C34(game, ring, word(game, ring + 8u));
    put(game, ring + 0x10u, sentinel);
    put(game, ring + 0x14u, 0u);
    put(game, ring + 0xCu, sentinel);
    put(game, ring + 8u, 0u);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, 0x08CF4E98u);
}

// 0x089C9528 (a0 = object): the destructor. Store the vtable 0x08CBB888, trim the array at +0x14 through
// 0x08C012FC, point its words at +0x10 / +0xC at +0x18 and clear +8 / +0x14, run 0x089C946C, release the arrays at
// +0x48 (0x08C01C34), +0x40, +0x3C and +0x38, release +0x30 (0x08C00980), trim +0x14 again, 0x08A780B0, and
// continue in the tail call 0x08A5BC54(a0, 0x80, 4).
GT_FUNCTION(0x089C9528u, func_089C9528, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 array = self + 0x14u;
        put(game, self, 0x08CBB888u);
        func_08C012FC(game, array, word(game, array + 8u));
        const u32 empty = self + 0x18u;
        put(game, array + 0x10u, empty);
        put(game, array + 0xCu, empty);
        put(game, array + 8u, 0u);
        put(game, array + 0x14u, 0u);  // in 0x089C946C's delay slot: before it runs
        func_089C946C(game, self);
        const u32 record = self + 0x48u;  // its word at +8 was the a1 below
        func_08C01C34(game, record, word(game, record + 8u));
        gt_core_holder_destroy(game, self + 0x40u);
        gt_core_holder_destroy(game, self + 0x3Cu);
        gt_core_holder_destroy(game, self + 0x38u);
        func_08C00980(game, self + 0x30u);
        func_08C012FC(game, array, word(game, array + 8u));
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// 0x089C95D4(self): stores the vtable 0x08CBB888 at +0, runs func_08C012FC(self + 0x14, word(self + 0x1C)), makes
// self + 0x18 the list sentinel of the member at self + 0x14 (+0x10 and +0xC point at it, +8 and +0x14 are 0), runs
// func_089C946C(self) and func_08C01C34(self + 0x48, word(self + 0x48 + 8)), destroys self + 0x40 / +0x3C / +0x38, runs
// func_08C00980(self + 0x30) and func_08C012FC(self + 0x14, its +8), then tail-jumps to func_08A780B0(self).
GT_FUNCTION(0x089C95D4u, func_089C95D4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 list = self + 0x14u;
        put(game, self, 0x08CBB888u);
        func_08C012FC(game, list, word(game, list + 8u));
        put(game, list + 0x10u, self + 0x18u);
        put(game, list + 0xCu, self + 0x18u);
        put(game, list + 8u, 0u);
        put(game, list + 0x14u, 0u);  // the delay slot of the call below
        func_089C946C(game, self);
        func_08C01C34(game, self + 0x48u, word(game, self + 0x48u + 8u));
        gt_core_holder_destroy(game, self + 0x40u);
        gt_core_holder_destroy(game, self + 0x3Cu);
        gt_core_holder_destroy(game, self + 0x38u);
        func_08C00980(game, self + 0x30u);
        func_08C012FC(game, list, word(game, list + 8u));
    }
    return func_08A780B0(game, self);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x089C9670 (a0 = the object): destructor-shaped. Store the vtable 0x08CBB888 at +0, release the list at +0x1C
// through 0x08C012FC(a0 + 0x14, word(a0 + 0x1C)), point the pair at +0x20 / +0x24 to +0x2C, clear +0x1C / +0x24 /
// +0x28/+0x2C's tail word, run 0x089C946C(a0), release +0x50 (0x08C01C34(a0 + 0x48, word(a0 + 0x50))), destroy the
// value objects at +0x40 / +0x3C / +0x38 (0x08A5B9EC), release the block at +0x30 (0x08C00980), release the list
// again (0x08C012FC(a0 + 0x14, word(a0 + 0x1C))) and tail-jump to 0x08A780B0(a0).
// v0 = the tail call's. Branches: none.
GT_FUNCTION(0x089C9670u, func_089C9670, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 list = self + 0x14u;
    put(game, self, 0x08CBB888u);
    func_08C012FC(game, list, word(game, list + 8u));
    const u32 pair_value = self + 0x18u;
    put(game, list + 0x10u, pair_value);
    put(game, list + 0xCu, pair_value);
    put(game, list + 8u, 0u);
    put(game, list + 0x14u, 0u);
    func_089C946C(game, self);
    func_08C01C34(game, self + 0x48u, word(game, self + 0x50u));
    gt_core_holder_destroy(game, self + 0x40u);
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, self + 0x38u);
    func_08C00980(game, self + 0x30u);
    func_08C012FC(game, list, word(game, list + 8u));
    frame.close();
    return func_08A780B0(game, self);
}

// Build the object in a0 (vtable + two intrusive sub-lists), hand the two heap-built 0x38-byte list holders to
// func_08A76AB4, copy eight words out of the global 0x08C8CC74 into the object, then walk the global node chain
// returned by func_0897D4AC(0) (head at 0x08CF40A0) calling each node's virtual at +4; v0 is the last such call's.
//
// The old draft differed in two delay slots: the pointer stored at self+0x3C / +0x40 is s1, captured in the *delay*
// slot of the func_08A7E914 call (so it is the 0x38-byte allocation, n1/n2), not the constructor's return (that is
// object+0x20 because func_08A7E914 ends with `addiu v0, s0, 0x20`); and the chain's `lw v0, 0x4(node); jalr v0` must
// start the callee with v0 = its own address, so it goes through call_indirect, not a plain call.
GT_FUNCTION(0x089C9834u, func_089C9834, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 s2 = sp + 0x8u;

    func_08A76ACC(game, self);
    put(game, self, 0x08CBB888u);
    const u32 v1 = self + 0x14u;
    const u32 a3 = self + 0x18u;
    const u32 a2 = self + 0x30u;
    put(game, v1 + 0x10u, a3);
    put(game, v1 + 0xCu, a3);
    put(game, v1 + 0x14u, 0u);
    put(game, v1 + 0x4u, 0u);
    put(game, v1 + 0x8u, 0u);
    put(game, self + 0x30u, a2);
    put(game, self + 0x2Cu, 0u);
    put(game, a2 + 0x4u, a2);  // delay slot of the call below
    func_08977AE4(game, self + 0x38u, 0x08CF6ED8u);

    func_08A69B3C(game, s2, 0x08CA63ACu);
    const u32 n1 = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, n1, s2);
    put(game, sp + 0xCu, n1);  // delay slot of the call below; s1 = the allocation, set before the ctor ran
    func_08A76AB4(game, self + 0x3Cu, sp + 0xCu);
    func_08A69D68(game, s2);

    func_08A69B3C(game, sp, 0x08CA63BCu);
    const u32 n2 = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, n2, sp);
    put(game, sp + 0x4u, n2);  // delay slot of the call below
    func_08A76AB4(game, self + 0x40u, sp + 0x4u);
    func_08A69D68(game, sp);

    const u32 g = 0x08C8CC74u;
    const u32 t_a2 = word(game, g + 0x1Cu);
    const u32 t_a3 = word(game, g);
    const u32 t_t0 = word(game, g + 0x4u);
    const u32 t_t1 = word(game, g + 0x8u);
    const u32 t_t2 = word(game, g + 0xCu);
    const u32 t_t3 = word(game, g + 0x10u);
    const u32 t_t4 = word(game, g + 0x14u);
    const u32 t_t5 = word(game, g + 0x18u);
    const u32 block = self + 0x48u;
    const u32 list = self + 0x4Cu;
    put8(game, self + 0x46u, 1u);
    put8(game, self + 0x44u, 0u);
    put8(game, self + 0x45u, 0u);
    put8(game, self + 0x47u, 0u);
    put(game, block + 0x10u, list);
    put(game, block + 0x14u, 0u);
    put(game, block + 0x4u, 0u);
    put(game, block + 0x8u, 0u);
    put(game, block + 0xCu, list);
    put(game, self + 0x7Cu, t_a2);
    put(game, self + 0x60u, t_a3);
    put(game, self + 0x64u, t_t0);
    put(game, self + 0x68u, t_t1);
    put(game, self + 0x6Cu, t_t2);
    put(game, self + 0x70u, t_t3);
    put(game, self + 0x74u, t_t4);
    put(game, self + 0x78u, t_t5);

    u32 node = func_0897D4AC(game, 0u); result = node;
    while (node != 0u) {
        result = call_pointer(game, word(game, node + 0x4u), {}).v0;
        node = word(game, node + 0xCu);
    }
    return result;
}

GT_FUNCTION(0x089CA680u, func_089CA680, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089C9C34(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089CA6C0u, func_089CA6C0, Word, (Game &game)) {
    return word(game, 0x08CF4EE4u);
}

GT_FUNCTION(0x089CA6CCu, func_089CA6CC, Word, (Game &game)) {
    return func_089CA6C0(game);
}

GT_FUNCTION(0x089CA6D4u, func_089CA6D4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4EE4u, answer);
    return result;
}

GT_FUNCTION(0x089CA6F8u, func_089CA6F8, Word, (Game &game)) {
    put(game, 0x08CF4EE4u, 0u);
    return ((0x08CF4EE4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089CA704u, func_089CA704, Word, (Game &game, u32 self)) {
    return word(game, self + 288u);
}

// Stores the value, at least 1.
GT_FUNCTION(0x089CA70Cu, func_089CA70C, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self + 0x120u, a1);
    if (static_cast<s32>(a1) <= 0) {
        put(game, self + 0x120u, 1u);
    }
}

GT_FUNCTION(0x089CA724u, func_089CA724, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// func_08995138 with other constants:
GT_FUNCTION(0x089CA760u, func_089CA760, Void, (Game &game, u32 self, u32 other)) {
    u32 answer = 0u;
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    {
        Frame frame(game, 0x10u);
        func_08A0D0CC(game, self, other);
    }
    if (other == 0u) return;
    // the three loads come before the stores
    kept_f0 = float_at(game, other + 0x128u);
    answer = word(game, other + 0x120u);
    kept_f1 = float_at(game, other + 0x124u);
    put_float(game, self + 0x128u, kept_f0);
    put(game, self + 0x120u, answer);
    put_float(game, self + 0x124u, kept_f1);
}

// Draws every item of a list in a grid: measures the cell steps, then places and draws row by row.
GT_FUNCTION(0x089CA94Cu, func_089CA94C, Void, (Game &game, u32 self, u32 painter)) {
    const Frame frame(game, 0x80u);
    if (func_089673F4(game, self) == 0u) {
        func_08A01C30(game, self, painter);
        return;
    }
    const auto integer = [&](u32 offset) { return static_cast<float>(static_cast<s32>(word(game, frame.at(offset)))); };
    const auto local = [&](u32 offset) { return float_at(game, frame.at(offset)); };
    const auto set_local = [&](u32 offset, float value) { put_float(game, frame.at(offset), value); };
    func_08A0D048(game, self, frame.at(0x20u), 0u, frame.at(0x24u), 0u);
    func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
    func_08966DA4(game, self, frame.at(0x18u), frame.at(0x1Cu));
    const s32 columns = static_cast<s32>(word(game, self + 0x15Cu));
    float stretch_x = 0.0f;
    if (columns > 0) stretch_x = (local(0u) - local(0x18u)) / static_cast<float>(columns);
    const s32 rows = static_cast<s32>(word(game, self + 0x160u));
    float stretch_y = 0.0f;
    if (rows > 0) stretch_y = (local(4u) - local(0x1Cu)) / static_cast<float>(rows);
    float x = integer(0x20u);
    float y = integer(0x24u);
    u32 item = word(game, self + 0xF4u);
    const float gap_x = float_at(game, self + 0x124u);
    const float gap_y = float_at(game, self + 0x128u);
    if (item == 0u) {
        return;
    }
    u32 column = 0u;
    u32 row = 0u;
    do {
        if (func_08A00448(game, self, item) != 0u) {
            func_0896B7AC(game, item, frame.at(0u), frame.at(4u));
            func_08966B20(game, item, frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u));
            float outer_x = integer(8u) + local(0u);
            float outer_y = integer(0x10u) + local(4u);
            outer_x += integer(0xCu);
            outer_y += integer(0x14u);
            set_local(0x18u, outer_x);
            set_local(0x1Cu, outer_y);
            func_08967380(game, item, frame.at(0x28u), frame.at(0x2Cu));
            float width = float_at(game, word(game, self + 0x12Cu) + (column << 2));
            const u8 align_x = u8_at(game, word(game, self + 0x144u) + column);
            float draw_x = x + integer(8u);
            if (align_x != 0u) {
                width += stretch_x;
                if (func_08966434(game, item) != 0u) {
                    const u32 margin = word(game, frame.at(8u)) + word(game, frame.at(0xCu));
                    set_local(0u, width - static_cast<float>(static_cast<s32>(margin)));
                } else {
                    draw_x = x + hot::psp_mul(width - local(0x18u), local(0x28u));
                }
            }
            const u8 align_y = u8_at(game, word(game, self + 0x150u) + row);
            float height = float_at(game, word(game, self + 0x138u) + (row << 2));
            float draw_y = y + integer(0x10u);
            if (align_y != 0u) {
                height += stretch_y;
                if (func_08966370(game, item) != 0u) {
                    const u32 margin = word(game, frame.at(0x10u)) + word(game, frame.at(0x14u));
                    set_local(4u, height - static_cast<float>(static_cast<s32>(margin)));
                } else {
                    draw_y = y + hot::psp_mul(height - local(0x1Cu), local(0x2Cu));
                }
            }
            func_08A0D124(game, self, item, draw_x, draw_y, local(0u), local(4u));
            const float advance = width + gap_x;
            ++column;
            x += advance;
            if (column == word(game, self + 0x120u)) {
                const float line = height + gap_y;
                ++row;
                column = 0u;
                y += line;
                x = integer(0x20u);
            }
        }
        func_08A01B7C(game, self, painter, item);
        item = func_08968A38(game, item);
    } while (item != 0u);
}

GT_FUNCTION(0x089CADA0u, func_089CADA0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D868(game, a0, a1);
}

GT_FUNCTION(0x089CADA8u, func_089CADA8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D868(game, a0, a1);
}

GT_FUNCTION(0x089CADB0u, func_089CADB0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D858(game, a0, a1);
}

GT_FUNCTION(0x089CADB8u, func_089CADB8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D858(game, a0, a1);
}

GT_FUNCTION(0x089CADC0u, func_089CADC0, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089CACF4(game, out, source);
}

// func_089CAE40(this): func_08A02244(this), then func_08BEF1A8 (twice) / func_08C01DFC (twice) on the members +0x12C,
// +0x138, +0x144, +0x150 with (member, its first word, its second word); the last is a tail call.
GT_FUNCTION(0x089CAE40u, func_089CAE40, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A02244(game, self, a1);
        for (const u32 member : {300u, 312u})
            (void)func_08BEF1A8(game, self + member, word(game, self + member), word(game, self + member + 4u));
        (void)func_08C01DFC(game, self + 324u, word(game, self + 324u), word(game, self + 328u));
    }
    func_08C01DFC(game, self + 336u, word(game, self + 336u), word(game, self + 340u));
}

GT_FUNCTION(0x089CB0B0u, func_089CB0B0, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76DB4u + 0x8u);
    func_08BE9B60(game, 0x08D76DB4u, argument_value);
}

GT_FUNCTION(0x089CB100u, func_089CB100, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C021D0(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x089CB144u, func_089CB144, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C021D0(game);
    }
    func_089CAF8C(game, object);
}

// A constructor: 0x08A0D658(self), the vtables 0x08CC9FD8 at *self and 0x08CCA230 at self + 0x38, the constant 2 at
// self + 0x120, and self + 0x124 .. self + 0x160 zeroed (the four three-word groups at +0x12C, +0x138, +0x144 and +0x150
// among them).
GT_FUNCTION(0x089CBAB4u, func_089CBAB4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A0D658(game, self);
        }
        const u32 triple_a = self + 0x12Cu;
        const u32 triple_b = self + 0x138u;
        const u32 triple_c = self + 0x144u;
        const u32 triple_d = self + 0x150u;
        put(game, self, 0x08CC9FD8u);
        put(game, self + 0x38u, 0x08CCA230u);
        put(game, self + 0x120u, 2u);
        put(game, self + 0x124u, 0u);
        put(game, self + 0x128u, 0u);
        put(game, triple_a, 0u);
        put(game, triple_a + 8u, 0u);
        put(game, triple_a + 4u, 0u);
        put(game, triple_b + 8u, 0u);
        put(game, triple_b + 4u, 0u);
        put(game, self + 0x138u, 0u);
        put(game, self + 0x144u, 0u);
        put(game, triple_c + 8u, 0u);
        put(game, triple_c + 4u, 0u);
        put(game, triple_d + 8u, 0u);
        put(game, triple_d + 4u, 0u);
        put(game, self + 0x150u, 0u);
        put(game, self + 0x160u, 0u);
        put(game, self + 0x15Cu, 0u);
    }
}

GT_FUNCTION(0x089CBB48u, func_089CBB48, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x170u, 0x4u);
    func_089CBAB4(game, object);
    put(game, frame.at(0u), object);
    func_08A0D868(game, out, frame.at(0u));
}

GT_FUNCTION(0x089CBB98u, func_089CBB98, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089CBB48(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089CBBD8u, func_089CBBD8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x170u, 4u);
    func_089CBAB4(game, object);
    put(game, block, object);
    return func_08A0D868(game, out, block);
}

GT_FUNCTION(0x089CBF48u, func_089CBF48, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x089CBF50u, func_089CBF50, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x089CBF58u, func_089CBF58, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x089CBF60u, func_089CBF60, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x089CBF68u, func_089CBF68, Word, (Game &, u32 self)) {
    return self + 12u;
}

GT_FUNCTION(0x089CBF70u, func_089CBF70, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x089CBFD4u, func_089CBFD4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B855E0(game, a0 + 0xCu, a1);
}

GT_FUNCTION(0x089CBFDCu, func_089CBFDC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B855E0(game, a0 + 0x10u, a1);
}

// func_089CBFE4(a0, a1): func_08B85EB8(a0, a1[5], &tmp) between func_08B344E0 and func_08B3457C of the object at 0x08CF4F40. v0 = a0.
GT_FUNCTION(0x089CBFE4u, func_089CBFE4, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x20u);
    (void)gt_libc_page_heap_heap_lock(game, 0x08CF4F40u);
    (void)func_08B85EB8(game, out, word(game, source + 0x14u), frame.at(0u));
    (void)gt_libc_page_heap_heap_unlock(game, 0x08CF4F40u);
}

} // namespace gt::game
