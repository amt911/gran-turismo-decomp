// Functions from 08AFC000 on, in address order.
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/textures.hpp"
#include "gt/render/transforms.hpp"

#include <array>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// is_inside_any_tetrahedron (a0 = n, a1 = a value passed on, a2 = p, a3 = q): a triple search over i < j < k < n. The indices equal to q are skipped and
// those equal to p are skipped too (a j equal to p also moves on past it); each triple goes to is_point_in_tetrahedron with (a1, p, i, j, k, q) and the
// first accepted triple answers 1, otherwise 0.
GT_FUNCTION(0x08AFC230u, is_inside_any_tetrahedron, Word, (Game &game, s32 count, Ptr<Vector3> test_arg, s32 p, s32 q)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = test_arg;
    for (s32 i = 0; i < count;) {
        if (i == q) {
            ++i;
            continue;
        }
        const s32 next = i + 1;
        if (i == p || !(next < count)) {
            i = next;
            continue;
        }
        for (s32 j = next; j < count;) {
            if (j == q) {
                ++j;
                continue;
            }
            const s32 after = j + 1;
            if (j == p || !(after < count)) {
                j = after;
                continue;
            }
            for (s32 k = after; k != count; ++k) {
                if (k == q || k == p) continue;
                const u32 hit = is_point_in_tetrahedron(game, test_arg, static_cast<u32>(p), static_cast<u32>(i), static_cast<u32>(j), static_cast<u32>(k), static_cast<u32>(q));
                if (hit != 0u) {
                    return 1u;
                }
            }
            j = after;
        }
        i = next;
    }
    return 0u;
}

GT_FUNCTION(0x08AFC458u, func_08AFC458, Void, (Game &)) {
}

// 0x08AFC460: 0x08AFC360(a local 0x50-byte block at sp, caller's a0, caller's a1); a2 receives a1 and a1 receives a0
// before the delay slot hands sp over as a0.
GT_FUNCTION(0x08AFC460u, mark_outside_pairs_with_buffer, Void, (Game &game, u32 first, Ptr<Vector3> second)) {
    GT_FRAME(0x50u);
    mark_pairs_outside_tetrahedra(game, frame.at(0u), first, second);
}

// Calls the object's virtual slot 0x18, sets the colour and fills a rectangle whose left, top, width and height are
// given as factors of the object's width and height.
GT_FUNCTION(0x08AFC484u, fill_relative_rectangle, Word, (Game &game, Ptr<Object_08AFC484> self, float left, float top, float width, float height, float colour_1, float colour_2, float colour_3, float colour_4)) {
    GT_FRAME(0x30u);
    disable_render_states(game);
    const Ptr<Object_08AFC484_vtable> vtable = self->method_table;
    call_pointer(game, vtable->f18, {self});
    render::set_colour_from(game, colour_1, colour_2, colour_3, colour_4);
    const float object_width = static_cast<float>(static_cast<s32>(self->width));
    const float object_height = static_cast<float>(static_cast<s32>(self->height));
    const float x = hot::psp_mul(object_width, left);
    const float y = hot::psp_mul(object_height, top);
    const float x_end = x + hot::psp_mul(object_width, width);
    const float y_end = y + hot::psp_mul(object_height, height);
    frame.close();
    return render::fill_rectangle_in_space(game, x, y, x_end, y_end);
}

// Reverses the bytes of each word of an array.
GT_FUNCTION(0x08AFC784u, swap_word_bytes, Void, (Game &game, Ptr<Object_08AFC784> at, u32 count)) {
    if (count == 0u) return;
    for (u32 i = 0; i != count; ++i, ++at) {
        const u8 b0 = at->byte0;
        const u8 b3 = at->byte3;
        const u8 b1 = at->byte1;
        const u8 b2 = at->byte2;
        at->byte0 = b3;
        at->byte3 = b0;
        at->byte1 = b2;
        at->byte2 = b1;
    }
}

// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// 0x08AFC7C8 (a0 = the object, a1 = a byte, a2 = an optional name): walk the table at +0x1C (0x16 = its count as an
// unsigned half, entries of 0xC bytes, the count re-read every pass). With a name, an entry whose first word 0x08B35FD8
// matches is skipped; otherwise 0x08AFC8C8(self, its signed half at +0xA) and 0x08AFC8B8(that, 0x47) run, and a non-null
// answer gets the byte stored at +0xD.
GT_FUNCTION(0x08AFC7C8u, set_named_entry_byte, Void, (Game &game, Ptr<Object_08AFC7C8> self, u32 byte, Ptr<u8> name)) {
    GT_FRAME(0x20u);
    u32 offset = 0;
    u32 index = 0;
    for (; index < u32(self->entry_count); ++index, offset += 0xCu) {
        const Ptr<Object_08AFC7C8_entry> entry = self->entries + offset;
        if (name != 0u && gt_libc_strcmp(game, entry->f0, name) != 0u) continue;
        func_08AFC8C8(game);
        const Ptr<Object_08AFC7C8_target> target = func_08AFC8B8(game);
        if (target != 0u) target->fD = static_cast<u8>(byte);
    }
    if (index != 0u) {} // the failed loop test
}

GT_FUNCTION(0x08AFC8A8u, func_08AFC8A8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8B0u, func_08AFC8B0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8B8u, func_08AFC8B8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8C0u, func_08AFC8C0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8C8u, func_08AFC8C8, Word, (Game &)) {
    return 0u;
}

// 0x08AFC8D0: equal when [self+4] == [object+4]. Then p = [self], q = [object]: p == 0 gives (q == 0), p != 0 gives
// (q != 0 and 0x08B35FD8(p, q) == 0). Returns 0 or 1.
GT_FUNCTION(0x08AFC8D0u, is_equal_to_2, Word, (Game &game, Ptr<Object_08AFC8D0> self, Ptr<Object_08AFC8D0_1> object)) {
    GT_FRAME(0x10u);
    if (self->f4 != object->f4) {
        return 0u;
    }
    const Ptr<u8> p = self->name;
    const Ptr<u8> q = object->name;
    if (p == 0u) {
        return (q != 0u) ? 0u : 1u;
    }
    if (q == 0u) {
        return 0u;
    }
    const u32 r = gt_libc_strcmp(game, p, q);
    return (r == 0u) ? 1u : 0u;
}

