// Functions from 089DC000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x089DC0ECu, register_static_map_names_2, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_m(game);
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
GT_FUNCTION(0x089DC2C0u, mImageShape_outline_color, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_089DC2C0_3> objects)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, holder, 0x14u);
    const u32 block = frame.at(0x20);
    mImageShape_holder_from(game, address_of(holder), source);
    if (mode == 0u) {
        ArrayObject_make(game, block, 4u);
        Ptr<Object_089DA8F4> owner = holder;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<float> values = func_089DA8F4(game, owner);
        for (u32 element = 0; element < 4u; ++element) {
            const u32 temporary = frame.at(0x10u - 4u * element);
            const float value = values[element];
            const u32 destination = word(game, word(game, block) + 0x14u) + 4u * element;
            adhoc_new_float_object(game, temporary, value);
            if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        if (out != block) gt_core_holder_reset(game, out, word(game, block));
        gt_core_holder_destroy(game, block);
    } else if (mode == 1u) {
        Ptr<Object_089DC2C0_object> object = objects->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 count = call_pointer(game, object->method_table->f7C, {object}).v0;
        put_float(game, frame.at(0x20), 1.0f);
        put(game, frame.at(0x30), 0xFFFFFFFFu);
        put_float(game, frame.at(0x2C), 1.0f);
        put_float(game, frame.at(0x28), 1.0f);
        put_float(game, frame.at(0x24), 1.0f);
        if (count != 0u) {
            u32 index = 0u;
            do {
                if (index == 4u) break;
                object = objects->f0;
                if (object == 0u) gt_core_null_object_check(game);
                const u32 current = index;
                ++index;
                call_pointer(game, object->method_table->f84, {frame.at(0), object, current});
                const Ptr<Object_089DC2C0_text> text = word(game, frame.at(0));
                if (text == 0u) gt_core_null_object_check(game);
                const float measured = call_pointer(game, text->f0->f54, {text}).f0;
                put_float(game, block + 4u * current, measured);
                gt_core_holder_destroy(game, frame.at(0));
            } while (index != count);
        }
        const Ptr<Object_089DB588> owner = holder;
        if (owner == 0u) gt_core_null_object_check(game);
        set_outline_color(game, owner, block);
    }
    return gt_core_holder_destroy(game, &holder);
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
GT_FUNCTION(0x089DC564u, mImageShape_base_color, Void, (Game &game, u32 destination, u32 a1, u32 mode, Ptr<Object_089DC564_3> source)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_20, 0x20u);
    mImageShape_holder_from(game, address_of(local_14), a1);
    if (mode == 0u) {
        ArrayObject_make(game, &local_20, 4u);
        Ptr<Object_089DA8FC> object = local_14;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const Ptr<float> values = func_089DA8FC(game, object);
        GT_LOCAL(u32, vector, 0x20u);
        for (u32 index = 0u; index != 4u; ++index) {
            const u32 temporary = frame.at(0x10u - index * 4u);
            const float value = values[index];
            const Ptr<Object_089DC564_base> base = vector;
            const u32 previous = index == 0u ? u32(base->base_offset) : base->base_offset + index * 4u;
            adhoc_new_float_object(game, temporary, value);
            if (previous != temporary) (void)gt_core_holder_reset(game, previous, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        if (destination != address_of(vector)) (void)gt_core_holder_reset(game, destination, vector);
        gt_core_holder_destroy(game, &vector);
    } else if (mode == 1u) {
        Ptr<Object_089DC564_current> object = source->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
        const u32 buffer = frame.at(0x20u);
        put_float(game, buffer, 1.0f);
        put_float(game, buffer + 4u, 1.0f);
        put_float(game, buffer + 8u, 1.0f);
        put_float(game, buffer + 0x0Cu, 1.0f);
        put(game, buffer + 0x10u, 0xFFFFFFFFu);
        for (u32 index = 0u; index != count && index != 4u; ++index) {
            Ptr<Object_089DC564_current> current = source->f0;
            if (current == 0u) (void)gt_core_null_object_check(game);
            call_virtual(game, current, 0x84u, {frame.at(0u), current, index});
            current = word(game, frame.at(0u));
            if (current == 0u) (void)gt_core_null_object_check(game);
            const float value = call_pointer(game, current->method_table->f54, {current}).f0;
            put_float(game, buffer + index * 4u, value);
            gt_core_holder_destroy(game, frame.at(0u));
        }
        Ptr<mImageShape> built = local_14;
        if (built == 0u) (void)gt_core_null_object_check(game);
        set_color_2(game, built, buffer);
    }
    gt_core_holder_destroy(game, &local_14);
}

// Element count of the vector picked by one flag bit.
GT_FUNCTION(0x089DCAACu, get_color_count, Word, (Game &game, Ptr<Object_089DCAAC> self)) {
    const u32 which = (self->color_list_index >> 9) & 1u;
    const u32 begin = self->color_lists[which].f0;
    const u32 end = self->color_lists[which].f4;
    return static_cast<u32>(static_cast<s32>(end - begin) >> 4);
}

// Converts the source's list of four-float rows (list selected by bit 9 of +0x140) into a container of four-float objects
// and gives it to `object` (0x08A76ABC).
GT_FUNCTION(0x089DCADCu, get_colors_as_array, Void, (Game &game, u32 object, Ptr<Object_089DCADC_1> source)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, rows, 0x10u);
    const u32 vector = frame.at(0x14u);
    const u32 saved_object = frame.at(0x20u);
    put(game, saved_object, object);
    const u32 list = source + 12u * ((source->color_list_index >> 9) & 1u);
    const u32 count = static_cast<u32>(signed_of(word(game, list + 0x120u) - word(game, list + 0x11Cu)) >> 4);
    ArrayObject_make(game, &rows, count);
    for (u32 index = 0u; index < count; ++index) {
        const u32 selected = (source->color_list_index >> 9) & 1u;
        const Ptr<float> row = source->color_lists[selected].f0 + (index << 4);
        ArrayObject_make(game, vector, 3u);
        for (u32 component = 0u; component < 4u; ++component) {
            const u32 temporary = frame.at(0x0Cu - 4u * component);
            const u32 target = word(game, word(game, vector) + 0x14u) + 4u * component;
            adhoc_new_float_object(game, temporary, row[component]);
            if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        const u32 entry = word(game, rows + 0x14u) + (index << 2);
        if (entry != vector) gt_core_holder_reset(game, entry, word(game, vector));
        gt_core_holder_destroy(game, vector);
    }
    Holder_copy_3(game, word(game, saved_object), &rows);
    gt_core_holder_destroy(game, &rows);
}

// resize_vector4_list(this, n): resizes the vector of float[4] at +0x11C (+0x128 with bit 9 of +0x140) to n:
// shrinking erases the tail (erase_vector_range_2), growing appends (1, 1, 1, 1) values (fill_insert_vec4).
GT_FUNCTION(0x089DCCD0u, resize_vector4_list, Void, (Game &game, Ptr<mImageShape> self, u32 n)) {
    const Ptr<Object_089E8408_current> vector = self + 284u + 12u * ((word(game, self + 320u) >> 9) & 1u);
    GT_FRAME(0x20u);
    const u32 one = std::bit_cast<u32>(1.0f);
    const u32 fill = frame.at(0u);
    for (u32 at = 0u; at < 16u; at += 4u) put(game, fill + at, one);
    const Ptr<Object_089DCCD0_begin> begin = vector->f0[0u];
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    if (n < size)
        (void)erase_vector_range_2(game, vector, begin + 16u * n, end);
    else
        (void)fill_insert_vec4(game, vector, end, n - size, fill);
}

// 0x089DCE68 (a0 = sequence object, a1 = pointer to its current holder): the object owns two vectors of 16-byte
// values at +0x110 and +0x11C; bit 9 of (a0+0x140 ^ 0x200) selects one. The holder object's vtable +0x7C gives the
// element count, its vtable +0x78 (of element 0) decides how the values are built:
//  - count 0: the vector is destroyed;
//  - +0x78 count 0: one element, holding the +0x54 float of up to four children (vtable +0x84), the rest 1.0f;
//  - otherwise: `count` elements, each holding three (child kind 3) or four (kind 4) +0x54 floats of its children,
//    the missing one 1.0f. A kind that is neither leaves the value as it was (1.0f from the fill on the first pass).
GT_FUNCTION(0x089DCE68u, load_vector4_list, Void, (Game &game, Ptr<Object_089DCE68> self, Ptr<Object_089DCE68_1> holder)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    const u32 variant = ((self->flags ^ 0x200u) >> 9) & 1u;
    const u32 values = frame.at(0x60u);  // the four floats an element is built from
    Ptr<Object_089DCE68_object> object = holder->list;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 total = call_virtual(game, object, 0x7Cu, {object}).v0;
    if (total == 0u) {
        {
            const u32 begin = self->vectors[variant + 4u].f0[0u];
            const u32 end = self->vectors[variant + 4u].f0[1u];
            self->vectors[variant + 4u].f0[0u] = 0u;
            self->vectors[variant + 4u].f0[1u] = 0u;
            self->vectors[variant + 4u].capacity[0u] = 0u;
              // the asm's v0 is still the vector at this call
            func_08C06684(game, begin, end);
            if (begin != 0u) gt_libc_free(game, begin);
        }
        return;
    }
    // Element 0's +0x78 count: zero means the whole vector collapses to one element.
    object = holder->list;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x84u, {address_of(local_24), object, 0u});
    const u32 first = local_24;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, first, 0x78u, {first}).v0;
    gt_core_holder_destroy(game, &local_24);
    if (count == 0u) {
        // The four values start at 1.0f, then each of up to four children's +0x54 float replaces one of them.
        float_before(game, 1.0f);  // `mtc1 $at, $f0`: the register the values are stored from, and what a callee leaving f0 alone returns
        for (u32 slot = 0x60u; slot <= 0x6Cu; slot += 4u) put_float(game, frame.at(slot), 1.0f);
        u32 index = 0u;
        while (index != total && index != 4u) {
            const Ptr<Object_089DCE68_object> owner = holder->list;
            if (owner == 0u) gt_core_null_object_check(game);
            call_virtual(game, owner, 0x84u, {address_of(local_4), owner, index});
            const u32 child = local_4;
            if (child == 0u) gt_core_null_object_check(game);
            const float value = call_virtual(game, child, 0x54u, {child}).f0;
            put_float(game, frame.at(0x60u + index * 4u), value);
            ++index;
            gt_core_holder_destroy(game, &local_4);
        }
        // Exactly one element, written from the four values.
        float_before(game, 1.0f);  // `mtc1 $at, $f0` (089DD3D0)
        for (u32 slot = 0x40u; slot <= 0x4Cu; slot += 4u) put_float(game, frame.at(slot), 1.0f);
        {
            u32 fill = frame.at(0x40u);
            const u32 begin = self->vectors[variant + 4u].f0[0u];
            const u32 end = self->vectors[variant + 4u].f0[1u];
            const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
            // the helpers take the std::vector object, which starts at +0xC of the sequence object's vector block
            const Ptr<Object_089E8408_current> object = address_of(self->vectors[variant + 4u]);
            if (1u < size) erase_vector_range_2(game, object, begin + (1u << 4), end);
            else fill_insert_vec4(game, object, end, 1u - size, fill);
        }
        Vector4_assign(game, self->vectors[variant + 4u].f0[0u], values);
        return;
    }
    // One element per count: the fill value (8 floats, all 1.0f) is at sp+0x50.
    float_before(game, 1.0f);  // `mtc1 $at, $f0` (089DCF54)
    for (u32 slot = 0x50u; slot <= 0x6Cu; slot += 4u) put_float(game, frame.at(slot), 1.0f);
    {
        u32 fill = frame.at(0x50u);
        const u32 begin = self->vectors[variant + 4u].f0[0u];
        const u32 end = self->vectors[variant + 4u].f0[1u];
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
        // the helpers take the std::vector object, which starts at +0xC of the sequence object's vector block
        const Ptr<Object_089E8408_current> object = address_of(self->vectors[variant + 4u]);
        if (total < size) erase_vector_range_2(game, object, begin + (total << 4), end);
        else fill_insert_vec4(game, object, end, total - size, fill);
    }
    u32 index = 0u;
    do {
        const Ptr<Object_089DCE68_object> owner = holder->list;
        if (owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, owner, 0x84u, {address_of(local_28), owner, index});
        const u32 child = local_28;
        if (child == 0u) gt_core_null_object_check(game);
        const u32 kind = call_virtual(game, child, 0x7Cu, {child}).v0;
        if (kind == 3u) {
            {
                u32 owner = child;
                GT_LOCAL(u32, slot, 0x20u);
                call_virtual(game, owner, 0x84u, {address_of(slot), owner, 0u});
                const u32 child = slot;
                if (child == 0u) gt_core_null_object_check(game);
                const float value = call_virtual(game, child, 0x54u, {child}).f0;
                put_float(game, frame.at(0x60u), value);
                gt_core_holder_destroy(game, &slot);
            }
            {
                u32 owner = child;
                GT_LOCAL(u32, slot, 0x1Cu);
                call_virtual(game, owner, 0x84u, {address_of(slot), owner, 1u});
                const u32 child = slot;
                if (child == 0u) gt_core_null_object_check(game);
                const float value = call_slot(game, child, 0x54u, {child}).f0;
                put_float(game, frame.at(0x64u), value);
                gt_core_holder_destroy(game, &slot);
            }
            {
                u32 owner = child;
                GT_LOCAL(u32, slot, 0x18u);
                call_virtual(game, owner, 0x84u, {address_of(slot), owner, 2u});
                const u32 child = slot;
                if (child == 0u) gt_core_null_object_check(game);
                const float value = call_virtual(game, child, 0x54u, {child}).f0;
                put_float(game, frame.at(0x68u), value);
                gt_core_holder_destroy(game, &slot);
            }
            put_float(game, frame.at(0x6Cu), 1.0f);
        } else {
            // The original dispatches a second time through +0x7C for the other kinds (it does not reuse the
            // first result across the call).
            const u32 again = local_28;
            if (again == 0u) gt_core_null_object_check(game);
            if (call_virtual(game, again, 0x7Cu, {again}).v0 == 4u) {
                {
                    GT_LOCAL(u32, slot, 0x14u);
                    call_virtual(game, again, 0x84u, {address_of(slot), again, 0u});
                    const u32 child = slot;
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x60u), value);
                    gt_core_holder_destroy(game, &slot);
                }
                {
                    GT_LOCAL(u32, slot, 0x10u);
                    call_virtual(game, again, 0x84u, {address_of(slot), again, 1u});
                    const u32 child = slot;
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x64u), value);
                    gt_core_holder_destroy(game, &slot);
                }
                {
                    GT_LOCAL(u32, slot, 0xCu);
                    call_virtual(game, again, 0x84u, {address_of(slot), again, 2u});
                    const u32 child = slot;
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x68u), value);
                    gt_core_holder_destroy(game, &slot);
                }
                {
                    GT_LOCAL(u32, slot, 8u);
                    call_virtual(game, again, 0x84u, {address_of(slot), again, 3u});
                    const u32 child = slot;
                    if (child == 0u) gt_core_null_object_check(game);
                    const float value = call_virtual(game, child, 0x54u, {child}).f0;
                    put_float(game, frame.at(0x6Cu), value);
                    gt_core_holder_destroy(game, &slot);
                }
            }
        }
        Vector4_assign(game, self->vectors[variant + 4u].f0[0u] + (index << 4), values);
        ++index;
        gt_core_holder_destroy(game, &local_28);
    } while (index != total);
}

