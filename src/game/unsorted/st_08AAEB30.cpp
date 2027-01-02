// Structured rewrites of functions from 08AAEB30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shared body of 0x08AAEB30 and 0x08AAEBF0.
static void construct_handle_object_603(Game &game, u32 object, u32 handle, u32 member_source, u32 field_14, u32 other_source, u32 field_1C) {
    GT_FRAME(0x20u);
    Class_08CD2318_construct(game, object);
    put(game, object, methods_08CD55E8);
    const u32 target = word(game, handle);
    put(game, object + 0xCu, target);
    if (target != 0u) gt_core_object_retain_weak(game, target);
    Symbol_copy(game, object + 0x10u, member_source);
    put(game, object + 0x14u, field_14);
    String_copy(game, object + 0x18u, other_source);
    put(game, object + 0x1Cu, field_1C);
    put8(game, object + 0x20u, 0u);
}

// Constructor (vtable 0x08CD55E8): a0 object, a1 handle whose pointer goes to +0xC (weak retain), a2 copied into +0x10,
// a3 to +0x14, t0 copied into +0x18, t1 to +0x1C; the byte +0x20 is cleared.
GT_FUNCTION(0x08AAEB30u, construct_base_handle_object, Void, (Game &game, Ptr<Object_08AAE250> object, Ptr<Object_08A8D308_2> handle, Ptr<u32> member_source, u32 field_14, Ptr<u32> other_source, u32 field_1C)) {
    construct_handle_object_603(game, object, handle, member_source, field_14, other_source, field_1C);
}

// Constructor, same code as 0x08AAEB30: a0 object, a1 handle, a2 and t0 copied into members, a3 and t1 stored as they are.
GT_FUNCTION(0x08AAEBF0u, construct_derived_handle_object, Void, (Game &game, Ptr<Object_08AAE288> object, Ptr<Object_08A8D308_2> handle, Ptr<u32> member_source, u32 field_14, Ptr<u32> other_source, u32 field_1C)) {
    construct_handle_object_603(game, object, handle, member_source, field_14, other_source, field_1C);
}

// Reads a code from the object a0; after a 0xD it reads the next one, hands it to 0x08A70D40 unless it is 0xA, and counts
// it as 0xA. Each 0xA increments the counter at +0x24. Returns the code.
GT_FUNCTION(0x08AB2B50u, read_char_counting_lines, Word, (Game &game, Ptr<Object_08A70D40> object)) {
    GT_FRAME(0x10u);
    u32 code = read_byte(game, object);
    if (code == 0xDu) {
        const u32 next = read_byte(game, object);
        if (next != 0xAu) append_byte_2(game, object, next);
        code = 0xAu;
    }
    if (code == 0xAu) object->line_count += 1u;
    return code;
}

// Runs 0x08A70EC8 on a0 with the data at 0x08CF6ED8, then continues in 0x08AB2CD4(a0, a1).
GT_FUNCTION(0x08AB2D80u, hTextReader_holder_from, Void, (Game &game, u32 object, Ptr<Object_08AB2CD4_1> source)) {
    {
        GT_FRAME(0x10u);
        func_08A70EC8(game, object, &g_empty_holder);
    }
    hTextReader_take_or_empty(game, object, source);
}

// Iterator step on a0: the 64-bit result of virtual +0x40 of entry [+0x2C] of the table +0x28 (0 when the entry is null or
// the index is not below +0x24); the index is incremented.
GT_FUNCTION(0x08AB3690u, Class_08CD5768_read_next_item_wide, DoubleWord, (Game &game, Ptr<Object_08AB34FC> object)) {
    GuestResult both{};
    GT_FRAME(0x10u);
    u32 index = object->index;
    const u32 entry = object->items[index];
    u32 low = 0u;
    u32 high = 0u;
    if (entry != 0u && signed_of(index) < signed_of(object->item_count)) {
        low = (both = call_virtual(game, entry, 0x40u, {entry, index, 0u, 0u})).v0;
        high = both.v1;
        index = object->index;
    }
    object->index = index + 1u;
    return pair(low, high);
}

// Iterator step on a0: calls virtual +0x54 of entry [+0x2C] of the table +0x28 when it is set and the index is below +0x24,
// then increments the index and returns it. f0 is cleared first.
GT_FUNCTION(0x08AB370Cu, Class_08CD5768_read_next_item_float, Float, (Game &game, Ptr<Object_08AB34FC> object)) {
    float result = 0.0f;
    GT_FRAME(0x10u);
    u32 index = object->index;
    const u32 entry = object->items[index];
    if (entry != 0u && signed_of(index) < signed_of(object->item_count)) {
        float_before(game, 0.0f);
        result = call_slot(game, entry, 0x54u, {entry, index}).f0;
        index = object->index;
    }
    object->index = index + 1u;
    return result;
}

