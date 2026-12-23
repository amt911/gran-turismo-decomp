// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C {

using namespace gt::game::structured;

namespace {

// Bit `index` of the set at object + 0x2C: a set bit means that slot is left out.
static bool slot_is_skipped_042(Runtime &rt, u32 object, u32 index) {
    return ((word(rt, object + 0x2Cu + (index >> 5) * 4u) >> (index & 31u)) & 1u) != 0u;
}

// The float widened to a double by 0x08B70F28, as the two words of the double.
static u64 to_double_042(Runtime &rt, AllegrexContext &ctx, float value) {
    const auto result = call_full(rt, ctx, 0x08B70F28u, {}, {value});
    return static_cast<u64>(result.v1) << 32 | result.v0;
}

} // namespace

// Builds the rotated square of the item `params[3]` around the point in `params`, tests its corners against a plane and
// draws it whole (0x088F3254) or cut into two parts. a0 = the object, a1 = the parameters (x, y, z, item index).
void func_088F381C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 params = argument(ctx, 1);
    GuestFrame frame(ctx, 0x160u);
    const u32 sine = frame.at(0x0u), cosine = frame.at(0x4u);
    const u32 plane = frame.at(0x8u);      // four floats: normal and distance
    const u32 corners = frame.at(0x68u);   // four points of three floats
    const u32 cuts = frame.at(0x98u);      // four points of three floats
    const u32 near_side = frame.at(0x18u), far_side = frame.at(0x2Cu);
    const u32 vertices = frame.at(0xC8u), extra = frame.at(0x40u);

    const u32 item = word(rt, self + 4u) + word(rt, params + 0xCu) * 0x40u;
    const u32 material = call(rt, ctx, 0x088F3084u, {self, params});

    const float angle = float_at(rt, item + 0x14u);
    const float half_size = float_at(rt, item + 8u);
    const float size = half_size + half_size;
    call_full(rt, ctx, 0x08B580F0u, {sine, cosine}, {angle});

    const float first = psp_mul(float_at(rt, item + 8u), float_at(rt, sine));
    const float x = float_at(rt, params);
    const float y = float_at(rt, params + 4u);
    const float z = float_at(rt, params + 8u);
    const float second_factor = float_at(rt, cosine);
    put_float(rt, sine, first);
    const float second = psp_mul(float_at(rt, item + 8u), second_factor);
    const float sum = first + second;
    const float difference = second - first;
    put_float(rt, cosine, second);

    put_float(rt, corners, difference + x);
    put_float(rt, corners + 4u, sum + y);
    put_float(rt, corners + 8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, x - difference);
    put_float(rt, corners + 0x1Cu, y - sum);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, sum + x);
    put_float(rt, corners + 0x28u, y - difference);
    put_float(rt, corners + 0x2Cu, z);

    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B568DCu, {word(rt, self + 0x1B0u)});
    call(rt, ctx, 0x08B5A7F0u, {plane, item + 0x30u});
    call(rt, ctx, 0x08B56940u);

    const float distance = float_at(rt, plane + 0xCu);
    const u32 kind = u8_at(rt, item + 2u) >> 6;
    put(rt, self + 0x1ACu, plane);
    put(rt, self + 0x1A4u, 0x08C8A220u + kind * 0x20u);
    put(rt, self + 0x1A8u, corners);

    u32 behind = 0u;  // one bit per corner behind the plane
    const bool test_corners = !(distance < 0.0f);
    if (test_corners) {
        for (u32 i = 0u; i != 4u; ++i) {
            const u32 corner = corners + i * 0xCu;
            const float side = psp_mul(float_at(rt, corner), float_at(rt, plane)) +
                               psp_mul(float_at(rt, corner + 4u), float_at(rt, plane + 4u)) +
                               psp_mul(float_at(rt, corner + 8u), float_at(rt, plane + 8u)) +
                               float_at(rt, plane + 0xCu);
            if (side < 0.0f) {
                behind |= 1u << i;
                call(rt, ctx, 0x088F32A4u, {self, cuts + i * 0xCu, corner});
            }
        }
    }

    if (!test_corners || behind == 0u || behind == 0xFu) {
        give(ctx, !test_corners ? 0x08C8A220u : behind == 0u ? 0xCu : 0xFu);
        call(rt, ctx, 0x088F3254u, {self, corners, material, kind});
        return;
    }

    const u32 edges = behind << 4;
    u32 near_edge = 0xFFFFFFFFu, far_edge = 0xFFFFFFFFu;
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 mask = 0x33u << i;
        const u32 hit = edges & mask;
        if (hit == 0u || hit == (mask & 0xF0u)) continue;
        if (hit == 0x10u << i) {
            const float t = call_float(rt, ctx, 0x088F3304u, {self, far_side, i});
            far_edge = i;
            call(rt, ctx, 0x088F3400u, {self, far_side, cuts + i * 0xCu}, {psp_mul(size, t)});
        } else {
            const float t = call_float(rt, ctx, 0x088F3304u, {self, near_side, i});
            near_edge = i;
            call(rt, ctx, 0x088F3400u, {self, near_side, cuts + 0xCu + i * 0xCu}, {psp_mul(size, 1.0f - t)});
        }
    }

    const u32 behind_count =
        call(rt, ctx, 0x088F3484u, {self, near_edge, far_edge, vertices, extra, near_side, far_side, cuts});
    call(rt, ctx, 0x088F3564u, {self, behind_count, vertices, extra});
    call(rt, ctx, 0x088F2F90u, {self, vertices, extra, material, word(rt, item + 4u), behind_count});
    const u32 front_count =
        call(rt, ctx, 0x088F3484u, {self, far_edge, near_edge, vertices, extra, far_side, near_side, corners});
    call(rt, ctx, 0x088F3564u, {self, front_count, vertices, extra});
    call(rt, ctx, 0x088F2F90u, {self, vertices, extra, material, material, front_count});
}

