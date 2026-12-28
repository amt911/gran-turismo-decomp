// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// Shape B: s0 = this. If first_call is set it runs first with this. Then, when the member at +4 is non-null, its slot 0 runs
// with (member, *this) and *this and +4 are cleared. v0 is the first call's result (or untouched without it).
void release_member_void(Game &game, u32 self, bool has_first_call, u32 first_call) {
    Frame frame(game, 0x10u);
    if (has_first_call) {
        call_address(game, first_call, {self});
    }
    const u32 member = word(game, self + 4u);
    if (member == 0u) {
        return;
    }
    const u32 vtable = word(game, member);
    const u32 slot = word(game, vtable);
    call_pointer(game, slot, {member, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

enum class Field { Word, Half, UnsignedByte, Float };

u32 copy_field_at_14(Game &game, u32 dst, u32 src, Field kind) {
    float kept_f0 = 0.0f;
    Frame frame(game, 0x10u);
    if (dst != src) {
        func_08A781D4(game, dst, src);
        switch (kind) {
        case Field::Word: {
            const u32 value = word(game, src + 0x14u);
            put(game, dst + 0x14u, value);
            break;
        }
        case Field::Half: {
            const u32 value = u16_at(game, src + 0x14u);
            put16(game, dst + 0x14u, static_cast<u16>(value));
            break;
        }
        case Field::UnsignedByte: {
            const u32 value = u8_at(game, src + 0x14u);
            put8(game, dst + 0x14u, static_cast<u8>(value));
            break;
        }
        case Field::Float: {
            kept_f0 = std::bit_cast<float>(word(game, src + 0x14u));
            put(game, dst + 0x14u, std::bit_cast<u32>(kept_f0));
            break;
        }
        }
    }
    return dst;
}

} // namespace

// func_0890B158 with other constants:
GT_FUNCTION(0x088D5CACu, func_088D5CAC, Void, (Game &game, u32 self)) {
    release_member_void(game, self, false, 0u);
}

// 0x0890B158: release the member at +4 (no first call).
GT_FUNCTION(0x0890B158u, func_0890B158, Void, (Game &game, u32 self)) {
    release_member_void(game, self, false, 0u);
}

// 0x08A5F4C0: copy the word at +0x14 of a1 to a0; v0 = a0.
GT_FUNCTION(0x08A5F4C0u, func_08A5F4C0, Word, (Game &game, Ptr<Object_08A5B8B0> dst, Ptr<Object_08A5D888_1> src)) {
    return copy_field_at_14(game, dst, src, Field::Word);
}

// 0x08A72E00: copy the halfword at +0x14 of a1 to a0; v0 = a0.
GT_FUNCTION(0x08A72E00u, func_08A72E00, Word, (Game &game, Ptr<Object_08A5B8B0> dst, Ptr<Object_08A5D888_1> src)) {
    return copy_field_at_14(game, dst, src, Field::Half);
}

// 0x08A97484: copy the byte at +0x14 of a1 to a0 (a0 != a1 after 0x08A781D4); v0 = a0.
GT_FUNCTION(0x08A97484u, func_08A97484, Word, (Game &game, Ptr<Object_08A5B8B0> dst, Ptr<Object_08A5D888_1> src)) {
    return copy_field_at_14(game, dst, src, Field::UnsignedByte);
}

// 0x08AAFCC0: copy the halfword at +0x14 of a1 to a0; v0 = a0.
GT_FUNCTION(0x08AAFCC0u, func_08AAFCC0, Word, (Game &game, Ptr<Object_08A5B8B0> dst, Ptr<Object_08A5D888_1> src)) {
    return copy_field_at_14(game, dst, src, Field::Half);
}

// 0x08AC32C4: release the member at +4 (no first call).
GT_FUNCTION(0x08AC32C4u, func_08AC32C4, Void, (Game &game, u32 self)) {
    release_member_void(game, self, false, 0u);
}

GT_FUNCTION(0x08ACB004u, func_08ACB004, Void, (Game &game, u32 self)) {
    release_member_void(game, self, false, 0u);
}

} // namespace gt::game
