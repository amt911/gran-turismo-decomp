// Structured rewrites of functions from 0898B53C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898B53C {

using namespace gt::game::structured;

namespace {

// Drops one use of the shared string whose characters are at `data` (its header is 0xC bytes before them); the last use frees it.
// The empty string at 0x08D74FD0 is never counted. `allocator` is the stack byte handed to the free routine.
static void release_string_060(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    const u32 uses = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(uses) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// Empties the word vector at `vector` (begin, end, capacity end) and frees its buffer if it has one.
static void destroy_word_vector_060(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 allocator) {
    call(rt, ctx, 0x08BEEA84u, {word(rt, vector), word(rt, vector + 4u), allocator});
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 buffer = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - buffer) >> 2);
    give(ctx, capacity);
    if (buffer != 0u) call(rt, ctx, 0x08A5BC54u, {buffer, capacity * 4u, 4u});
}

} // namespace

} // namespace st_0898B53C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0898B53C;

// Script accessor of a float attribute at `offset` of the object 0x089896CC finds. a0 = result holder, a2 = mode (0 reads the
// attribute into a0, 1 sets it from the script value *a3, others do nothing), a3 = pointer to the value.
static u32 float_attribute_060(Game &game, u32 destination, u32 context, u32 mode, u32 source_cell, u32 offset) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, object_holder, 4u);
        mTextFace_holder_from(game, address_of(object_holder), context);
        const u32 object = object_holder;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, result, 8u);
        adhoc_new_float_object(game, address_of(result), float_at(game, object + offset));
        const u32 built = result;
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &object_holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, object_holder, 0u);
    mTextFace_holder_from(game, address_of(object_holder), context);
    const u32 object = object_holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = word(game, source_cell);
    if (source == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, source) + 0x54u);
    low_word_before(game, method);
    const float value = call_address(game, method, {source}).f0;
    put_float(game, object + offset, value);
    return gt_core_holder_destroy(game, &object_holder);
}

// Script accessor of a string attribute of the object 0x089896CC finds. a0 = result holder, a2 = mode (0 reads +0x120 into a0,
// 1 sets +0x120 and the flag +0x1B4 from the script value *a3), a3 = pointer to the value.
GT_FUNCTION(0x0898B53Cu, mTextFace_font, Word, (Game &game, u32 destination, u32 context, u32 mode, Ptr<Object_0898B53C_3> source_cell)) {
    GT_FRAME(0x40u);
    if (mode == 0u) {
        GT_LOCAL(u32, object_holder, 0xCu);
        mTextFace_holder_from(game, address_of(object_holder), context);
        const Ptr<Object_0898B53C_object> object = object_holder;
        GT_LOCAL(u32, result, 0x10u);
        if (object == 0u) gt_core_null_object_check(game);
        StringObject_make(game, &result, address_of(object->f120));
        const u32 built = result;
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &object_holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, object_holder, 8u);
    mTextFace_holder_from(game, address_of(object_holder), context);
    const Ptr<Object_0898B53C_object_v2> object = object_holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = source_cell->f0;
    if (source == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, text, 4u);
    call_virtual(game, source, 0xCu, {address_of(text), source});
    String_assign(game, address_of(object->f120), &text);
    object->f1B4 = mode;
    release_string_060(game.rt, game.ctx, text, frame.at(0u));
    return gt_core_holder_destroy(game, &object_holder);
}