// a0 = five floats: stores f12, f13 and 2 * f14, then at +8 the value (4/3 pi f14^3) * f12 and at +0xC pi * f14^2,
// both computed in double precision.
void func_088F63C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const float density = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    const float radius = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const float square = psp_mul(radius, radius);
    put_float(rt, out, density);
    put_float(rt, out + 4u, second);
    put_float(rt, out + 0x10u, radius + radius);

    const u64 cube = to_double_042(rt, ctx, psp_mul(radius, square));
    u64 volume = call_wide(rt, ctx, 0x08B71394u,
                           {static_cast<u32>(cube), static_cast<u32>(cube >> 32), 0x54442D18u, 0x400921FBu});  // * pi
    volume = call_wide(rt, ctx, 0x08B71394u,
                       {static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40100000u});  // * 4.0
    volume = call_wide(rt, ctx, 0x08B71720u,
                       {static_cast<u32>(volume), static_cast<u32>(volume >> 32), 0u, 0x40080000u});  // / 3.0
    const u64 factor = to_double_042(rt, ctx, density);
    const u64 mass = call_wide(rt, ctx, 0x08B71394u,
                               {static_cast<u32>(volume), static_cast<u32>(volume >> 32), static_cast<u32>(factor),
                                static_cast<u32>(factor >> 32)});
    put_float(rt, out + 8u,
              call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(mass), static_cast<u32>(mass >> 32)}));

    const u64 wide_square = to_double_042(rt, ctx, square);
    const u64 area = call_wide(rt, ctx, 0x08B71394u,
                               {static_cast<u32>(wide_square), static_cast<u32>(wide_square >> 32), 0x54442D18u,
                                0x400921FBu});
    put_float(rt, out + 0xCu,
              call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(area), static_cast<u32>(area >> 32)}));
}

// Sets up the object at a0 (a1-a3 and f12, f13 are its parameters): computes the constants of a sphere, fills the block
// at +0x34 and updates the flags at +0x100. Returns the flags as they were before their low byte was cleared.
void func_088F6DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const float field_38 = float_argument(ctx, 0);
    const float field_00 = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 sphere = frame.at(0u);
    call(rt, ctx, 0x088F63C8u, {sphere}, {7874.0f, 2.6f, 0.001f});
    call(rt, ctx, 0x088F7364u, {object, first, second, sphere});

    const u32 block = object + 0x34u;
    const float scaled = float_at(rt, sphere + 0xCu) * 0.5f * float_at(rt, sphere + 4u);
    const float divisor = float_at(rt, sphere + 8u);
    put_float(rt, block, field_00);
    put_float(rt, block + 4u, 27.0f);
    put_float(rt, block + 0x18u, scaled / divisor);
    call(rt, ctx, 0x088F6C54u, {object + 0x50u, third});
    put_float(rt, block + 0x3Cu, float_of(0xBE60389Bu));
    put_float(rt, block + 0x38u, field_38);

    const u32 flags = with_bit_field(word(rt, object + 0x100u), 0u, 11u, 1u) | 0x400u;
    put(rt, object + 0x100u, flags);
    put8(rt, object + 0x100u, 0u);
    give(ctx, flags);
}