// mImageShape_copy_from(self, other): the copy assignment of an object. mWidget_copy_from(self, other) first; a null `other` ends there (v0 = that answer). Otherwise self[0xE8] = other[0xE8]; for the two blocks of three vectors at 0xEC, 0x104 (assign_float_pair_vector(self + k, other + k) when they differ) and 0x11C (assign_vec4_vector), twice with a step of 0xC; String_assign(self + 0x134, other + 0x134);
// the flag bits 0-6 of self[0x140] come from other[0x140] and bits 7-12 are cleared; self[0x144] = other[0x144]; the members at 0x150, 0x170 and 0x190 are assigned with Vector4_assign(self + k, other + k) when they differ, each followed by self[k + 0x10] = other[k + 0x10]; self[0x1B0] / self[0x1B4] = other's, self[0x1B8] and self[0x1BC] = 0. v0 = the last call's answer, or other[0x144] when no call ran after it.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (other == 0u) return;`; `if (a != a_other) (void)call_set(rt, ctx, 0x08C07E24u, {a, a_other});`; `if (b != b_other) (void)call_set(rt, ctx, 0x08C07E24u, {b, b_other});`; `if (c != c_other) (void)call_set(rt, ctx, 0x08C070FCu, {c, c_other});`; `if (member != member_other) {`; `if (self + offset != other + offset) {`
GT_FUNCTION(0x089DDA80u, mImageShape_copy_from, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_0896E9F4_1> other)) {
    GT_FRAME(0x30u);
    mWidget_copy_from(game, pointer_cast<Object_08808D54>(self), other);
    if (other == 0u) return;
    const u32 answer = other->color.begin;
    self->digit_count = answer;
    Ptr<Object_089E8408_current> a = self + 0xECu;
    u32 a_other = other + 0xECu;
    u32 b = self + 0x104u;
    u32 b_other = other + 0x104u;
    u32 c = self + 0x11Cu;
    u32 c_other = other + 0x11Cu;
    for (unsigned i = 0u; i != 2u; ++i, ++a, a_other += 0xCu, b += 0xCu, b_other += 0xCu, c += 0xCu, c_other += 0xCu) {
        if (a != a_other) (void)assign_float_pair_vector(game, a, a_other);
        if (b != b_other) (void)assign_float_pair_vector(game, b, b_other);
        if (c != c_other) (void)assign_vec4_vector(game, c, c_other);
    }
    String_assign(game, address_of(self->image_path), other + 0x134u);
    u32 flags = (word(game, self + 0x140u) & ~0x7Fu) | (bits(other->style.f50) & 0x7Fu);
    put(game, self + 0x140u, flags);
    Ptr<Object_08A0B050> member = address_of(self->color);
    Ptr<Object_089DDA80_member_other> member_other = other + 0x150u;
    if (member != member_other) {
        Vector4_assign(game, member, member_other);
        member->color_index = member_other->color_index;
        flags = word(game, self + 0x140u);
    }
    flags &= ~(0x3Fu << 7);
    put(game, self + 0x140u, flags);
    const u32 answer_2 = other->style.f54;
    put(game, self + 0x144u, answer_2);
    if (member != member_other) {
        Vector4_assign(game, member, member_other);
        member->color_index = member_other->color_index;
    }
    for (const u32 offset : {0x170u, 0x190u}) {
        if (self + offset != other + offset) {
            Vector4_assign(game, self + offset, other + offset);
            put(game, self + offset + 0x10u, word(game, other + offset + 0x10u));
        }
    }
    const u32 f1 = other->style.fC4;
    const u32 f0 = other->style.fC0;
    self->reload_flag = 0u;
    bits(self->shadow_dx) = f0;
    bits(self->shadow_dy) = f1;
    self->f1BC = 0u;
}