// Script accessor of an optional integer (flag at +0x128, value at +0x12C) of the object 0x089896CC finds. a0 = result holder,
// a2 = mode (0 reads it, -1 when unset; 1 sets it from the script value *a3, a negative one unsets it), a3 = pointer to the value.
GT_FUNCTION(0x0898BDB4u, mTextFace_align, Word, (Game &game, u32 destination, u32 context, u32 mode, Ptr<Object_0898BDB4_3> source_cell)) {
    GT_FRAME(0x30u);
    if (mode != 0u) {
        if (mode != 1u) return 1u;
    }
    GT_LOCAL(u32, object_holder, 8u);
    mTextFace_holder_from(game, address_of(object_holder), context);
    if (mode == 0u) {
        Ptr<Object_0898BDB4_object> object = object_holder;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 is_set = object->f128;
        object = object_holder;
        u32 result;
        if (is_set != 0u) {
            if (object == 0u) gt_core_null_object_check(game);
            const u32 value = object->f12C;
            result = frame.at(4u);
            adhoc_new_integer_object(game, result, value);
        } else {
            result = frame.at(0u);
            adhoc_new_integer_object(game, result, 0xFFFFFFFFu);
        }
        const Ptr<Object_0881B068> built = word(game, result);
        if (destination != result) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, result);
    } else {
        const u32 source = source_cell->f0;
        if (source == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, source, 0x3Cu, {source}).v0;
        if (signed_of(value) >= 0) {
            Ptr<Object_0898BDB4_object_v2> object = object_holder;
            if (object == 0u) gt_core_null_object_check(game);
            object->f128 = mode;
            object = object_holder;
            if (object == 0u) gt_core_null_object_check(game);
            object->f12C = value;
        } else {
            const Ptr<Object_0898BDB4_object_v3> object = object_holder;
            if (object == 0u) gt_core_null_object_check(game);
            object->f128 = 0u;
        }
    }
    return gt_core_holder_destroy(game, &object_holder);
}

// Script accessor of the float attribute at +0x1AC. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C258u, mTextFace_current_scale_x, Word, (Game &game, u32 destination, u32 context, u32 mode, Ptr<Object_0898C258_3> source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x1ACu);
}

// Script accessor of the float attribute at +0x1B0. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C34Cu, mTextFace_current_scale_y, Word, (Game &game, u32 destination, u32 context, u32 mode, Ptr<Object_0898C258_3> source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x1B0u);
}

// Script accessor of the float attribute at +0x138. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C630u, mTextFace_shadow_value, Word, (Game &game, u32 destination, u32 context, u32 mode, Ptr<Object_0898C258_3> source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x138u);
}

// Script accessor of the float attribute at +0x160. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C948u, mTextFace_outline_value, Word, (Game &game, u32 destination, u32 context, u32 mode, Ptr<Object_0898C258_3> source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x160u);
}

// Script accessor of a float computed by 0x089833AC from the object's part at +0xF0. a0 = result holder, a2 = mode (0 get;
// 1 only calls virtual +0x54 of the value *a3 and stores nothing), a3 = pointer to the value.
GT_FUNCTION(0x0898CC60u, mTextFace_line_height, Word, (Game &game, u32 destination, u32 context, u32 mode, Ptr<Object_0898CC60_3> source_cell)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, object_holder, 4u);
        mTextFace_holder_from(game, address_of(object_holder), context);
        const Ptr<Object_0898CC60_object> object = object_holder;
        if (object == 0u) gt_core_null_object_check(game);
        const float value = get_line_height(game, address_of(object->line_height));
        GT_LOCAL(u32, result, 8u);
        adhoc_new_float_object(game, address_of(result), value);
        const u32 built = result;
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &object_holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, object_holder, 0u);
    mTextFace_holder_from(game, address_of(object_holder), context);
    const u32 object = object_holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = source_cell->f0;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0x54u, {source});
    return gt_core_holder_destroy(game, &object_holder);
}

// Destructor of the object in a0: releases its strings at +0x1F4 and +0x120, the holder at +0x1E0 and the vectors at +0x1D4
// and +0x1BC, then destroys the part at +0xF0 and the base.
GT_FUNCTION(0x0898D6D8u, mTextFace_destroy, Word, (Game &game, Ptr<Object_08969B48> object)) {
    GT_FRAME(0x30u);
    const u32 title = object->text;
    object->method_table = methods_of_mTextFace;
    object->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CBC26C);
    release_string_060(game.rt, game.ctx, title, frame.at(3u));
    gt_core_holder_destroy(game, address_of(object->name_string));
    object->f38.fB8 = float_of(methods_08CCE158);
    destroy_word_vector_060(game.rt, game.ctx, object + 0x1D4u, frame.at(2u));
    destroy_word_vector_060(game.rt, game.ctx, object + 0x1BCu, frame.at(1u));
    release_string_060(game.rt, game.ctx, object->f38.right_vector.end, frame.at(0u));
    func_0897D548(game, object + 0xF0u);
    return mWidget_destroy_2(game, pointer_cast<mWidget>(object));
}