// Runs the member function of the state in the byte at a0 + 0x100 (table at 0x08CDD79C: function or vtable offset, then
// this-adjustment * 2 + virtual flag); a state without a function clears bit 8 of the flags instead.
void func_088F73EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 entry = 0x08CDD79Cu + u8_at(rt, self + 0x100u) * 8u;
    u32 function = word(rt, entry);
    const u32 info = word(rt, entry + 4u);
    if (function == 0u) {
        const u32 flags = with_bit_field(word(rt, self + 0x100u), 0u, 8u, 1u);
        put(rt, self + 0x100u, flags);
        give(ctx, flags);
        return;
    }
    const s32 adjustment = signed_of(info) >> 1;
    const u32 object = self + static_cast<u32>(adjustment);
    if ((info & 1u) != 0u) {
        const u32 slot = word(rt, object) + function;
        give(ctx, slot);
        function = word(rt, slot);
    } else {
        give(ctx, 0x08CDD79Cu);
    }
    tail_call(ctx, function, {object, argument(ctx, 1), argument(ctx, 2), static_cast<u32>(adjustment)});
}

// An arctangent of the point (f12 = x, f13 = y) by octants: 0x08B65F0C on the ratio of the smaller to the larger
// absolute coordinate, then scaled and offset by the tables of the octant.
void func_088F7A88(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float abs_x = std::fabs(x);
    const float abs_y = std::fabs(y);
    GuestFrame frame(ctx, 0x10u);
    u32 octant;
    float ratio;
    if (abs_x < abs_y) {
        octant = 4u;
        if (abs_y == 0.0f) {
            give_float(ctx, 0.0f);
            return;
        }
        ratio = abs_x / abs_y;
    } else {
        octant = 0u;
        if (abs_x == 0.0f) {
            give_float(ctx, 0.0f);
            return;
        }
        ratio = abs_y / abs_x;
    }
    if (x < 0.0f) octant |= 1u;
    if (y < 0.0f) octant |= 2u;
    const float angle = call_float(rt, ctx, 0x08B65F0Cu, {}, {ratio});
    const float scale = float_at(rt, 0x08CDD7A4u + octant * 4u);
    const float offset = float_at(rt, 0x08CDD7C4u + octant * 4u);
    give_float(ctx, offset + psp_mul(angle, scale));
}

// Draws a textured square around the point at a0 + 0x3C (x, y, z, colour), its half side 3 * z * (a1 + 0x120):
// four vertices of (u, v, colour, x, y, z).
void func_088F7C30(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 view = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 record = source + 0x3Cu;
        const float z = float_at(rt, record + 8u);
        const float view_scale = float_at(rt, view + 0x120u);
        const float x = float_at(rt, record);
        const float y = float_at(rt, record + 4u);
        const u32 colour = word(rt, record + 0xCu);
        const float half = z * 3.0f * view_scale;
        const u32 block = call(rt, ctx, 0x08B550E0u, {0x60u});

        for (u32 i = 0u; i != 4u; ++i) {
            const u32 vertex = block + i * 0x18u;
            put_float(rt, vertex, (i & 1u) != 0u ? 0.96875f : 0.03125f);
            put_float(rt, vertex + 4u, (i & 2u) != 0u ? 0.96875f : 0.03125f);
            put(rt, vertex + 8u, colour);
            put_float(rt, vertex + 0xCu, (i & 1u) != 0u ? x - half : x + half);
            put_float(rt, vertex + 0x10u, (i & 2u) != 0u ? y + half : y - half);
            put_float(rt, vertex + 0x14u, z);
        }
        call(rt, ctx, 0x08B555F8u, {block, block + 0x30u, block + 0x48u});
        call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0x103u});
    }
    tail_call(ctx, 0x08B55588u, {4u, 4u});
}

