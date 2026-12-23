// Structured rewrites of functions from 088F3484 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F3484 {

using namespace gt::game::structured;

namespace {

// Destructor body shared by 088F4094 and 088F40CC: restores the vtable, frees the buffer at +4 and runs the base destructor.
static void destroy_buffer_owner_328(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 buffer = word(rt, object + 4u);
        put(rt, object, 0x08CC3C58u);
        give(ctx, 0x08CC3C58u);
        call(rt, ctx, guest::free, {buffer});
    }
    tail_call(ctx, 0x08AF20E8u, {object});
}

// Calls 0x089467AC on the curve at `curve` with `input`; the other argument registers go through as they stand.
static float curve_value_328(Runtime &rt, AllegrexContext &ctx, u32 curve, float input) {
    return call_float(rt, ctx, 0x089467ACu,
                      {curve, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
                       argument(ctx, 6)},
                      {input});
}

} // namespace

// Builds a polygon outline: one block of fixed rows / coordinate pairs, then the corners from `corner` up to `last`
// (both arguments plus one, modulo 4). Returns the number of points.
void func_088F3484(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    u32 corner = (argument(ctx, 1) + 1u) & 3u;
    const u32 last = (argument(ctx, 2) + 1u) & 3u;
    const u32 rows = argument(ctx, 3);
    const u32 pairs = argument(ctx, 4);
    const u32 second_block = argument(ctx, 5);
    const u32 first_block = argument(ctx, 6);
    const u32 corner_rows = argument(ctx, 7);
    for (u32 i = 0u; i < 3u; ++i) put(rt, rows + i * 4u, word(rt, first_block + i * 4u));
    for (u32 i = 0u; i < 2u; ++i) put(rt, pairs + i * 4u, word(rt, first_block + 0xCu + i * 4u));
    for (u32 i = 0u; i < 3u; ++i) put(rt, rows + 0xCu + i * 4u, word(rt, second_block + i * 4u));
    for (u32 i = 0u; i < 2u; ++i) put(rt, pairs + 8u + i * 4u, word(rt, second_block + 0xCu + i * 4u));
    u32 row_out = rows + 0x18u;
    u32 pair_out = pairs + 0x10u;
    u32 count = 2u;
    while (corner != last) {
        const u32 row = corner_rows + corner * 12u;
        const u32 pair_offset = corner * 8u;
        for (u32 i = 0u; i < 3u; ++i) put(rt, row_out + i * 4u, word(rt, row + i * 4u));
        corner = (corner + 1u) & 3u;
        ++count;
        row_out += 0xCu;
        put(rt, pair_out, word(rt, word(rt, owner + 0x1A4u) + pair_offset));
        put(rt, pair_out + 4u, word(rt, word(rt, owner + 0x1A4u) + pair_offset + 4u));
        pair_out += 8u;
    }
    give(ctx, count);
}

// Destructor: sets the vtable, frees the buffer at +4 of the object and tail-calls the base destructor 0x08AF20E8.
void func_088F4094(Runtime &rt, AllegrexContext &ctx) {
    destroy_buffer_owner_328(rt, ctx);
}

// Destructor: sets the vtable, frees the buffer at +4 of the object and tail-calls the base destructor 0x08AF20E8.
void func_088F40CC(Runtime &rt, AllegrexContext &ctx) {
    destroy_buffer_owner_328(rt, ctx);
}

// Builds the 0x828-byte object with its self-referencing links, publishes it at *out, builds the function-local static
// on first use, stores it at out+4 and tail-calls 0x088F574C.
void func_088F5594(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    constexpr u32 guard = 0x08D76128u;
    constexpr u32 instance = 0x08D76130u;
    u32 object = 0u;
    u32 second_argument = 0x08CC3BA8u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B62344u, {0x828u});
        put(rt, object + 0x404u, 0u);
        put(rt, object + 0x80Cu, 0u);
        put(rt, object + 0x810u, 0x08CC3DF0u);
        put(rt, object + 0x408u, 0x08CC3BA8u);
        put(rt, object, 0x08CC3BA8u);
        put(rt, object + 0x81Cu, 0x12345678u);
        put(rt, object + 0x814u, object + 0x408u);
        put(rt, object + 0x820u, 0u);
        put(rt, object + 0x818u, object);
        put8(rt, object + 0x824u, 1u);
        put(rt, out, object);
        const s32 built = s8_at(rt, guard);
        give(ctx, static_cast<u32>(built));
        if (built == 0) {
            const u32 acquired = call(rt, ctx, 0x08B6441Cu, {guard, second_argument, object + 0x810u, object + 0x408u});
            second_argument = 0x08D70000u;
            if (acquired != 0u) {
                put(rt, instance, 0x08CC3E20u);
                give(ctx, 0x08CC3E20u);
                call(rt, ctx, 0x08B64494u, {guard});
            }
        }
        put(rt, out + 4u, instance);
    }
    tail_call(ctx, 0x088F574Cu, {guard, second_argument, object + 0x810u, object + 0x408u});
}