// get_vertex_count(this) -> the item count (8-byte items) of one of two vectors at +0xEC / +0xF8, chosen
// by bit 7 of the word at +0x140.
GT_FUNCTION(0x089DDC94u, get_vertex_count, Word, (Game &game, Ptr<mImageShape> window)) {
    const u32 which = (word(game, window + 0x140u) >> 7) & 1u;
    return static_cast<u32>(static_cast<s32>(window->vertex_buffers[which].f0[1u] - window->vertex_buffers[which].f0[0u]) >> 3);
}

// 0x089DDCC4 (a0 = the output list, a1 = the object; v0 = the output list): the object's flag bit 7 of +0x140 selects one of two 12-byte descriptors from +0xE0 (the list of
// 8-byte entries at object + 12 * bit + 0xEC .. +0xF0, the float table at that first word). A string list of that many entries is created on the frame
// (0x08A98C1C(list, count)); for each entry a list of two strings is created, its two strings are the float pair of the entry formatted with 0x08A87EEC (assigned to the
// string slots at +0x14 and +0x14 + 4 of the pair, 0x08A5BAD8 unless it already is the target), and the pair itself becomes entry i of the list (+0x14 + 4 * i). The list is
// then copied into the output (0x08A76ABC) and released (0x08A5B9EC); every temporary goes through 0x08A5B9EC.
GT_FUNCTION(0x089DDCC4u, get_vertices_as_array, Void, (Game &game, u32 output, Ptr<Object_089DDCC4_1> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, list, 8u);
    GT_LOCAL(u32, pair_value_2, 0xCu);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, other, 0u);
    const auto descriptor = [&]() -> u32 { return object + 12u * ((object->descriptor_index >> 7) & 1u); };
    const u32 first_entry = word(game, descriptor() + 0xE0u + 0xCu);
    const u32 count = static_cast<u32>((static_cast<s32>(word(game, descriptor() + 0xE0u + 0x10u) - first_entry)) >> 3);
    ArrayObject_make(game, &list, count);
    if (count != 0u) {
        u32 i = 0u;
        do {
            const u32 offset = i << 3;
            ArrayObject_make(game, &pair_value_2, 2u);
            const Ptr<float> floats = word(game, descriptor() + 0xECu) + offset;
            const u32 slot = word(game, pair_value_2 + 0x14u);
            const float x_value = *floats;
            adhoc_new_float_object(game, address_of(text), x_value);
            if (slot != address_of(text)) gt_core_holder_reset(game, slot, text);
            gt_core_holder_destroy(game, &text);
            const Ptr<Object_089DDCC4_pair_value> pair_value = pair_value_2;
            const u32 slot_b = pair_value->f14 + 4u;
            const Ptr<Object_089DDCC4_floats_b> floats_b = offset + word(game, descriptor() + 0xECu);
            const float y_value = floats_b->f4;
            adhoc_new_float_object(game, address_of(other), y_value);
            if (slot_b != address_of(other)) gt_core_holder_reset(game, slot_b, other);
            gt_core_holder_destroy(game, &other);
            const u32 target = (i << 2) + word(game, list + 0x14u);
            ++i;
            if (target != address_of(pair_value_2)) gt_core_holder_reset(game, target, pair_value_2);
            gt_core_holder_destroy(game, &pair_value_2);
        } while (i < count);
    }
    Holder_copy_3(game, output, &list);
    gt_core_holder_destroy(game, &list);
}

