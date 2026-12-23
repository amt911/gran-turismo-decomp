// Structured rewrites of functions from 0898B53C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Script accessor of a float attribute at `offset` of the object 0x089896CC finds. a0 = result holder, a2 = mode (0 reads the
// attribute into a0, 1 sets it from the script value *a3, others do nothing), a3 = pointer to the value.
static void float_attribute_060(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 destination = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source_cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object_holder = frame.at(4u);
        call(rt, ctx, 0x089896CCu, {object_holder, context});
        const u32 object = word(rt, object_holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const u32 result = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, object + offset)});
        const u32 built = word(rt, result);
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, built});
        call(rt, ctx, guest::holder_destroy, {result});
        call(rt, ctx, guest::holder_destroy, {object_holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object_holder = frame.at(0u);
    call(rt, ctx, 0x089896CCu, {object_holder, context});
    const u32 object = word(rt, object_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
    const u32 source = word(rt, source_cell);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
    const u32 method = word(rt, word(rt, source) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {source});
    put_float(rt, object + offset, value);
    call(rt, ctx, guest::holder_destroy, {object_holder});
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

// Script accessor of a string attribute of the object 0x089896CC finds. a0 = result holder, a2 = mode (0 reads +0x120 into a0,
// 1 sets +0x120 and the flag +0x1B4 from the script value *a3), a3 = pointer to the value.
void func_0898B53C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source_cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (mode == 0u) {
        const u32 object_holder = frame.at(0xCu);
        call(rt, ctx, 0x089896CCu, {object_holder, context});
        const u32 object = word(rt, object_holder);
        const u32 result = frame.at(0x10u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        call(rt, ctx, 0x08A6D2D4u, {result, object + 0x120u});
        const u32 built = word(rt, result);
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, built});
        call(rt, ctx, guest::holder_destroy, {result});
        call(rt, ctx, guest::holder_destroy, {object_holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object_holder = frame.at(8u);
    call(rt, ctx, 0x089896CCu, {object_holder, context});
    const u32 object = word(rt, object_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
    const u32 source = word(rt, source_cell);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
    const u32 text = frame.at(4u);
    call_virtual(rt, ctx, source, 0xCu, {text, source});
    call(rt, ctx, 0x08B855E0u, {object + 0x120u, text});
    put8(rt, object + 0x1B4u, mode);
    give(ctx, 0x08D74FD0u);
    release_string_060(rt, ctx, word(rt, text), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {object_holder});
}

// Script accessor of an optional integer (flag at +0x128, value at +0x12C) of the object 0x089896CC finds. a0 = result holder,
// a2 = mode (0 reads it, -1 when unset; 1 sets it from the script value *a3, a negative one unsets it), a3 = pointer to the value.
void func_0898BDB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source_cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 0u) {
        give(ctx, 1u);
        if (mode != 1u) return;
    }
    const u32 object_holder = frame.at(8u);
    call(rt, ctx, 0x089896CCu, {object_holder, context});
    if (mode == 0u) {
        u32 object = word(rt, object_holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const u32 is_set = u8_at(rt, object + 0x128u);
        give(ctx, is_set);
        object = word(rt, object_holder);
        u32 result;
        if (is_set != 0u) {
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
            const u32 value = word(rt, object + 0x12Cu);
            result = frame.at(4u);
            call(rt, ctx, guest::new_integer_object, {result, value});
        } else {
            result = frame.at(0u);
            call(rt, ctx, guest::new_integer_object, {result, 0xFFFFFFFFu});
        }
        const u32 built = word(rt, result);
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, built});
        call(rt, ctx, guest::holder_destroy, {result});
    } else {
        const u32 source = word(rt, source_cell);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
        const u32 value = call_virtual(rt, ctx, source, 0x3Cu, {source});
        if (signed_of(value) >= 0) {
            u32 object = word(rt, object_holder);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
            put8(rt, object + 0x128u, mode);
            object = word(rt, object_holder);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
            put(rt, object + 0x12Cu, value);
        } else {
            const u32 object = word(rt, object_holder);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
            put8(rt, object + 0x128u, 0u);
        }
    }
    call(rt, ctx, guest::holder_destroy, {object_holder});
}

// Script accessor of the float attribute at +0x1AC. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
void func_0898C258(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_060(rt, ctx, 0x1ACu);
}

// Script accessor of the float attribute at +0x1B0. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
void func_0898C34C(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_060(rt, ctx, 0x1B0u);
}

// Script accessor of the float attribute at +0x138. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
void func_0898C630(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_060(rt, ctx, 0x138u);
}

// Script accessor of the float attribute at +0x160. a0 = result holder, a2 = mode (0 get, 1 set), a3 = pointer to the value.
void func_0898C948(Runtime &rt, AllegrexContext &ctx) {
    float_attribute_060(rt, ctx, 0x160u);
}

// Script accessor of a float computed by 0x089833AC from the object's part at +0xF0. a0 = result holder, a2 = mode (0 get;
// 1 only calls virtual +0x54 of the value *a3 and stores nothing), a3 = pointer to the value.
void func_0898CC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source_cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object_holder = frame.at(4u);
        call(rt, ctx, 0x089896CCu, {object_holder, context});
        const u32 object = word(rt, object_holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const float value = call_float(rt, ctx, 0x089833ACu, {object + 0xF0u});
        const u32 result = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {result}, {value});
        const u32 built = word(rt, result);
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, built});
        call(rt, ctx, guest::holder_destroy, {result});
        call(rt, ctx, guest::holder_destroy, {object_holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object_holder = frame.at(0u);
    call(rt, ctx, 0x089896CCu, {object_holder, context});
    const u32 object = word(rt, object_holder);
    give(ctx, object);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
    const u32 source = word(rt, source_cell);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
    call_virtual(rt, ctx, source, 0x54u, {source});
    call(rt, ctx, guest::holder_destroy, {object_holder});
}

// Destructor of the object in a0: releases its strings at +0x1F4 and +0x120, the holder at +0x1E0 and the vectors at +0x1D4
// and +0x1BC, then destroys the part at +0xF0 and the base.
void func_0898D6D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 title = word(rt, object + 0x1F4u);
    put(rt, object, 0x08CBC030u);
    put(rt, object + 0x38u, 0x08CBC26Cu);
    give(ctx, 0x08CBC030u);
    release_string_060(rt, ctx, title, frame.at(3u));
    call(rt, ctx, guest::holder_destroy, {object + 0x1E0u});
    put(rt, object + 0xF0u, 0x08CCE158u);
    give(ctx, 0x08CCE158u);
    destroy_word_vector_060(rt, ctx, object + 0x1D4u, frame.at(2u));
    destroy_word_vector_060(rt, ctx, object + 0x1BCu, frame.at(1u));
    release_string_060(rt, ctx, word(rt, object + 0x120u), frame.at(0u));
    call(rt, ctx, 0x0897D548u, {object + 0xF0u});
    call(rt, ctx, 0x0896BC0Cu, {object});
}

