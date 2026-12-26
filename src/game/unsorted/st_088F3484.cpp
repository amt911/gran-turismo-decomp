// Structured rewrites of functions from 088F3484 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F3484 {

using namespace gt::game::structured;

namespace {

// Calls 0x089467AC on the curve at `curve` with `input`; the other argument registers go through as they stand.
static float curve_value_328(Runtime &rt, AllegrexContext &ctx, u32 curve, float input) {
    return call_float(rt, ctx, 0x089467ACu,
                      {curve, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
                       argument(ctx, 6)},
                      {input});
}

} // namespace

} // namespace st_088F3484
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F3484;

// Destructor body shared by 088F4094 and 088F40CC: restores the vtable, frees the buffer at +4 and runs the base destructor.
static u32 destroy_buffer_owner_328(Game &game, u32 object) {
    {
        Frame frame(game, 0x10u);
        const u32 buffer = word(game, object + 4u);
        put(game, object, 0x08CC3C58u);
        gt_libc_free(game, buffer);
    }
    return func_08AF20E8(game, object);
}

// Builds a polygon outline: one block of fixed rows / coordinate pairs, then the corners from `corner` up to `last`
// (both arguments plus one, modulo 4). Returns the number of points.
GT_FUNCTION(0x088F3484u, func_088F3484, Word,
            (Game &game, u32 owner, u32 a1, u32 a2, u32 rows, u32 pairs, u32 second_block, u32 first_block, u32 corner_rows)) {
    u32 corner = (a1 + 1u) & 3u;
    const u32 last = (a2 + 1u) & 3u;
    for (u32 i = 0u; i < 3u; ++i) put(game, rows + i * 4u, word(game, first_block + i * 4u));
    for (u32 i = 0u; i < 2u; ++i) put(game, pairs + i * 4u, word(game, first_block + 0xCu + i * 4u));
    for (u32 i = 0u; i < 3u; ++i) put(game, rows + 0xCu + i * 4u, word(game, second_block + i * 4u));
    for (u32 i = 0u; i < 2u; ++i) put(game, pairs + 8u + i * 4u, word(game, second_block + 0xCu + i * 4u));
    u32 row_out = rows + 0x18u;
    u32 pair_out = pairs + 0x10u;
    u32 count = 2u;
    while (corner != last) {
        const u32 row = corner_rows + corner * 12u;
        const u32 pair_offset = corner * 8u;
        for (u32 i = 0u; i < 3u; ++i) put(game, row_out + i * 4u, word(game, row + i * 4u));
        corner = (corner + 1u) & 3u;
        ++count;
        row_out += 0xCu;
        put(game, pair_out, word(game, word(game, owner + 0x1A4u) + pair_offset));
        put(game, pair_out + 4u, word(game, word(game, owner + 0x1A4u) + pair_offset + 4u));
        pair_out += 8u;
    }
    return count;
}

// Destructor: sets the vtable, frees the buffer at +4 of the object and tail-calls the base destructor 0x08AF20E8.
GT_FUNCTION(0x088F4094u, func_088F4094, Word, (Game &game, u32 object)) {
    return destroy_buffer_owner_328(game, object);
}

// Destructor: sets the vtable, frees the buffer at +4 of the object and tail-calls the base destructor 0x08AF20E8.
GT_FUNCTION(0x088F40CCu, func_088F40CC, Word, (Game &game, u32 object)) {
    return destroy_buffer_owner_328(game, object);
}