// Element count of the vector picked by one flag bit.
GT_FUNCTION(0x089DDE74u, get_texcoord_count, Word, (Game &game, Ptr<Object_089DDE74> self)) {
    const u32 which = (self->texcoord_list_index >> 8) & 1u;
    const Ptr<Object_089DDE74_list> list = address_of(self->f100[which]);
    const u32 begin = list->begin_index;
    const u32 end = list->f8;
    return static_cast<u32>(static_cast<s32>(end - begin) >> 3);
}

// 0x089DDEA4 (a0 = the output list, a1 = the object; v0 = the output list): the object's flag bit 8 of +0x140 selects one of two 12-byte descriptors from +0x100 (the list of
// 8-byte entries at object + 12 * bit + 0x104 .. +0x108, the float table at that first word). A string list of that many entries is created on the frame
// (0x08A98C1C(list, count)); for each entry a list of two strings is created, its two strings are the float pair of the entry formatted with 0x08A87EEC (assigned to the
// string slots at +0x14 and +0x14 + 4 of the pair, 0x08A5BAD8 unless it already is the target), and the pair itself becomes entry i of the list (+0x14 + 4 * i). The list is
// then copied into the output (0x08A76ABC) and released (0x08A5B9EC); every temporary goes through 0x08A5B9EC.
GT_FUNCTION(0x089DDEA4u, get_texcoords_as_array, Void, (Game &game, u32 output, Ptr<Object_089DDEA4_1> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, list, 8u);
    GT_LOCAL(u32, pair_value_2, 0xCu);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, other, 0u);
    const auto descriptor = [&]() -> u32 { return object + 12u * ((object->descriptor_index >> 8) & 1u); };
    const u32 first_entry = word(game, descriptor() + 0x104u);
    const u32 count = static_cast<u32>((static_cast<s32>(word(game, descriptor() + 0x100u + 8u) - first_entry)) >> 3);
    ArrayObject_make(game, &list, count);
    if (count != 0u) {
        u32 i = 0u;
        do {
            const u32 offset = i << 3;
            ArrayObject_make(game, &pair_value_2, 2u);
            const Ptr<float> floats = word(game, descriptor() + 0x104u) + offset;
            const u32 slot = word(game, pair_value_2 + 0x14u);
            const float x_value = *floats;
            adhoc_new_float_object(game, address_of(text), x_value);
            if (slot != address_of(text)) gt_core_holder_reset(game, slot, text);
            gt_core_holder_destroy(game, &text);
            const Ptr<Object_089DDEA4_pair_value> pair_value = pair_value_2;
            const u32 slot_b = pair_value->f14 + 4u;
            const Ptr<Object_089DDEA4_floats_b> floats_b = offset + word(game, descriptor() + 0x104u);
            const float y_value = floats_b->f4;
            adhoc_new_float_object(game, address_of(other), y_value);
            if (slot_b != address_of(other)) gt_core_holder_reset(game, slot_b, other);
            gt_core_holder_destroy(game, &other);
            const u32 target = (i << 2) + word(game, list + 0x14u);
            ++i;
            if (target != address_of(pair_value_2)) gt_core_holder_reset(game, target, pair_value_2);
            gt_core_holder_destroy(game, &pair_value_2);
        } while (i < count);
    }
    Holder_copy_3(game, output, &list);
    gt_core_holder_destroy(game, &list);
}

