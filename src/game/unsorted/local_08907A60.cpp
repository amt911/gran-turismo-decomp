// Functions that share the helpers of this file.
#include "gt/types/0890.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFFu;
    if (value <= -2147483648.0f) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(value));
}

u32 own_unaligned_word(Game &game, u32 address) {
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(u8_at(game, address + i)) << (8u * i);
    return value;
}

void put_unaligned_word(Game &game, u32 address, u32 value) {
    for (u32 i = 0u; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
}

} // namespace

// Span of whole steps between the two positions, less one, times the step.
GT_FUNCTION(0x08907A60u, get_inner_step_span, Float, (Game &game, Ptr<Object_08907A60> self)) {
    const Ptr<Object_08907A60_origin> origin = self->records;
    const float step = self->step_span;
    const float end = self->period;
    const float begin = origin->begin;
    const u32 last = trunc_w_s(end / step);
    const u32 first = trunc_w_s(begin / step);
    const u32 count = last - first - 1u;
    return hot::psp_mul(step, static_cast<float>(static_cast<s32>(count)));
}

// The float at +0x14 as an unsigned byte.
GT_FUNCTION(0x08A878C0u, hFloat_to_uint8, Word, (Game &game, Ptr<hFloat> self)) {
    const float value = self->f14;
    const u32 number = 2147483648.0f <= value ? trunc_w_s(value - 2147483648.0f) | 0x80000000u : trunc_w_s(value);
    return number & 0xFFu;
}

// hFloat_to_uint8 with other constants:
GT_FUNCTION(0x08A878F8u, hFloat_to_uint16, Word, (Game &game, Ptr<hFloat> self)) {
    const float value = self->f14;
    const u32 number = 2147483648.0f <= value ? trunc_w_s(value - 2147483648.0f) | 0x80000000u : trunc_w_s(value);
    return number & 0xFFFFu;
}

// The float at +0x14 as an unsigned word.
GT_FUNCTION(0x08A87930u, hFloat_to_uint32, Word, (Game &game, Ptr<hFloat> self)) {
    const float value = self->f14;
    const u32 number = 2147483648.0f <= value ? trunc_w_s(value - 2147483648.0f) | 0x80000000u : trunc_w_s(value);
    return number;
}

// When the flag is clear, stores the float as an unsigned halfword at +0x34.
GT_FUNCTION(0x08AD6144u, Class_08CD6F28_set_halfword_from_float, Void, (Game &game, Ptr<Object_08AD6144> self, u32 skip_flag, float value)) {
    if (skip_flag != 0u) return;
    u32 number = 0u;
    if (2147483648.0f <= value) {
        number = trunc_w_s(value - 2147483648.0f) | 0x80000000u;
    } else {
        number = trunc_w_s(value);
    }
    self->number = static_cast<u16>(number);
}

// Copies a 13-byte record that need not be aligned.
GT_FUNCTION(0x08B9B224u, Class_08CC0DC8_copy_13_byte_record, Word, (Game &game, u32, Ptr<Object_08B9B224_1> out, Ptr<Object_08B9B224_2> source)) {
    const u32 first = own_unaligned_word(game, source);
    const u32 second = own_unaligned_word(game, source + 0x4u);
    const u32 third = own_unaligned_word(game, source + 0x8u);
    put_unaligned_word(game, out, first);
    put_unaligned_word(game, out + 0x4u, second);
    put_unaligned_word(game, out + 0x8u, third);
    const u8 last = source->fC;
    out->fC = last;
    return last;
}

// Class_08CC0DC8_copy_13_byte_record with other constants:
GT_FUNCTION(0x08BBC5ACu, Class_08CC4CD0_copy_13_byte_record, Word, (Game &game, u32, Ptr<Object_08BBC5AC_1> out, Ptr<Object_08BBC5AC_2> source)) {
    const u32 first = own_unaligned_word(game, source);
    const u32 second = own_unaligned_word(game, source + 0x4u);
    const u32 third = own_unaligned_word(game, source + 0x8u);
    put_unaligned_word(game, out, first);
    put_unaligned_word(game, out + 0x4u, second);
    put_unaligned_word(game, out + 0x8u, third);
    const u8 last = source->fC;
    out->fC = last;
    return last;
}

} // namespace gt::game