// ---- 0x08AFC92C: compare self->+4 with other_record->+4; different -> sltu; equal -> when self->+0 is set,
// 0x08B35FD8(self->+0, other_record->+0) >> 31 (unsigned), else 0. v0 = that. ----
GT_FUNCTION(0x08AFC92Cu, is_record_less_by_field_and_name, Word, (Game &game, Ptr<Object_08AFC92C> self, Ptr<Object_08AFC92C_1> other_record)) {
    GT_FRAME(0x10u);
    const u32 left = self->f4;
    const u32 right = other_record->f4;
    u32 result = 0u;
    if (left != right) {
        result = left < right ? 1u : 0u;
    } else {
        const Ptr<u8> object = self->name;
        const Ptr<u8> other = other_record->name;
        if (object != 0u) result = gt_libc_strcmp(game, object, other) >> 31u;
    }
    return result;
}

GT_FUNCTION(0x08AFC99Cu, func_08AFC99C, Word, (Game &game, Ptr<Object_08AFC99C> self)) {
    return self->f0 + 0x8CB7BBADu == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AFC9B4u, func_08AFC9B4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFC9BCu, func_08AFC9BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9C4u, func_08AFC9C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9CCu, func_08AFC9CC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9D4u, func_08AFC9D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9DCu, func_08AFC9DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9E4u, func_08AFC9E4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFC9ECu, func_08AFC9EC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFC9F4u, func_08AFC9F4, Void, (Game &game, Ptr<u32> destination)) {
    *destination = 0x73484453u;
}

GT_FUNCTION(0x08AFCA04u, func_08AFCA04, Void, (Game &game, Ptr<u32> destination)) {
    *destination = 0x53484453u;
}

GT_FUNCTION(0x08AFCA14u, func_08AFCA14, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA1Cu, func_08AFCA1C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA24u, func_08AFCA24, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA2Cu, func_08AFCA2C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA34u, func_08AFCA34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCA3Cu, func_08AFCA3C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCA44u, func_08AFCA44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA4Cu, func_08AFCA4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA54u, func_08AFCA54, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA5Cu, func_08AFCA5C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA64u, func_08AFCA64, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA6Cu, func_08AFCA6C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA74u, func_08AFCA74, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA7Cu, func_08AFCA7C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA84u, func_08AFCA84, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA8Cu, func_08AFCA8C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA94u, func_08AFCA94, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA9Cu, func_08AFCA9C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAA4u, func_08AFCAA4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAACu, func_08AFCAAC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAB4u, func_08AFCAB4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCABCu, func_08AFCABC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCAC4u, func_08AFCAC4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCACCu, func_08AFCACC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAD4u, func_08AFCAD4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCADCu, func_08AFCADC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAE4u, func_08AFCAE4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAECu, func_08AFCAEC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAF4u, func_08AFCAF4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAFCu, func_08AFCAFC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB04u, func_08AFCB04, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB0Cu, func_08AFCB0C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB14u, func_08AFCB14, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB1Cu, func_08AFCB1C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB24u, func_08AFCB24, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB2Cu, func_08AFCB2C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB34u, func_08AFCB34, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB3Cu, func_08AFCB3C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB44u, func_08AFCB44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB4Cu, func_08AFCB4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB54u, func_08AFCB54, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCB5Cu, func_08AFCB5C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08AFCB64u, func_08AFCB64, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB6Cu, func_08AFCB6C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB74u, func_08AFCB74, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB7Cu, func_08AFCB7C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB84u, func_08AFCB84, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB8Cu, func_08AFCB8C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB94u, func_08AFCB94, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08AFCB9Cu, func_08AFCB9C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBA4u, func_08AFCBA4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBACu, func_08AFCBAC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBB4u, func_08AFCBB4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBBCu, func_08AFCBBC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBC4u, func_08AFCBC4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBCCu, func_08AFCBCC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBD4u, func_08AFCBD4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBDCu, func_08AFCBDC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBE4u, func_08AFCBE4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBECu, func_08AFCBEC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCBF4u, func_08AFCBF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCBFCu, func_08AFCBFC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC04u, func_08AFCC04, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC0Cu, func_08AFCC0C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC14u, func_08AFCC14, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC1Cu, func_08AFCC1C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC24u, func_08AFCC24, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC2Cu, func_08AFCC2C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC34u, func_08AFCC34, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC3Cu, func_08AFCC3C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC44u, func_08AFCC44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC4Cu, func_08AFCC4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC54u, func_08AFCC54, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC5Cu, func_08AFCC5C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC64u, func_08AFCC64, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08AFCC6Cu, func_08AFCC6C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC74u, func_08AFCC74, Void, (Game &)) {
}

// Clears 64 records of six entries, two groups of pairs and one last record.
GT_FUNCTION(0x08AFCC7Cu, clear_all_records, Void, (Game &game, Ptr<Object_08AFCC7C> self)) {
    const auto clear_entries = [&](Ptr<Object_08AFCC7C_first_clear_entries> first) {
        for (u32 i = 0; i < 6u; ++i) put8(game, first + i * 0x28u, 0u);
    };
    u32 record = self;
    for (u32 i = 0; i < 64u; ++i, record += 0x1C8u) {
        put(game, record + 0x0u, 0u);
        clear_entries(record + 0x8u);
        put(game, record + 0xF8u, 0u);
    }
    self->f7330 = 0u;
    Ptr<Object_08AFCC7C_group> group = address_of(self->group);
    for (u32 i = 0; i < 2u; ++i, ++group) {
        group->f30 = 0u;
        clear_entries(address_of(group->f38));
        group->f38.fF0 = 0u;
        put(game, group + 0x1F8u, 0u);
        clear_entries(address_of(group->f200));
        group->f200.fF0 = 0u;
    }
    self->f7CD0 = 0u;
    self->f7CCC = 0u;
    self->f7CC8 = 0u;
    self->f7CD8 = 0u;
    clear_entries(address_of(self->f7CE0));
    self->f7CE0.fF0 = 0u;
}

