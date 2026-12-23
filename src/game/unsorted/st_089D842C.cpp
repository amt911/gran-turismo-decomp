// Structured rewrites of functions from 089D842C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D842C {

using namespace gt::game::structured;

namespace {

// Releases the reference of a reference-counted string: its count is at data - 4, its header at data - 0xC.
static void release_string_574(Runtime &rt, AllegrexContext &ctx, u32 field, u32 allocator_slot) {
    constexpr u32 kEmptyHeader = 0x08D74FD0u;
    const u32 data = word(rt, field);
    const u32 header = data - 0xCu;
    give(ctx, data);
    if (header == kEmptyHeader) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
}

} // namespace

// Stores the float in +0x88 when the byte at +0x8C is set, else in +0x84, then tail-calls the object's virtual +0x198.
void func_089D842C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 offset = u8_at(rt, object + 0x8Cu) == 0u ? 0x84u : 0x88u;
    put_float(rt, object + offset, float_argument(ctx, 0));
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x198u), {object});
}

// Stores the float in +0x84 when the byte at +0x8C is set, else in +0x88, then tail-calls the object's virtual +0x198.
void func_089D844C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 offset = u8_at(rt, object + 0x8Cu) == 0u ? 0x88u : 0x84u;
    put_float(rt, object + offset, float_argument(ctx, 0));
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x198u), {object});
}

// A float of the object's current record. With the byte at +0x8C set, the record is picked by (virtual +0x1C8) - value - 1
// and its float at +0xC is returned; otherwise virtual +0x1D0 gives the record and its float at +0x10 is returned.
void func_089DA4E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        const u32 table = word(rt, object);
        const u32 lookup = word(rt, table + 0x1D0u);
        const u32 position = call_virtual(rt, ctx, object, 0x1C8u, {object}) - value;
        give(ctx, position);
        const u32 record = call(rt, ctx, lookup, {object, position - 1u});
        give_float(ctx, float_at(rt, record + 0xCu));
        return;
    }
    const u32 record = call_virtual(rt, ctx, object, 0x1D0u, {object});
    give_float(ctx, float_at(rt, record + 0x10u));
}

// Static constructor / destructor of this unit: (selector, id). Only id 0xFFFF does anything; selector 1 builds the statics
// and registers the twelve named entries, selector 0 destroys them.
void func_089DA994(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x70u);
        give(ctx, 0xFFFFu);
        if (selector == 1u) {
            if (id != 0xFFFFu) return;
            call(rt, ctx, 0x08B28DCCu, {0x08CF5428u});
            call(rt, ctx, 0x08B28DCCu, {0x08CF5400u});
            call(rt, ctx, 0x08A92114u, {0x08CF531Cu, 0x08CA7434u, 0x1C0u, 0x089DA8C4u, 0x089DBB5Cu, 0x089DA8E8u});
            constexpr u32 kTable = 0x08CDEAB8u;
            for (u32 index = 0u; index < 11u; ++index)
                put(rt, kTable + index * 8u, word(rt, 0x08C8CC28u - index * 4u));
            give(ctx, 0x08C90000u);
            call(rt, ctx, 0x08B2095Cu, {0x08CF53F8u, kTable, 11u, kTable});
            call(rt, ctx, 0x0897D534u, {0x08CF530Cu, 0x08CA7434u, 0x089DC0ECu, 0x089DB78Cu});

            struct Registration {
                u32 name, text, pair;
            };
            static constexpr Registration kRegistrations[] = {
                {0x08CF53E8u, 0x08CA7440u, 0x08C8D364u}, {0x08CF53D8u, 0x08CA744Cu, 0x08C8D35Cu},
                {0x08CF53C8u, 0x08CA7454u, 0x08C8D354u}, {0x08CF53B8u, 0x08CA745Cu, 0x08C8D34Cu},
                {0x08CF53A8u, 0x08CA7468u, 0x08C8D344u}, {0x08CF5398u, 0x08CA7474u, 0x08C8D33Cu},
                {0x08CF5388u, 0x08CA7480u, 0x08C8D334u}, {0x08CF5378u, 0x08CA7490u, 0x08C8D32Cu},
                {0x08CF5368u, 0x08CA749Cu, 0x08C8D324u}, {0x08CF5358u, 0x08CA74A8u, 0x08C8D31Cu},
                {0x08CF5348u, 0x08CA74B4u, 0x08C8D314u}, {0x08CF5338u, 0x08CA74BCu, 0x08C8D30Cu},
            };
            // Each pair of words is copied to its own stack slot, from +0x58 down.
            u32 offset = 0x58u;
            for (const Registration &entry : kRegistrations) {
                const u32 copy = frame.at(offset);
                const u32 first = word(rt, entry.pair), second = word(rt, entry.pair + 4u);
                put(rt, copy, first);
                put(rt, copy + 4u, second);
                give(ctx, entry.pair);
                call(rt, ctx, 0x08C0645Cu, {entry.name, entry.text, copy, 0x08CF530Cu, first, second});
                offset -= 8u;
            }
            return;
        }
        if (selector != 0u || id != 0xFFFFu) return;
        call(rt, ctx, 0x08B28DC4u, {0x08CF5400u});
    }
    tail_call(ctx, 0x08B28DC4u, {0x08CF5428u});
}

