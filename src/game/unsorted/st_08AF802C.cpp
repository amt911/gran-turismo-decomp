// Structured rewrites of functions from 08AF802C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C92.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/pictures.hpp"
#include "gt/render/transforms.hpp"
#include "gt/render/visibility.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Width of a record: when the signed halfword at +0x2E is not positive, rebuilds it as 0x30 + 4 * (halfwords +0x1E and +0x20)
// + 4 * the largest (width + height) of the entries at +0x58 (8 bytes each, +0x1E of them). Returns the halfword, sign extended.
GT_FUNCTION(0x08AF802Cu, get_descriptor_size, Word, (Game &game, Ptr<Object_088853F0_1> record)) {
    const s32 stored = record->f2E;
    if (stored > 0) {
        return static_cast<u32>(stored);
    }
    const u32 count = record->named_entry_count;
    const u32 base = (record->word_count + count) * 4u + 0x30u;
    s32 largest = 0;
    if (count != 0u) {
        const Ptr<Object_08AF802C_entries> entries = record->handler_entries;
        for (u32 index = 0u; index < count; ++index) {
            const Ptr<Object_08AF802C_entries> entry = entries + index * 8u;
            const s32 sum = signed_of(entry->offset + entry->count);
            if (sum > largest) largest = sum;
        }
    }
    const u32 width = static_cast<u32>(largest) * 4u + base;
    record->f2E = width;
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(width)));
}

// For an index within the bounds at 0x08D4725C/0x08D47260, takes the object's 48-byte entry (+0x38) and tail calls
// 0x08AF84B0(entry, 0, object +0x94), except that mode 1 with bit 9 of the entry set returns 1 and mode 2 without it returns 2.
GT_FUNCTION(0x08AF8500u, func_08AF8500, Void, (Game &game, Ptr<Object_088853F0_1> object, s32 index, u32, u32, u32 mode, float amount)) {
    const Ptr<Object_08AF8500_bounds> bounds = pointer_cast<Object_08AF8500_bounds>(&g_index_bound_low);
    if (index < bounds->min_index) {
        return;
    }
    if (bounds->f4 < index) {
        return;
    }
    const Ptr<Object_08AF8624> entry = object->display_entries + static_cast<u32>(index) * 48u;
    if (mode == 0u) {
    } else {
        const u32 flag = bit_field(entry->flags, 9u, 1u);
        if (mode == 1u) {
            if (flag != 0u) return;
        } else {
            if (mode == 2u && flag == 0u) return;
        }
    }
    func_08AF84B0(game, pointer_cast<Object_08AF84B0>(entry), 0u, object->mesh, 0u, amount);
}

// When the byte at object +7 is not 0, tail calls 0x08AFCC0C(second, object +0x28, that byte, object byte +6 if bit 7 of the
// first word is set (else -1), bit 8 of the first word). Otherwise returns 0.
GT_FUNCTION(0x08AF8624u, forward_element_if_enabled, Void, (Game &game, Ptr<Object_08AF8624> object, u32 second)) {
    const u32 count = object->count;
    if (count == 0u) {
        return;
    }
    const u32 flags = object->flags & 0xFFFu;
    u32 extra = 0xFFFFFFFFu;
    if ((flags & 0x80u) != 0u) extra = object->extra;
    func_08AFCC0C(game);
}

// Visibility-like test of an object: 0 if byte +7 is set and 0x08B543B4 refuses it, or if the sub-object at +0x2C has a range
// scale (+0x18) and distance * scale to the point of 0x08B5A6F0 is below the projection on its direction (+0xC). Else 1.
GT_FUNCTION(0x08AF8750u, is_object_visible, Word, (Game &game, Ptr<Object_08AF8750> object)) {
    GT_FRAME(0x20u);
    const u32 flag = object->f7;
    if (flag != 0u && render::any_point_visible(game, flag, object->f28) == 0u) {
        return 0u;
    }
    const Ptr<Object_08AF8750_sub> sub = object->sub_object;
    if (sub == 0u || sub->f18 == 0.0f) {
        return 1u;
    }
    const u32 offset = frame.at(0u);
    render::transform_point_back(game, offset, data_08C92A5C);
    const float dx = float_at(game, offset) - sub->position_x;
    put_float(game, offset, dx);
    const float dy = float_at(game, offset + 4u) - sub->position_y;
    put_float(game, offset + 4u, dy);
    const float dz = float_at(game, offset + 8u) - sub->position_z;
    put_float(game, offset + 8u, dz);
    const float length_squared = psp_mul(dx, dx) + psp_mul(dy, dy) + psp_mul(dz, dz);
    const float along = psp_mul(dx, sub->direction_x) + psp_mul(dy, sub->f10) +
                        psp_mul(dz, sub->direction_z);
    const float reach = psp_mul(std::sqrt(length_squared), sub->f18);
    return reach < along ? 0u : 1u;
}