// clear_all_records with other constants:
GT_FUNCTION(0x08AFCD58u, clear_all_records_2, Void, (Game &game, Ptr<Object_08AFCD58> self)) {
    const auto clear_entries = [&](Ptr<Object_08AFCD58_first_clear_entries> first) {
        for (u32 i = 0; i < 6u; ++i) put8(game, first + i * 0x28u, 0u);
    };
    u32 record = self;
    for (u32 i = 0; i < 64u; ++i, record += 0x1C8u) {
        put(game, record + 0x0u, 0u);
        clear_entries(record + 0x8u);
        put(game, record + 0xF8u, 0u);
    }
    self->f7330 = 0u;
    Ptr<Object_08AFCD58_group> group = address_of(self->group);
    for (u32 i = 0; i < 2u; ++i, ++group) {
        group->f30 = 0u;
        clear_entries(address_of(group->f38));
        group->f38.fF0 = 0u;
        put(game, group + 0x1F8u, 0u);
        clear_entries(address_of(group->f200));
        group->f200.fF0 = 0u;
    }
    self->f7CD0 = 0u;
    self->f7CCC = 0u;
    self->f7CC8 = 0u;
    self->f7CD8 = 0u;
    clear_entries(address_of(self->f7CE0));
    self->f7CE0.fF0 = 0u;
}

GT_FUNCTION(0x08AFCE34u, func_08AFCE34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCE3Cu, func_08AFCE3C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE44u, func_08AFCE44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE4Cu, func_08AFCE4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE54u, func_08AFCE54, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE5Cu, func_08AFCE5C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE64u, func_08AFCE64, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCE6Cu, func_08AFCE6C, Word, (Game &game, Ptr<Object_08AFCE6C> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AFCE74u, func_08AFCE74, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08AFCE7Cu, func_08AFCE7C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE84u, func_08AFCE84, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE8Cu, func_08AFCE8C, Void, (Game &)) {
}

// Points self at the source record: the pointer goes to word 0, then fields +4..+0x1C are copied (source +0x10..+0x1C land at +0xC..+0x18). Leaves v0/v1 as the last copied words.
GT_FUNCTION(0x08AFCE94u, set_source, Void, (Game &game, Ptr<Object_08AFCE94> self, Ptr<Object_08AFCE94_1> source)) {
    self->source = source;
    if (source == 0u) return;
    self->f4 = source->y;
    self->f8 = source->x;
    self->left = source->left;
    self->top = source->f14;
    const u32 answer = source->width;
    bits(self->width) = answer;
    const u32 value = source->height;
    bits(self->height) = value;
}

// set_source with other constants:
GT_FUNCTION(0x08AFCFACu, set_source_2, Void, (Game &game, Ptr<Object_08AFCFAC> self, Ptr<Object_08AFCFAC_1> source)) {
    self->f0 = source;
    if (source == 0u) return;
    self->f4 = source->f4;
    self->f8 = source->f8;
    self->fC = source->f10;
    self->f10 = source->f14;
    const u32 answer = source->f18;
    self->f14 = answer;
    const u32 value = source->f1C;
    self->f18 = value;
}

// apply_size_and_rectangle_2(this): the object at +0x0 gets +0x4 / +0x8 and its virtual +0x34 twice — (0, 0, +0x4,
// +0x8) then (+0xC, +0x10, +0x14, +0x18).
GT_FUNCTION(0x08AFD06Cu, apply_size_and_rectangle_2, Void, (Game &game, Ptr<Object_08AFD06C> self)) {
    const Ptr<Object_08AFD06C_again> object = self->f0;
    if (object == 0u) return;
    object->width = self->width;
    object->f8 = self->height;
    {
        GT_FRAME(0x10u);
        call_pointer(game, object->answer->f34, {object, 0u, 0u, self->width, self->height});
    }
    const Ptr<Object_08AFD06C_again> again = self->f0;
    const Ptr<Object_08AFD06C_answer> answer = again->answer;
    call_address(game, answer->f34, {again, self->fC, self->f10, self->f14, self->f18});
}

// self->f0 is 0 when x and y are 0 and a, b, c, d are all 1 (nothing to transform), else 1. The four records from +0x4 are set up from the
// four sources (from 0 when nothing is to be transformed); the first two then get x, y, a, b and the last two a * c, b * d.
GT_FUNCTION(0x08AFD0ECu, set_up_transformed_sources, Void, (Game &game, Ptr<Object_08AFD0EC> self, u32 first_source, u32 second_source, u32 third_source, u32 fourth_source, float x, float y, float a, float b, float c, float d)) {
    GT_FRAME(0x50u);
    const float ac = hot::psp_mul(a, c);
    const float bd = hot::psp_mul(b, d);
    const bool identity = x == 0.0f && y == 0.0f && a == 1.0f && b == 1.0f && c == 1.0f && d == 1.0f;
    self->is_non_identity = identity ? 0u : 1u;
    set_source(game, address_of(self->first_source), identity ? 0u : first_source);
    // the flag is read again after each call
    set_source(game, address_of(self->second_source), self->is_non_identity != 0u ? second_source : 0u);
    set_source(game, address_of(self->third_source), self->is_non_identity != 0u ? third_source : 0u);
    set_source(game, address_of(self->fourth_source), self->is_non_identity != 0u ? fourth_source : 0u);
    apply_scaled_rectangle(game, address_of(self->first_source), x, y, a, b);
    apply_scaled_rectangle(game, address_of(self->second_source), x, y, a, b);
    apply_scaled_size(game, address_of(self->third_source), ac, bd);
    apply_scaled_size(game, address_of(self->fourth_source), ac, bd);
}

// get_cell(grid, column, row) -> &cells[column + row × width]: cells of 28 bytes at +0x0, the u16
// width at +0x4.
GT_FUNCTION(0x08AFD45Cu, get_cell, Word, (Game &game, Ptr<Object_08AFD45C> grid, u32 column, u32 chosen)) {
    const u32 index = column + grid->column_count * chosen;
    return grid->cells + index * 28u;
}

// make_cell_material_lists(this, x): clamp_step_for_cell_material_lists(x, this), then render::make_material_list on each of the +0x4 x +0x6 28-byte cells
// at +0x0.
GT_FUNCTION(0x08AFD484u, make_cell_material_lists, Void, (Game &game, Ptr<Object_08AFD45C> self, Ptr<Object_08AF7460_1> limits)) {
    GT_FRAME(0x10u);
    (void)clamp_step_for_cell_material_lists(game, limits, self);
    if (self->cells == 0u) return;
    for (s32 i = 0; i < static_cast<s32>(self->column_count * self->row_count); ++i)
        render::make_material_list(game, self->cells + static_cast<u32>(i) * 28u);
}

// lower_limit_to_next_index(this, n): the half at +0xE6 = n + 1 when n + 1 is below it (signed); v0 = that comparison.
GT_FUNCTION(0x08AFD524u, lower_limit_to_next_index, Void, (Game &game, Ptr<Object_08AFD524> self, u32 candidate)) {
    const u32 limit = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(self->rank))));
    const u32 next_candidate = candidate + 1u;
    if ((signed_of(next_candidate) < signed_of(limit) ? 1u : 0u) != 0u) self->rank = next_candidate;
}