// Iterator step on a0: the 64-bit result of virtual +0x58 of entry [+0x2C] of the table +0x28 (0 when the entry is null or
// the index is not below +0x24); the index is incremented.
GT_FUNCTION(0x08AB3774u, Class_08CD5768_step_entry_table_iterator, DoubleWord, (Game &game, Ptr<Object_08AB34FC> object)) {
    GuestResult both{};
    GT_FRAME(0x10u);
    u32 index = object->index;
    const Ptr<Object_08AB3774_entry> entry = object->items[index];
    u32 low = 0u;
    u32 high = 0u;
    if (entry != 0u && signed_of(index) < signed_of(object->item_count)) {
        const Ptr<Object_08AB3774_table> table = entry->table;
        const u32 method = table->f58;
        high_word_before(game, entry);
        low_word_before(game, table);
          // what a method that returns nothing hands back
        low = (both = call_address(game, method, {entry, method, 0u, 0u})).v0;
        high = both.v1;
        index = object->index;
    }
    object->index = index + 1u;
    return pair(low, high);
}

// Runs 0x08A76AB4 on a0 with the data at 0x08CF6ED8, then continues in 0x08AB3EB4(a0, a1).
GT_FUNCTION(0x08AB3FC0u, hRegexp_holder_from_2, Void, (Game &game, Ptr<u32> object, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    hRegexp_take_or_empty(game, object, source);
}

// Makes the string at a0 (empty at first) from part a2 of a1: the 8-byte [first, end) entries at +0x1C (count +0x18) cut
// the string at +0x24. Returns a0.
GT_FUNCTION(0x08AB4090u, get_part_by_index, Void, (Game &game, Ptr<u32> result, Ptr<Object_08AB4090_1> source, u32 index)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AB4090_empty_header> empty_header = pointer_cast<Object_08AB4090_empty_header>(&g_empty_string_sentinel);
    *result = empty_header + 0xCu;
    if (signed_of(index) < source->part_count) {
        const Ptr<Object_08AB4090_entry> entry = source->parts + index * 8u;
        const u32 length = word(game, source->f24 - 0xCu);
        const u32 first = entry->f0;
        const u32 size = entry->f4 - first;
        const u32 whole = source + 0x24u;
        if (length < first) throw_out_of_range(game, text_08CB3D90);
        GT_LOCAL(Object_08B8D96C, text, 4u);
        construct_substring(game, &text, whole, first, size);
        String_assign(game, result, &text.string_data);
        const u32 data = text.string_data;
        const u32 header = data - 0xCu;
        if (header != empty_header) {
            const s32 references = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (references <= 0) String_free_block(game, header);
        }
    }
}

// Destructor of the object a0 (vtable 0x08CD4A58): releases the string at +0x24, then 0x08B1E9F0 on +0x14 and the base
// 0x08A780B0.
GT_FUNCTION(0x08AB4724u, hRegexp_destroy, Word, (Game &game, Ptr<hRegexp> object)) {
    GT_FRAME(0x20u);
    const u32 data = object->string_data;
    const u32 header = data - 0xCu;
    const u32 empty_header = pointer_cast<Object_08AB4090_empty_header>(&g_empty_string_sentinel);
    object->method_table = methods_of_hRegexp;
    if (header != empty_header) {
        const s32 references = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, header);
    }
    destroy_hregexp_member(game, address_of(object->f14));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Scales a matrix given as arrays of column pointers (a0 source, a1 target, a2 columns, a3 rows) by f12; t0 and t1 are the
// row strides of source and target in floats.
GT_FUNCTION(0x08AB8B10u, scale_matrix_by_factor, Void, (Game &game, Ptr<u32> sources, Ptr<u32> targets, s32 columns, s32 rows, u32 source_stride, u32 target_stride, float scale)) {
    const u32 source_step = source_stride * 4u;
    const u32 target_step = target_stride * 4u;
    for (s32 column = 0; column < columns; ++column) {
        u32 source = *sources;
        u32 target = *targets;
        for (s32 row = 0; row < rows; ++row) {
            put_float(game, target, psp_mul(float_at(game, source), scale));
            source += source_step;
            target += target_step;
        }
        ++sources;
        ++targets;
    }
}

// Meter update: a0 levels, a1 column pointers, a2 columns, a3 samples, t0 stride in floats. Each level becomes a quarter of
// the column's square sum plus 3/4 of itself; t1 gets the peak magnitude, t2 the root of the levels' sum / (a2 * a3).
GT_FUNCTION(0x08AB8C44u, update_meter_levels, Void,
            (Game &game, Ptr<float> levels, Ptr<u32> columns, s32 column_count, s32 sample_count, u32 float_stride, Ptr<float> peak_out, Ptr<float> rms_out)) {
    const u32 stride = float_stride * 4u;
    GT_FRAME(0x10u);
    float lowest = 0.0f;
    float highest = 0.0f;
    float level_sum = 0.0f;
    for (s32 column = 0; column < column_count; ++column) {
        u32 track = *columns;
        float square_sum = 0.0f;
        for (s32 sample = 0; sample < sample_count; ++sample) {
            const float value = float_at(game, track);
            track += stride;
            square_sum += value * value;
            if (!(lowest < value)) lowest = value;
            if (highest < value) highest = value;
        }
        const float level = square_sum * 0.25f + *levels * 0.75f;
        *levels = level;
        level_sum += level;
        ++columns;
        ++levels;
    }
    float peak = std::fabs(highest);
    const float low_magnitude = std::fabs(lowest);
    if (peak < low_magnitude) peak = low_magnitude;
    *peak_out = peak;
    const s32 total = signed_of(static_cast<u32>(column_count) * static_cast<u32>(sample_count));
    const float mean = level_sum / static_cast<float>(total);
    *rms_out = sqrt_or_zero(game, mean);
}

} // namespace gt::game