// Fills the 0x3C-byte record `out` from the car object `source` (`id` is stored at +2), unless the holder's byte +2 is
// set. The weight at +0x2C comes from two curves of the gear's group.
void func_088F587C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 id = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = word(rt, source + 8u);
    const u32 gate = u8_at(rt, holder + 2u);
    if (gate != 0u) {
        give(ctx, gate);
        return;
    }
    const u32 reduced = call(rt, ctx, 0x08949A08u, {word(rt, source + 0xCu)});
    const u32 state = call(rt, ctx, 0x08955300u, {source, id});
    const u32 pose = call(rt, ctx, 0x0893C780u, {source, id});
    float weight = 0.0f;
    if (u8_at(rt, state + 0x10Cu) != 0u) {
        const u32 gear = u8_at(rt, state + 0xE9u);
        u32 group = 0u;
        if (gear < 0x17u) {
            const u32 gear_bit = 1u << gear;
            if ((gear_bit & 0x703Cu) != 0u) {
                group = 1u;
            } else if ((gear_bit & 0x00700040u) != 0u) {
                group = 2u;
            }
        }
        float scale = float_at(rt, state + 0x104u);
        if (reduced != 0u) scale = scale * 0.8f;
        const u32 offset = group * 132u;
        constexpr u32 curves = 0x08CE9C88u;
        const float across = curve_value_328(rt, ctx, curves + offset + 0x20u, scale);
        const float along = curve_value_328(rt, ctx, curves + offset + 0x6Cu, float_at(rt, state + 0x100u));
        const u32 settings = curves + offset;
        weight = call_float(rt, ctx, 0x08B49D7Cu, {}, {along * along + across * across});
        const float over = float_at(rt, state + 0x4Cu) - float_at(rt, settings + 0x7Cu);
        if (0.0f < over) weight = weight + over * float_at(rt, settings + 0x80u);
        if (u8_at(rt, state + 0xE9u) == 8u) {
            weight = 0.0f;
        } else {
            if (!(weight == 0.0f)) weight = weight + float_at(rt, settings + 0x78u);
            if (1.0f < weight) weight = 1.0f;
        }
    }
    const u32 tag = call(rt, ctx, 0x089552F4u, {source});
    put16(rt, out, tag);
    put16(rt, out + 2u, id);
    const u32 gear = u8_at(rt, state + 0xE9u);
    put(rt, out + 4u, gear);
    const u32 pose_value = word(rt, pose + 0x10u);
    put_float(rt, out + 0x2Cu, weight);
    put(rt, out + 0x18u, pose_value);
    put_float(rt, out + 0x14u, float_at(rt, holder + 0x704u) + float_at(rt, state + 0x10u));
    put_float(rt, out + 8u, float_at(rt, holder + 0x10u) + float_at(rt, state));
    put(rt, out + 0xCu, word(rt, state + 0xBCu));
    put_float(rt, out + 0x10u, -(float_at(rt, holder + 0x14u) + float_at(rt, state + 4u)));
    for (u32 i = 0u; i < 4u; ++i) put(rt, out + 0x1Cu + i * 4u, word(rt, pose + 0x18u + i * 4u));
    const float shift = float_at(rt, out + 0x20u);
    put_float(rt, out + 0x28u, float_at(rt, out + 0x28u) + shift * -0.05f);
    put(rt, out + 0x30u, word(rt, state + 0x3Cu));
    put(rt, out + 0x34u, word(rt, state + 0x30u));
    put(rt, out + 0x38u, word(rt, state + 0x34u));
    give(ctx, gear);
}

