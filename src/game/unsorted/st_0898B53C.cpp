// Structured rewrites of functions from 0898B53C on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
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
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 object_holder = frame.at(4u);
        func_089896CC(game, object_holder, context);
        const u32 object = word(game, object_holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = frame.at(8u);
        adhoc_new_float_object(game, result, float_at(game, object + offset));
        const u32 built = word(game, result);
        if (destination != result) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, result);
        return gt_core_holder_destroy(game, object_holder);
    }
    if (mode != 1u) return 1u;
    const u32 object_holder = frame.at(0u);
    func_089896CC(game, object_holder, context);
    const u32 object = word(game, object_holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = word(game, source_cell);
    if (source == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, source) + 0x54u);
    low_word_before(game, method);
    const float value = call_address(game, method, {source}).f0;
    put_float(game, object + offset, value);
    return gt_core_holder_destroy(game, object_holder);
}

// Script accessor of a string attribute of the object 0x089896CC finds. a0 = result holder, a2 = mode (0 reads +0x120 into a0,
// 1 sets +0x120 and the flag +0x1B4 from the script value *a3), a3 = pointer to the value.
GT_FUNCTION(0x0898B53Cu, func_0898B53C, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 source_cell)) {
    Frame frame(game, 0x40u);
    if (mode == 0u) {
        const u32 object_holder = frame.at(0xCu);
        func_089896CC(game, object_holder, context);
        const u32 object = word(game, object_holder);
        const u32 result = frame.at(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
        func_08A6D2D4(game, result, object + 0x120u);
        const u32 built = word(game, result);
        if (destination != result) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, result);
        return gt_core_holder_destroy(game, object_holder);
    }
    if (mode != 1u) return 1u;
    const u32 object_holder = frame.at(8u);
    func_089896CC(game, object_holder, context);
    const u32 object = word(game, object_holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = word(game, source_cell);
    if (source == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(4u);
    call_virtual(game, source, 0xCu, {text, source});
    func_08B855E0(game, object + 0x120u, text);
    put8(game, object + 0x1B4u, mode);
    release_string_060(game.rt, game.ctx, word(game, text), frame.at(0u));
    return gt_core_holder_destroy(game, object_holder);
}

// Script accessor of an optional integer (flag at +0x128, value at +0x12C) of the object 0x089896CC finds. a0 = result holder,
// a2 = mode (0 reads it, -1 when unset; 1 sets it from the script value *a3, a negative one unsets it), a3 = pointer to the value.
GT_FUNCTION(0x0898BDB4u, func_0898BDB4, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 source_cell)) {
    Frame frame(game, 0x30u);
    if (mode != 0u) {
        if (mode != 1u) return 1u;
    }
    const u32 object_holder = frame.at(8u);
    func_089896CC(game, object_holder, context);
    if (mode == 0u) {
        u32 object = word(game, object_holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 is_set = u8_at(game, object + 0x128u);
        object = word(game, object_holder);
        u32 result;
        if (is_set != 0u) {
            if (object == 0u) gt_core_null_object_check(game);
            const u32 value = word(game, object + 0x12Cu);
            result = frame.at(4u);
            adhoc_new_integer_object(game, result, value);
        } else {
            result = frame.at(0u);
            adhoc_new_integer_object(game, result, 0xFFFFFFFFu);
        }
        const u32 built = word(game, result);
        if (destination != result) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, result);
    } else {
        const u32 source = word(game, source_cell);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, source, 0x3Cu, {source}).v0;
        if (signed_of(value) >= 0) {
            u32 object = word(game, object_holder);
            if (object == 0u) gt_core_null_object_check(game);
            put8(game, object + 0x128u, mode);
            object = word(game, object_holder);
            if (object == 0u) gt_core_null_object_check(game);
            put(game, object + 0x12Cu, value);
        } else {
            const u32 object = word(game, object_holder);
            if (object == 0u) gt_core_null_object_check(game);
            put8(game, object + 0x128u, 0u);
        }
    }
    return gt_core_holder_destroy(game, object_holder);
}

// Script accessor of the float attribute at +0x1AC. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C258u, func_0898C258, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x1ACu);
}

// Script accessor of the float attribute at +0x1B0. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C34Cu, func_0898C34C, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x1B0u);
}

// Script accessor of the float attribute at +0x138. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C630u, func_0898C630, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x138u);
}

// Script accessor of the float attribute at +0x160. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
GT_FUNCTION(0x0898C948u, func_0898C948, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 source_cell)) {
    return float_attribute_060(game, destination, context, mode, source_cell, 0x160u);
}

// Script accessor of a float computed by 0x089833AC from the object's part at +0xF0. a0 = result holder, a2 = mode (0 get;
// 1 only calls virtual +0x54 of the value *a3 and stores nothing), a3 = pointer to the value.
GT_FUNCTION(0x0898CC60u, func_0898CC60, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 source_cell)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 object_holder = frame.at(4u);
        func_089896CC(game, object_holder, context);
        const u32 object = word(game, object_holder);
        if (object == 0u) gt_core_null_object_check(game);
        const float value = func_089833AC(game, object + 0xF0u);
        const u32 result = frame.at(8u);
        adhoc_new_float_object(game, result, value);
        const u32 built = word(game, result);
        if (destination != result) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, result);
        return gt_core_holder_destroy(game, object_holder);
    }
    if (mode != 1u) return 1u;
    const u32 object_holder = frame.at(0u);
    func_089896CC(game, object_holder, context);
    const u32 object = word(game, object_holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 source = word(game, source_cell);
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0x54u, {source});
    return gt_core_holder_destroy(game, object_holder);
}