// Draws the log in a0, a ring of 128 lines from +0x220 to +0x224. If the content height (+0x4AC) reaches the room (+0x4A8) every
// line is drawn; otherwise the newest lines are counted back by their heights (+0x428) and drawn from a computed position.
GT_FUNCTION(0x0898DDB8u, draw_log_lines, Void, (Game &game, Ptr<mTextBoxFace> log)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0898D9E8_1, cursor, 0u);
    update_fade_window(game, pointer_cast<Object_0898D9C0>(log));
    const s32 room = signed_of(log->total_count);
    const s32 content = signed_of(log->content_count);
    if (content >= room) {
        u32 index = log->begin_index.ring_index;
        u32 end = log->end_index.ring_index;
        cursor.ring_index = index;
        while (index != end) {
            update_entry_line_count(game, log, index);
            advance_ring_index(game, log, &cursor, 0x80u, 1u);
            index = cursor.ring_index;
            end = log->end_index.ring_index;
        }
        return;
    }
    const u32 end = log->end_index.ring_index;
    cursor.ring_index = end - 1u;
    if (signed_of(end - 1u) < 0) cursor.ring_index = end + 0x7Fu;
    const u32 begin = log->begin_index.ring_index;
    u32 index = cursor.ring_index;
    const u32 stop = signed_of(begin - 1u) < 0 ? begin + 0x7Fu : begin - 1u;
    if (stop == index) {
        return;
    }
    s32 height = s8_at(game, index + log + 0x428u);
    if (height < content) {
        do {
            advance_ring_index(game, log, &cursor, 0x80u, 0xFFFFFFFFu);
            index = cursor.ring_index;
            if (stop == index) {
                index = 0u;
                break;
            }
            height += s8_at(game, index + log + 0x428u);
        } while (height < signed_of(log->content_count));
    }
    if (height <= 0) return;
    const Ptr<Object_08A4CDD8> renderer = g_game_global;
    const s32 space = signed_of(log->content_count - static_cast<u32>(height));
    const float line = renderer->line_height + 14.0f;
    const float y = psp_mul(psp_mul(line, renderer->y_scale), static_cast<float>(space)) + log->y_position;
    set_position_2(game, renderer, 0.0f, y);
    cursor.ring_index = index;
    u32 line_index = cursor.ring_index;
    s32 drawn = 0;
    do {
        ++drawn;
        update_entry_line_count(game, log, line_index);
        advance_ring_index(game, log, &cursor, 0x80u, 1u);
        line_index = cursor.ring_index;
    } while (drawn != height);
}

// Copy assignment of the log in a0 from the one in a1: the base, the part at +0x130, the ring of 128 strings (+0x228) with their
// heights (+0x428) and the layout fields from +0x4A8 to +0x4C0. A null source copies only what 0x08995138 does.
GT_FUNCTION(0x0898DF5Cu, mTextBoxFace_copy_from, Void, (Game &game, Ptr<mTextBoxFace> log, Ptr<Object_0896E9F4_1> other)) {
    GT_FRAME(0x30u);
    mScrollRange_copy_from(game, pointer_cast<mScrollRange>(log), other);
    if (other == 0u) return;
    assign_style(game, log + 0x130u, other + 0x130u);
    const u32 begin = other->begin;
    const u32 end = other->end;
    log->begin_index.ring_index = begin;
    log->end_index.ring_index = end;
    for (u32 i = 0u; i != 0x80u; ++i) {
        String_assign(game, log + 0x228u + i * 4u, other + 0x228u + i * 4u);
        log->line_counts[i] = other->point_data.f1C4[i];
    }
    const u32 flag = other->point_data.f25C;
    const u32 room = other->point_data.f244;
    const u32 content = other->point_data.f248;
    const u32 position = other->point_data.f24C;
    const u32 field_4B4 = other->point_data.f250;
    const u32 field_4B8 = other->point_data.f254;
    const u32 field_4BC = other->point_data.f258;
    log->advance_flag = flag;
    log->total_count = room;
    log->content_count = content;
    bits(log->y_position) = position;
    log->mode = field_4B4;
    bits(log->scroll_position) = field_4B8;
    log->cursor_offset = field_4BC;
}

} // namespace gt::game
