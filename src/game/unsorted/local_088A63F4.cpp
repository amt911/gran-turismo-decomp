// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/screen.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

// Stores the byte `value` at +0x198 of the current record (0x180 bytes each; the signed index is at +8 of the table).
GT_FUNCTION(0x088A63F4u, CarParameter_set_quicktune_chassis_performance, Void, (Game &game, Ptr<Object_088A63F4> self, u32 value)) {
    const Ptr<Object_088A63F4_table> table = self->f0;
    const u32 index = static_cast<u32>(table->f8);
    const Ptr<Object_088A63F4_record> record = table + (index << 9) - (index << 7);
    record->f198 = value;
}

// Calls 0x08A7A3D4(self, source); when source is set, copies its float at +0x14 to self's +0x14.
GT_FUNCTION(0x08A879A8u, func_08A879A8, Void, (Game &game, Ptr<Object_08A876C8> self, Ptr<Object_08A879A8_1> source)) {
    GT_FRAME(0x10u);
    func_08A7A3D4(game, pointer_cast<Object_08A7A3D4>(self), pointer_cast<Object_0896E9F4_1>(source));
    if (source != 0u) self->f14 = source->f14;
}

// Fills a local through virtual +8, takes a float from virtual +0x20 and passes both to 0x08AF4918.
GT_FUNCTION(0x08AF4C6Cu, func_08AF4C6C, Void, (Game &game, u32 self)) {
    GT_FRAME(0x50u);
    call_virtual(game, self, 8u, {frame.at(0u), self});
    const float value = call_virtual(game, self, 0x20u, {self}).f0;
    func_08AF4918(game, frame.at(0u), value);
}

// The 64-bit value days * 86400 + seconds - 43200, both arguments signed.
GT_FUNCTION(0x08B1B620u, func_08B1B620, DoubleWord, (Game &game, u32 days, u32 seconds)) {
    const s64 product = static_cast<s64>(static_cast<s32>(days)) * 0x15180;
    return static_cast<u64>(product + static_cast<s32>(seconds) - 0xA8C0);
}

// A float polynomial of eight arguments and a ninth passed on the stack. When two NaNs meet, the first operand's bits stay,
// as in the original: the explicit test keeps that whatever order the compiler gives the operands.
GT_FUNCTION(0x08B513B0u, func_08B513B0, Float, (Game &game, float a, float b, float c, float d, float e, float f, float g, float h)) {
    Frame frame(game, 0u);
    const float stacked = float_at(game, frame.at(0u));
    const auto times = [](float left, float right) { return std::isnan(left) ? left + left : psp_mul(left, right); };
    const auto plus = [](float left, float right) { return std::isnan(left) ? left + left : left + right; };
    const auto minus = [](float left, float right) { return std::isnan(left) ? left + left : left - right; };
    const float negated_c = float_of(bits_of(c) ^ 0x80000000u);
    float sum = plus(times(times(e, negated_c), g), times(g, times(b, f)));
    sum = plus(sum, times(times(c, d), h));
    sum = minus(sum, times(h, times(f, a)));
    sum = minus(sum, times(times(b, d), stacked));
    return plus(sum, times(stacked, times(e, a)));
}

// Calls platform::display_wait_vblank_start_cb `count` times (signed; none when not positive) and returns the word at 0x08D6CE20.
GT_FUNCTION(0x08B599E0u, func_08B599E0, Word, (Game &game, u32 count)) {
    GT_FRAME(0x10u);
    for (s32 index = 0; index < static_cast<s32>(count); ++index) platform::display_wait_vblank_start_cb(game);
    return render_state->vblanks;
}

} // namespace gt::game