// resize_vertices(effect, n): as resize_texture_coords for the first list (bit 7; +0xEC / +0xF8).
GT_FUNCTION(0x089DE054u, resize_vertices, Void, (Game &game, Ptr<mImageShape> effect, u32 value)) {
    const u32 pick = (word(game, effect + 320u) >> 7) & 1u;
    {
        Ptr<Object_089E8408_current> vector = effect + 224u + pick * 12u + 12u;
        u32 n = value;
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08BF1768_3, local_0, 0u);
        const Ptr<Object_089DCCD0_begin> begin = vector->f0[0u];
        const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
        const auto size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        if (n < size) erase_float_pairs(game, vector, address_of(begin->float_pairs[n]), pointer_cast<Object_08BF1080_2>(end));
        else fill_insert_float_pairs(game, vector, pointer_cast<Object_08BF0DA0>(end), n - size, &local_0);
    }
}

// resize_texture_coords(effect, n): resizes the effect's current second list (by bit 8 of +0x140; +0x104 / +0x110)
// to n (resize_pairs).
GT_FUNCTION(0x089DE1BCu, resize_texture_coords, Void, (Game &game, Ptr<mImageShape> effect, u32 value)) {
    const u32 pick = (word(game, effect + 320u) >> 8) & 1u;
    {
        Ptr<Object_089E8408_current> vector = effect + 256u + pick * 12u + 4u;
        u32 n = value;
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08BF1768_3, local_0, 0u);
        const Ptr<Object_089DCCD0_begin> begin = vector->f0[0u];
        const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
        const auto size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        if (n < size) erase_float_pairs(game, vector, address_of(begin->float_pairs[n]), pointer_cast<Object_08BF1080_2>(end));
        else fill_insert_float_pairs(game, vector, pointer_cast<Object_08BF0DA0>(end), n - size, &local_0);
    }
}

