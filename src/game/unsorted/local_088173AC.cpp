// Functions that share the helpers of this file.
#include "gt/functions/0881.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call(Game &game, u32 target, std::initializer_list<u32> arguments = {}) {
    const u32 result = call_address(game, target, arguments, {}).v0;
    return result;
}

} // namespace

// 0x088173AC(renderer = a0, data = a1, mode = a2): rebuilds a batch of sprites. renderer[1] is the display list whose
// flag word gets bit 14 cleared; the device renderer[0] starts at 7 (device[0x3A] = 7) and gets two 0x089DE054 /
// 0x089DE1BC calls with a1 = count * 4, the count being the signed half data[4]. Then, back to front (the half array at
// data + 0x558 + 2 * (count - 1) walks down), each entry `e` = signed half at the cursor, a byte `kind` = data[e] and two
// floats at data + 8 * e + 0x2288 / + 0x228C: f20 is 16.0 when kind == 1 else 0.0, 0x08B4AD64(sp + 4, 0x08CE2A04, sp + 4,
// kind, 0) is asked, and when e is the `mode` argument the display-list flag word's bit 14 becomes (kind == 1),
// 0x0896A9C4(renderer[1], sp, 0, 0, 0) is called with sp[0] = sp[1] - 20.0 and then 0x0896A9C4(renderer[1], 0, sp, 0, 0)
// with sp[0] = sp[2] - 20.0. Every entry ends with 0x089DADCC(device, index * 4) and 0x089DAFA4(device, index * 4), the
// first with f12 = sp[1] - 8.0, f13 = sp[2] - 8.0, f14 = f15 = f20, the second with (0, 0, 1, 1). v0: the last call's
// answer, or (count - 1) * 2 when there is nothing to draw.
GT_FUNCTION(0x088173ACu, func_088173AC, Word, (Game &game, u32 self, u32 data, u32 mode)) {
    u32 result = 0u;
    float kept_f0 = 0.0f;
    Frame frame(game, 0x60u);
    const u32 handle = word(game, self + 4u);
    const s32 count = s16_at(game, data + 4u);
    const u32 bytes = static_cast<u32>(count) << 2;
    put(game, handle + 0xE0u, word(game, handle + 0xE0u) & ~(1u << 14));
    const u32 device = word(game, self);
    put(game, device + 0xE8u, 7u);
    put(game, frame.at(0x10u), mode);
    (void)own_call(game, 0x089DE054u, {device, bytes});
    (void)(result = own_call(game, 0x089DE1BCu, {device, bytes}));
    if (count - 1 < 0) {
        return static_cast<u32>(count - 1) << 1;
    }
    u32 cursor = data + 0x558u + 2u * static_cast<u32>(count - 1);
    for (u32 i = 0; i != static_cast<u32>(count); ++i) {
        const s32 entry = s16_at(game, cursor);
        const u32 index = i << 2;
        cursor -= 2u;
        const s32 kind = s8_at(game, data + static_cast<u32>(entry));
        const u32 base = data + (static_cast<u32>(entry) << 3);
        float marker = kind == 1 ? 16.0f : 0.0f;
        kept_f0 = float_at(game, base + 0x228Cu);
        const float first = float_at(game, base + 0x2288u);
        put_float(game, frame.at(8u), kept_f0);
        put_float(game, frame.at(4u), first);
        func_08B4AD64(game, frame.at(4u), 0x08CE2A04u, frame.at(4u));
        if (entry == static_cast<s32>(word(game, frame.at(0x10u)))) {
            marker = 0.0f;
            const u32 flag_owner = word(game, self + 4u);  // `lw v1, 0(fp)` again
            const u32 flags = word(game, flag_owner + 0xE0u);
            const u32 bit = kind == 1 ? 1u : 0u;
            put(game, flag_owner + 0xE0u, (flags & ~(1u << 14)) | (bit << 14));
            kept_f0 = float_at(game, frame.at(4u)) - 20.0f;
            put_float(game, frame.at(0u), kept_f0);
            func_0896A9C4(game, word(game, self + 4u), frame.at(0u), 0u, 0u, 0u);
            kept_f0 = float_at(game, frame.at(8u)) - 20.0f;
            put_float(game, frame.at(0u), kept_f0);
            func_0896A9C4(game, word(game, self + 4u), 0u, frame.at(0u), 0u, 0u);
        }
        const float x = float_at(game, frame.at(4u)) - 8.0f;
        const float y = float_at(game, frame.at(8u)) - 8.0f;
        func_089DADCC(game, device, index, x, y, marker, marker);
        result = func_089DAFA4(game, device, index, 0.0f, 0.0f, 1.0f, 1.0f);
    }
    return result;
}

} // namespace gt::game
