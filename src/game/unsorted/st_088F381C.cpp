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

GT_DECOMP(0x088F6DFCu, gt::game::st_088F381C::func_088F6DFC, gt::ReturnKind::Word);
GT_DECOMP(0x088F73ECu, gt::game::st_088F381C::func_088F73EC, gt::ReturnKind::Word);
GT_DECOMP(0x088F7A88u, gt::game::st_088F381C::func_088F7A88, gt::ReturnKind::Float);
GT_DECOMP(0x088F7C30u, gt::game::st_088F381C::func_088F7C30, gt::ReturnKind::Word);
GT_DECOMP(0x088F8E10u, gt::game::st_088F381C::func_088F8E10, gt::ReturnKind::Word);
GT_DECOMP(0x088F9008u, gt::game::st_088F381C::func_088F9008, gt::ReturnKind::Word);
GT_DECOMP(0x088FB8F8u, gt::game::st_088F381C::func_088FB8F8, gt::ReturnKind::Word);