// Refills one of the object's two vectors of float pairs (the one the selector at +0x140 picks) from the object in `holder`:
// one pair per element of it (virtual 0x7C counts, 0x84 gets an element, 0x54 reads a float). With no elements, empties the vector.
GT_FUNCTION(0x089DE324u, set_texture_coords_from_list, Void, (Game &game, Ptr<Object_089DE324> self, Ptr<Object_089DE324_1> holder)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    put(game, frame.at(0x30u), holder);
    const u32 bit = ((self->texture_coord_list_index ^ 0x100u) >> 8) & 1u;
    u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
    if (count == 0u) {
        put(game, frame.at(0x18u), 0u);
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x20u), 0u);
        put(game, frame.at(0x18u), self->texture_coord_lists[bit].f0[0u]);
        self->texture_coord_lists[bit].f0[0u] = 0u;
        put(game, frame.at(0x1Cu), self->texture_coord_lists[bit].f0[1u]);
        self->texture_coord_lists[bit].f0[1u] = 0u;
        put(game, frame.at(0x20u), self->texture_coord_lists[bit].capacity[0u]);
        self->texture_coord_lists[bit].capacity[0u] = 0u;
        func_08BF0BF0(game, word(game, frame.at(0x18u)), word(game, frame.at(0x1Cu)));
        const u32 old_begin = word(game, frame.at(0x18u));
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        return;
    }
    const Ptr<Object_089E8408_current> vector = address_of(self->texture_coord_lists[bit]);
    const Ptr<Object_089DCCD0_begin> begin = vector->f0[0u];
    const u32 elements = static_cast<u32>(static_cast<s32>(vector->f0[1u] - begin) >> 3);
    if (count < elements) {
        erase_float_pairs(game, vector, address_of(begin->float_pairs[count]), vector->f0[1u]);
    } else {
        fill_insert_float_pairs(game, vector, vector->f0[1u], count - elements, frame.at(0x10u));
    }
    for (u32 index = 0u; index != count; ++index) {
        object = word(game, word(game, frame.at(0x30u)));
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x84u, {address_of(local_C), object, index});
        const Ptr<Object_08BF1070> first_entry = vector->f0[0u] + index * 8u;
        const u32 current = local_C;
        if (current == 0u) gt_core_null_object_check(game);
        call_virtual(game, current, 0x84u, {address_of(local_8), current, 0u});
        const u32 first_value = local_8;
        if (first_value == 0u) gt_core_null_object_check(game);
        first_entry->f0 = call_slot(game, first_value, 0x54u, {first_value}).f0;
        gt_core_holder_destroy(game, &local_8);
        const Ptr<Object_08BF1070> second_entry = vector->f0[0u] + index * 8u;
        const u32 writer = local_C;
        if (writer == 0u) gt_core_null_object_check(game);
        call_virtual(game, writer, 0x84u, {address_of(local_4), writer, 1u});
        const u32 second_value = local_4;
        if (second_value == 0u) gt_core_null_object_check(game);
        second_entry->f4 = call_virtual(game, second_value, 0x54u, {second_value}).f0;
        gt_core_holder_destroy(game, &local_4);
        gt_core_holder_destroy(game, &local_C);
    }
}