// Constructor of the object: base class, vtables, six empty 12-byte entries, an empty string, two members, the flag word at
// +0x140 and three default 16-byte records. Returns the flag word.
void func_089DE7D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896BDF8u, {object});
    put(rt, object, 0x08CBC738u);
    put(rt, object + 0x38u, 0x08CBC970u);
    put(rt, object + 0xE8u, word(rt, 0x08C8CC04u));
    for (u32 entry = object + 0xECu; entry != object + 0x134u; entry += 0xCu) {
        put(rt, entry, 0u);
        put(rt, entry + 4u, 0u);
        put(rt, entry + 8u, 0u);
    }
    constexpr u32 kEmptyString = 0x08D74FD0u + 0xCu;
    put(rt, object + 0x134u, kEmptyString);
    give(ctx, kEmptyString);
    call(rt, ctx, 0x089E4BB8u, {object + 0x138u});
    call(rt, ctx, 0x089E4BB8u, {object + 0x13Cu});

    // Bits 0-1 set, bits 2-12 cleared.
    const u32 flags = with_bit_field(word(rt, object + 0x140u) | 3u, 0u, 2u, 11u);
    put(rt, object + 0x140u, flags);
    put(rt, object + 0x144u, 0u);
    const u32 first = object + 0x150u, second = object + 0x170u, third = object + 0x190u;
    put_float(rt, first, 1.0f);
    put(rt, first + 0x10u, 0xFFFFFFFFu);
    put_float(rt, first + 4u, 1.0f);
    put_float(rt, first + 8u, 1.0f);
    put_float(rt, first + 0xCu, 1.0f);
    put(rt, second, 0u);
    put(rt, second + 0x10u, 0xFFFFFFFFu);
    put(rt, second + 4u, 0u);
    put(rt, second + 8u, 0u);
    put_float(rt, second + 0xCu, 1.0f);
    put(rt, third, 0u);
    put(rt, third + 0x10u, 0xFFFFFFFFu);
    put_float(rt, third + 0xCu, 1.0f);
    put(rt, third + 4u, 0u);
    put(rt, third + 8u, 0u);
    put(rt, object + 0x1B8u, 0u);
    put(rt, object + 0x1B0u, 0u);
    put(rt, object + 0x1BCu, 0u);
    put(rt, object + 0x1B4u, 0u);
    give(ctx, flags);
}

// Texture-cell rectangle of a sprite sheet: clamps the column (+0x20A, count +0x208) and row (+0x20B, count +0x209), writes
// the four corner coordinates from +0x1E8 and tail-calls 0x089E00E4.
void func_089E0188(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 columns = u8_at(rt, object + 0x208u);
    u32 column = u8_at(rt, object + 0x20Au);
    const s32 last_column = signed_of(columns) - 1;
    if (last_column < signed_of(column)) {
        put8(rt, object + 0x20Au, static_cast<u32>(last_column));
        column = static_cast<u32>(last_column);
    }
    column &= 0xFFu;
    const u32 rows = u8_at(rt, object + 0x209u);
    const float cell_width = 1.0f / static_cast<float>(columns);
    u32 row = u8_at(rt, object + 0x20Bu);
    const float left_column = static_cast<float>(column);
    const s32 last_row = signed_of(rows) - 1;
    if (last_row < signed_of(row)) {
        put8(rt, object + 0x20Bu, static_cast<u32>(last_row));
        row = static_cast<u32>(last_row);
    }
    const float cell_height = 1.0f / static_cast<float>(rows);
    const u32 stored_column = u8_at(rt, object + 0x20Au);
    const u32 stored_row = u8_at(rt, object + 0x20Bu);
    row &= 0xFFu;

    const float left = cell_width * left_column;
    const float right = cell_width * static_cast<float>(stored_column + 1u);
    const float left_again = cell_width * static_cast<float>(stored_column);
    const float bottom = cell_height * static_cast<float>(stored_row + 1u);
    const float top = cell_height * static_cast<float>(row);
    const float top_again = cell_height * static_cast<float>(stored_row);
    put_float(rt, object + 0x1E8u, left);
    put_float(rt, object + 0x1F0u, right);
    put_float(rt, object + 0x1F8u, right);
    put_float(rt, object + 0x200u, left_again);
    put_float(rt, object + 0x204u, bottom);
    put_float(rt, object + 0x1ECu, top);
    put_float(rt, object + 0x1F4u, top_again);
    put_float(rt, object + 0x1FCu, bottom);

    give_pair(ctx, stored_row + 1u, static_cast<u32>(last_row));
    give_float(ctx, right);
    tail_call(ctx, 0x089E00E4u, {object, stored_column + 1u, argument(ctx, 2), object, row});
}

