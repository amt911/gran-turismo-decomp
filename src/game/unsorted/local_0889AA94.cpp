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
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x0889AA94u, func_0889AA94, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_08899D84> mode, float seconds)) {
    // Adds the duration (f12 seconds, in milliseconds) to the clock and tells the attached listeners.
    const float millis = hot::psp_mul(seconds, 1000.0f);
    const u32 clock = self->fB00;
    const Ptr<Object_0889A5BC_nested> owner = self->f20;
    self->fB04 = mode;
    self->fAFC = seconds;
    const u32 total = clock + static_cast<u32>(trunc_w_s(millis));
    self->fB00 = total;
    {
        GT_FRAME(0x10u);
        if (owner != 0u) {
            const Ptr<Object_0889A5BC_inner> listener = owner->f8;
            if (listener != 0u) {
                const Ptr<Object_08AF7FF8_1> target = listener->f68;
                func_08AF8214(game, target->f0, target, self);
            }
        }
    }
    const Ptr<Object_08AF8590> extra = self->f60.f8[0u];
    if (extra == 0u) return;
    const Ptr<Object_08AF7FF8_1> target = extra->f68;
    func_08AF8214(game, target->f0, target, self);
}

GT_FUNCTION(0x08AC16E0u, func_08AC16E0, Word, (Game &game, Ptr<Object_0887D38C> self, float f0)) {
    // Adds f12 (as 16-bit fixed point) to the accumulator and passes the step to every entry.
    const float scaled = hot::psp_mul(f0, 65535.0f);
    GT_FRAME(0x20u);
    const u32 step = static_cast<u32>(trunc_w_s(scaled));
    const u32 sum = step + self->f40;
    const u32 count = self->f3C;
    self->f40 = sum;
    if (count == 0u) return sum;
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const Ptr<Object_08AC2204> entries = self->f38;
        ++index;
        func_08AC2324(game, offset + entries, step);
        offset += 0x2Cu;
    } while (index < u32(self->f3C));
    return 0u;
}

GT_FUNCTION(0x08B595C8u, func_08B595C8, Word, (Game &game, Ptr<render::State> self)) {
    // Writes the two scissor/offset commands for the clamped, scaled view origin to the display list.
    const float e = self->f160;
    const float d = self->f150;
    const float c = self->f14C;
    const float f = self->f15C;
    const float x_delta = hot::psp_mul(d, e);
    float x = self->f158;
    const float y_delta = hot::psp_mul(c, f);
    float y = self->f154;
    x = x + x_delta;
    y = y + y_delta;
    const float scale = g_08CB6208;
    const u32 base_y = self->screen_offset_y;
    x = hot::psp_mul(x, scale);
    y = hot::psp_mul(y, scale);
    const u32 base_x = self->screen_offset_x;
    const Ptr<render::List> list = self->list;
    const s32 ix = trunc_w_s(x);
    const s32 iy = trunc_w_s(y);
    const u32 second = static_cast<u32>(ix < 15 ? ix : 15) - 8u + base_y;
    const u32 first = static_cast<u32>(iy < 15 ? iy : 15) - 8u + base_x;
    list->word[0] = render::command(Command::ScreenOffsetX, first & 0xFFFFu);
    list->word[1] = render::command(Command::ScreenOffsetY, second & 0xFFFFu);
    self->list = list + 8u;
    return list + 8u;
}

} // namespace gt::game