// is_touching_body(a, b) -> whether two bodies touch: their centres (+0x20, func_08BAC270 / subtract_vectors /
// func_08BBBEC4) closer than the sum of their radii (+0x20 of +0xD8), then neither's box (+0x98 / +0xA4)
// separating them (func_08C45E80 / compare_less_componentwise / is_nonzero).
GT_FUNCTION(0x08AFD540u, is_touching_body, Word, (Game &game, Ptr<Object_08AFD524> a, Ptr<Object_08AFD524> b)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08BAE2B0, local_18, 0x18u);
    const Ptr<Object_088A82F8_2> shape_a = a->collision_shape;
    const Ptr<Object_088A82F8_2> shape_b = b->collision_shape;
    const u64 offset = func_08BAC270(game, a + 32u, b + 32u);
    put(game, frame.at(48u), static_cast<u32>(offset));
    put(game, frame.at(52u), static_cast<u32>(offset >> 32));
    put(game, frame.at(16u), static_cast<u32>(offset));
    put(game, frame.at(20u), static_cast<u32>(offset >> 32));
    (void)subtract_vectors(game, &local_18.x, static_cast<u32>(offset), static_cast<u32>(offset >> 32));
    const float reach = shape_a->reach + shape_b->reach;
    const float distance = func_08BBBEC4(game, &local_18, &local_18);
    if (hot::psp_mul(reach, reach) < distance) return 0u;
    for (const auto [from, to, low, high] : {std::array<u32, 4>{b + 164u, a + 152u, 8u, 12u},
                                             std::array<u32, 4>{a + 164u, b + 152u, 0u, 4u}}) {
        const u64 gap = func_08C45E80(game, from, to);
        put(game, frame.at(52u), static_cast<u32>(gap >> 32));
        put(game, frame.at(48u), static_cast<u32>(gap));
        put(game, frame.at(low), static_cast<u32>(gap));
        put(game, frame.at(high), static_cast<u32>(gap >> 32));
        (void)compare_less_componentwise(game, frame.at(36u), static_cast<u32>(gap), static_cast<u32>(gap >> 32));
        if (is_nonzero(game, frame.at(36u)) != 0u) return 0u;
    }
    return 1u;
}

// update_downward_query(this, object): when bit 0 of +0xE2 is set, +0xD0 = object's virtual +0x8 (object, this +
// 0xB0, this + 0x20, &{0, -1.0, 0}, +0xD0).
GT_FUNCTION(0x08AFD748u, update_downward_query, Void, (Game &game, Ptr<Object_08AFD67C> self, Ptr<Object_08AFD748_1> object)) {
    const u32 answer = self->flags & 1u;
    if (answer == 0u) return;
    GT_FRAME(0x20u);
    put(game, frame.at(4u), std::bit_cast<u32>(-1.0f));
    put(game, frame.at(0u), 0u);
    put(game, frame.at(8u), 0u);
    const u32 answer_2 = call_pointer(game, object->f0->f8, {object, self + 0xB0u, self + 0x20u, frame.at(0u), self->fD0}).v0;
    self->fD0 = answer_2;
}

// 0x08AFD7B0 (a0 = object, f12 / f13 = two scales): 0x08BAC230(object) and 0x08C46020(&object, object + 0x38) only
// hand back their arguments (v0 = the frame slot, v1 = object + 0x38); the first four floats of the object (the first
// three negated) become a rotation (0x08BAC284) whose scaled axis is accumulated into object + 0x80. The magnitude
// from the object's +0xD8 points and that rotation's three floats (0x08BBBEC4) becomes length_squared; a zero stops here and the
// exit v0 is the pointer loaded from object + 0xD8. The working path ends on 0x08C45E00's v0 (its a0, the frame slot).
GT_FUNCTION(0x08AFD7B0u, add_drag_force, Void, (Game &game, Ptr<Object_08AFD7B0> self, float first, float second)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(Object_08BAE2B0, out, 0x1Cu);
    GT_LOCAL(Vector4, axis, 0x34u);
    GT_LOCAL(Vector3, point, 0x28u);
    const u32 slot = func_08BAC230(game, self);  // v0 = a0 = self
    local_0 = slot;
    const u64 pair = func_08C46020(game, address_of(local_0), self + 0x38u);  // v0 = the frame slot, v1 = self + 0x38
    const Ptr<Vector4> record = word(game, static_cast<u32>(pair));  // `lw v0, 0(v0)`: the value stored above (self)
    const float factor = hot::psp_mul(-first, second);
    axis.x = -record->x;
    axis.y = -record->y;
    axis.z = -record->z;
    axis.w = record->w;
    rotate_vector_by_quaternion(game, pointer_cast<Vector3>(&out), &axis, static_cast<u32>(pair >> 32));
    const Ptr<Object_08AFD7B0_points> points = self->points;
      // `lw v0, 0xD8(s2)`: a zero magnitude exits with this pointer in v0
    const float x0 = points->f0;
    const float y0 = points->y0;
    const float z0 = points->z0;
    const float dx = points->x1 - x0;
    const float dy = points->y1 - y0;
    const float dz = points->z1 - z0;
    const float px = out.x;
    const float py = out.y;
    const float pz = out.z;
    const float projected_area = (std::fabs(hot::psp_mul(hot::psp_mul(dx, dy), pz)) + std::fabs(hot::psp_mul(hot::psp_mul(dy, dz), px))) +
                      std::fabs(hot::psp_mul(hot::psp_mul(dx, dz), py));
    const float length_squared = func_08BBBEC4(game, &out, &out);  // v0 of this call is the exit v0 when length_squared == 0
    if (length_squared == 0.0f) {
          // the original clears f0 before the compare (`mtc1 $zero, $f0`)
        return;
    }
    const float half = hot::psp_mul(factor, 0.5f);
    const u64 quaternion = func_08C45E40(game, self + 0x38u, hot::psp_mul(length_squared, hot::psp_mul(projected_area, half)));
    put(game, frame.at(4u), static_cast<u32>(quaternion));
    put(game, frame.at(8u), static_cast<u32>(quaternion >> 32));
    const u64 scale = func_08C45E00(game, frame.at(4u), 1.0f / std::sqrt(length_squared));
    bits(local_10) = static_cast<u32>(scale >> 32);
    scale_vector3_2(game, &axis.x, static_cast<u32>(scale), word(game, static_cast<u32>(scale) + 4u));
    scale_vector(game, &point, pointer_cast<Vector3>(&axis), &local_10);
    add_to_vector3(game, address_of(self->f80), &point);
      // 0x08C45E00 answers its a0; the last three callees leave v0 alone
}

