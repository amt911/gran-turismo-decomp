// Functions from 089DC000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089DC0ECu, func_089DC0EC, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C07064(game);
    }
    func_089DBFC8(game, object);
}

// 0x089DC2C0 (a0 = out string, a2 = mode, a3 = pointer to an object pointer): a holder at sp+0x14 is built by 0x089DB3B4. Mode 0:
// a string-vector at sp+0x20 (0x08A98C1C(vec, 4)) gets its four elements set from the four floats the holder's 0x089DA8F4 gives,
// each through a temporary string 0x08A87EEC(tmp, f12 = float), assigned (0x08A5BAD8) to the element unless it is the temporary
// itself and destroyed (0x08A5B9EC); the result is assigned to the out string. Mode 1: the object *a3 reports a count with its
// virtual +0x7C; for each index below min(count, 4) the virtual +0x84 builds a string (sp) and the virtual +0x54 of that gives a
// float stored in the 4-float block at sp+0x20 (initially 1.0f, with -1 at +0x30); then 0x089DB588(holder, block). Other modes do
// nothing. v0 = the last call's result (the holder's destructor).
GT_FUNCTION(0x089DC2C0u, func_089DC2C0, Word, (Game &game, u32 out, u32 a1, u32 mode, u32 objects)) {
    Frame frame(game, 0x70u);
    const u32 holder = frame.at(0x14);
    const u32 block = frame.at(0x20);
    func_089DB3B4(game, holder, a1);
    if (mode == 0u) {
        func_08A98C1C(game, block, 4u);
        u32 owner = word(game, holder);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 values = func_089DA8F4(game, owner);
        for (u32 element = 0; element < 4u; ++element) {
            const u32 temporary = frame.at(0x10u - 4u * element);
            const float value = float_at(game, values + 4u * element);
            const u32 destination = word(game, word(game, block) + 0x14u) + 4u * element;
            adhoc_new_float_object(game, temporary, value);
            if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        if (out != block) gt_core_holder_reset(game, out, word(game, block));
        gt_core_holder_destroy(game, block);
    } else if (mode == 1u) {
        u32 object = word(game, objects);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 count = call_pointer(game, word(game, word(game, object) + 0x7Cu), {object}).v0;
        put_float(game, frame.at(0x20), 1.0f);
        put(game, frame.at(0x30), 0xFFFFFFFFu);
        put_float(game, frame.at(0x2C), 1.0f);
        put_float(game, frame.at(0x28), 1.0f);
        put_float(game, frame.at(0x24), 1.0f);
        if (count != 0u) {
            u32 index = 0u;
            do {
                if (index == 4u) break;
                object = word(game, objects);
                if (object == 0u) gt_core_null_object_check(game);
                const u32 current = index;
                ++index;
                call_pointer(game, word(game, word(game, object) + 0x84u), {frame.at(0), object, current});
                const u32 text = word(game, frame.at(0));
                if (text == 0u) gt_core_null_object_check(game);
                const float measured = call_pointer(game, word(game, word(game, text) + 0x54u), {text}).f0;
                put_float(game, block + 4u * current, measured);
                gt_core_holder_destroy(game, frame.at(0));
            } while (index != count);
        }
        const u32 owner = word(game, holder);
        if (owner == 0u) gt_core_null_object_check(game);
        func_089DB588(game, owner, block);
    }
    return gt_core_holder_destroy(game, holder);
}

// ---------------------------------------------------------------------------------------------------
// 0x089DC564 (a0 = destination, a1 = the argument of 0x089DB3B4, a2 = mode, a3 = source): the temporary built by
// 0x089DB3B4(frame + 0x14, a1). Mode 0 copies the four floats of 0x089DA8FC(temporary[0]) into a frame vector:
// for each index a shared value is built at frame +0x10/0xC/8/4 from the float (0x08A87EEC), the vector's old
// cell (its +0x14 word for index 0, that word plus 4 * index otherwise) is released (0x08A5BAD8(old, temp[0]))
// when it is not the temporary, and the temporary is released (0x08A5B9EC); the vector is then assigned to the
// destination (release 0x08A5BAD8 unless it is the frame vector, then 0x08A5B9EC). Mode 1 fills the four floats of
// frame +0x20 from the 0x54 virtual of the 0x84 virtual of a3's object for each index below its 0x7C count (and
// below 4) and hands them to 0x089DB5CC(a3's object, frame + 0x20). Any other mode only releases the temporary.
GT_FUNCTION(0x089DC564u, func_089DC564, Void, (Game &game, u32 destination, u32 a1, u32 mode, u32 source)) {
    Frame frame(game, 0x70u);
    func_089DB3B4(game, frame.at(0x14u), a1);
    if (mode == 0u) {
        func_08A98C1C(game, frame.at(0x20u), 4u);
        u32 object = word(game, frame.at(0x14u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 values = func_089DA8FC(game, object);
        const u32 vector = frame.at(0x20u);
        for (u32 index = 0u; index != 4u; ++index) {
            const u32 temporary = frame.at(0x10u - index * 4u);
            const float value = float_at(game, values + index * 4u);
            const u32 base = word(game, vector);
            const u32 previous = index == 0u ? word(game, base + 0x14u) : word(game, base + 0x14u) + index * 4u;
            adhoc_new_float_object(game, temporary, value);
            if (previous != temporary) (void)gt_core_holder_reset(game, previous, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        if (destination != vector) (void)gt_core_holder_reset(game, destination, word(game, vector));
        gt_core_holder_destroy(game, vector);
    } else if (mode == 1u) {
        u32 object = word(game, source);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
        const u32 buffer = frame.at(0x20u);
        put_float(game, buffer, 1.0f);
        put_float(game, buffer + 4u, 1.0f);
        put_float(game, buffer + 8u, 1.0f);
        put_float(game, buffer + 0x0Cu, 1.0f);
        put(game, buffer + 0x10u, 0xFFFFFFFFu);
        for (u32 index = 0u; index != count && index != 4u; ++index) {
            u32 current = word(game, source);
            if (current == 0u) (void)gt_core_null_object_check(game);
            call_virtual(game, current, 0x84u, {frame.at(0u), current, index});
            current = word(game, frame.at(0u));
            if (current == 0u) (void)gt_core_null_object_check(game);
            const float value = call_address(game, word(game, word(game, current) + 0x54u), {current}).f0;
            put_float(game, buffer + index * 4u, value);
            gt_core_holder_destroy(game, frame.at(0u));
        }
        u32 built = word(game, frame.at(0x14u));
        if (built == 0u) (void)gt_core_null_object_check(game);
        func_089DB5CC(game, built, buffer);
    }
    gt_core_holder_destroy(game, frame.at(0x14u));
}

// Element count of the vector picked by one flag bit.
GT_FUNCTION(0x089DCAACu, func_089DCAAC, Word, (Game &game, u32 self)) {
    const u32 which = (word(game, self + 0x140u) >> 9) & 1u;
    const u32 list = self + which * 12u + 0x110u;
    const u32 begin = word(game, list + 0xCu);
    const u32 end = word(game, list + 0x10u);
    return static_cast<u32>(static_cast<s32>(end - begin) >> 4);
}

// Converts the source's list of four-float rows (list selected by bit 9 of +0x140) into a container of four-float objects
// and gives it to `object` (0x08A76ABC).
GT_FUNCTION(0x089DCADCu, func_089DCADC, Void, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x60u);
    const u32 rows = frame.at(0x10u);
    const u32 vector = frame.at(0x14u);
    const u32 saved_object = frame.at(0x20u);
    put(game, saved_object, object);
    const u32 list = source + 12u * ((word(game, source + 0x140u) >> 9) & 1u);
    const u32 count = static_cast<u32>(signed_of(word(game, list + 0x120u) - word(game, list + 0x11Cu)) >> 4);
    func_08A98C1C(game, rows, count);
    for (u32 index = 0u; index < count; ++index) {
        const u32 selected = (word(game, source + 0x140u) >> 9) & 1u;
        const u32 row = word(game, source + 12u * selected + 0x11Cu) + (index << 4);
        func_08A98C1C(game, vector, 3u);
        for (u32 component = 0u; component < 4u; ++component) {
            const u32 temporary = frame.at(0x0Cu - 4u * component);
            const u32 target = word(game, word(game, vector) + 0x14u) + 4u * component;
            adhoc_new_float_object(game, temporary, float_at(game, row + 4u * component));
            if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        const u32 entry = word(game, word(game, rows) + 0x14u) + (index << 2);
        if (entry != vector) gt_core_holder_reset(game, entry, word(game, vector));
        gt_core_holder_destroy(game, vector);
    }
    func_08A76ABC(game, word(game, saved_object), rows);
    gt_core_holder_destroy(game, rows);
}

// func_089DCCD0(this, n): resizes the vector of float[4] at +0x11C (+0x128 with bit 9 of +0x140) to n:
// shrinking erases the tail (func_08C06570), growing appends (1, 1, 1, 1) values (func_08C0729C).
GT_FUNCTION(0x089DCCD0u, func_089DCCD0, Void, (Game &game, u32 self, u32 n)) {
    const u32 vector = self + 284u + 12u * ((word(game, self + 320u) >> 9) & 1u);
    Frame frame(game, 0x20u);
    const u32 one = std::bit_cast<u32>(1.0f), fill = frame.at(0u);
    for (u32 at = 0u; at < 16u; at += 4u) put(game, fill + at, one);
    const u32 begin = word(game, vector), end = word(game, vector + 4u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    if (n < size)
        (void)func_08C06570(game, vector, begin + 16u * n, end);
    else
        (void)func_08C0729C(game, vector, end, n - size, fill);
}

// 0x089DCE68 (a0 = sequence object, a1 = pointer to its current holder): the object owns two vectors of 16-byte
// values at +0x110 and +0x11C; bit 9 of (a0+0x140 ^ 0x200) selects one. The holder object's vtable +0x7C gives the
// element count, its vtable +0x78 (of element 0) decides how the values are built:
//  - count 0: the vector is destroyed;
//  - +0x78 count 0: one element, holding the +0x54 float of up to four children (vtable +0x84), the rest 1.0f;
//  - otherwise: `count` elements, each holding three (child kind 3) or four (kind 4) +0x54 floats of its children,
//    the missing one 1.0f. A kind that is neither leaves the value as it was (1.0f from the fill on the first pass).
GT_FUNCTION(0x089DCE68u, func_089DCE68, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0xA0u);
    const u32 variant = ((word(game, self + 0x140u) ^ 0x200u) >> 9) & 1u;
    const u32 vector = self + 0x110u + variant * 12u;
    const u32 values = frame.at(0x60u);  // the four floats an element is built from
    u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 total = call_virtual(game, object, 0x7Cu, {object}).v0;
    if (total == 0u) {
        {
            const u32 begin = word(game, vector + 0xCu);
            const u32 end = word(game, vector + 0x10u);
            put(game, vector + 0xCu, 0u);
            put(game, vector + 0x10u, 0u);
            put(game, vector + 0x14u, 0u);
              // the asm's v0 is still the vector at this call
            func_08C06684(game, begin, end);
            if (begin != 0u) gt_libc_free(game, begin);
        }
        return;
    }
    // Element 0's +0x78 count: zero means the whole vector collapses to one element.
    object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x84u, {frame.at(0x24u), object, 0u});
    const u32 first = word(game, frame.at(0x24u));
    if (first == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, first, 0x78u, {first}).v0;
    gt_core_holder_destroy(game, frame.at(0x24u));
    if (count == 0u) {
        // The four values start at 1.0f, then each of up to four children's +0x54 float replaces one of them.
        float_before(game, 1.0f);  // `mtc1 $at, $f0`: the register the values are stored from, and what a callee leaving f0 alone returns
        for (u32 slot = 0x60u; slot <= 0x6Cu; slot += 4u) put_float(game, frame.at(slot), 1.0f);
        u32 index = 0u;
        while (index != total && index != 4u) {
            const u32 owner = word(game, holder);
            if (owner == 0u) gt_core_null_object_check(game);
            call_virtual(game, owner, 0x84u, {frame.at(4u), owner, index});
            const u32 child = word(game, frame.at(4u));
            if (child == 0u) gt_core_null_object_check(game);
            const float value = call_virtual(game, child, 0x54u, {child}).f0;
            put_float(game, frame.at(0x60u + index * 4u), value);
            ++index;
            gt_core_holder_destroy(game, frame.at(4u));
        }
        // Exactly one element, written from the four values.
        float_before(game, 1.0f);  // `mtc1 $at, $f0` (089DD3D0)
        for (u32 slot = 0x40u; slot <= 0x4Cu; slot += 4u) put_float(game, frame.at(slot), 1.0f);
        {
            u32 fill = frame.at(0x40u);
            const u32 begin = word(game, vector + 0xCu);
            const u32 end = word(game, vector + 0x10u);
            const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
            // the helpers take the std::vector object, which starts at +0xC of the sequence object's vector block
            const u32 object = vector + 0xCu;
            if (1u < size) func_08C06570(game, object, begin + (1u << 4), end);
            else func_08C0729C(game, object, end, 1u - size, fill);
        }
        func_089641C4(game, word(game, vector + 0xCu), values);
        return;
    }
    // One element per count: the fill value (8 floats, all 1.0f) is at sp+0x50.
    float_before(game, 1.0f);  // `mtc1 $at, $f0` (089DCF54)
    for (u32 slot = 0x50u; slot <= 0x6Cu; slot += 4u) put_float(game, frame.at(slot), 1.0f);
    {
        u32 fill = frame.at(0x50u);
        const u32 begin = word(game, vector + 0xCu);
        const u32 end = word(game, vector + 0x10u);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
        // the helpers take the std::vector object, which starts at +0xC of the sequence object's vector block
        const u32 object = vector + 0xCu;
        if (total < size) func_08C06570(game, object, begin + (total << 4), end);
        else func_08C0729C(game, object, end, total - size, fill);
    }
    u32 index = 0u;
    do {
        const u32 owner = word(game, holder);
        if (owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, owner, 0x84u, {frame.at(0x28u), owner, index});
        const u32 child = word(game, frame.at(0x28u));
        if (child == 0u) gt_core_null_object_check(game);
        const u32 kind = call_virtual(game, child, 0x7Cu, {child}).v0;
        if (kind == 3u) {
            {
                u32 owner = child;
                const u32 slot = frame.at(0x20u);
                call_virtual(game, owner, 0x84u, {slot, owner, 0u});
                const u32 child = word(game, slot);
                if (child == 0u) gt_core_null_object_check(game);
                const float value = call_virtual(game, child, 0x54u, {child}).f0;
                put_float(game, frame.at(0x60u), value);
                gt_core_holder_destroy(game, slot);
            }
            {
                u32 owner = child;
                const u32 slot = frame.at(0x1Cu);
                call_virtual(game, owner, 0x84u, {slot, owner, 1u});
                const u32 child = word(game, slot);
                if (child == 0u) gt_core_null_object_check(game);
                const float value = call_virtual(game, child, 0x54u, {child}).f0;
                put_float(game, frame.at(0x64u), value);
                gt_core_holder_destroy(game, slot);
            }
            {
                u32 owner = child;
                const u32 slot = frame.at(0x18u);
                call_virtual(game, owner, 0x84u, {slot, owner, 2u});
                const u32 child = word(game, slot);
                if (child == 0u) gt_core_null_object_check(game);
                const float value = call_virtual(game, child, 0x54u, {child}).f0;
                put_float(game, frame.at(0x68u), value);
                gt_core_holder_destroy(game, slot);
            }
            put_float(game, frame.at(0x6Cu), 1.0f);
        } else {
            // The original dispatches a second time through +0x7C for the other kinds (it does not reuse the
            // first result across the call).
            const u32 again = word(game, frame.at(0x28u));
            if (again == 0u) gt_core_null_object_check(game);
            if (call_virtual(game, again, 0x7Cu, {again}).v0 == 4u) {
                {
                    const u32 slot = frame.at(0x14u);
                    call_virtual(game, again, 0x84u, {slot, again, 0u});
                    const u32 child = word(game, slot);
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x60u), value);
                    gt_core_holder_destroy(game, slot);
                }
                {
                    const u32 slot = frame.at(0x10u);
                    call_virtual(game, again, 0x84u, {slot, again, 1u});
                    const u32 child = word(game, slot);
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x64u), value);
                    gt_core_holder_destroy(game, slot);
                }
                {
                    const u32 slot = frame.at(0x0Cu);
                    call_virtual(game, again, 0x84u, {slot, again, 2u});
                    const u32 child = word(game, slot);
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x68u), value);
                    gt_core_holder_destroy(game, slot);
                }
                {
                    const u32 slot = frame.at(0x08u);
                    call_virtual(game, again, 0x84u, {slot, again, 3u});
                    const u32 child = word(game, slot);
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x6Cu), value);
                    gt_core_holder_destroy(game, slot);
                }
            }
        }
        func_089641C4(game, word(game, vector + 0xCu) + (index << 4), values);
        ++index;
        gt_core_holder_destroy(game, frame.at(0x28u));
    } while (index != total);
}