// Looks up a target with 0x088F5C8C and, if found, passes it to 0x088F6DFC with stack copies of the point `position`
// (w = 1), the vector `direction` and the 4-word value `colour`, plus the two floats.
void func_088F5D20(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 1);
    const u32 direction = argument(ctx, 2);
    const u32 colour = argument(ctx, 3);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 target = call(rt, ctx, 0x088F5C8Cu, {argument(ctx, 0), position, direction, colour}, {first, second});
    if (target == 0u) return;
    const u32 position_copy = frame.at(0xCu);
    const u32 direction_copy = frame.at(0u);
    const u32 colour_copy = frame.at(0x1Cu);
    for (u32 i = 0u; i < 3u; ++i) put(rt, position_copy + i * 4u, word(rt, position + i * 4u));
    put_float(rt, position_copy + 0xCu, 1.0f);
    for (u32 i = 0u; i < 3u; ++i) put(rt, direction_copy + i * 4u, word(rt, direction + i * 4u));
    for (u32 i = 0u; i < 4u; ++i) put(rt, colour_copy + i * 4u, word(rt, colour + i * 4u));
    call(rt, ctx, 0x088F6DFCu, {target, position_copy, direction_copy, colour_copy}, {first, second});
}

// Updates a camera object from the viewport `view`: loads its matrices, stores transposed copies and the eye position,
// then derives the clip planes, the screen scale factors and the field of view.
void func_088F6FC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 camera = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 viewport = call(rt, ctx, 0x08AF2834u, {argument(ctx, 1)});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B567F4u, {camera});
    call(rt, ctx, 0x08B56A00u, {0u});
    call(rt, ctx, 0x08B567F4u, {camera + 0x40u});
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B563C0u);
    call(rt, ctx, 0x08B567F4u, {camera + 0x80u});
    call(rt, ctx, 0x08B56940u);

    constexpr u32 origin = 0x08C8A420u;
    const u32 origin_x = word(rt, origin), origin_y = word(rt, origin + 4u);
    const u32 origin_z = word(rt, origin + 8u), origin_w = word(rt, origin + 0xCu);
    for (u32 row = 0u; row < 2u; ++row) {
        for (u32 column = 0u; column < 4u; ++column) {
            put(rt, camera + 0xC0u + (row * 4u + column) * 4u, word(rt, camera + column * 0x10u + row * 4u));
        }
    }
    put(rt, frame.at(0x18u), origin_z);
    put(rt, frame.at(0x1Cu), origin_w);
    put(rt, frame.at(0x10u), origin_x);
    put(rt, frame.at(0x14u), origin_y);
    call(rt, ctx, 0x08B569A0u, {origin_x, origin_y, origin_w});
    call(rt, ctx, 0x08B563C0u);
    call(rt, ctx, 0x08B5A7A8u, {frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x08B56940u);

    const float depth = float_at(rt, camera + 0x28u);
    const float depth_minus = depth - 1.0f;
    for (u32 row = 0u; row < 3u; ++row) {
        for (u32 column = 0u; column < 3u; ++column) {
            put(rt, camera + 0xECu + (row * 3u + column) * 4u, word(rt, camera + 0x40u + column * 0x10u + row * 4u));
        }
    }
    put_float(rt, camera + 0x130u, 0.01f);
    put_float(rt, camera + 0x134u, 1000.0f);
    if (!(depth_minus == 0.0f)) put_float(rt, camera + 0x130u, float_at(rt, camera + 0x38u) / depth_minus);
    const float depth_plus = depth + 1.0f;
    if (!(depth_plus == 0.0f)) put_float(rt, camera + 0x134u, float_at(rt, camera + 0x38u) / depth_plus);

    s32 width = s32_at(rt, viewport + 4u);
    s32 height = s32_at(rt, viewport + 8u);
    float width_value = static_cast<float>(width);
    if (width <= 0) {
        width_value = 1.0f;
        width = 1;
    }
    float height_value = static_cast<float>(height);
    if (height <= 0) {
        height = 1;
        height_value = 1.0f;
    }

    const float scale_x = float_at(rt, camera);
    float left = -1.0f, right = 1.0f, span_x = 2.0f, sum_x = 0.0f;
    float near_plane;
    if (scale_x == 0.0f) {
        near_plane = float_at(rt, camera + 0x130u);
    } else {
        const float offset = float_at(rt, camera + 0x20u);
        near_plane = float_at(rt, camera + 0x130u);
        right = psp_mul(near_plane, offset + 1.0f) / scale_x;
        left = psp_mul(offset - 1.0f, near_plane) / scale_x;
        span_x = right - left;
        sum_x = left + right;
    }
    const float scale_y = float_at(rt, camera + 0x14u);
    float bottom = -1.0f, top = 1.0f, span_y = 2.0f, sum_y = 0.0f;
    if (!(scale_y == 0.0f)) {
        const float offset = float_at(rt, camera + 0x24u);
        top = psp_mul(near_plane, offset + 1.0f) / scale_y;
        bottom = psp_mul(offset - 1.0f, near_plane) / scale_y;
        span_y = top - bottom;
        sum_y = bottom + top;
    }

    const float near_width = psp_mul(near_plane, width_value);
    const u32 eye_y = word(rt, frame.at(4u));
    const u32 eye_z = word(rt, frame.at(8u));
    const u32 eye_x = word(rt, frame.at(0u));
    put(rt, camera + 0xE4u, eye_y);
    put(rt, camera + 0xE0u, eye_x);
    put(rt, camera + 0xE8u, eye_z);
    put(rt, camera + 0x148u, static_cast<u32>(width));
    put(rt, camera + 0x14Cu, static_cast<u32>(height));
    put_float(rt, camera + 0x114u, sum_x);
    put_float(rt, camera + 0x11Cu, sum_y);
    put_float(rt, camera + 0x110u, span_x);
    put_float(rt, camera + 0x118u, span_y);
    put_float(rt, camera + 0x120u, 1.0f);
    if (!(near_width == 0.0f)) put_float(rt, camera + 0x120u, span_x / near_width);
    const float near_height = psp_mul(near_plane, height_value);
    put_float(rt, camera + 0x124u, 1.0f);
    if (!(near_height == 0.0f)) put_float(rt, camera + 0x124u, span_y / near_height);
    put_float(rt, camera + 0x138u, left);
    put_float(rt, camera + 0x13Cu, right);
    put_float(rt, camera + 0x140u, bottom);
    put_float(rt, camera + 0x144u, top);
    put_float(rt, camera + 0x128u, 90.0f);
    put_float(rt, camera + 0x12Cu, 1.0f);
    if (!(scale_y == 0.0f)) {
        const float half_angle = call_float(rt, ctx, 0x08B65F0Cu, {}, {1.0f / scale_y});
        const float angle = half_angle + half_angle;
        const GuestResult scaled = call_full(rt, ctx, 0x08B70F28u, {}, {psp_mul(angle, 180.0f)});
        // Divided by pi as a double, then back to float.
        const u64 degrees = call_wide(rt, ctx, 0x08B71720u, {scaled.v0, scaled.v1, 0x54442D18u, 0x400921FBu});
        const float field_of_view =
            call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(degrees), static_cast<u32>(degrees >> 32)});
        const float aspect = scale_x / scale_y;
        put_float(rt, camera + 0x128u, field_of_view);
        put_float(rt, camera + 0x12Cu, aspect);
    }
}