// Asks the two objects of each of the four slots of a0 (virtual +0x24) and returns how many answered yes; the first a2
// of them are stored in the array a1, when there is one.
void func_088F8BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const s32 limit = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x40u);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        if (slot_is_skipped_042(rt, self, index)) continue;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(rt, self + index * 8u + 4u + side * 4u);
            if (object == 0u || call_virtual(rt, ctx, object, 0x24u, {object}) == 0u) continue;
            if (out != 0u && signed_of(count) < limit) put(rt, out + count * 4u, object);
            ++count;
        }
    }
    give(ctx, count);
}

// The least non-negative value (virtual +0x2C) among the objects that 0x088F8DB4 gives for the four slots of a0 that are
// not skipped; 0 when there is none.
void func_088F8E10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    s32 least = 0x7FFFFFFF;
    bool found = false;
    for (u32 index = 0u; index != 4u; ++index) {
        if (slot_is_skipped_042(rt, self, index)) continue;
        const u32 object = call(rt, ctx, 0x088F8DB4u, {self, index});
        if (object == 0u) continue;
        const s32 value = signed_of(call_virtual(rt, ctx, object, 0x2Cu, {object}));
        if (value >= 0 && value < least) {
            least = value;
            found = true;
        }
    }
    give(ctx, found ? static_cast<u32>(least) : 0u);
}

// Collects into the array a2 (at most a3) the objects of the four slots of a0 that accept a1 (virtual +0x28); returns
// how many.
void func_088F8EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 subject = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    const s32 limit = signed_of(argument(ctx, 3));
    GuestFrame frame(ctx, 0x40u);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        if (slot_is_skipped_042(rt, self, index)) continue;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(rt, self + index * 8u + 4u + side * 4u);
            if (object == 0u) continue;
            if (call_virtual(rt, ctx, object, 0x28u, {object, subject}) != 0u && signed_of(count) < limit) {
                put(rt, out + count * 4u, object);
                ++count;
            }
        }
    }
    give(ctx, count);
}

// Calls virtual +0x3C on the two objects of each of the four slots of a0 that are not skipped. v0 is left as the last
// load or call made it.
void func_088F9008(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index != 4u; ++index) {
        give(ctx, self + 0x2Cu + (index >> 5) * 4u);
        if (slot_is_skipped_042(rt, self, index)) continue;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(rt, self + index * 8u + 4u + side * 4u);
            give(ctx, object);
            if (object == 0u) continue;
            const u32 table = word(rt, object);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 0x3Cu), {object});
        }
    }
}

// Copies the two 12-byte vectors a3 and t0 into a1 and a2, then calls 0x088FB3D8(a0, a1, a2, 0).
void func_088FB8F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 first_source = argument(ctx, 3);
    const u32 second_source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::memmove, {first, first_source, 0xCu});
    call(rt, ctx, guest::memmove, {second, second_source, 0xCu});
    call(rt, ctx, 0x088FB3D8u, {self, first, second, 0u});
}

} // namespace st_088F381C
} // namespace gt::game

GT_DECOMP(0x088F381Cu, gt::game::st_088F381C::func_088F381C, gt::ReturnKind::Word);
GT_DECOMP(0x088F63C8u, gt::game::st_088F381C::func_088F63C8, gt::ReturnKind::Word);
GT_DECOMP(0x088F6DFCu, gt::game::st_088F381C::func_088F6DFC, gt::ReturnKind::Word);
GT_DECOMP(0x088F73ECu, gt::game::st_088F381C::func_088F73EC, gt::ReturnKind::Word);
GT_DECOMP(0x088F7A88u, gt::game::st_088F381C::func_088F7A88, gt::ReturnKind::Float);
GT_DECOMP(0x088F7C30u, gt::game::st_088F381C::func_088F7C30, gt::ReturnKind::Word);
GT_DECOMP(0x088F8BACu, gt::game::st_088F381C::func_088F8BAC, gt::ReturnKind::Word);
GT_DECOMP(0x088F8E10u, gt::game::st_088F381C::func_088F8E10, gt::ReturnKind::Word);
GT_DECOMP(0x088F8EE8u, gt::game::st_088F381C::func_088F8EE8, gt::ReturnKind::Word);
GT_DECOMP(0x088F9008u, gt::game::st_088F381C::func_088F9008, gt::ReturnKind::Word);
GT_DECOMP(0x088FB8F8u, gt::game::st_088F381C::func_088FB8F8, gt::ReturnKind::Word);
