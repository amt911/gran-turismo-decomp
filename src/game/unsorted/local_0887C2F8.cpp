// Functions that share the helpers of this file.
#include "gt/render/state.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

u32 extract_value(Game &game, u32 stream, u32 tag) {
    GT_FRAME(0x30u);
    constexpr u32 kEmptyRepresentation = &g_08D74FD0;
    GT_LOCAL(u32, value_slot, 4u);
    const u32 descriptor = frame.at(8u);
    const u32 vtable = word(game, stream);
    put(game, frame.at(0xCu), kEmptyRepresentation + 0xCu);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), address_of(value_slot));
    put(game, descriptor, tag);
    call_pointer(game, word(game, vtable + 8u), {stream, descriptor, vtable});
    const u32 data = word(game, frame.at(0xCu));
    const u32 representation = data - 0xCu;
    put(game, descriptor, methods_08CCD990);
    if (representation != kEmptyRepresentation) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    return value_slot;
}

} // namespace

// 0x0887C2F8 (a0 = an object, a1 = an entry, a2 = a pointer to a value; v0 = the new count): while the signed
// halfword count at +0x366 is below 0x30, stores an entry's three words at object + 0x124 + 12 * count: a virtual +0x10
// answer from a1, a1 itself and the value at *a2 (the count re-read each time), then answers count + 1 and bumps the
// halfword. At the limit it answers 0.
GT_FUNCTION(0x0887C2F8u, func_0887C2F8, Word, (Game &game, Ptr<Object_0887C2BC> object, Ptr<Object_0887C2F8_1> argument1, Ptr<u32> argument2)) {
    GT_FRAME(0x20u);
    const u32 index = sext(object->f366, 16);
    if (static_cast<s32>(index) >= 0x30) {
        return 0u;
    }
    const u32 answer = call_pointer(game, argument1->f0->f10, {argument1}).v0;
    object->f124[index].f0 = answer;
    object->f124[sext(object->f366, 16)].f4 = argument1;
    object->f124[sext(object->f366, 16)].f8 = *argument2;
    const u32 count = object->f366 + 1u;
    object->f366 = count;
    return count;
}

GT_FUNCTION(0x08973898u, func_08973898, Void, (Game &game, Ptr<Object_08973898> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD9F0);
    self->fC4 = value;
}

GT_FUNCTION(0x08985238u, func_08985238, Void, (Game &game, Ptr<Object_08985238> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD9F0);
    self->f48 = value;
}

GT_FUNCTION(0x0898D328u, func_0898D328, Word, (Game &game, Ptr<Object_0898D328> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD978);
    self->f1E4 = value;
    return value;
}

GT_FUNCTION(0x0899942Cu, func_0899942C, Word, (Game &game, Ptr<Object_0899942C> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD978);
    self->f120 = value;
    return value;
}

GT_FUNCTION(0x0899A838u, func_0899A838, Word, (Game &game, Ptr<Object_0899A838> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD978);
    self->f120 = value;
    return value;
}

GT_FUNCTION(0x0899B5DCu, func_0899B5DC, Word, (Game &game, Ptr<Object_0899B5DC> self, u32 a1)) {
    const u32 value = sext(extract_value(game, a1, methods_08CCD978), 16u);
    self->f124 = value;
    return value;
}

GT_FUNCTION(0x0899B690u, func_0899B690, Word, (Game &game, Ptr<Object_0899B690> self, u32 a1)) {
    const u32 value = sext(extract_value(game, a1, methods_08CCD978), 16u);
    self->f122 = value;
    return value;
}

GT_FUNCTION(0x0899B744u, func_0899B744, Word, (Game &game, Ptr<Object_0899B744> self, u32 a1)) {
    const u32 value = sext(extract_value(game, a1, methods_08CCD978), 16u);
    self->f120 = value;
    return value;
}

GT_FUNCTION(0x089D82C0u, func_089D82C0, Word, (Game &game, Ptr<Object_089D82C0> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD978);
    self->f8 = value;
    return value;
}

GT_FUNCTION(0x089DF7D4u, func_089DF7D4, Word, (Game &game, Ptr<Object_089DF7D4> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD978);
    self->f144 = value;
    return value;
}

GT_FUNCTION(0x089E44A4u, func_089E44A4, Void, (Game &game, Ptr<Object_089E44A4> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD9F0);
    self->f1E0 = value;
}

GT_FUNCTION(0x089F0650u, func_089F0650, Void, (Game &game, Ptr<Object_089F0650> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD9F0);
    self->f24C = value;
}

GT_FUNCTION(0x089F0704u, func_089F0704, Void, (Game &game, Ptr<Object_089F0704> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD9F0);
    self->f248 = value;
}

GT_FUNCTION(0x089F086Cu, func_089F086C, Word, (Game &game, Ptr<Object_089F086C> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD978);
    self->f22C = value;
    return value;
}

GT_FUNCTION(0x089F0920u, func_089F0920, Void, (Game &game, Ptr<Object_089F0920> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD9F0);
    self->f254 = value;
}

GT_FUNCTION(0x08A1A28Cu, func_08A1A28C, Word, (Game &game, Ptr<Object_08A1A28C> self, u32 a1)) {
    const u32 value = extract_value(game, a1, methods_08CCD978);
    self->f20 = value;
    return value;
}

// Transform setup of the object at a0: the four 16-bit fields +0x130/+0x132 (scaled by 16 and added to the words at
// +0xAC/+0xAE) and +0x134/+0x136 become floats at +0x110..+0x124 through the constants at 0x08CB61E0..EC; flags |= 0x18
// at +0x6C; +0x180/+0x184 cleared. Exit: v0 = 0x08CB0000, v1 = the flags, f0 = the last constant (as the original).
GT_FUNCTION(0x08B589A0u, func_08B589A0, Void, (Game &game, Ptr<render::State> self)) {
    const float f136 = static_cast<float>(static_cast<s32>(sext(self->view_height, 16)));
    const float f134 = static_cast<float>(static_cast<s32>(sext(self->view_width, 16)));
    const u32 x = u32(self->screen_offset_x) + (sext(self->view_x, 16) << 4);
    const u32 y = u32(self->screen_offset_y) + (sext(self->view_y, 16) << 4);
    const float fx = static_cast<float>(static_cast<s32>(x));
    const float fy = static_cast<float>(static_cast<s32>(y));
    const float k0 = g_08CB61E0;
    const float k1 = g_08CB61E4;
    const float k2 = g_08CB61E8;
    const float k3 = g_08CB61EC;
    const u32 flags = self->pending | render::Pending::Scissor | render::Pending::ScreenScale;
    const float f110 = hot::psp_mul(f134, k1);
    self->pending = flags;
    self->screen_scale_y = hot::psp_mul(f136, k2);
    self->screen_centre_x = hot::psp_mul(fx, k0) + f110;
    self->screen_centre_y = hot::psp_mul(fy, k0) + hot::psp_mul(f136, k1);
    self->flat_scale.y = k3;
    self->screen_scale_x = f110;
    self->flat_scale.x = k3;
    bits(self->flat_offset.x) = 0u;
    bits(self->flat_offset.y) = 0u;
}

} // namespace gt::game