// Calls the member-function pointer (8-byte entry: function or vtable offset, then this-adjustment * 2 | virtual bit)
// picked by the object's byte +0x100 from the table 0x08CDD794; a null entry does nothing.
void func_088F7440(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08CDD794u;
    u32 object = argument(ctx, 0);
    const u32 entry = table + u8_at(rt, object + 0x100u) * 8u;
    u32 target = word(rt, entry);
    const u32 flags = word(rt, entry + 4u);
    give(ctx, table);
    if (target == 0u) return;
    const s32 adjustment = signed_of(flags) >> 1;
    object += static_cast<u32>(adjustment);
    if ((flags & 1u) != 0u) {
        const u32 slot = word(rt, object) + target;
        give(ctx, slot);
        target = word(rt, slot);
    }
    tail_call(ctx, target,
              {object, argument(ctx, 1), argument(ctx, 2) & 0xFFu, argument(ctx, 3), static_cast<u32>(adjustment)});
}

// Asks `provider` (virtual +0x28) for a buffer; when there is one, stores it at +0xC of the object at owner+8 and
// tail-calls 0x08AF1DC8 to fill that object from the data at source+4 (144).
void func_088F95A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 provider = argument(ctx, 2);
    u32 destination = 0u;
    u32 data = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        destination = word(rt, owner + 8u);
        data = word(rt, source + 4u);
        if (call_virtual(rt, ctx, provider, 0x28u, {provider}) == 0u) return;
        put(rt, destination + 0xCu, given(ctx));
    }
    tail_call(ctx, 0x08AF1DC8u, {data, destination, 144u});
}

