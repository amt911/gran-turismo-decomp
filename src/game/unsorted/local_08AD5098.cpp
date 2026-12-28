// Functions that share the helpers of this file.
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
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

// Sets up the two views' settings: from a script-style record (state 0) or by copying them (state 1).
GT_FUNCTION(0x08AD5098u, func_08AD5098, Word, (Game &game, Ptr<Object_08AC94B8_1> self, Ptr<Object_08AC94B8_2> source)) {
    u32 returned = 0u;
    Frame frame(game, 0x20u);
    const u32 state = self->f4;
    if (state == 0u) {
        const u32 a2 = bits(source->f0[0u].f4);
        const u32 a3 = source->f0[0u].f8;
        const u32 t0 = bits(source->f0[0u].fC);
        const u32 a0 = bits(source->f0[0u].f10);
        const u32 a1 = source->f0[0u].f0;
        put(game, 0x08D4057Cu, a0);
        put(game, 0x08D40570u, a2);
        put(game, 0x08D40574u, a3);
        put(game, 0x08D40578u, t0);
        put(game, 0x08D4056Cu, a1);
        func_08AB9CB0(game);
        const u32 kind = source->f0[0u].f0;
        u32 setting = 0u;
        switch (kind) {
        case 0u: setting = 5u; break;
        case 2u: setting = 1u; break;
        case 4u: setting = 2u; break;
        case 5u: setting = 3u; break;
        case 6u: setting = 4u; break;
        case 7u: setting = 6u; break;
        case 8u:
            func_08AEFC74(game, 0u, 1u, static_cast<u32>(trunc_w_s(hot::psp_mul(source->f0[0u].f10, 128.0f))));
            setting = 7u;
            break;
        case 9u:
            func_08AEFC74(game, 0u, 0u, static_cast<u32>(trunc_w_s(hot::psp_mul(source->f0[0u].fC, 128.0f))));
            setting = 8u;
            break;
        case 10u: setting = 9u; break;
        default: break;
        }
        func_08AEFB40(game, 0u, setting);
        const u32 volume = static_cast<u32>(trunc_w_s(hot::psp_mul(source->f0[0u].f4, 128.0f)));
        func_08AEFC14(game, 0u, volume, volume);
        frame.close();
        return func_08AB9CFC(game);
    }
    if (state != 1u) {
        return 1u;
    }
    u32 from = source;
    Ptr<Object_08AD5098_to> to = 0x08D404E4u;
    const u32 limit = source + 0x80u;
    do {
        const u32 w0 = word(game, from);
        const u32 w1 = word(game, from + 4u);
        const u32 w2 = word(game, from + 8u);
        const u32 w3 = word(game, from + 0xCu);
        to->f0 = w0;
        to->f4 = w1;
        to->f8 = w2;
        to->fC = w3;
        from += 0x10u;
        ++to;
    } while (from != limit);
    const u32 second = word(game, from + 4u);
    const u32 first = word(game, from);
    to->f4 = second;
    to->f0 = first;
    u32 index = 0u;
    do {
        const float level = static_cast<float>(static_cast<s32>(source->f0[0u].f8));
        const u32 enabled = (bits(source->f0[0u].f4) == 1u) ? 1u : 0u;
        const float scale = source->f0[0u].f10;
        const u32 view = index;
        ++index;
        const u32 result = func_08AD45C4(game, 0x08CFFE40u, view, enabled, level, scale);
        returned = result;
        ++source;
    } while (index != 2u);
    return returned;
}

} // namespace gt::game
