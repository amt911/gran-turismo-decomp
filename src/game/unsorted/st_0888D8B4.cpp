// Structured rewrites of functions from 0888D8B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888D8B4 {

using namespace gt::game::structured;

// Stepped setup of self: two virtual calls on object (slots 0x18, 0x1C) give a source and a target; 36 steps of the source's
// base value, wrapped into [0, period), go through 0x088CC988 (option is its seventh argument). Returns 1, or the target on early exit.
void func_088CCBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 option = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 table = word(rt, object);
    const u32 context = word(rt, self + 0x2Cu);
    const u32 get_source = word(rt, table + 0x18u);
    give(ctx, get_source);
    const u32 source = call(rt, ctx, get_source, {object, context});
    const u32 table_again = word(rt, object);
    const u32 context_again = word(rt, self + 0x2Cu);
    const u32 get_target = word(rt, table_again + 0x1Cu);
    give(ctx, get_target);
    const GuestResult target_result = call_full(rt, ctx, get_target, {object, context_again});
    const u32 target = target_result.v0;
    if (target == 0u || source == 0u) {
        give(ctx, target);
        return;
    }
    // The next virtual calls do not set a1: each callee sees what the previous one left there.
    const u32 stepper = word(rt, self + 0x63Cu);
    const u32 get_period = word(rt, word(rt, stepper) + 0x14u);
    give(ctx, get_period);
    const GuestResult period_result = call_full(rt, ctx, get_period, {stepper, target_result.a1});
    const float period = period_result.f0;
    const u32 get_base = word(rt, word(rt, source) + 0x50u);
    give(ctx, get_base);
    const GuestResult base_result = call_full(rt, ctx, get_base, {source, period_result.a1});
    const float base = base_result.f0;
    const float scale = float_at(rt, self + 0x608u);
    put(rt, self + 0x5D8u, 0x23u);
    put(rt, self + 0x5DCu, 0u);
    put_float(rt, self + 0x5E0u, base + psp_mul(scale, 35.0f));
    put_float(rt, self + 0x5E4u, base + psp_mul(scale, -0.0f));
    put_float(rt, self + 0x5E8u, base);
    // f0 still holds the 35.0 of the multiplication: a period getter that writes nothing hands it back.
    give_float(ctx, 35.0f);
    call(rt, ctx, 0x088CBEB0u, {self, base_result.a1});
    put(rt, self + 0x5F8u, 0u);
    put(rt, self + 0x5FCu, 0u);
    const u32 fill = word(rt, word(rt, target) + 0x10u);
    give(ctx, fill);
    call(rt, ctx, fill, {target, frame.at(0u)});
    float value = base - psp_mul(float_at(rt, self + 0x608u), 0.0f);
    float element = float_at(rt, frame.at(4u));
    while (period <= value) value = value - period;
    while (value < 0.0f) value = value + period;
    u32 mode = word(rt, self + 0x30u);
    give_float(ctx, 0.0f);  // f0 at the call, as the wrap above leaves it
    const GuestResult first = call_full(rt, ctx, 0x088CC988u,
                                        {self, mode, 0u, 0u, word(rt, self + 0x5F8u), word(rt, self + 0x5FCu), option},
                                        {value, element});
    element = float_at(rt, self + 0x3Cu);
    put(rt, self + 0x5F8u, first.v0);
    put(rt, self + 0x5FCu, first.v1);
    put(rt, self + 0x5F0u, 0u);
    put(rt, self + 0x5F4u, 0u);
    u32 cursor = self + 0x64u;
    for (u32 index = 1u; index != 0x24u; ++index) {
        const float offset = psp_mul(float_at(rt, self + 0x608u), static_cast<float>(signed_of(index)));
        value = base + offset;
        while (period <= value) value = value - period;
        // f0 at the call: the offset, or the 0.0 the test for a negative value loaded.
        give_float(ctx, value < 0.0f ? 0.0f : offset);
        while (value < 0.0f) value = value + period;
        mode = word(rt, self + 0x30u);
        const GuestResult stepped = call_full(rt, ctx, 0x088CC988u,
                                              {self, mode, 0u, index, word(rt, self + 0x5F0u), word(rt, self + 0x5F4u), option},
                                              {value, element});
        put(rt, self + 0x5F0u, stepped.v0);
        put(rt, self + 0x5F4u, stepped.v1);
        element = float_at(rt, cursor);
        cursor += 0x28u;
    }
    put8(rt, self + 0x635u, 1u);
    give(ctx, 1u);
}

} // namespace st_0888D8B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888D8B4;

// For each of the count halfword keys, when the entry from 0x088DA788(self->+4, key) has byte +0x26 clear, the
// value from 0x0889417C(self->+0xC, key) has bit 1 set and 0x088DB2C8(self->+4, key) finds it, clears byte
// +0x618 of *(self->+4) and runs virtual slot 0x70 with (self, second, &key, 1, 0, 0).
GT_FUNCTION(0x0888D8B4u, func_0888D8B4, Void, (Game &game, u32 self, u32 second, u32 keys, u32 count)) {
    if (signed_of(count) <= 0) return;
    Frame frame(game, 0x30u);
    for (u32 index = 0u; index != count; ++index) {
        const u32 key = u16_at(game, keys + index * 2u);
        const u32 entry = func_088DA788(game, word(game, self + 4u), key);
        const u32 flags = func_0889417C(game, word(game, self + 0xCu));
        const u32 busy = u8_at(game, entry + 0x26u);
        if (busy != 0u) {
            continue;
        }
        const u32 wanted = word(game, flags) & 2u;
        if (wanted == 0u) continue;
        const u32 found = func_088DB2C8(game, word(game, self + 4u), key);
        if (found == 0u) continue;
        put16(game, frame.at(0u), key);
        put8(game, word(game, word(game, self + 4u) + 0x618u), 0u);
        call_virtual(game, self, 0x70u, {self, second, frame.at(0u), 1u, 0u, 0u});
    }
}

} // namespace gt::game

GT_DECOMP(0x088CCBCCu, gt::game::st_0888D8B4::func_088CCBCC, gt::ReturnKind::Word);