// For an enabled self (half +0xE2 bit 0, word +0xD0 not negative) whose plane (+0x20.., 1.0) lies at or below the float +0x20
// of self->+0xD8, builds a record (0x08BAC230, 0x08C45F58) whose negated plane goes into a frame vector and whose distance
// 0x08BBBEC4 adds to the fourth float. For each 16-byte item of each 0x200-byte group at owner +0x80 (owner +0x7E groups;
// count = word +0x1FC bits 8-11) whose 0x08C46364 distance from the plane vector is negative, 0x08B01D1C(a, &out, 0, b,
// group, item, record, -1) makes an object (+0x30 = -distance, +0x24/+0x28 = half sums of owner +0x68/+0x64 with self
// +0xC4/+0xC0, +0x2C = owner +0x6C x self +0xC8). A null object returns (out != 0); at the end out gets bit 0 on its half and
// 0x08B012D8(out, a) runs. Returns (out != 0).
GT_FUNCTION(0x08AFE0C4u, collide_with_plane, Word, (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_08AFD994_1> first_argument, u32 second_argument)) {
    Frame frame(game, 0xD0u);
    put(game, frame.at(0x80u), first_argument);
    put(game, frame.at(0x84u), second_argument);
    if ((self->flags & 1u) == 0u || signed_of(self->collision_limit) < 0) {
        return 0u;
    }
    const Ptr<Object_08BAE2B0> bounds = address_of(self->position);
    const Ptr<Vector4> origin = address_of(self->plane_origin);
    put_float(game, frame.at(0x40u), bounds->x);
    put_float(game, frame.at(0x44u), bounds->y);
    put_float(game, frame.at(0x48u), bounds->z);
    put_float(game, frame.at(0x4Cu), 1.0f);
    const float plane_distance = func_08C46364(game, origin, frame.at(0x40u));
    if (self->collision_shape->reach < plane_distance) {
        return 0u;
    }
    const u32 source = func_08BAC230(game, self);
    put(game, frame.at(0x18u), source);
    const u64 record_pair = func_08C45F58(game, frame.at(0x18u), origin);
    const Ptr<Object_08AFE0C4_record> record = static_cast<u32>(record_pair);
    const Ptr<Object_08C4624C_2> record_extra = static_cast<u32>(record_pair >> 32);
    const u32 plane_vector = frame.at(0x50u);
    const u32 plane = frame.at(0x60u);
    put(game, frame.at(0x74u), record_extra);
    put(game, frame.at(0x30u), record_extra);
    put(game, frame.at(0x70u), record);
    put(game, frame.at(0x2Cu), record);
    const Ptr<Vector4> normal = record->normal;
    put_float(game, plane, -normal->x);
    put_float(game, plane + 4u, -normal->y);
    put_float(game, plane + 8u, -normal->z);
    put_float(game, plane + 0xCu, normal->w);
    rotate_vector_by_quaternion_2(game, plane_vector, plane, record_extra);
    put_float(game, plane, origin->x);
    put_float(game, plane + 4u, origin->y);
    put_float(game, plane + 8u, origin->z);
    put(game, frame.at(0x14u), origin);
    const float base_offset = float_at(game, frame.at(0x5Cu));
    const float box_distance = func_08BBBEC4(game, plane, bounds);
    const float offset = base_offset + box_distance;
    Ptr<Object_088A82F8_2> owner = self->collision_shape;
    put(game, frame.at(0x1Cu), 0u);
    put_float(game, frame.at(0x5Cu), offset);
    const u32 cursor = frame.at(0x20u);
    if (owner->element_count != 0u) {
        u32 group_index = 0u;
        u32 group_offset = 0x80u;
        do {
            const Ptr<Object_08AFE0C4_group> group = owner + group_offset;
            const u32 end = group + bit_field(group->f1FC, 8u, 4u) * 16u;
            put(game, cursor, group);
            if (end != group) {
                u32 item_index = 0u;
                do {
                    const Ptr<Vector4> item = func_08C45D84(game, cursor);
                    const float distance = func_08C46364(game, item, plane_vector);
                    if (distance < 0.0f) {
                        const u32 entry = func_08C45D7C(game, cursor);
                        const u64 pair_result = func_08BAE278(game, self, entry);
                        const Ptr<Vector4> pair_low = static_cast<u32>(pair_result);
                        const Ptr<Vector3> pair_high = static_cast<u32>(pair_result >> 32);
                        put(game, frame.at(0x74u), pair_high);
                        put(game, frame.at(0x28u), pair_high);
                        put(game, frame.at(0x70u), pair_low);
                        put(game, frame.at(0x24u), pair_low);
                        rotate_vector_by_quaternion(game, plane, pair_low, pair_high);
                        put_float(game, frame.at(0x34u), origin->x);
                        put_float(game, frame.at(0x38u), origin->y);
                        put_float(game, frame.at(0x3Cu), origin->z);
                        put(game, frame.at(0xCu), frame.at(0x34u));
                        put(game, frame.at(0x10u), origin);
                        put(game, frame.at(0u), 0u);
                        put(game, frame.at(4u), 0u);
                        put(game, frame.at(8u), plane);
                        const Ptr<Object_08AFE0C4_object> object = set_keyed_element_vectors(
                            game, word(game, frame.at(0x80u)), frame.at(0x1Cu), 0u, word(game, frame.at(0x84u)),
                            group_index, item_index, plane, 0xFFFFFFFFu);
                        if (object == 0u) {
                            return word(game, frame.at(0x1Cu)) != 0u ? 1u : 0u;
                        }
                        object->f30 = -distance;
                        const Ptr<Object_088A82F8_2> body = self->collision_shape;
                        object->f24 = psp_mul(body->y_coordinate + self->body_offset_y, 0.5f);
                        object->f28 = psp_mul(body->x_coordinate + self->body_offset_x, 0.5f);
                        const Ptr<Object_088A82F8_2> body_again = self->collision_shape;
                        object->f2C = psp_mul(body_again->z_coordinate, self->body_scale);
                    }
                    ++item_index;
                    put(game, cursor, word(game, cursor) + 0x10u);
                } while (word(game, cursor) != end);
            }
            owner = self->collision_shape;
            ++group_index;
            group_offset += 0x200u;
        } while (static_cast<s32>(group_index) < static_cast<s32>(owner->element_count));
    }
    const Ptr<u16> out = word(game, frame.at(0x1Cu));
    if (out != 0u) {
        *out |= 1u;
        remove_unflagged_chain_nodes(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x80u)));
    }
    return word(game, frame.at(0x1Cu)) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AFEA88u, func_08AFEA88, Void, (Game &game, Ptr<Object_08AFD67C> first)) {
    (void)first;
    compute_combined_rotation_matrix(game, first, first + 0x5Cu, first);
}