// Constructor: sets the vtable, allocates the 0x18-byte part (stored at +8), builds the function-local static on first
// use, stores it at +0xC and writes `value` to the part's +0x10. Returns the part.
void func_088F9970(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    constexpr u32 guard = 0x08D76140u;
    constexpr u32 instance = 0x08D7614Cu;
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC3F08u);
    put(rt, self + 4u, 0u);
    const u32 part = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, part, 0x08CC3FD8u);
    put(rt, part + 4u, 0x08CC4004u);
    put(rt, part + 8u, 0u);
    put(rt, part + 0xCu, 0u);
    put(rt, part + 0x10u, 0u);
    put8(rt, part + 0x14u, 0u);
    put(rt, self + 8u, part);
    const s32 built = s8_at(rt, guard);
    give(ctx, static_cast<u32>(built));
    if (built == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, instance, 0x08CC4090u);
        give(ctx, 0x08CC4090u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    const u32 current = word(rt, self + 8u);
    put(rt, self + 0xCu, instance);
    put(rt, current + 0x10u, value);
    give(ctx, current);
}

// Creates an entry through 0x08B03BD0 (name defaults to the string at 0x08C8A444), sets it up according to which options
// are zero, appends its packed key / id word to the owner's vector and returns the id (0 on failure).
void func_088F9CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 2);
    const u32 name = argument(ctx, 4);
    const u32 first_option = argument(ctx, 5);
    const u32 second_option = argument(ctx, 6);
    GuestFrame frame(ctx, 0x40u);
    const u32 manager = word(rt, word(rt, self) + 0x1Cu);
    put(rt, frame.at(4u), 0x1000u);
    put(rt, frame.at(8u), 1u);
    put(rt, frame.at(0u), 0u);
    const u32 id = call(rt, ctx, 0x08B03BD0u,
                        {manager, argument(ctx, 1), argument(ctx, 3), name != 0u ? name : 0x08C8A444u, first_option,
                         second_option, argument(ctx, 7) & 0xFFu, 0u});
    if (signed_of(id) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x08B03BB4u, {word(rt, word(rt, self) + 0x1Cu), id});
    const u32 options = name | first_option | second_option;
    give(ctx, options);
    if (options == 0u) call(rt, ctx, 0x08AFFECCu, {entry});
    if ((first_option | second_option) == 0u) put16(rt, entry + 0xE2u, u16_at(rt, entry + 0xE2u) | 4u);
    const u32 packed = with_bit_field(id & 0xFFFFu, key, 16u, 15u) | 0x80000000u;
    const u32 owner = word(rt, self);
    put(rt, frame.at(0x10u), packed);
    const u32 vector = owner + 4u;
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call(rt, ctx, 0x08BBBA44u, {vector, end, frame.at(0x10u)});
    } else {
        u32 next = 4u;
        if (end != 0u) {
            put_unaligned(rt, end, packed);
            next = word(rt, vector + 4u) + 4u;
        }
        put(rt, vector + 4u, next);
    }
    give(ctx, id);
}

} // namespace st_088F3484
} // namespace gt::game

GT_DECOMP(0x088F3484u, gt::game::st_088F3484::func_088F3484, gt::ReturnKind::Word);
GT_DECOMP(0x088F4094u, gt::game::st_088F3484::func_088F4094, gt::ReturnKind::Word);
GT_DECOMP(0x088F40CCu, gt::game::st_088F3484::func_088F40CC, gt::ReturnKind::Word);
GT_DECOMP(0x088F5594u, gt::game::st_088F3484::func_088F5594, gt::ReturnKind::Word);
GT_DECOMP(0x088F587Cu, gt::game::st_088F3484::func_088F587C, gt::ReturnKind::Word);
GT_DECOMP(0x088F5D20u, gt::game::st_088F3484::func_088F5D20, gt::ReturnKind::Word);
GT_DECOMP(0x088F6FC8u, gt::game::st_088F3484::func_088F6FC8, gt::ReturnKind::Void);
GT_DECOMP(0x088F7440u, gt::game::st_088F3484::func_088F7440, gt::ReturnKind::Word);
GT_DECOMP(0x088F95A8u, gt::game::st_088F3484::func_088F95A8, gt::ReturnKind::Word);
GT_DECOMP(0x088F9970u, gt::game::st_088F3484::func_088F9970, gt::ReturnKind::Word);
GT_DECOMP(0x088F9CE4u, gt::game::st_088F3484::func_088F9CE4, gt::ReturnKind::Word);
