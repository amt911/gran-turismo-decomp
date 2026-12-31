// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

void drop_string_reference(Game &game, Frame &frame, u32 data, u32 empty_text, u32 destroy) {
    const u32 representation = data - 0xCu;
    if (representation == empty_text) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) call_address(game, destroy, {representation, frame.at(0u)});
}

// 0x089E3EA4 / 0x089E3F70: reads a float pair from the stream a1 (virtual +8 with a descriptor tagged 0x08CCDA08 and a temporary
// string that points at the pair), drops the string, truncates both floats to integers (`trunc.w.s`, whose raw bits stay in
// f0 / f1) and calls `target(self, x, y)`.
u32 apply_stream_vector(Game &game, u32 self, u32 stream, u32 target) {
    u32 returned = 0u;
    float x_value = 0.0f;
    float y_value = 0.0f;
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    Frame frame(game, 0x30u);
    const u32 vtable = word(game, stream);
    put(game, frame.at(0x10u), kEmptyStreamText + 0xCu);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x18u), frame.at(4u));
    put(game, frame.at(0xCu), methods_08CCDA08);
    call_pointer(game, word(game, vtable + 8u), {stream, frame.at(0xCu), vtable});
    const u32 data = word(game, frame.at(0x10u));
    put(game, frame.at(0xCu), methods_08CCD990);
    drop_string_reference(game, frame, data, kEmptyStreamText, 0x08B8542Cu);
    x_value = float_at(game, frame.at(4u));
    y_value = float_at(game, frame.at(8u));
    const u32 truncated_x = static_cast<u32>(trunc_w_s(x_value));
    x_value = std::bit_cast<float>(truncated_x);
    const u32 truncated_y = static_cast<u32>(trunc_w_s(y_value));
    y_value = std::bit_cast<float>(truncated_y);
    {
        const GuestResult result = call_address(game, target, {self, truncated_x, truncated_y});
        returned = result.v0;
    }
    return returned;
}

u32 blend_pair(u32 pixel, s32 weight) {
    const u32 rest = 256u - static_cast<u32>(weight);
    const u32 mask = 0x00FF00FFu;
    const u32 even = pixel & mask;
    const u32 odd = (pixel >> 8) & mask;
    const auto low_sum = [weight, rest](u32 channel) {
        const s64 total = static_cast<s64>(weight) * channel + static_cast<s64>(static_cast<s32>(rest)) * channel;
        return static_cast<u32>(total);
    };
    const u32 even_mix = (low_sum(even) >> 8) & mask;
    const u32 odd_mix = low_sum(odd) & 0xFF00FF00u;
    return odd_mix | even_mix;
}

} // namespace

GT_FUNCTION(0x089E3EA4u, mImageFace_load_pattern_size, Word, (Game &game, u32 self, u32 stream)) {
    return apply_stream_vector(game, self, stream, 0x089E027Cu);
}

// 0x089E3F70: the entry of 0x089E3EA4 with its own target (0x089E0270): the same stream-vector read and call.
GT_FUNCTION(0x089E3F70u, apply_stream_vector_alternate, Word, (Game &game, u32 self, u32 stream)) {
    return apply_stream_vector(game, self, stream, 0x089E0270u);
}

GT_FUNCTION(0x08AF7148u, apply_blended_keyframe, Void, (Game &game, Ptr<Object_08AF6FE0> self, Ptr<Object_08AF7148_1> object)) {
    if (self->f17 == 0u) {
        return;
    }
    const Ptr<Object_08AF6FE0_source> entry = self->source + (static_cast<u32>(self->source_index) << 3);
    const float ratio = self->ratio / std::fabs(float(entry->f0));
    const s32 weight = trunc_w_s(hot::psp_mul(ratio, 256.0f));
    const s32 count = static_cast<s32>(self->count);
    const u32 source = entry->source;
    const u32 destination = object->destination;
    for (s32 k = 0; k < count; ++k) {
        const u32 offset = static_cast<u32>(k) * 4u;
        put(game, destination + offset, blend_pair(word(game, source + offset), weight));
    }
    self->f17 = 0u;
}

} // namespace gt::game