// Copy four words from source to dest, then tail-jump to func_08AFEA88 (all four loads happen before the stores).
GT_FUNCTION(0x08AFEA94u, copy_four_words_and_update, Void, (Game &game, Ptr<Object_08AFD67C> dest, Ptr<Object_08AFEA94_1> source)) {
    const u32 w0 = source->f0;
    const u32 w1 = source->f4;
    const u32 w2 = source->f8;
    const u32 w3 = source->fC;
    dest->rotation_w = w3;
    dest->rotation_x = w0;
    dest->rotation_y = w1;
    dest->rotation_z = w2;
    func_08AFEA88(game, dest);
}

// set_angular_velocity(this, vector): this[0x14..0x16] = the three words of `vector`; when the float at block + 0x60 (block = this[0x36]) is 0 the floats this[0x11], this[0x12], this[0x13] are zeroed (v0 = this + 0x44).
// Otherwise f = func_08C45F94(this + 0x5C, block) is stored in the frame, r = func_08C45E18(&frame, this + 0x50) (a pair v0 / v1) is stored too, func_08C464B4(&frame + 0xC, *r.v0) and
// transform_vector3(this + 0x44, &frame + 0xC, frame[2] = r.v1) finish it. v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the float at block + 0x60 equal to 0 (the `bc1t` lands on the three zero stores, v0 = this + 0x44 from its delay slot).
GT_FUNCTION(0x08AFEB98u, set_angular_velocity, Void, (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_08AFEB98_1> vector)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32[3], local_0, 0u);
    const u32 w0 = vector->f0;
    const u32 w2 = vector->angular_velocity_z;
    const u32 w1 = vector->f4;
    const Ptr<Object_088A82F8_2> block = self->collision_shape;
    bits(self->f50.x) = w0;
    bits(self->f50.y) = w1;
    bits(self->f50.z) = w2;
    if (block->scale == 0.0f) {
        self->angular_velocity.x = 0.0f;
        self->angular_velocity.z = 0.0f;
        self->angular_velocity.y = 0.0f;
        return;
    }
    const u32 first = func_08C45F94(game, self + 0x5Cu);
    local_0[0] = first;
    const u64 second = func_08C45E18(game, address_of(local_0[0]), address_of(self->f50));
    local_0[2] = static_cast<u32>(second >> 32);
    put(game, frame.at(0x30u), static_cast<u32>(second));
    put(game, frame.at(0x34u), static_cast<u32>(second >> 32));
    local_0[1] = static_cast<u32>(second);
    func_08C464B4(game, frame.at(0xCu), word(game, static_cast<u32>(second)));
    transform_vector3(game, address_of(self->angular_velocity), frame.at(0xCu), local_0[2]);
}

