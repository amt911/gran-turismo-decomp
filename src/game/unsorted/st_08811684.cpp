// Structured rewrites of functions from 08811684 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0881.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08811684 {

using namespace gt::game::structured;

// Lays out one key of an on-screen keyboard on the window self[0x48] (nothing when null): prepares the window (4 slots)
// when needed, draws the two halves of the key record self[0x23C] into the colour copy on the frame (alpha 0 when
// index < 0, else dimmed by self[0x10] when dim != 0; 1.0f or 0.5f when flag == 0) and the key's glyph.
void func_08812A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const u32 dim = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 window = word(rt, self + 0x48u);
    if (window == 0u) return;
    const u32 list = self + 0x21Cu;
    if (call(rt, ctx, 0x089DDC94u, {window}) != 4u) {
        put(rt, window + 0xE8u, 6u);
        call(rt, ctx, 0x089DCCD0u, {window, 4u});
        call(rt, ctx, 0x089DE054u, {window, 4u});
        call(rt, ctx, 0x089DE1BCu, {window, 4u});
        call_float(rt, ctx, 0x0880E024u, {list, window, 0u, 0x30u}, {7.0f, 8.0f});
        call(rt, ctx, 0x089DB204u, {window, 1u, word(rt, self + 0x23Cu) + 0x40u});
        call_float(rt, ctx, 0x0880E024u, {list, window, 2u, 0x30u}, {31.0f, 8.0f});
        call(rt, ctx, 0x089DB204u, {window, 3u, word(rt, self + 0x23Cu) + 0x20u});
    }
    const u32 colour = frame.at(0u);
    call(rt, ctx, 0x0896418Cu, {colour, word(rt, self + 0x23Cu) + 0x40u});
    const auto glyph = [&](u32 table, u32 entry_index, u32 slot) {
        const u32 rows = ctx.fpu_float_to_word(float_at(rt, table + 8u), 1u);
        const u32 record = table + (entry_index - (rows - 1u)) * 16u + 0x300u;
        call_float(rt, ctx, 0x089DB078u, {window, slot},
                   {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
    };
    if (static_cast<s32>(index) < 0) {
        put(rt, colour + 0xCu, 0u);
    } else {
        if (dim != 0u) {
            const u32 scaled = (word(rt, self + 0x10u) << 4u) & 0xFFu;
            put_float(rt, colour + 0xCu, static_cast<float>(static_cast<s32>(scaled)) / 255.0f);
        }
        glyph(word(rt, self + 0x21Cu), index, 0u);
    }
    call(rt, ctx, 0x089DB204u, {window, 1u, colour});
    u32 selected;
    if (key == 0x4Eu) selected = 0xBu;
    else if (key == 0x52u) selected = 0xCu;
    else if (key == 0x44u) selected = 0xAu;
    else selected = key - 0x30u;
    call(rt, ctx, 0x089641C4u, {colour, word(rt, self + 0x23Cu) + 0x20u});
    put_float(rt, colour + 0xCu, flag != 0u ? 1.0f : 0.5f);
    glyph(word(rt, list), selected, 2u);
    call(rt, ctx, 0x089DB204u, {window, 3u, colour});
}

} // namespace st_08811684
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08811684;

// Builds a call description on the frame (type 2 at +4, a1 as the first word, a2/a3/t0 as bytes at +5..+7, t1 at +8)
// and passes it to 0x08818168 with a0 unchanged.
GT_FUNCTION(0x08818264u, func_08818264, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0xB0u);
    put(game, frame.at(0u), a1);
    put8(game, frame.at(4u), 2u);
    put8(game, frame.at(5u), a2);
    put8(game, frame.at(6u), a3);
    put8(game, frame.at(7u), a4);
    put(game, frame.at(8u), a5);
    func_08818168(game, self, frame.at(0u));
}

// Builds a call description on the frame out of the argument registers (type 1 at +4, a1 at +0, a2 at +5, t0 at +8,
// t2 at +0xC, t3 at +0x10), fills +0x14 with 0x08B7C830(*stack[0], 0x80) and passes it to 0x08818168(self, block).
GT_FUNCTION(0x088183D4u, func_088183D4, Void, (Game &game, u32 self, u32 a1, u32 a2, u32, u32 a4, u32, u32 a6, u32 a7)) {
    Frame frame(game, 0xB0u);
    const u32 source = word(game, frame.at(0xB0u));
    put(game, frame.at(0u), a1);
    put8(game, frame.at(4u), 1u);
    put8(game, frame.at(5u), a2);
    put(game, frame.at(8u), a4);
    put8(game, frame.at(0xCu), a6);
    put(game, frame.at(0x10u), a7);
    func_08B7C830(game, frame.at(0x14u), word(game, source), 0x80u);
    func_08818168(game, self, frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x08812A8Cu, gt::game::st_08811684::func_08812A8C, gt::ReturnKind::Word);