// Builds the 0x828-byte object with its self-referencing links, publishes it at *out, builds the function-local static
// on first use, stores it at out+4 and tail-calls 0x088F574C.
GT_FUNCTION(0x088F5594u, func_088F5594, Word, (Game &game, u32 out)) {
    constexpr u32 guard = 0x08D76128u;
    constexpr u32 instance = 0x08D76130u;
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = static_cast<u32>(func_08B62344(game, 0x828u));
        put(game, object + 0x404u, 0u);
        put(game, object + 0x80Cu, 0u);
        put(game, object + 0x810u, 0x08CC3DF0u);
        put(game, object + 0x408u, 0x08CC3BA8u);
        put(game, object, 0x08CC3BA8u);
        put(game, object + 0x81Cu, 0x12345678u);
        put(game, object + 0x814u, object + 0x408u);
        put(game, object + 0x820u, 0u);
        put(game, object + 0x818u, object);
        put8(game, object + 0x824u, 1u);
        put(game, out, object);
        const s32 built = s8_at(game, guard);
        if (built == 0) {
            const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
            if (acquired != 0u) {
                put(game, instance, 0x08CC3E20u);
                func_08B64494(game, guard);
            }
        }
        put(game, out + 4u, instance);
    }
    return func_088F574C(game);
}

// Looks up a target with 0x088F5C8C and, if found, passes it to 0x088F6DFC with stack copies of the point `position`
// (w = 1), the vector `direction` and the 4-word value `colour`, plus the two floats.
GT_FUNCTION(0x088F5D20u, func_088F5D20, Void, (Game &game, u32 a0, u32 position, u32 direction, u32 colour, float first, float second)) {
    Frame frame(game, 0x50u);
    const u32 target = func_088F5C8C(game, a0);
    if (target == 0u) return;
    const u32 position_copy = frame.at(0xCu);
    const u32 direction_copy = frame.at(0u);
    const u32 colour_copy = frame.at(0x1Cu);
    for (u32 i = 0u; i < 3u; ++i) put(game, position_copy + i * 4u, word(game, position + i * 4u));
    put_float(game, position_copy + 0xCu, 1.0f);
    for (u32 i = 0u; i < 3u; ++i) put(game, direction_copy + i * 4u, word(game, direction + i * 4u));
    for (u32 i = 0u; i < 4u; ++i) put(game, colour_copy + i * 4u, word(game, colour + i * 4u));
    func_088F6DFC(game, target, position_copy, direction_copy, colour_copy, first, second);
}

