// Structured rewrites of functions from 089D842C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D842C {

using namespace gt::game::structured;

namespace {

// Releases the reference of a reference-counted string: its count is at data - 4, its header at data - 0xC.
static void release_string_574(Runtime &rt, AllegrexContext &ctx, u32 field, u32 allocator_slot) {
    constexpr u32 kEmptyHeader = &g_empty_string_sentinel;
    const u32 data = word(rt, field);
    const u32 header = data - 0xCu;
    give(ctx, data);
    if (header == kEmptyHeader) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
}

} // namespace

} // namespace st_089D842C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089D842C;

// Stores the float in +0x88 when the byte at +0x8C is set, else in +0x84, then tail-calls the object's virtual +0x198.
GT_FUNCTION(0x089D842Cu, mInterpolator_set_start_delay, Word, (Game &game, Ptr<Object_089D83F4> object, float value)) {
    const u32 offset = object->delay_flag == 0u ? 0x84u : 0x88u;
    put_float(game, object + offset, value);
    const Ptr<Object_089D842C_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->delay_setter, {object}).v0;
}

// Stores the float in +0x84 when the byte at +0x8C is set, else in +0x88, then tail-calls the object's virtual +0x198.
GT_FUNCTION(0x089D844Cu, mInterpolator_set_end_delay, Word, (Game &game, Ptr<Object_089D83F4> object, float value)) {
    const u32 offset = object->delay_flag == 0u ? 0x88u : 0x84u;
    put_float(game, object + offset, value);
    const Ptr<Object_089D842C_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->delay_setter, {object}).v0;
}

// A float of the object's current record. With the byte at +0x8C set, the record is picked by (virtual +0x1C8) - value - 1
// and its float at +0xC is returned; otherwise virtual +0x1D0 gives the record and its float at +0x10 is returned.
GT_FUNCTION(0x089DA4E0u, mInterpolator_getEndDuration, Float, (Game &game, Ptr<Object_089D83F4> object, Ptr<Object_089DA370_1> value)) {
    GT_FRAME(0x10u);
    if (object->delay_flag != 0u) {
        const Ptr<Object_089D842C_table> table = object->method_table;
        const u32 lookup = table->lookup_method;
        const u32 position = call_virtual(game, object, 0x1C8u, {object}).v0 - value;
        low_word_before(game, position);
        const Ptr<Object_089DA4E0_record> record = call_address(game, lookup, {object, position - 1u}).v0;
        return record->fC;
    }
    const Ptr<Object_089DA4E0_record_v2> record = call_virtual(game, object, 0x1D0u, {object}).v0;
    return record->f10;
}