// 0x089DE688: constructor-shaped. Calls 0x0896BDF8(this), sets the vtables, clears three record tables, then two
// 0x089E4BB8 sub-inits, and fills the four slots at +0x150..+0x1B8. v0 = the masked word at +0x140.
GT_FUNCTION(0x089DE688u, mImageShape_construct_2, Word, (Game &game, Ptr<mImageShape> self)) {
    constexpr u32 kOneFloat = 0x3F800000u;
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mImageShape;
    self->f38 = methods_08CBC970;
    self->digit_count = g_default_digit_count;
    for (u32 i = 0; i < 2u; ++i) {  // three words each, 0x0C stride, from +0xEC
        const Ptr<Object_089E8408_current> at = self + 0xECu + 0x0Cu * i;
        at->f0[0u] = 0u;
        at->f0[1u] = 0u;
        at->capacity[0u] = 0u;
    }
    for (u32 i = 0; i < 2u; ++i) {  // from +0x104
        const Ptr<Object_089E8408_current> at = self + 0x104u + 0x0Cu * i;
        at->f0[0u] = 0u;
        at->f0[1u] = 0u;
        at->capacity[0u] = 0u;
    }
    for (u32 i = 0; i < 2u; ++i) {  // from +0x11C
        const Ptr<Object_089E8408_current> at = self + 0x11Cu + 0x0Cu * i;
        at->f0[0u] = 0u;
        at->f0[1u] = 0u;
        at->capacity[0u] = 0u;
    }
    self->image_path = &g_empty_string_table;
    func_089E4BB8(game, self + 0x138u);
    func_089E4BB8(game, self + 0x13Cu);
    // ins v0, zero, 2, 11: clear bits 2..12 of the word at +0x140, after or-ing 3 into it.
    const u32 flags = (word(game, self + 0x140u) | 3u) & ~0x1FFCu;
    put(game, self + 0x140u, flags);
    put(game, self + 0x144u, 0u);
    bits(self->color.red) = kOneFloat;
    bits(self->color.green) = kOneFloat;
    bits(self->color.blue) = kOneFloat;
    bits(self->color.alpha) = kOneFloat;
    self->color.color_index = 0xFFFFFFFFu;
    self->color.f20.f0 = 0u;
    self->color.f20.f4 = 0u;
    self->color.f20.f8 = 0u;
    self->color.f20.fC = kOneFloat;
    self->color.f20.f10 = 0xFFFFFFFFu;
    self->f190.f0 = 0u;
    self->f190.f4 = 0u;
    self->f190.f8 = 0u;
    bits(self->f190.fC) = kOneFloat;
    self->f190.f10 = 0xFFFFFFFFu;
    self->reload_flag = 0u;
    self->shadow_dx = 0.0f;
    self->f1BC = 0u;
    self->shadow_dy = 0.0f;
    return flags;
}