// func_089DDA80(self, other): the copy assignment of an object. func_0896E9F4(self, other) first; a null `other` ends there (v0 = that answer). Otherwise self[0xE8] = other[0xE8]; for the two blocks of three vectors at 0xEC, 0x104 (func_08C07E24(self + k, other + k) when they differ) and 0x11C (func_08C070FC), twice with a step of 0xC; func_08B855E0(self + 0x134, other + 0x134);
// the flag bits 0-6 of self[0x140] come from other[0x140] and bits 7-12 are cleared; self[0x144] = other[0x144]; the members at 0x150, 0x170 and 0x190 are assigned with func_089641C4(self + k, other + k) when they differ, each followed by self[k + 0x10] = other[k + 0x10]; self[0x1B0] / self[0x1B4] = other's, self[0x1B8] and self[0x1BC] = 0. v0 = the last call's answer, or other[0x144] when no call ran after it.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (other == 0u) return;`; `if (a != a_other) (void)call_set(rt, ctx, 0x08C07E24u, {a, a_other});`; `if (b != b_other) (void)call_set(rt, ctx, 0x08C07E24u, {b, b_other});`; `if (c != c_other) (void)call_set(rt, ctx, 0x08C070FCu, {c, c_other});`; `if (member != member_other) {`; `if (self + offset != other + offset) {`
GT_FUNCTION(0x089DDA80u, func_089DDA80, Void, (Game &game, u32 self, u32 other)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const Frame original_frame(game, 0x30u);
    func_0896E9F4(game, self, other);
    if (other == 0u) return;
    answer = word(game, other + 0xE8u);
    put(game, self + 0xE8u, answer);
    u32 a = self + 0xECu, a_other = other + 0xECu, b = self + 0x104u, b_other = other + 0x104u, c = self + 0x11Cu, c_other = other + 0x11Cu;
    for (unsigned i = 0u; i != 2u; ++i, a += 0xCu, a_other += 0xCu, b += 0xCu, b_other += 0xCu, c += 0xCu, c_other += 0xCu) {
        if (a != a_other) (void)func_08C07E24(game, a, a_other);
        if (b != b_other) (void)func_08C07E24(game, b, b_other);
        if (c != c_other) (void)func_08C070FC(game, c, c_other);
    }
    func_08B855E0(game, self + 0x134u, other + 0x134u);
    u32 flags = (word(game, self + 0x140u) & ~0x7Fu) | (word(game, other + 0x140u) & 0x7Fu);
    put(game, self + 0x140u, flags);
    u32 member = self + 0x150u, member_other = other + 0x150u;
    if (member != member_other) {
        func_089641C4(game, member, member_other);
        put(game, member + 0x10u, word(game, member_other + 0x10u));
        flags = word(game, self + 0x140u);
    }
    flags &= ~(0x3Fu << 7);
    put(game, self + 0x140u, flags);
    answer_2 = word(game, other + 0x144u);
    put(game, self + 0x144u, answer_2);
    if (member != member_other) {
        func_089641C4(game, member, member_other);
        put(game, member + 0x10u, word(game, member_other + 0x10u));
    }
    for (const u32 offset : {0x170u, 0x190u}) {
        if (self + offset != other + offset) {
            func_089641C4(game, self + offset, other + offset);
            put(game, self + offset + 0x10u, word(game, other + offset + 0x10u));
        }
    }
    const u32 f1 = word(game, other + 0x1B4u), f0 = word(game, other + 0x1B0u);
    put(game, self + 0x1B8u, 0u);
    put(game, self + 0x1B0u, f0);
    put(game, self + 0x1B4u, f1);
    put(game, self + 0x1BCu, 0u);
}

