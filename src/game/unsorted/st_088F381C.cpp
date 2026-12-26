// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088F381C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F381C;

// Sets up the object at a0 (a1-a3 and f12, f13 are its parameters): computes the constants of a sphere, fills the block
// at +0x34 and updates the flags at +0x100. Returns the flags as they were before their low byte was cleared.
GT_FUNCTION(0x088F6DFCu, func_088F6DFC, Void, (Game &game, u32 object, u32 first, u32 second, u32 third, float field_38, float field_00)) {
    Frame frame(game, 0x50u);
    const u32 sphere = frame.at(0u);
    func_088F63C8(game, sphere, 7874.0f, 2.6f, 0.001f);
    func_088F7364(game, object, first, second, sphere);

    const u32 block = object + 0x34u;
    const float scaled = float_at(game, sphere + 0xCu) * 0.5f * float_at(game, sphere + 4u);
    const float divisor = float_at(game, sphere + 8u);
    put_float(game, block, field_00);
    put_float(game, block + 4u, 27.0f);
    put_float(game, block + 0x18u, scaled / divisor);
    func_088F6C54(game, object + 0x50u, third);
    put_float(game, block + 0x3Cu, float_of(0xBE60389Bu));
    put_float(game, block + 0x38u, field_38);

    const u32 flags = with_bit_field(word(game, object + 0x100u), 0u, 11u, 1u) | 0x400u;
    put(game, object + 0x100u, flags);
    put8(game, object + 0x100u, 0u);
}

// Runs the member function of the state in the byte at a0 + 0x100 (table at 0x08CDD79C: function or vtable offset, then
// this-adjustment * 2 + virtual flag); a state without a function clears bit 8 of the flags instead.
GT_FUNCTION(0x088F73ECu, func_088F73EC, Void, (Game &game, u32 self, u32 a1, float f0)) {
    const u32 entry = 0x08CDD79Cu + u8_at(game, self + 0x100u) * 8u;
    u32 function = word(game, entry);
    const u32 info = word(game, entry + 4u);
    if (function == 0u) {
        const u32 flags = with_bit_field(word(game, self + 0x100u), 0u, 8u, 1u);
        put(game, self + 0x100u, flags);
        return;
    }
    const s32 adjustment = signed_of(info) >> 1;
    const u32 object = self + static_cast<u32>(adjustment);
    if ((info & 1u) != 0u) {
        const u32 slot = word(game, object) + function;
        function = word(game, slot);
    }
    call_address(game, function, {object, a1}, {f0});
}

// An arctangent of the point (f12 = x, f13 = y) by octants: 0x08B65F0C on the ratio of the smaller to the larger
// absolute coordinate, then scaled and offset by the tables of the octant.
GT_FUNCTION(0x088F7A88u, func_088F7A88, Float, (Game &game, float x, float y)) {
    const float abs_x = std::fabs(x);
    const float abs_y = std::fabs(y);
    Frame frame(game, 0x10u);
    u32 octant;
    float ratio;
    if (abs_x < abs_y) {
        octant = 4u;
        if (abs_y == 0.0f) {
            return 0.0f;
        }
        ratio = abs_x / abs_y;
    } else {
        octant = 0u;
        if (abs_x == 0.0f) {
            return 0.0f;
        }
        ratio = abs_y / abs_x;
    }
    if (x < 0.0f) octant |= 1u;
    if (y < 0.0f) octant |= 2u;
    const float angle = func_08B65F0C(game, ratio);
    const float scale = float_at(game, 0x08CDD7A4u + octant * 4u);
    const float offset = float_at(game, 0x08CDD7C4u + octant * 4u);
    return offset + psp_mul(angle, scale);
}

// Draws a textured square around the point at a0 + 0x3C (x, y, z, colour), its half side 3 * z * (a1 + 0x120):
// four vertices of (u, v, colour, x, y, z).
GT_FUNCTION(0x088F7C30u, func_088F7C30, Word, (Game &game, u32 source, u32 view)) {
    {
        Frame frame(game, 0x20u);
        const u32 record = source + 0x3Cu;
        const float z = float_at(game, record + 8u);
        const float view_scale = float_at(game, view + 0x120u);
        const float x = float_at(game, record);
        const float y = float_at(game, record + 4u);
        const u32 colour = word(game, record + 0xCu);
        const float half = z * 3.0f * view_scale;
        const u32 block = func_08B550E0(game, 0x60u);

        for (u32 i = 0u; i != 4u; ++i) {
            const u32 vertex = block + i * 0x18u;
            put_float(game, vertex, (i & 1u) != 0u ? 0.96875f : 0.03125f);
            put_float(game, vertex + 4u, (i & 2u) != 0u ? 0.96875f : 0.03125f);
            put(game, vertex + 8u, colour);
            put_float(game, vertex + 0xCu, (i & 1u) != 0u ? x - half : x + half);
            put_float(game, vertex + 0x10u, (i & 2u) != 0u ? y + half : y - half);
            put_float(game, vertex + 0x14u, z);
        }
        func_08B555F8(game, block);
        func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
    }
    return func_08B55588(game, 4u, 4u);
}

// The least non-negative value (virtual +0x2C) among the objects that 0x088F8DB4 gives for the four slots of a0 that are
// not skipped; 0 when there is none.
GT_FUNCTION(0x088F8E10u, func_088F8E10, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    s32 least = 0x7FFFFFFF;
    bool found = false;
    for (u32 index = 0u; index != 4u; ++index) {
        if (slot_is_skipped_042(game, self, index)) continue;
        const u32 object = func_088F8DB4(game, self, index);
        if (object == 0u) continue;
        const s32 value = signed_of(call_virtual(game, object, 0x2Cu, {object}).v0);
        if (value >= 0 && value < least) {
            least = value;
            found = true;
        }
    }
    return found ? static_cast<u32>(least) : 0u;
}

// Copies the two 12-byte vectors a3 and t0 into a1 and a2, then calls 0x088FB3D8(a0, a1, a2, 0).
GT_FUNCTION(0x088FB8F8u, func_088FB8F8, Word, (Game &game, u32 self, u32 first, u32 second, u32 first_source, u32 second_source)) {
    Frame frame(game, 0x20u);
    gt_libc_memmove(game, first, first_source, 0xCu);
    gt_libc_memmove(game, second, second_source, 0xCu);
    return func_088FB3D8(game, self, first, second, 0u);
}

} // namespace gt::game

GT_DECOMP(0x088F9008u, gt::game::st_088F381C::func_088F9008, gt::ReturnKind::Word);