GT_FUNCTION(0x089DE920u, mImageShape_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mImageShape> object = allocate_memory(game, 0x1C0u, 0x4u);
    mImageShape_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x089DE970u, mImageShape_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mImageShape_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089DE9B0u, mImageShape_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mImageShape> object = allocate_memory(game, 0x1C0u, 4u);
    mImageShape_construct(game, object);
    put(game, block, object);
    return Holder_copy_7(game, out, block);
}

GT_FUNCTION(0x089DF9E4u, mImageFace_the_class, Word, (Game &game)) {
    return g_m_image_face_class;
}

GT_FUNCTION(0x089DF9F0u, mImageFace_holder_class, Word, (Game &game)) {
    return mImageFace_the_class(game);
}

GT_FUNCTION(0x089DF9F8u, mImageFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_image_face_class = result;
    return result;
}

GT_FUNCTION(0x089DFA1Cu, mImageFace_forget_class, Word, (Game &game)) {
    g_m_image_face_class = 0u;
    return ((data_image_face_class_id) & 0xFFFF0000u);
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

GT_FUNCTION(0x089DFA40u, mImageFace_call_member, Word, (Game &game, u32 self, Ptr<Object_089DFA40_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed_data;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089DFA40_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089DFA40_slot> slot = object->slot_base + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Address of the index-th 8-byte entry at +0x1E8.
GT_FUNCTION(0x089DFA7Cu, func_089DFA7C, Word, (Game &, u32 object, u32 index)) {
    return (index << 3) + object + 0x1E8u;
}

GT_FUNCTION(0x089DFA8Cu, func_089DFA8C, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x089DFA9Cu, func_089DFA9C, Float, (Game &)) {
    return 1.0f;
}

// func_089DFAAC / func_089DFAC0(this, int *a, int *b): the byte pairs at +0x208 / +0x20A.
GT_FUNCTION(0x089DFAACu, func_089DFAAC, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089DFAAC_1> first_out, Ptr<u32> second_out)) {
    const u32 first = self->f208;
    first_out->f0 = first;
    const u32 second = self->f209;
    *second_out = second;
}

// The byte pair at +0x20A.
GT_FUNCTION(0x089DFAC0u, func_089DFAC0, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089DFAC0_1> first_out, Ptr<u32> second_out)) {
    const u32 first = self->f20A;
    first_out->f0 = first;
    const u32 second = self->f20B;
    *second_out = second;
}

} // namespace gt::game
