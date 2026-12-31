// Functions that share the helpers of this file.
#include "gt/types/088B.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

void release_owner(Game &game, u32 self) {
    const u32 owner = word(game, self + 4u);
    if (owner == 0u) return;
    call_pointer(game, word(game, word(game, owner)), {owner, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

} // namespace

GT_FUNCTION(0x0885E31Cu, release_owner_2, Void, (Game &game, Ptr<Object_0885E31C> self)) {
    GT_FRAME(0x10u);
    release_owner(game, self);
}

GT_FUNCTION(0x0889D674u, release_owner_3, Void, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    release_owner(game, self);
}

// Negates the two floats at self+8 (f13) and self+0 (f12), calls 0x08B4A430 with them, scales its f0 result by the float 0x4622F983 (about 10425),
// truncates it to an int and returns it sign-extended from 16 bits.
GT_FUNCTION(0x088B5DE0u, get_xz_heading_as_short, Word, (Game &game, Ptr<Object_088B5DE0> self)) {
    float answer_2 = 0.0f;
    const float z_component = self->z_component;
    const float x_component = self->x_component;
    {
        GT_FRAME(0x10u);
        const float negated_z = -z_component;
        const float negated_x = -x_component;
        const float answer = compute_arctangent2(game, negated_x, negated_z);
        const float angle_scale = std::bit_cast<float>(0x4622F983u);
        answer_2 = hot::psp_mul(answer, angle_scale);
    }
    const u32 truncated = static_cast<u32>(trunc_w_s(answer_2));
    return sext(truncated, 16u);
}

// Same as 0x088B5DE0 with the floats at self+4 (f13) and self+0 (f12).
GT_FUNCTION(0x088B5E24u, get_xy_heading_as_short, Word, (Game &game, Ptr<Object_088B5E24> self)) {
    float answer_2 = 0.0f;
    const float z_component = self->z_component;
    const float x_component = self->x_component;
    {
        GT_FRAME(0x10u);
        const float negated_z = -z_component;
        const float negated_x = -x_component;
        const float answer = compute_arctangent2(game, negated_x, negated_z);
        const float angle_scale = std::bit_cast<float>(0x4622F983u);
        answer_2 = hot::psp_mul(answer, angle_scale);
    }
    const u32 truncated = static_cast<u32>(trunc_w_s(answer_2));
    return sext(truncated, 16u);
}

GT_FUNCTION(0x088F4A40u, release_owner_4, Void, (Game &game, Ptr<Object_088F4A38> self)) {
    GT_FRAME(0x10u);
    release_owner(game, self);
}

// Creates the accessor at 0x08B796C4 when the slot at its +0x38 is still empty, then answers the signed half at self + 0xE.
GT_FUNCTION(0x08B7831Cu, get_file_descriptor, Word, (Game &game, Ptr<Object_08B7831C> self)) {
    {
        GT_FRAME(0x10u);
        if (Ptr<Object_08B7831C_given>(libc_reent(game))->f38 == 0u) initialize_standard_streams(game, libc_reent(game));
    }
    return sext(self->file_descriptor, 16u);
}

// Lazily initialises: on the first call runs 0x08C5477C(self, 0x20), keeps its byte at +0x74 and marks +0x75 done;
// returns the signed byte at +0x74.
GT_FUNCTION(0x08C54880u, get_fill_char, Word, (Game &game, Ptr<Object_08C54880> self)) {
    {
        GT_FRAME(0x10u);
        if (self->f75 == 0u) {
            const u32 value = func_08C5477C(game, self, 0x20u);
            self->f75 = 1u;
            self->fill_char = value;
        }
        return sext(self->fill_char, 8u);
    }
}

} // namespace gt::game
