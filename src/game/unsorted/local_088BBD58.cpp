// Functions that share the helpers of this file.
#include "gt/types/08B3.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// 0x088BBCF8 (a0 unused, a1 = an object, a2 = an output float or 0): 0x088BBC40(a1) decides; when it answers, an output is asked
// for through 0x088BBC70(a1, 1) and the object's float field copied to it, and f0 = the float at word(a1 + 0x24) + 0x1C. Nothing
// found leaves f0 = 0.
float float_field_copy(Game &game, u32 object, u32 out, u32 selector, u32 field) {
    GT_FRAME(0x10u);
    const u32 found = query_object_with_entry_byte(game, object);
    if (found == 0u) return 0.0f;
    if (out != 0u) {
        const u32 entry = skip_records_repeatedly(game, object, selector);
        put_float(game, out, float_at(game, entry + 0x14u));
    }
    const u32 holder = word(game, object + 0x24u);
    return float_at(game, holder + field);
}

// Four functions (a0 = a 3-word container): the container is emptied into a local {unused, word +0, word +4, word +8} and the
// target gets (word +0, word +4, &local); the word at +0 the call leaves in the local is released by 0x08B35254 when it is set.
void container_step(Game &game, u32 self, u32 target) {
    GT_FRAME(0x20u);
    const u32 first = word(game, self);
    const u32 second = word(game, self + 4u);
    const u32 third = word(game, self + 8u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, frame.at(4u), first);
    put(game, frame.at(8u), second);
    put(game, frame.at(0xCu), third);
    call_address(game, target, {first, second, frame.at(0u)});
    const u32 leftover = word(game, frame.at(4u));
      // `lw v0, 0x4(sp)` before the release branch
    if (leftover != 0u) gt_libc_free(game, leftover);
}

} // namespace

GT_FUNCTION(0x088BBD58u, Class_08CC3288_copy_float_field, Float, (Game &game, Ptr<u32>, Ptr<Object_088BBC40> object, Ptr<float> out)) {
    return float_field_copy(game, object, out, 0u, 0x18u);
}

// 0x08B3EA88 (a0 = object, a1 = a value): index = trunc(100 * a1 / word(a0 + 0x644)) clamped to [.., count - 1], 1 when not
// positive; v0 / v1 = the pair at a0 + 0x320 + index * 8 (the arithmetic is the FPU's: divide, multiply, truncate toward zero).
GT_FUNCTION(0x08B3EA88u, get_entry_at_percent, DoubleWord, (Game &game, Ptr<Object_08B3E908> self, s32 value)) {
    const s32 count = static_cast<s32>(self->entry_count);
    float percent_scale = static_cast<float>(value);
    float percent_index = static_cast<float>(value);
    const float count_divisor = static_cast<float>(count);
    percent_scale = 100.0f;
    percent_index = hot::psp_mul(percent_index / count_divisor, percent_scale);
    const s32 scaled = trunc_w_s(percent_index);
    percent_index = std::bit_cast<float>(static_cast<u32>(scaled));  // `trunc.w.s` leaves the integer's bits in f0 (`mfc1`)
    s32 index;
    if (scaled > 0) {
        index = scaled < count ? scaled : count - 1;
    } else {
        index = 1;
    }
    return pair(self->value_pairs[index].f0, self->value_pairs[index].f4);
}

GT_FUNCTION(0x08C4B800u, step_four_byte_work_vector, Void, (Game &game, Ptr<Object_089E8408_current> self)) {
    container_step(game, self, 0x08C498D4u);
}

GT_FUNCTION(0x08C4B860u, func_08C4B860, Void, (Game &game, Ptr<Object_089AFA10_2> self)) {
    container_step(game, self, 0x08C499B0u);
}

} // namespace gt::game