// Draws the object's textured quad: (object, sprite, texture, quad_argument, blend_argument; float x, float y). When the
// texture differs from the object's measured one at +0x210, the quad is rescaled and recentred to match.
void func_089E0768(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sprite = argument(ctx, 1);
    const u32 texture = argument(ctx, 2);
    const u32 quad_argument = argument(ctx, 3);
    const u32 blend_argument = argument(ctx, 4);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x80u);

    // The four texture corners, in texels of this texture, as an array on the stack.
    const float width = float_at(rt, texture + 0x18u);
    const float height = float_at(rt, texture + 0x1Cu);
    for (u32 corner = 0u; corner < 4u; ++corner) {
        const float u = float_at(rt, object + 0x1E8u + corner * 8u);
        const float v = float_at(rt, object + 0x1ECu + corner * 8u);
        put_float(rt, frame.at(corner * 8u), psp_mul(width, u));
        put_float(rt, frame.at(corner * 8u + 4u), psp_mul(height, v));
    }

    const float saved_state = call_float(rt, ctx, 0x089A8BF4u, {sprite});
    u32 measured = word(rt, object + 0x210u);
    float shift_x = 0.0f, shift_y = 0.0f;
    float scale_x = 1.0f, scale_y = 1.0f;
    give(ctx, measured);
    if (measured != 0u && measured != texture) {
        call(rt, ctx, 0x089A8C0Cu, {sprite}, {psp_mul(saved_state, saved_state)});
        measured = word(rt, object + 0x210u);
        const s32 texture_width = s16_at(rt, texture + 0x12u);
        u32 previous = measured;
        if (measured == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
            measured = word(rt, object + 0x210u);
        }
        const s32 width_difference = texture_width - s16_at(rt, previous + 0x12u);
        const s32 texture_height = s16_at(rt, texture + 0x14u);
        shift_x = static_cast<float>(width_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
            measured = word(rt, object + 0x210u);
        }
        const s32 height_difference = texture_height - s16_at(rt, previous + 0x14u);
        const float new_width = static_cast<float>(s16_at(rt, texture + 0x12u));
        shift_y = static_cast<float>(height_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
            measured = word(rt, object + 0x210u);
        }
        const s32 old_width = s16_at(rt, previous + 0x12u);
        const float new_height = static_cast<float>(s16_at(rt, texture + 0x14u));
        scale_x = new_width / static_cast<float>(old_width);
        // This last check does not read the object again.
        if (measured == 0u) call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
        scale_y = new_height / static_cast<float>(s16_at(rt, measured + 0x14u));
    }

    float size_x = call_float(rt, ctx, 0x089A8B68u, {sprite});
    float size_y = call_float(rt, ctx, 0x089A8B80u, {sprite});
    const float epsilon = float_of(0x34000000u);
    const float move_x = x - shift_x;
    const float move_y = y - shift_y;
    bool moved = false;
    if (epsilon <= std::fabs(move_x) || epsilon <= std::fabs(move_y)) {
        const u32 transform = call(rt, ctx, 0x089A8B20u, {sprite});
        size_x = psp_mul(size_x, scale_x);
        size_y = psp_mul(size_y, scale_y);
        call(rt, ctx, 0x089C3DA8u, {transform}, {move_x, move_y});
        moved = true;
    }

    call_virtual(rt, ctx, sprite, 0x110u, {sprite, blend_argument});
    put8(rt, sprite + 0x118u, 1u);
    put8(rt, sprite + 0x150u, bit_field(word(rt, object + 0x1B0u), 7u, 1u));
    put8(rt, sprite + 0x151u, bit_field(word(rt, object + 0x1B0u), 8u, 1u));
    put8(rt, sprite + 0x152u, bit_field(word(rt, object + 0x1B0u), 9u, 1u));
    call(rt, ctx, 0x089641C4u, {sprite + 0x160u, object + 0x1C0u});
    put_float(rt, sprite + 0x170u, float_at(rt, object + 0x1E0u));
    const float field_1E4 = float_at(rt, object + 0x1E4u);
    put(rt, sprite + 0x11Cu, texture);
    put_float(rt, sprite + 0x174u, field_1E4);

    if ((word(rt, object + 0x1A0u) & 0x20u) != 0u) {
        const u32 first = call(rt, ctx, 0x08A06FA8u, {object}, {size_x});
        const u32 second = call(rt, ctx, 0x08A06FB0u, {object});
        const u32 third = call(rt, ctx, 0x08A06FB8u, {object});
        call(rt, ctx, 0x089ACCA0u, {sprite, first, second, third, frame.at(0u)}, {size_x, size_y});
    } else {
        call(rt, ctx, 0x089A9654u, {sprite, frame.at(0u), quad_argument},
             {size_x, size_y, float_at(rt, object + 0x11Cu)});
    }
    call(rt, ctx, 0x089A8C24u, {sprite});
    call_virtual(rt, ctx, sprite, 0x114u, {sprite});
    if (moved) {
        const u32 transform = call(rt, ctx, 0x089A8B20u, {sprite}, {saved_state});
        call(rt, ctx, 0x089C3DA8u, {transform}, {shift_x - x, shift_y - y});
    }
    call(rt, ctx, 0x089A8C0Cu, {sprite}, {saved_state});
}