// Static constructor / destructor of this unit: (selector, id). Only id 0xFFFF does anything; selector 1 builds the statics
// and registers the twelve named entries, selector 0 destroys them.
GT_FUNCTION(0x089DA994u, mImageShape_enlist_class, Word, (Game &game, u32 selector, u32 id)) {
    {
        GT_FRAME(0x70u);
        if (selector == 1u) {
            if (id != 0xFFFFu) return 0xFFFFu;
            LightMutex_create(game, &g_m_image_shape_image_mutex);
            LightMutex_create(game, &g_m_image_shape_mutex);
            ClassRecord_enlist(game, &g_image_shape_class_record, text_08CA7434, 0x1C0u, 0x089DA8C4u, 0x089DBB5Cu, 0x089DA8E8u);
            constexpr u32 kTable = data_image_shape_prim_table;
            for (u32 index = 0u; index < 11u; ++index)
                put(game, kTable + index * 8u, word(game, data_image_shape_entries - index * 4u));
            func_08B2095C(game, &g_image_shape_name_table, kTable, 11u);
            u32 result = func_0897D534(game, &g_image_shape_class_info, text_08CA7434, 0x089DC0ECu, 0x089DB78Cu);

            struct Registration {
                u32 name;
                u32 text;
                u32 pair;
            };
            static constexpr Registration kRegistrations[] = {
                {data_08CF53E8, text_08CA7440, method_08C8D364}, {data_08CF53D8, text_08CA744C, method_08C8D35C},
                {data_08CF53C8, text_08CA7454, method_08C8D354}, {data_08CF53B8, text_08CA745C, method_08C8D34C},
                {data_08CF53A8, text_08CA7468, method_08C8D344}, {data_08CF5398, text_08CA7474, method_08C8D33C},
                {data_08CF5388, text_08CA7480, method_08C8D334}, {data_08CF5378, text_08CA7490, method_08C8D32C},
                {data_08CF5368, text_08CA749C, method_08C8D324}, {data_08CF5358, text_08CA74A8, method_08C8D31C},
                {data_08CF5348, text_08CA74B4, method_08C8D314}, {data_08CF5338, text_08CA74BC, method_08C8D30C},
            };
            // Each pair of words is copied to its own stack slot, from +0x58 down.
            u32 offset = 0x58u;
            for (const Registration &entry : kRegistrations) {
                const u32 copy = frame.at(offset);
                const u32 first = word(game, entry.pair);
                const u32 second = word(game, entry.pair + 4u);
                put(game, copy, first);
                put(game, copy + 4u, second);
                result = init_and_push_free_node_3(game, entry.name, entry.text, copy);
                offset -= 8u;
            }
            return result;
        }
        if (selector != 0u || id != 0xFFFFu) return 0xFFFFu;
        LightMutex_delete_mutex(game, &g_m_image_shape_mutex);
    }
    return LightMutex_delete_mutex(game, &g_m_image_shape_image_mutex);
}

// Constructor of the object: base class, vtables, six empty 12-byte entries, an empty string, two members, the flag word at
// +0x140 and three default 16-byte records. Returns the flag word.
GT_FUNCTION(0x089DE7D4u, mImageShape_construct, Void, (Game &game, Ptr<mImageShape> object)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(object));
    object->method_table = methods_of_mImageShape;
    object->f38 = methods_08CBC970;
    object->digit_count = g_default_digit_count;
    for (Ptr<Object_089E8408_current> entry = object + 0xECu; entry != object + 0x134u; ++entry) {
        entry->f0[0u] = 0u;
        entry->f0[1u] = 0u;
        entry->capacity[0u] = 0u;
    }
    constexpr u32 kEmptyString = &g_empty_string_table;
    object->image_path = kEmptyString;
    func_089E4BB8(game, object + 0x138u);
    func_089E4BB8(game, object + 0x13Cu);

    // Bits 0-1 set, bits 2-12 cleared.
    const u32 flags = with_bit_field(word(game, object + 0x140u) | 3u, 0u, 2u, 11u);
    put(game, object + 0x140u, flags);
    put(game, object + 0x144u, 0u);
    const Ptr<Object_08A0B050> first = address_of(object->color);
    const Ptr<Object_089DE7D4_second> second = object + 0x170u;
    const Ptr<Object_089DE7D4_third> third = address_of(object->f190);
    first->red = 1.0f;
    first->color_index = 0xFFFFFFFFu;
    first->green = 1.0f;
    first->blue = 1.0f;
    first->alpha = 1.0f;
    second->f0 = 0u;
    second->f10 = 0xFFFFFFFFu;
    second->f4 = 0u;
    second->f8 = 0u;
    second->fC = 1.0f;
    third->f0 = 0u;
    third->f10 = 0xFFFFFFFFu;
    third->fC = 1.0f;
    third->f4 = 0u;
    third->f8 = 0u;
    object->reload_flag = 0u;
    object->shadow_dx = 0.0f;
    object->f1BC = 0u;
    object->shadow_dy = 0.0f;
}