// func_089DDC94(this) -> the item count (8-byte items) of one of two vectors at +0xEC / +0xF8, chosen
// by bit 7 of the word at +0x140.
GT_FUNCTION(0x089DDC94u, func_089DDC94, Word, (Game &game, u32 a0)) {
    const u32 which = (word(game, a0 + 0x140u) >> 7) & 1u;
    const u32 base = a0 + which * 12u + 0xE0u;
    return static_cast<u32>(static_cast<s32>(word(game, base + 0x10u) - word(game, base + 0xCu)) >> 3);
}

// 0x089DDCC4 (a0 = the output list, a1 = the object; v0 = the output list): the object's flag bit 7 of +0x140 selects one of two 12-byte descriptors from +0xE0 (the list of
// 8-byte entries at object + 12 * bit + 0xEC .. +0xF0, the float table at that first word). A string list of that many entries is created on the frame
// (0x08A98C1C(list, count)); for each entry a list of two strings is created, its two strings are the float pair of the entry formatted with 0x08A87EEC (assigned to the
// string slots at +0x14 and +0x14 + 4 of the pair, 0x08A5BAD8 unless it already is the target), and the pair itself becomes entry i of the list (+0x14 + 4 * i). The list is
// then copied into the output (0x08A76ABC) and released (0x08A5B9EC); every temporary goes through 0x08A5B9EC.
GT_FUNCTION(0x089DDCC4u, func_089DDCC4, Void, (Game &game, u32 output, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 list = frame.at(8u);
    const u32 pair_value_2 = frame.at(0xCu);
    const u32 text = frame.at(4u);
    const u32 other = frame.at(0u);
    const auto descriptor = [&]() -> u32 { return object + 12u * ((word(game, object + 0x140u) >> 7) & 1u); };
    const u32 first_entry = word(game, descriptor() + 0xE0u + 0xCu);
    const u32 count = static_cast<u32>((static_cast<s32>(word(game, descriptor() + 0xE0u + 0x10u) - first_entry)) >> 3);
    func_08A98C1C(game, list, count);
    if (count != 0u) {
        u32 i = 0u;
        do {
            const u32 offset = i << 3;
            func_08A98C1C(game, pair_value_2, 2u);
            const u32 floats = word(game, descriptor() + 0xECu) + offset;
            const u32 slot = word(game, word(game, pair_value_2) + 0x14u);
            const float next_f0 = float_at(game, floats);
            adhoc_new_float_object(game, text, next_f0);
            if (slot != text) gt_core_holder_reset(game, slot, word(game, text));
            gt_core_holder_destroy(game, text);
            const u32 pair_value = word(game, pair_value_2);
            const u32 slot_b = word(game, pair_value + 0x14u) + 4u;
            const u32 floats_b = offset + word(game, descriptor() + 0xECu);
            const float next_f0_2 = float_at(game, floats_b + 4u);
            adhoc_new_float_object(game, other, next_f0_2);
            if (slot_b != other) gt_core_holder_reset(game, slot_b, word(game, other));
            gt_core_holder_destroy(game, other);
            const u32 target = (i << 2) + word(game, word(game, list) + 0x14u);
            ++i;
            if (target != pair_value_2) gt_core_holder_reset(game, target, word(game, pair_value_2));
            gt_core_holder_destroy(game, pair_value_2);
        } while (i < count);
    }
    func_08A76ABC(game, output, list);
    gt_core_holder_destroy(game, list);
}

// Element count of the vector picked by one flag bit.
GT_FUNCTION(0x089DDE74u, func_089DDE74, Word, (Game &game, u32 self)) {
    const u32 which = (word(game, self + 0x140u) >> 8) & 1u;
    const u32 list = self + which * 12u + 0x100u;
    const u32 begin = word(game, list + 0x4u);
    const u32 end = word(game, list + 0x8u);
    return static_cast<u32>(static_cast<s32>(end - begin) >> 3);
}

// 0x089DDEA4 (a0 = the output list, a1 = the object; v0 = the output list): the object's flag bit 8 of +0x140 selects one of two 12-byte descriptors from +0x100 (the list of
// 8-byte entries at object + 12 * bit + 0x104 .. +0x108, the float table at that first word). A string list of that many entries is created on the frame
// (0x08A98C1C(list, count)); for each entry a list of two strings is created, its two strings are the float pair of the entry formatted with 0x08A87EEC (assigned to the
// string slots at +0x14 and +0x14 + 4 of the pair, 0x08A5BAD8 unless it already is the target), and the pair itself becomes entry i of the list (+0x14 + 4 * i). The list is
// then copied into the output (0x08A76ABC) and released (0x08A5B9EC); every temporary goes through 0x08A5B9EC.
GT_FUNCTION(0x089DDEA4u, func_089DDEA4, Void, (Game &game, u32 output, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 list = frame.at(8u);
    const u32 pair_value_2 = frame.at(0xCu);
    const u32 text = frame.at(4u);
    const u32 other = frame.at(0u);
    const auto descriptor = [&]() -> u32 { return object + 12u * ((word(game, object + 0x140u) >> 8) & 1u); };
    const u32 first_entry = word(game, descriptor() + 0x104u);
    const u32 count = static_cast<u32>((static_cast<s32>(word(game, descriptor() + 0x100u + 8u) - first_entry)) >> 3);
    func_08A98C1C(game, list, count);
    if (count != 0u) {
        u32 i = 0u;
        do {
            const u32 offset = i << 3;
            func_08A98C1C(game, pair_value_2, 2u);
            const u32 floats = word(game, descriptor() + 0x104u) + offset;
            const u32 slot = word(game, word(game, pair_value_2) + 0x14u);
            const float next_f0 = float_at(game, floats);
            adhoc_new_float_object(game, text, next_f0);
            if (slot != text) gt_core_holder_reset(game, slot, word(game, text));
            gt_core_holder_destroy(game, text);
            const u32 pair_value = word(game, pair_value_2);
            const u32 slot_b = word(game, pair_value + 0x14u) + 4u;
            const u32 floats_b = offset + word(game, descriptor() + 0x104u);
            const float next_f0_2 = float_at(game, floats_b + 4u);
            adhoc_new_float_object(game, other, next_f0_2);
            if (slot_b != other) gt_core_holder_reset(game, slot_b, word(game, other));
            gt_core_holder_destroy(game, other);
            const u32 target = (i << 2) + word(game, word(game, list) + 0x14u);
            ++i;
            if (target != pair_value_2) gt_core_holder_reset(game, target, word(game, pair_value_2));
            gt_core_holder_destroy(game, pair_value_2);
        } while (i < count);
    }
    func_08A76ABC(game, output, list);
    gt_core_holder_destroy(game, list);
}

// func_089DE054(effect, n): as func_089DE1BC for the first list (bit 7; +0xEC / +0xF8).
GT_FUNCTION(0x089DE054u, func_089DE054, Void, (Game &game, u32 effect, u32 a1)) {
    const u32 pick = (word(game, effect + 320u) >> 7) & 1u;
    {
        u32 vector = effect + 224u + pick * 12u + 12u;
        u32 n = a1;
        Frame frame(game, 0x20u);
        const u32 begin = word(game, vector), end = word(game, vector + 4u);
        const auto size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        if (n < size) func_08BF1080(game, vector, begin + n * 8u, end);
        else func_08BF1768(game, vector, end, n - size, frame.at(0u));
    }
}

// func_089DE1BC(effect, n): resizes the effect's current second list (by bit 8 of +0x140; +0x104 / +0x110)
// to n (resize_pairs).
GT_FUNCTION(0x089DE1BCu, func_089DE1BC, Void, (Game &game, u32 effect, u32 a1)) {
    const u32 pick = (word(game, effect + 320u) >> 8) & 1u;
    {
        u32 vector = effect + 256u + pick * 12u + 4u;
        u32 n = a1;
        Frame frame(game, 0x20u);
        const u32 begin = word(game, vector), end = word(game, vector + 4u);
        const auto size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        if (n < size) func_08BF1080(game, vector, begin + n * 8u, end);
        else func_08BF1768(game, vector, end, n - size, frame.at(0u));
    }
}

// Refills one of the object's two vectors of float pairs (the one the selector at +0x140 picks) from the object in `holder`:
// one pair per element of it (virtual 0x7C counts, 0x84 gets an element, 0x54 reads a float). With no elements, empties the vector.
GT_FUNCTION(0x089DE324u, func_089DE324, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), holder);
    const u32 bit = ((word(game, self + 0x140u) ^ 0x100u) >> 8) & 1u;
    u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
    const u32 base = self + 0x100u + bit * 12u;
    if (count == 0u) {
        put(game, frame.at(0x18u), 0u);
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x20u), 0u);
        put(game, frame.at(0x18u), word(game, base + 4u));
        put(game, base + 4u, 0u);
        put(game, frame.at(0x1Cu), word(game, base + 8u));
        put(game, base + 8u, 0u);
        put(game, frame.at(0x20u), word(game, base + 0xCu));
        put(game, base + 0xCu, 0u);
        func_08BF0BF0(game, word(game, frame.at(0x18u)), word(game, frame.at(0x1Cu)));
        const u32 old_begin = word(game, frame.at(0x18u));
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        return;
    }
    const u32 vector = base + 4u;
    const u32 begin = word(game, vector);
    const u32 elements = static_cast<u32>(static_cast<s32>(word(game, vector + 4u) - begin) >> 3);
    if (count < elements) {
        func_08BF1080(game, vector, begin + count * 8u, word(game, vector + 4u));
    } else {
        func_08BF1768(game, vector, word(game, vector + 4u), count - elements, frame.at(0x10u));
    }
    for (u32 index = 0u; index != count; ++index) {
        object = word(game, word(game, frame.at(0x30u)));
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x84u, {frame.at(0xCu), object, index});
        const u32 first_entry = word(game, vector) + index * 8u;
        const u32 current = word(game, frame.at(0xCu));
        if (current == 0u) gt_core_null_object_check(game);
        call_virtual(game, current, 0x84u, {frame.at(8u), current, 0u});
        const u32 first_value = word(game, frame.at(8u));
        if (first_value == 0u) gt_core_null_object_check(game);
        put_float(game, first_entry, call_virtual(game, first_value, 0x54u, {first_value}).f0);
        gt_core_holder_destroy(game, frame.at(8u));
        const u32 second_entry = word(game, vector) + index * 8u;
        const u32 writer = word(game, frame.at(0xCu));
        if (writer == 0u) gt_core_null_object_check(game);
        call_virtual(game, writer, 0x84u, {frame.at(4u), writer, 1u});
        const u32 second_value = word(game, frame.at(4u));
        if (second_value == 0u) gt_core_null_object_check(game);
        put_float(game, second_entry + 4u, call_virtual(game, second_value, 0x54u, {second_value}).f0);
        gt_core_holder_destroy(game, frame.at(4u));
        gt_core_holder_destroy(game, frame.at(0xCu));
    }
}