// Draws the log in a0, a ring of 128 lines from +0x220 to +0x224. If the content height (+0x4AC) reaches the room (+0x4A8) every
// line is drawn; otherwise the newest lines are counted back by their heights (+0x428) and drawn from a computed position.
void func_0898DDB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 log = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 cursor = frame.at(0u);
    call(rt, ctx, 0x0898D9C0u, {log});
    const s32 room = s32_at(rt, log + 0x4A8u);
    const s32 content = s32_at(rt, log + 0x4ACu);
    if (content >= room) {
        u32 index = word(rt, log + 0x220u);
        u32 end = word(rt, log + 0x224u);
        put(rt, cursor, index);
        while (index != end) {
            call(rt, ctx, 0x0898DB58u, {log, index});
            call(rt, ctx, 0x0898D9E8u, {log, cursor, 0x80u, 1u});
            index = word(rt, cursor);
            end = word(rt, log + 0x224u);
        }
        give(ctx, end);
        return;
    }
    const u32 end = word(rt, log + 0x224u);
    put(rt, cursor, end - 1u);
    if (signed_of(end - 1u) < 0) put(rt, cursor, end + 0x7Fu);
    const u32 begin = word(rt, log + 0x220u);
    u32 index = word(rt, cursor);
    const u32 stop = signed_of(begin - 1u) < 0 ? begin + 0x7Fu : begin - 1u;
    if (stop == index) {
        give(ctx, index + log);
        return;
    }
    s32 height = s8_at(rt, index + log + 0x428u);
    if (height < content) {
        do {
            call(rt, ctx, 0x0898D9E8u, {log, cursor, 0x80u, 0xFFFFFFFFu});
            index = word(rt, cursor);
            if (stop == index) {
                index = 0u;
                break;
            }
            height += s8_at(rt, index + log + 0x428u);
        } while (height < s32_at(rt, log + 0x4ACu));
    }
    give(ctx, 0x08CF0000u);
    if (height <= 0) return;
    const u32 renderer = word(rt, 0x08CF68E8u);
    const s32 space = signed_of(word(rt, log + 0x4ACu) - static_cast<u32>(height));
    const float line = float_at(rt, renderer + 0x68u) + 14.0f;
    const float y = psp_mul(psp_mul(line, float_at(rt, renderer + 0x24u)), static_cast<float>(space)) + float_at(rt, log + 0x4B0u);
    call(rt, ctx, 0x08A4D738u, {renderer}, {0.0f, y});
    put(rt, cursor, index);
    u32 line_index = word(rt, cursor);
    s32 drawn = 0;
    do {
        ++drawn;
        call(rt, ctx, 0x0898DB58u, {log, line_index});
        call(rt, ctx, 0x0898D9E8u, {log, cursor, 0x80u, 1u});
        line_index = word(rt, cursor);
    } while (drawn != height);
}