// Updates a camera object from the viewport `view`: loads its matrices, stores transposed copies and the eye position,
// then derives the clip planes, the screen scale factors and the field of view.
GT_FUNCTION(0x088F6FC8u, func_088F6FC8, Void, (Game &game, u32 camera, u32 a1)) {
    Frame frame(game, 0x40u);
    const u32 viewport = func_08AF2834(game, a1);
    func_08B56A00(game, 1u);
    func_08B567F4(game, camera);
    func_08B56A00(game, 0u);
    func_08B567F4(game, camera + 0x40u);
    func_08B569A0(game);
    func_08B563C0(game);
    func_08B567F4(game, camera + 0x80u);
    func_08B56940(game);

    constexpr u32 origin = 0x08C8A420u;
    const u32 origin_x = word(game, origin), origin_y = word(game, origin + 4u);
    const u32 origin_z = word(game, origin + 8u), origin_w = word(game, origin + 0xCu);
    for (u32 row = 0u; row < 2u; ++row) {
        for (u32 column = 0u; column < 4u; ++column) {
            put(game, camera + 0xC0u + (row * 4u + column) * 4u, word(game, camera + column * 0x10u + row * 4u));
        }
    }
    put(game, frame.at(0x18u), origin_z);
    put(game, frame.at(0x1Cu), origin_w);
    put(game, frame.at(0x10u), origin_x);
    put(game, frame.at(0x14u), origin_y);
    func_08B569A0(game);
    func_08B563C0(game);
    func_08B5A7A8(game, frame.at(0u), frame.at(0x10u));
    func_08B56940(game);

    const float depth = float_at(game, camera + 0x28u);
    const float depth_minus = depth - 1.0f;
    for (u32 row = 0u; row < 3u; ++row) {
        for (u32 column = 0u; column < 3u; ++column) {
            put(game, camera + 0xECu + (row * 3u + column) * 4u, word(game, camera + 0x40u + column * 0x10u + row * 4u));
        }
    }
    put_float(game, camera + 0x130u, 0.01f);
    put_float(game, camera + 0x134u, 1000.0f);
    if (!(depth_minus == 0.0f)) put_float(game, camera + 0x130u, float_at(game, camera + 0x38u) / depth_minus);
    const float depth_plus = depth + 1.0f;
    if (!(depth_plus == 0.0f)) put_float(game, camera + 0x134u, float_at(game, camera + 0x38u) / depth_plus);

    s32 width = s32_at(game, viewport + 4u);
    s32 height = s32_at(game, viewport + 8u);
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

    const float scale_x = float_at(game, camera);
    float left = -1.0f, right = 1.0f, span_x = 2.0f, sum_x = 0.0f;
    float near_plane;
    if (scale_x == 0.0f) {
        near_plane = float_at(game, camera + 0x130u);
    } else {
        const float offset = float_at(game, camera + 0x20u);
        near_plane = float_at(game, camera + 0x130u);
        right = psp_mul(near_plane, offset + 1.0f) / scale_x;
        left = psp_mul(offset - 1.0f, near_plane) / scale_x;
        span_x = right - left;
        sum_x = left + right;
    }
    const float scale_y = float_at(game, camera + 0x14u);
    float bottom = -1.0f, top = 1.0f, span_y = 2.0f, sum_y = 0.0f;
    if (!(scale_y == 0.0f)) {
        const float offset = float_at(game, camera + 0x24u);
        top = psp_mul(near_plane, offset + 1.0f) / scale_y;
        bottom = psp_mul(offset - 1.0f, near_plane) / scale_y;
        span_y = top - bottom;
        sum_y = bottom + top;
    }

    const float near_width = psp_mul(near_plane, width_value);
    const u32 eye_y = word(game, frame.at(4u));
    const u32 eye_z = word(game, frame.at(8u));
    const u32 eye_x = word(game, frame.at(0u));
    put(game, camera + 0xE4u, eye_y);
    put(game, camera + 0xE0u, eye_x);
    put(game, camera + 0xE8u, eye_z);
    put(game, camera + 0x148u, static_cast<u32>(width));
    put(game, camera + 0x14Cu, static_cast<u32>(height));
    put_float(game, camera + 0x114u, sum_x);
    put_float(game, camera + 0x11Cu, sum_y);
    put_float(game, camera + 0x110u, span_x);
    put_float(game, camera + 0x118u, span_y);
    put_float(game, camera + 0x120u, 1.0f);
    if (!(near_width == 0.0f)) put_float(game, camera + 0x120u, span_x / near_width);
    const float near_height = psp_mul(near_plane, height_value);
    put_float(game, camera + 0x124u, 1.0f);
    if (!(near_height == 0.0f)) put_float(game, camera + 0x124u, span_y / near_height);
    put_float(game, camera + 0x138u, left);
    put_float(game, camera + 0x13Cu, right);
    put_float(game, camera + 0x140u, bottom);
    put_float(game, camera + 0x144u, top);
    put_float(game, camera + 0x128u, 90.0f);
    put_float(game, camera + 0x12Cu, 1.0f);
    if (!(scale_y == 0.0f)) {
        const float half_angle = func_08B65F0C(game, 1.0f / scale_y);
        const float angle = half_angle + half_angle;
        const u64 scaled = func_08B70F28(game, psp_mul(angle, 180.0f));
        // Divided by pi as a double, then back to float.
        const u64 degrees = func_08B71720(game, static_cast<u32>(scaled), static_cast<u32>(scaled >> 32), 0x54442D18u, 0x400921FBu);
        const float field_of_view =
            func_08B71EC8(game, static_cast<u32>(degrees), static_cast<u32>(degrees >> 32));
        const float aspect = scale_x / scale_y;
        put_float(game, camera + 0x128u, field_of_view);
        put_float(game, camera + 0x12Cu, aspect);
    }
}

// Calls the member-function pointer (8-byte entry: function or vtable offset, then this-adjustment * 2 | virtual bit)
// picked by the object's byte +0x100 from the table 0x08CDD794; a null entry does nothing.
GT_FUNCTION(0x088F7440u, func_088F7440, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    constexpr u32 table = 0x08CDD794u;
    const u32 entry = table + u8_at(game, object + 0x100u) * 8u;
    u32 target = word(game, entry);
    const u32 flags = word(game, entry + 4u);
    if (target == 0u) return;
    const s32 adjustment = signed_of(flags) >> 1;
    object += static_cast<u32>(adjustment);
    if ((flags & 1u) != 0u) {
        const u32 slot = word(game, object) + target;
        target = word(game, slot);
    }
    call_address(game, target, {object, a1, a2 & 0xFFu});
}

