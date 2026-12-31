// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x0889AA94u, advance_clock_and_notify, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_08899D84> mode, float seconds)) {
    // Adds the duration (f12 seconds, in milliseconds) to the clock and tells the attached listeners.
    const float millis = hot::psp_mul(seconds, 1000.0f);
    const u32 clock = self->clock;
    const Ptr<Object_0889A5BC_nested> owner = self->nested_owner;
    self->painter = mode;
    self->seconds = seconds;
    const u32 total = clock + static_cast<u32>(trunc_w_s(millis));
    self->clock = total;
    {
        GT_FRAME(0x10u);
        if (owner != 0u) {
            const Ptr<Object_0889A5BC_inner> listener = owner->inner;
            if (listener != 0u) {
                const Ptr<Object_08AF7FF8_1> target = listener->target;
                run_entry_handlers_and_scripts(game, target->header, target, self);
            }
        }
    }
    const Ptr<Object_08AF8590> extra = self->second_node.f8[0u];
    if (extra == 0u) return;
    const Ptr<Object_08AF7FF8_1> target = extra->target;
    run_entry_handlers_and_scripts(game, target->header, target, self);
}

GT_FUNCTION(0x08AC16E0u, Class_08CD6530_advance_all_streams, Word, (Game &game, Ptr<Object_0887D38C> self, float increment)) {
    // Adds f12 (as 16-bit fixed point) to the accumulator and passes the step to every entry.
    const float scaled = hot::psp_mul(increment, 65535.0f);
    GT_FRAME(0x20u);
    const u32 step = static_cast<u32>(trunc_w_s(scaled));
    const u32 sum = step + self->accumulator;
    const u32 count = self->entry_count;
    self->accumulator = sum;
    if (count == 0u) return sum;
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const Ptr<Object_08AC2204> entries = self->entry_table;
        ++index;
        advance_stream(game, offset + entries, step);
        offset += 0x2Cu;
    } while (index < u32(self->entry_count));
    return 0u;
}

} // namespace gt::game