// 0x089DE688: constructor-shaped. Calls 0x0896BDF8(this), sets the vtables, clears three record tables, then two
// 0x089E4BB8 sub-inits, and fills the four slots at +0x150..+0x1B8. v0 = the masked word at +0x140.
GT_FUNCTION(0x089DE688u, func_089DE688, Word, (Game &game, u32 self)) {
    constexpr u32 kOneFloat = 0x3F800000u;
    Frame frame(game, 0x10u);
    func_0896BDF8(game, self);
    put(game, self + 0x00u, 0x08CBC738u);
    put(game, self + 0x38u, 0x08CBC970u);
    put(game, self + 0xE8u, word(game, 0x08C8CC04u));
    for (u32 i = 0; i < 2u; ++i) {  // three words each, 0x0C stride, from +0xEC
        const u32 at = self + 0xECu + 0x0Cu * i;
        put(game, at + 0x0u, 0u);
        put(game, at + 0x4u, 0u);
        put(game, at + 0x8u, 0u);
    }
    for (u32 i = 0; i < 2u; ++i) {  // from +0x104
        const u32 at = self + 0x104u + 0x0Cu * i;
        put(game, at + 0x0u, 0u);
        put(game, at + 0x4u, 0u);
        put(game, at + 0x8u, 0u);
    }
    for (u32 i = 0; i < 2u; ++i) {  // from +0x11C
        const u32 at = self + 0x11Cu + 0x0Cu * i;
        put(game, at + 0x0u, 0u);
        put(game, at + 0x4u, 0u);
        put(game, at + 0x8u, 0u);
    }
    put(game, self + 0x134u, 0x08D74FDCu);
    func_089E4BB8(game, self + 0x138u);
    func_089E4BB8(game, self + 0x13Cu);
    // ins v0, zero, 2, 11: clear bits 2..12 of the word at +0x140, after or-ing 3 into it.
    const u32 flags = (word(game, self + 0x140u) | 3u) & ~0x1FFCu;
    put(game, self + 0x140u, flags);
    put(game, self + 0x144u, 0u);
    put(game, self + 0x150u, kOneFloat);
    put(game, self + 0x154u, kOneFloat);
    put(game, self + 0x158u, kOneFloat);
    put(game, self + 0x15Cu, kOneFloat);
    put(game, self + 0x160u, 0xFFFFFFFFu);
    put(game, self + 0x170u, 0u);
    put(game, self + 0x174u, 0u);
    put(game, self + 0x178u, 0u);
    put(game, self + 0x17Cu, kOneFloat);
    put(game, self + 0x180u, 0xFFFFFFFFu);
    put(game, self + 0x190u, 0u);
    put(game, self + 0x194u, 0u);
    put(game, self + 0x198u, 0u);
    put(game, self + 0x19Cu, kOneFloat);
    put(game, self + 0x1A0u, 0xFFFFFFFFu);
    put(game, self + 0x1B8u, 0u);
    put(game, self + 0x1B0u, 0u);
    put(game, self + 0x1BCu, 0u);
    put(game, self + 0x1B4u, 0u);
    return flags;
}