// Asks `provider` (virtual +0x28) for a buffer; when there is one, stores it at +0xC of the object at owner+8 and
// tail-calls 0x08AF1DC8 to fill that object from the data at source+4 (144).
GT_FUNCTION(0x088F95A8u, func_088F95A8, Void, (Game &game, u32 owner, u32 source, u32 provider)) {
    u32 answer = 0u;
    u32 destination = 0u;
    u32 data = 0u;
    {
        Frame frame(game, 0x10u);
        destination = word(game, owner + 8u);
        data = word(game, source + 4u);
        if ((answer = call_virtual(game, provider, 0x28u, {provider}).v0) == 0u) return;
        put(game, destination + 0xCu, answer);
    }
    func_08AF1DC8(game, data, destination, 144u);
}

// Constructor: sets the vtable, allocates the 0x18-byte part (stored at +8), builds the function-local static on first
// use, stores it at +0xC and writes `value` to the part's +0x10. Returns the part.
GT_FUNCTION(0x088F9970u, func_088F9970, Void, (Game &game, u32 self, u32 value)) {
    constexpr u32 guard = 0x08D76140u;
    constexpr u32 instance = 0x08D7614Cu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC3F08u);
    put(game, self + 4u, 0u);
    const u32 part = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, part, 0x08CC3FD8u);
    put(game, part + 4u, 0x08CC4004u);
    put(game, part + 8u, 0u);
    put(game, part + 0xCu, 0u);
    put(game, part + 0x10u, 0u);
    put8(game, part + 0x14u, 0u);
    put(game, self + 8u, part);
    const s32 built = s8_at(game, guard);
    if (built == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, instance, 0x08CC4090u);
        func_08B64494(game, guard);
    }
    const u32 current = word(game, self + 8u);
    put(game, self + 0xCu, instance);
    put(game, current + 0x10u, value);
}

// Creates an entry through 0x08B03BD0 (name defaults to the string at 0x08C8A444), sets it up according to which options
// are zero, appends its packed key / id word to the owner's vector and returns the id (0 on failure).
GT_FUNCTION(0x088F9CE4u, func_088F9CE4, Word,
            (Game &game, u32 self, u32 a1, u32 key, u32 a3, u32 name, u32 first_option, u32 second_option, u32 a7)) {
    Frame frame(game, 0x40u);
    const u32 manager = word(game, word(game, self) + 0x1Cu);
    put(game, frame.at(4u), 0x1000u);
    put(game, frame.at(8u), 1u);
    put(game, frame.at(0u), 0u);
    const u32 id = func_08B03BD0(game, manager, a1, a3, name != 0u ? name : 0x08C8A444u, first_option, second_option, a7 & 0xFFu, 0u);
    if (signed_of(id) < 0) {
        return 0u;
    }
    const u32 entry = func_08B03BB4(game, word(game, word(game, self) + 0x1Cu), id);
    const u32 options = name | first_option | second_option;
    if (options == 0u) func_08AFFECC(game, entry);
    if ((first_option | second_option) == 0u) put16(game, entry + 0xE2u, u16_at(game, entry + 0xE2u) | 4u);
    const u32 packed = with_bit_field(id & 0xFFFFu, key, 16u, 15u) | 0x80000000u;
    const u32 owner = word(game, self);
    put(game, frame.at(0x10u), packed);
    const u32 vector = owner + 4u;
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        func_08BBBA44(game, vector, end, frame.at(0x10u));
    } else {
        u32 next = 4u;
        if (end != 0u) {
            put_unaligned(game, end, packed);
            next = word(game, vector + 4u) + 4u;
        }
        put(game, vector + 4u, next);
    }
    return id;
}

} // namespace gt::game