// (object, rows, index, source, t0, position): composes the source's inverse rotation with the object's (a quaternion
// product), writes the transformed rows of block `index` (0x200 bytes each) to `rows`, and copies 3 words to `position` if not null.
GT_FUNCTION(0x08AFF7E0u, transform_vertices_to_relative_frame, Void, (Game &game, Ptr<Object_08AFD524> object, Ptr<Object_08AFF7E0_1> rows, u32 index, Ptr<Object_08AFD524> source, u32 field_t0, Ptr<Object_08AFF7E0_5> position)) {
    GT_FRAME(0xE0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[4], local_10, 0x10u);
    GT_LOCAL(u32[4], local_20, 0x20u);
    GT_LOCAL(Vector3, local_30, 0x30u);
    GT_LOCAL(Vector4, local_4C, 0x4Cu);
    const u32 block_offset = (index << 9) + 0x80u;

    const Ptr<Vector4> rotation = func_08BAC230(game, source);
    local_0 = rotation;
    put_float(game, frame.at(0x3Cu), -rotation->x);
    put_float(game, frame.at(0x40u), -rotation->y);
    put_float(game, frame.at(0x44u), -rotation->z);
    put(game, frame.at(0x48u), bits(rotation->w));

    const u64 offset = func_08BAC270(game, object + 0x20u, field_t0);
    const u32 offset_low = static_cast<u32>(offset);
    const u32 offset_high = static_cast<u32>(offset >> 32);
    local_20[0] = offset_low;
    local_20[1] = offset_high;
    put(game, frame.at(0xA0u), offset_low);
    put(game, frame.at(0xA4u), offset_high);

    const u64 turned = func_08BAC25C(game, frame.at(0x3Cu), address_of(local_20[0]));
    const u32 turned_low = static_cast<u32>(turned);
    const Ptr<Object_08AFF7E0_turned_high> turned_high = static_cast<u32>(turned >> 32);
    local_20[2] = turned_low;
    local_20[3] = turned_high;
    put(game, frame.at(0xA0u), turned_low);
    put(game, frame.at(0xA4u), turned_high);

    subtract_vectors(game, &local_4C.x, turned_high->first_vector, turned_high->second_vector);
    rotate_vector_by_quaternion(game, &local_30, local_20[2], pointer_cast<Vector3>(&local_4C));

    const u64 operands = func_08BAC248(game, frame.at(0x3Cu), object);
    const u32 operands_low = static_cast<u32>(operands);
    const u32 operands_high = static_cast<u32>(operands >> 32);
    local_10[0] = operands_low;
    local_10[1] = operands_high;
    put(game, frame.at(0xA0u), operands_low);
    put(game, frame.at(0xA4u), operands_high);

    const u64 factors = func_08C45E94(game, address_of(local_10[0]), address_of(local_30));
    const Ptr<Object_08AFF7E0_factors_low> factors_low = static_cast<u32>(factors);
    const Ptr<Vector3> factors_high = static_cast<u32>(factors >> 32);
    put(game, frame.at(0xA0u), factors_low);
    put(game, frame.at(0xA4u), factors_high);
    local_10[2] = factors_low;
    local_10[3] = factors_high;

    const Ptr<Vector4> right = factors_low->right;
    const Ptr<Vector4> left = factors_low->f0;
    const float right_w = right->w, left_w = left->w;
    const float left_x = left->x, left_y = left->y, left_z = left->z;
    const float right_x = right->x, right_y = right->y, right_z = right->z;

    const float product_w = psp_mul(left_w, right_w) - psp_mul(left_x, right_x) - psp_mul(left_y, right_y) - psp_mul(left_z, right_z);
    const float product_x = psp_mul(left_y, right_z) - psp_mul(left_z, right_y) + psp_mul(left_x, right_w) + psp_mul(left_w, right_x);
    const float product_y = psp_mul(left_z, right_x) - psp_mul(left_x, right_z) + psp_mul(left_y, right_w) + psp_mul(left_w, right_y);
    const float product_z = psp_mul(left_x, right_y) - psp_mul(left_y, right_x) + psp_mul(left_z, right_w) + psp_mul(left_w, right_z);

    local_4C.x = product_x;
    local_4C.w = product_w;
    local_4C.y = product_y;
    local_4C.z = product_z;
    build_transform_matrix(game, frame.at(0x5Cu), &local_4C, factors_high);

    const Ptr<Object_08AFF7E0_block> block = object->collision_shape + block_offset;
    const u32 size = block->size & 0xF0u;
    const u32 end = block + size;
    if (end != block) {
        put(game, frame.at(4u), block);
        u32 last;
        do {
            const u32 entry = func_08C45D84(game, frame.at(4u));
            const u64 result = func_08C45F1C(game, frame.at(0x5Cu), entry);
            const u32 result_low = static_cast<u32>(result);
            const u32 result_high = static_cast<u32>(result >> 32);
            put(game, frame.at(8u), result_low);
            put(game, frame.at(0xCu), result_high);
            const Ptr<Object_08AFF7E0_1> out = rows;
            ++rows;
            put(game, frame.at(0xA0u), result_low);
            put(game, frame.at(0xA4u), result_high);
            transform_vector4(game, address_of(out->transformed_vector), word(game, frame.at(8u)), word(game, frame.at(0xCu)));
            last = word(game, frame.at(4u)) + 0x10u;
            put(game, frame.at(4u), last);
        } while (end != last);
    }
    if (position != 0u) {
        const u32 pos_y = bits(local_30.y);
        const u32 pos_z = bits(local_30.z);
        const u32 pos_x = bits(local_30.x);
        position->pos_y = pos_y;
        position->pos_x = pos_x;
        position->pos_z = pos_z;
    }
}