GT_FUNCTION(0x089DE920u, func_089DE920, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1C0u, 0x4u);
    func_089DE7D4(game, object);
    put(game, frame.at(0u), object);
    func_08969190(game, out, frame.at(0u));
}

GT_FUNCTION(0x089DE970u, func_089DE970, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089DE920(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089DE9B0u, func_089DE9B0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x1C0u, 4u);
    func_089DE7D4(game, object);
    put(game, block, object);
    return func_08969190(game, out, block);
}

GT_FUNCTION(0x089DF9E4u, func_089DF9E4, Word, (Game &game)) {
    return word(game, 0x08CF5474u);
}

GT_FUNCTION(0x089DF9F0u, func_089DF9F0, Word, (Game &game)) {
    return func_089DF9E4(game);
}

GT_FUNCTION(0x089DF9F8u, func_089DF9F8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5474u, answer);
    return result;
}

GT_FUNCTION(0x089DFA1Cu, func_089DFA1C, Word, (Game &game)) {
    put(game, 0x08CF5474u, 0u);
    return ((0x08CF5474u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089DFA28u, func_089DFA28, Word, (Game &, u32 self)) {
    return self + 420u;
}

GT_FUNCTION(0x089DFA30u, func_089DFA30, Word, (Game &, u32 self)) {
    return self + 424u;
}

GT_FUNCTION(0x089DFA38u, func_089DFA38, Word, (Game &, u32 self)) {
    return self + 428u;
}

GT_FUNCTION(0x089DFA40u, func_089DFA40, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

// Address of the a1-th 8-byte entry at +0x1E8.
GT_FUNCTION(0x089DFA7Cu, func_089DFA7C, Word, (Game &, u32 a0, u32 a1)) {
    return (a1 << 3) + a0 + 0x1E8u;
}

GT_FUNCTION(0x089DFA8Cu, func_089DFA8C, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x089DFA9Cu, func_089DFA9C, Float, (Game &)) {
    return 1.0f;
}

// func_089DFAAC / func_089DFAC0(this, int *a, int *b): the byte pairs at +0x208 / +0x20A.
GT_FUNCTION(0x089DFAACu, func_089DFAAC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = u8_at(game, a0 + 0x208u);
    put(game, a1, answer);
    kept_v1 = u8_at(game, a0 + 0x208u + 1u);
    put(game, a2, kept_v1);
}

GT_FUNCTION(0x089DFAC0u, func_089DFAC0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = u8_at(game, a0 + 0x20Au);
    put(game, a1, answer);
    kept_v1 = u8_at(game, a0 + 0x20Au + 1u);
    put(game, a2, kept_v1);
}

} // namespace gt::game
