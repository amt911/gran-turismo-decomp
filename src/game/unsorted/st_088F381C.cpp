// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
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

} // namespace st_088F381C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F381C;

// Sets up the object at a0 (a1-a3 and f12, f13 are its parameters): computes the constants of a sphere, fills the block
// at +0x34 and updates the flags at +0x100. Returns the flags as they were before their low byte was cleared.
GT_FUNCTION(0x088F6DFCu, func_088F6DFC, Void, (Game &game, Ptr<Object_088F5BB8_2> object, u32 first, Ptr<Vector3> second, Ptr<Vector4> third, float field_38, float field_00)) {
    Frame frame(game, 0x50u);
    const u32 sphere = frame.at(0u);
    func_088F63C8(game, sphere, 7874.0f, 2.6f, 0.001f);
    func_088F7364(game, object, first, second, sphere);

    const Ptr<Object_088F6DFC_block> block = address_of(object->f34);
    const float scaled = float_at(game, sphere + 0xCu) * 0.5f * float_at(game, sphere + 4u);
    const float divisor = float_at(game, sphere + 8u);
    block->f0 = field_00;
    block->f4 = 27.0f;
    block->f18 = scaled / divisor;
    func_088F6C54(game, object + 0x50u, third);
    block->f3C = float_of(0xBE60389Bu);
    block->f38 = field_38;

    const u32 flags = with_bit_field(object->f100, 0u, 11u, 1u) | 0x400u;
    object->f100 = flags;
    put8(game, object + 0x100u, 0u);
}

// Runs the member function of the state in the byte at a0 + 0x100 (table at 0x08CDD79C: function or vtable offset, then
// this-adjustment * 2 + virtual flag); a state without a function clears bit 8 of the flags instead.
GT_FUNCTION(0x088F73ECu, func_088F73EC, Void, (Game &game, Ptr<Object_088F5BB8_2> self, u32 a1, float f0)) {
    const Ptr<Object_088F73EC_entry> entry = 0x08CDD79Cu + u8_at(game, self + 0x100u) * 8u;
    u32 function = entry->f0;
    const u32 info = entry->f4;
    if (function == 0u) {
        const u32 flags = with_bit_field(self->f100, 0u, 8u, 1u);
        self->f100 = flags;
        return;
    }
    const s32 adjustment = signed_of(info) >> 1;
    const Ptr<Object_088F73EC_object> object = self + static_cast<u32>(adjustment);
    if ((info & 1u) != 0u) {
        const Ptr<Object_088F73EC_slot> slot = object->f0 + function;
        function = slot->f0;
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
GT_FUNCTION(0x088F7C30u, func_088F7C30, Word, (Game &game, Ptr<Object_088F7C30> source, Ptr<Object_088F7C30_1> view)) {
    {
        Frame frame(game, 0x20u);
        const Ptr<Object_088F7C30_record> record = address_of(source->f3C);
        const float z = record->f8;
        const float view_scale = view->f120;
        const float x = record->f0;
        const float y = record->f4;
        const u32 colour = record->fC;
        const float half = z * 3.0f * view_scale;
        const Ptr<Object_088F7C30_block> block = func_08B550E0(game, 0x60u);

        for (u32 i = 0u; i != 4u; ++i) {
            const Ptr<Object_088F7C30_block> vertex = block + i * 0x18u;
            vertex->f0 = (i & 1u) != 0u ? 0.96875f : 0.03125f;
            vertex->f4 = (i & 2u) != 0u ? 0.96875f : 0.03125f;
            vertex->f8 = colour;
            vertex->fC = (i & 1u) != 0u ? x - half : x + half;
            vertex->f10 = (i & 2u) != 0u ? y + half : y - half;
            vertex->f14 = z;
        }
        func_08B555F8(game, block);
        func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
    }
    return func_08B55588(game, 4u, 4u);
}

// The least non-negative value (virtual +0x2C) among the objects that 0x088F8DB4 gives for the four slots of a0 that are
// not skipped; 0 when there is none.
GT_FUNCTION(0x088F8E10u, func_088F8E10, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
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
GT_FUNCTION(0x088FB8F8u, func_088FB8F8, Word, (Game &game, Ptr<float> self, Ptr<Object_088FB8F8_1> first, Ptr<Object_088FB8F8_2> second, Ptr<u8> first_source, Ptr<u8> second_source)) {
    Frame frame(game, 0x20u);
    gt_libc_memmove(game, pointer_cast<u8>(first), first_source, 0xCu);
    gt_libc_memmove(game, pointer_cast<u8>(second), second_source, 0xCu);
    return func_088FB3D8(game, self, address_of(first->f0), address_of(second->f0), 0u);
}

} // namespace gt::game