// When bit 0 of the halfword at +0xE2 is set: turns the object's quaternion by the rotation that goes with the plane
// at +0xB0 (normal x, y, z and offset w), picks the child with the smallest float at +4, and moves the object along y
// by the distance from a point of that child to the plane.
GT_FUNCTION(0x08AFFECCu, align_to_plane, Void, (Game &game, Ptr<Object_08AFD524> self)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, plane_slot, 0u);
    GT_LOCAL(u32, normal_slot, 4u);
    GT_LOCAL(u32, turned_slot, 8u);
    GT_LOCAL(float, axis_scale, 0x34u);
    GT_LOCAL(Vector3, offset, 0x44u);
    GT_LOCAL(Vector3, scaled_axis, 0x50u);
    GT_LOCAL(Vector3, prepared_axis, 0x5Cu);
    const u32 enabled = self->flags & 1u;
    if (enabled == 0u) {
        return;
    }

    const Ptr<Vector4> plane = address_of(self->plane_origin);
    GT_LOCAL(Object_08BAE2B0, second_vector, 0x74u);
    GT_LOCAL(Object_08BAE2B0, first_vector, 0x68u);
    const float one = 1.0f;
    const float half = 0.5f;
    const float normal_y = plane->y;
    // the rotation quaternion, built at +0x80 of the frame
    if (one <= normal_y) {
        put_float(game, frame.at(0x8Cu), one);
        put(game, frame.at(0x88u), 0u);
        put(game, frame.at(0x84u), 0u);
        put(game, frame.at(0x80u), 0u);
    } else {
        // the sine and cosine of half the angle whose cosine is the normal's y
        const float sin_half_squared = hot::psp_mul(one - normal_y, half);
        const float cos_half_squared = hot::psp_mul(normal_y + one, half);
        put_float(game, frame.at(0x3Cu), one);
        put(game, frame.at(0x38u), 0u);
        put(game, frame.at(0x40u), 0u);
        const float sin_half = std::sqrt(sin_half_squared);
        const float cos_half = std::sqrt(cos_half_squared);

        normal_slot = plane;
        const u64 axis = func_08BDCC84(game, frame.at(0x38u), address_of(normal_slot));
        put(game, frame.at(0x2Cu), static_cast<u32>(axis >> 32));
        put(game, frame.at(0x94u), static_cast<u32>(axis >> 32));
        put(game, frame.at(0x28u), static_cast<u32>(axis));
        put(game, frame.at(0x90u), static_cast<u32>(axis));
        const u32 turned = func_08BDCC98(game, frame.at(0x28u));
        turned_slot = turned;
        const u64 scaled = func_08BDCCA0(game, address_of(turned_slot), sin_half);

        const Ptr<Object_08AFFECC_holder> holder = word(game, static_cast<u32>(scaled));
        const Ptr<Object_08AFFECC_vector> vector = holder->vector;
        const Ptr<Vector3> source = vector->source_vector;
        bits(axis_scale) = static_cast<u32>(scaled >> 32);
        first_vector.x = source->x;
        first_vector.y = source->y;
        first_vector.z = source->z;
        compute_cross_product(game, &second_vector, holder->f0, pointer_cast<Vector3>(&first_vector));
        normalize_vector(game, &prepared_axis, pointer_cast<Vector3>(&second_vector));
        scale_vector(game, &scaled_axis, &prepared_axis, &axis_scale);
        put_float(game, frame.at(0x8Cu), cos_half);
        put_float(game, frame.at(0x80u), scaled_axis.x);
        put_float(game, frame.at(0x84u), scaled_axis.y);
        put_float(game, frame.at(0x88u), scaled_axis.z);
    }

    const u64 factors = func_08BAC248(game, frame.at(0x80u), self);
    put(game, frame.at(0x90u), static_cast<u32>(factors));
    put(game, frame.at(0x94u), static_cast<u32>(factors >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(factors));
    put(game, frame.at(0x24u), static_cast<u32>(factors >> 32));

    // the Hamilton product of the two quaternions (x, y, z, w)
    const Ptr<Vector4> first = static_cast<u32>(factors);
    const Ptr<Vector4> second = static_cast<u32>(factors >> 32);
    const float ax = first->x, ay = first->y, az = first->z, aw = first->w;
    const float bx = second->x, by = second->y, bz = second->z, bw = second->w;
    const float qx = hot::psp_mul(ay, bz) - hot::psp_mul(az, by) + hot::psp_mul(ax, bw) + hot::psp_mul(aw, bx);
    const float qy = hot::psp_mul(az, bx) - hot::psp_mul(ax, bz) + hot::psp_mul(ay, bw) + hot::psp_mul(aw, by);
    const float qz = hot::psp_mul(ax, by) - hot::psp_mul(ay, bx) + hot::psp_mul(az, bw) + hot::psp_mul(aw, bz);
    const float qw = hot::psp_mul(aw, bw) - hot::psp_mul(ax, bx) - hot::psp_mul(ay, by) - hot::psp_mul(az, bz);

    self->f0 = qx;
    self->quat_y = qy;
    self->quat_z = qz;
    self->quat_w = qw;

    // The children are 0x200 apart from +0x80 of the block at +0xD8. The one with the smallest float at +4 is kept in the
    // frame's +0xC word; the previous pick stays unless the new one is smaller.
    put(game, frame.at(0x0Cu), 0u);
    u32 index = 0u;
    while (index < u32(self->collision_shape->element_count)) {
        const Ptr<Object_08B03124> entry = find_lowest_entry(game, self->collision_shape + 0x80u + 0x200u * index);
        const Ptr<Object_08AFFECC_previous> previous = word(game, frame.at(0x0Cu));
        if (previous == 0u || entry->distance < previous->f4) {
            put(game, frame.at(0x0Cu), entry);
        }
        ++index;
    }

    const u32 ranked = func_08C45D7C(game, frame.at(0x0Cu));
    const u64 rotation_and_vector = func_08BAE278(game, self, ranked);
    put(game, frame.at(0x90u), static_cast<u32>(rotation_and_vector));
    put(game, frame.at(0x94u), static_cast<u32>(rotation_and_vector >> 32));
    put(game, frame.at(0x18u), static_cast<u32>(rotation_and_vector));
    put(game, frame.at(0x1Cu), static_cast<u32>(rotation_and_vector >> 32));
    rotate_vector_by_quaternion(game, &offset, static_cast<u32>(rotation_and_vector), static_cast<u32>(rotation_and_vector >> 32));
    const u64 placed = func_08BDCCB8(game, self + 0x20u, address_of(offset));
    put(game, frame.at(0x90u), static_cast<u32>(placed));
    put(game, frame.at(0x94u), static_cast<u32>(placed >> 32));
    put(game, frame.at(0x10u), static_cast<u32>(placed));
    put(game, frame.at(0x14u), static_cast<u32>(placed >> 32));
    plane_slot = plane;
    add_vector3_2(game, &first_vector.x, static_cast<u32>(placed), static_cast<u32>(placed >> 32));

    const Ptr<Vector3> normal = plane_slot;
    second_vector.y = normal->y;
    second_vector.z = normal->z;
    second_vector.x = normal->x;
    const float dot = func_08BBBEC4(game, &first_vector, &second_vector);
    const float distance = dot + plane->w;
    const float along_y = distance / plane->y;
    self->position.y -= along_y;
    update_bounding_box(game, pointer_cast<Object_08AFD67C>(self));
}

} // namespace gt::game