// Copy assignment of the log in a0 from the one in a1: the base, the part at +0x130, the ring of 128 strings (+0x228) with their
// heights (+0x428) and the layout fields from +0x4A8 to +0x4C0. A null source copies only what 0x08995138 does.
void func_0898DF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 log = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08995138u, {log, other});
    if (other == 0u) return;
    call(rt, ctx, 0x0898449Cu, {log + 0x130u, other + 0x130u});
    const u32 begin = word(rt, other + 0x220u);
    const u32 end = word(rt, other + 0x224u);
    put(rt, log + 0x220u, begin);
    put(rt, log + 0x224u, end);
    for (u32 i = 0u; i != 0x80u; ++i) {
        call(rt, ctx, 0x08B855E0u, {log + 0x228u + i * 4u, other + 0x228u + i * 4u});
        put8(rt, log + 0x428u + i, u8_at(rt, other + 0x428u + i));
    }
    const u32 flag = u8_at(rt, other + 0x4C0u);
    const u32 room = word(rt, other + 0x4A8u);
    const u32 content = word(rt, other + 0x4ACu);
    const u32 position = word(rt, other + 0x4B0u);
    const u32 field_4B4 = word(rt, other + 0x4B4u);
    const u32 field_4B8 = word(rt, other + 0x4B8u);
    const u32 field_4BC = word(rt, other + 0x4BCu);
    put8(rt, log + 0x4C0u, flag);
    put(rt, log + 0x4A8u, room);
    put(rt, log + 0x4ACu, content);
    put(rt, log + 0x4B0u, position);
    put(rt, log + 0x4B4u, field_4B4);
    put(rt, log + 0x4B8u, field_4B8);
    put(rt, log + 0x4BCu, field_4BC);
    give(ctx, flag);
}

} // namespace st_0898B53C
} // namespace gt::game

GT_DECOMP(0x0898B53Cu, gt::game::st_0898B53C::func_0898B53C, gt::ReturnKind::Word);
GT_DECOMP(0x0898BDB4u, gt::game::st_0898B53C::func_0898BDB4, gt::ReturnKind::Word);
GT_DECOMP(0x0898C258u, gt::game::st_0898B53C::func_0898C258, gt::ReturnKind::Word);
GT_DECOMP(0x0898C34Cu, gt::game::st_0898B53C::func_0898C34C, gt::ReturnKind::Word);
GT_DECOMP(0x0898C630u, gt::game::st_0898B53C::func_0898C630, gt::ReturnKind::Word);
GT_DECOMP(0x0898C948u, gt::game::st_0898B53C::func_0898C948, gt::ReturnKind::Word);
GT_DECOMP(0x0898CC60u, gt::game::st_0898B53C::func_0898CC60, gt::ReturnKind::Word);
GT_DECOMP(0x0898D6D8u, gt::game::st_0898B53C::func_0898D6D8, gt::ReturnKind::Word);
GT_DECOMP(0x0898DDB8u, gt::game::st_0898B53C::func_0898DDB8, gt::ReturnKind::Word);
GT_DECOMP(0x0898DF5Cu, gt::game::st_0898B53C::func_0898DF5C, gt::ReturnKind::Word);