// Destructor of the object in a0: releases its strings at +0x1F4 and +0x120, the holder at +0x1E0 and the vectors at +0x1D4
// and +0x1BC, then destroys the part at +0xF0 and the base.
GT_FUNCTION(0x0898D6D8u, func_0898D6D8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 title = word(game, object + 0x1F4u);
    put(game, object, 0x08CBC030u);
    put(game, object + 0x38u, 0x08CBC26Cu);
    release_string_060(game.rt, game.ctx, title, frame.at(3u));
    gt_core_holder_destroy(game, object + 0x1E0u);
    put(game, object + 0xF0u, 0x08CCE158u);
    destroy_word_vector_060(game.rt, game.ctx, object + 0x1D4u, frame.at(2u));
    destroy_word_vector_060(game.rt, game.ctx, object + 0x1BCu, frame.at(1u));
    release_string_060(game.rt, game.ctx, word(game, object + 0x120u), frame.at(0u));
    func_0897D548(game, object + 0xF0u);
    return func_0896BC0C(game, object);
}

// Draws the log in a0, a ring of 128 lines from +0x220 to +0x224. If the content height (+0x4AC) reaches the room (+0x4A8) every
// line is drawn; otherwise the newest lines are counted back by their heights (+0x428) and drawn from a computed position.
GT_FUNCTION(0x0898DDB8u, func_0898DDB8, Void, (Game &game, u32 log)) {
    Frame frame(game, 0x30u);
    const u32 cursor = frame.at(0u);
    func_0898D9C0(game, log);
    const s32 room = s32_at(game, log + 0x4A8u);
    const s32 content = s32_at(game, log + 0x4ACu);
    if (content >= room) {
        u32 index = word(game, log + 0x220u);
        u32 end = word(game, log + 0x224u);
        put(game, cursor, index);
        while (index != end) {
            func_0898DB58(game, log, index);
            func_0898D9E8(game, log, cursor, 0x80u, 1u);
            index = word(game, cursor);
            end = word(game, log + 0x224u);
        }
        return;
    }
    const u32 end = word(game, log + 0x224u);
    put(game, cursor, end - 1u);
    if (signed_of(end - 1u) < 0) put(game, cursor, end + 0x7Fu);
    const u32 begin = word(game, log + 0x220u);
    u32 index = word(game, cursor);
    const u32 stop = signed_of(begin - 1u) < 0 ? begin + 0x7Fu : begin - 1u;
    if (stop == index) {
        return;
    }
    s32 height = s8_at(game, index + log + 0x428u);
    if (height < content) {
        do {
            func_0898D9E8(game, log, cursor, 0x80u, 0xFFFFFFFFu);
            index = word(game, cursor);
            if (stop == index) {
                index = 0u;
                break;
            }
            height += s8_at(game, index + log + 0x428u);
        } while (height < s32_at(game, log + 0x4ACu));
    }
    if (height <= 0) return;
    const u32 renderer = word(game, 0x08CF68E8u);
    const s32 space = signed_of(word(game, log + 0x4ACu) - static_cast<u32>(height));
    const float line = float_at(game, renderer + 0x68u) + 14.0f;
    const float y = psp_mul(psp_mul(line, float_at(game, renderer + 0x24u)), static_cast<float>(space)) + float_at(game, log + 0x4B0u);
    func_08A4D738(game, renderer, 0.0f, y);
    put(game, cursor, index);
    u32 line_index = word(game, cursor);
    s32 drawn = 0;
    do {
        ++drawn;
        func_0898DB58(game, log, line_index);
        func_0898D9E8(game, log, cursor, 0x80u, 1u);
        line_index = word(game, cursor);
    } while (drawn != height);
}

// Copy assignment of the log in a0 from the one in a1: the base, the part at +0x130, the ring of 128 strings (+0x228) with their
// heights (+0x428) and the layout fields from +0x4A8 to +0x4C0. A null source copies only what 0x08995138 does.
GT_FUNCTION(0x0898DF5Cu, func_0898DF5C, Void, (Game &game, u32 log, u32 other)) {
    Frame frame(game, 0x30u);
    func_08995138(game, log, other);
    if (other == 0u) return;
    func_0898449C(game, log + 0x130u, other + 0x130u);
    const u32 begin = word(game, other + 0x220u);
    const u32 end = word(game, other + 0x224u);
    put(game, log + 0x220u, begin);
    put(game, log + 0x224u, end);
    for (u32 i = 0u; i != 0x80u; ++i) {
        func_08B855E0(game, log + 0x228u + i * 4u, other + 0x228u + i * 4u);
        put8(game, log + 0x428u + i, u8_at(game, other + 0x428u + i));
    }
    const u32 flag = u8_at(game, other + 0x4C0u);
    const u32 room = word(game, other + 0x4A8u);
    const u32 content = word(game, other + 0x4ACu);
    const u32 position = word(game, other + 0x4B0u);
    const u32 field_4B4 = word(game, other + 0x4B4u);
    const u32 field_4B8 = word(game, other + 0x4B8u);
    const u32 field_4BC = word(game, other + 0x4BCu);
    put8(game, log + 0x4C0u, flag);
    put(game, log + 0x4A8u, room);
    put(game, log + 0x4ACu, content);
    put(game, log + 0x4B0u, position);
    put(game, log + 0x4B4u, field_4B4);
    put(game, log + 0x4B8u, field_4B8);
    put(game, log + 0x4BCu, field_4BC);
}

} // namespace gt::game