// Destructor: restores the vtables, destroys the six holders from +0x220 down to +0x20C, releases the strings at +0x1AC,
// +0x1A8 and +0x1A4, then runs the base destructor 0x08A08B2C.
void func_089E2548(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CBC4E0u);
    put(rt, object + 0x38u, 0x08CBC71Cu);
    give(ctx, 0x08CBC71Cu);
    for (u32 offset = 0x220u; offset >= 0x20Cu; offset -= 4u) call(rt, ctx, guest::holder_destroy, {object + offset});
    release_string_574(rt, ctx, object + 0x1ACu, frame.at(2u));
    release_string_574(rt, ctx, object + 0x1A8u, frame.at(1u));
    release_string_574(rt, ctx, object + 0x1A4u, frame.at(0u));
    call(rt, ctx, 0x08A08B2Cu, {object});
}

// Constructor over base 0x089FE2F8 (object, argument): vtable, both scales at +0x18 / +0x1C to 1.0, size halfwords to zero.
void func_089E4B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089FE2F8u, {object, argument(ctx, 1)});
    constexpr u32 kVtable = 0x08CCF8B0u;
    put_float(rt, object + 0x1Cu, 1.0f);
    put(rt, object, kVtable);
    put16(rt, object + 0x12u, 0u);
    put16(rt, object + 0x14u, 0u);
    put_float(rt, object + 0x18u, 1.0f);
    give(ctx, kVtable);
}

// The float 0x0896A35C(object, 0, 0, 0, &out) produces, minus the sum of the signed halves at +0x124 and +0x126.
void func_089E4E3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, 0u, frame.at(0u)});
    const s32 sum = s16_at(rt, object + 0x124u) + s16_at(rt, object + 0x126u);
    give(ctx, static_cast<u32>(sum));
    give_float(ctx, float_at(rt, frame.at(0u)) - static_cast<float>(sum));
}

} // namespace st_089D842C
} // namespace gt::game

GT_DECOMP(0x089D842Cu, gt::game::st_089D842C::func_089D842C, gt::ReturnKind::Word);
GT_DECOMP(0x089D844Cu, gt::game::st_089D842C::func_089D844C, gt::ReturnKind::Word);
GT_DECOMP(0x089DA4E0u, gt::game::st_089D842C::func_089DA4E0, gt::ReturnKind::Float);
GT_DECOMP(0x089DA994u, gt::game::st_089D842C::func_089DA994, gt::ReturnKind::Word);
GT_DECOMP(0x089DE7D4u, gt::game::st_089D842C::func_089DE7D4, gt::ReturnKind::Word);
GT_DECOMP(0x089E0188u, gt::game::st_089D842C::func_089E0188, gt::ReturnKind::Word);
GT_DECOMP(0x089E0768u, gt::game::st_089D842C::func_089E0768, gt::ReturnKind::Word);
GT_DECOMP(0x089E2548u, gt::game::st_089D842C::func_089E2548, gt::ReturnKind::Word);
GT_DECOMP(0x089E4B34u, gt::game::st_089D842C::func_089E4B34, gt::ReturnKind::Word);
GT_DECOMP(0x089E4E3Cu, gt::game::st_089D842C::func_089E4E3C, gt::ReturnKind::Float);