// Releases what a record holds: the object at +0x2C -> +0x30, and with flag 0x20 the ones at +0x10 and +0x1C; then clears
// flag 0x20 in the flags word of the record, which it returns.
GT_FUNCTION(0x08AF8A50u, release_record_resources, Void, (Game &game, Ptr<Object_08AF8624> record)) {
    GT_FRAME(0x10u);
    func_08B537BC(game);
    u32 flags = record->flags;
    if ((flags & 0x20u) != 0u) {
        render::free_video_copy(game, record->first_video_copy);
        render::free_video_copy(game, record->second_video_copy);
        flags = record->flags;
    }
    const u32 cleared = with_bit_field(flags, flags & 0xFDFu, 0u, 12u);
    record->flags = cleared;
}

// Unloads an object if 0x08AF7FEC agrees: releases the members at +0x48 and +0x4C, the records at +0x38 (0x30 bytes) and the
// table at +0xA8 (0x20 bytes), both counted by the halfword +0x14, then clears the top bit of the halfword +0xE.
GT_FUNCTION(0x08AF8AB0u, release_loaded_resources, Void, (Game &game, Ptr<Object_088853F0_1> object)) {
    GT_FRAME(0x10u);
    if (func_08AF7FEC(game, object) == 0u) return;
    const Ptr<Object_0890153C> first = object->textures;
    if (first != 0u) reset_entries_if_held(game, first);
    const Ptr<u32> second = object->f4C;
    if (second != 0u) func_08AFCA04(game, second);
    if (object->display_entries != 0u) {
        for (s32 index = 0; index < signed_of(object->part_count); ++index) {
            release_record_resources(game, object->display_entries + static_cast<u32>(index) * 0x30u);
        }
    }
    if (object->draw_entries != 0u) {
        for (s32 index = 0; index < signed_of(object->part_count); ++index) {
            func_08B537BC(game);
        }
    }
    const u32 state = object->fE & 0x7FFFu;
    object->fE = state;
}

// Stores four values in the object: the fourth at +0x1C and the others at +0x10..+0x18.
GT_FUNCTION(0x08AFA3F0u, func_08AFA3F0, Void, (Game &game, Ptr<Object_08AFA3F0> object, u32 first, u32 second, u32 third, u32 fourth)) {
    object->f1C = fourth;
    object->f10 = first;
    object->f14 = second;
    object->f18 = third;
}

// Stores the four values with 0x08AFA3F0, then passes them on to 0x08B5293C for the member at +0x2C.
GT_FUNCTION(0x08AFA410u, Class_08CD7738_set_picture_area, Void, (Game &game, Ptr<Object_08AFA3F0> object, u32 first, u32 second, u32 third, u32 fourth)) {
    {
        GT_FRAME(0x20u);
        func_08AFA3F0(game, object, first, second, third, fourth);
    }
    render::set_picture_area(game, address_of(object->picture), first, second, third, fourth);
}

// Stores the four values with 0x08AFA3F0, then passes them on to 0x08B52CE4 for the member at +0x2C.
GT_FUNCTION(0x08AFA60Cu, set_textured_picture_area_2, Void, (Game &game, Ptr<Object_08AFA3F0> object, u32 first, u32 second, u32 third, u32 fourth)) {
    {
        GT_FRAME(0x20u);
        func_08AFA3F0(game, object, first, second, third, fourth);
    }
    render::set_textured_picture_area(game, address_of(object->picture), first, second, third, fourth);
}

// Clears the words +4 and +8 of the object and tail calls its virtual function +0x34 with four zeros.
GT_FUNCTION(0x08AFAC58u, reset_size, Word, (Game &game, Ptr<Object_08AFAC58> object)) {
    const Ptr<Object_08AFAC58_table> table = object->table;
    object->f4 = 0u;
    object->f8 = 0u;
    return call_address(game, table->callback, {object, 0u, 0u, 0u, 0u}).v0;
}

// Opens an object: virtual +0x14 with all six arguments, +0xC = a3, then 0x08B52870 on the member at +0x2C. On success stores
// a1 and a2 at +4 and +8 and calls virtual +0x34 with (object, 0, 0, a1, a2). Returns 1 on success, else 0.
GT_FUNCTION(0x08AFACCCu, create_picture, Word, (Game &game, Ptr<Object_08AFACCC> object, u32 first, u32 second, u32 third, u32 fourth, u32 fifth)) {
    GT_FRAME(0x20u);
    call_virtual(game, object, 0x14u, {object, first, second, third, fourth, fifth});
    object->fC = third;
    const bool opened = render::make_picture(game, address_of(object->f2C), first, second, third) != 0u;
    if (opened) {
        object->f4 = first;
        object->f8 = second;
        call_virtual(game, object, 0x34u, {object, 0u, 0u, first, second});
    }
    return opened ? 1u : 0u;
}

} // namespace gt::game