// Texture-cell rectangle of a sprite sheet: clamps the column (+0x20A, count +0x208) and row (+0x20B, count +0x209), writes
// the four corner coordinates from +0x1E8 and tail-calls 0x089E00E4.
GT_FUNCTION(0x089E0188u, update_cell_texture_coords, Word, (Game &game, Ptr<mImageFace> object)) {
    const u32 columns = object->column_count;
    u32 column = object->current_column;
    const s32 last_column = signed_of(columns) - 1;
    if (last_column < signed_of(column)) {
        object->current_column = static_cast<u32>(last_column);
        column = static_cast<u32>(last_column);
    }
    column &= 0xFFu;
    const u32 rows = object->row_count;
    const float cell_width = 1.0f / static_cast<float>(columns);
    u32 row = object->current_row;
    const float left_column = static_cast<float>(column);
    const s32 last_row = signed_of(rows) - 1;
    if (last_row < signed_of(row)) {
        object->current_row = static_cast<u32>(last_row);
        row = static_cast<u32>(last_row);
    }
    const float cell_height = 1.0f / static_cast<float>(rows);
    const u32 stored_column = object->current_column;
    const u32 stored_row = object->current_row;
    row &= 0xFFu;

    const float left = cell_width * left_column;
    const float right = cell_width * static_cast<float>(stored_column + 1u);
    const float left_again = cell_width * static_cast<float>(stored_column);
    const float bottom = cell_height * static_cast<float>(stored_row + 1u);
    const float top = cell_height * static_cast<float>(row);
    const float top_again = cell_height * static_cast<float>(stored_row);
    object->texture_rect[0u].f0 = left;
    object->texture_right_1 = right;
    object->f1F8 = right;
    object->texture_left_2 = left_again;
    object->texture_bottom_2 = bottom;
    object->texture_rect[0u].f4 = top;
    object->texture_top_1 = top_again;
    object->texture_bottom_1 = bottom;

    return update_boxes_match_flag(game, object);
}

// Destructor: restores the vtables, destroys the six holders from +0x220 down to +0x20C, releases the strings at +0x1AC,
// +0x1A8 and +0x1A4, then runs the base destructor 0x08A08B2C.
GT_FUNCTION(0x089E2548u, mImageFace_destroy, Word, (Game &game, Ptr<mImageFace> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_08966878_0>(methods_of_mImageFace);
    object->secondary_method_table = methods_08CBC71C;
    for (u32 offset = 0x220u; offset >= 0x20Cu; offset -= 4u) gt_core_holder_destroy(game, object + offset);
    release_string_574(game.rt, game.ctx, object + 0x1ACu, frame.at(2u));
    release_string_574(game.rt, game.ctx, object + 0x1A8u, frame.at(1u));
    release_string_574(game.rt, game.ctx, object + 0x1A4u, frame.at(0u));
    return mColorFace_destroy_2(game, pointer_cast<Object_089E1F4C>(object));
}

// Constructor over base 0x089FE2F8 (object, argument): vtable, both scales at +0x18 / +0x1C to 1.0, size halfwords to zero.
GT_FUNCTION(0x089E4B34u, Class_08CCF8B0_construct_2, Word, (Game &game, Ptr<Object_089E4B34> object, u32 a1)) {
    GT_FRAME(0x10u);
    Class_08CCFD98_construct(game, object, a1);
    constexpr u32 kVtable = methods_08CCF8B0;
    object->f1C = 1.0f;
    object->method_table = kVtable;
    object->f12 = 0u;
    object->f14 = 0u;
    object->f18 = 1.0f;
    return kVtable;
}

// The float 0x0896A35C(object, 0, 0, 0, &out) produces, minus the sum of the signed halves at +0x124 and +0x126.
GT_FUNCTION(0x089E4E3Cu, get_height_minus_margins, Float, (Game &game, Ptr<Object_089E4E3C> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, 0u, &local_0);
    const s32 sum = object->f124 + object->f126;
    return local_0 - static_cast<float>(sum);
}

} // namespace gt::game
