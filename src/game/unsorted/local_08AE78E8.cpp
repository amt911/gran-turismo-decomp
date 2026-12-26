// Functions that share the helpers of this file.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline u32 mul_sra12(u32 a, u32 b) { return static_cast<u32>(static_cast<s32>(a * b) >> 12); }

} // namespace

// Fills the chain of nodes selected by the level in p (key, list, id, level, scale) from the list records,
// then checks the chain and returns the result of func_08ADC230(list).
GT_FUNCTION(0x08AE78E8u, func_08AE78E8, Word, (Game &game, u32 self, u32 p)) {
    Frame frame(game, 0x50u);
    Game &context_game = game;
    SavedAndReloaded saved(context_game.rt, context_game.ctx, frame,
                           {{31, 0x44u}, {30, 0x40u}, {23, 0x3Cu}, {22, 0x38u}, {21, 0x34u},
                            {20, 0x30u}, {19, 0x2Cu}, {18, 0x28u}, {17, 0x24u}, {16, 0x20u}});
    const u32 key = word(game, p + 4u);
    put(game, frame.at(8u), key);
    const u32 list = word(game, p + 8u);
    const u32 scale = word(game, p + 0x14u);
    put(game, frame.at(4u), self);
    put(game, frame.at(0xCu), scale);
    const u32 id = word(game, p + 0xCu);
    const u32 level = word(game, p + 0x10u);
    func_08AE753C(game, self, key, 0u);
    if (func_08ADC1CC(game, list) == 0u) return 0u;
    u32 r = func_08ADBF4C(game, list, id, frame.at(0u));
    u32 fp = 0u;
    const auto finish = [&]() -> u32 { return func_08ADC230(game, list); };
    // 0x7A34: the remembered node's chain has a negative halfword, or a node could not be made.
    const auto report = [&]() -> u32 {
        if (fp != 0u) func_08AE75C0(game, word(game, frame.at(4u)), fp);
        return finish();
    };
    if (r != 0u && signed_of(word(game, frame.at(0u))) > 0) {
        const u32 scaled_level = level << 7u;
        put(game, frame.at(0x14u), scaled_level);
        u32 index = 0u;
        for (;;) {
            const bool below = signed_of(level) < s8_at(game, r + 0x18u);
            const bool above = !below && s8_at(game, r + 0x19u) < signed_of(level);
            if (!below && !above) {
                const u32 bits = word(game, r);
                const u32 flag4 = bits & 4u;
                put(game, frame.at(0x10u), flag4);
                const u32 field = flag4 != 0u ? u8_at(game, r + 0x1Cu) - 0x3E8u : word(game, r + 0x34u);
                const u32 node = func_08AE7618(game, word(game, frame.at(4u)), word(game, frame.at(8u)), list, field,
                                                static_cast<u32>(s8_at(game, r + 0xCu)),
                                                u8_at(game, r + 0xDu), static_cast<u32>(s8_at(game, r + 0xEu)),
                                                static_cast<u32>(s8_at(game, r + 0xFu)));
                if (node == 0u) return report();
                if (fp == 0u) fp = node;
                const u32 entries = static_cast<u32>(s8_at(game, node + 0x36u));
                if (signed_of(entries) > 0) {
                    u32 at = node + 0x38u;
                    u32 i = 0u;
                    do {
                        func_08AEF874(game, static_cast<u32>(s16_at(game, at)), 7u, word(game, r + 0x28u),
                                      word(game, r + 0x2Cu));
                        ++i;
                        at += 2u;
                    } while (signed_of(i) < signed_of(static_cast<u32>(s8_at(game, node + 0x36u))));
                }
                if ((bits & 1u) != 0u) {
                    put16(game, node + 0x40u,
                          mul_sra12(word(game, frame.at(0xCu)), static_cast<u32>(s16_at(game, r + 0x20u))));
                    put16(game, node + 0x42u, u16_at(game, r + 0x22u));
                } else {
                    const u32 y = static_cast<u32>(s16_at(game, node + 0x4Au));
                    put16(game, node + 0x40u, word(game, frame.at(0xCu)));
                    put16(game, node + 0x48u,
                          mul_sra12(static_cast<u32>(s16_at(game, node + 0x48u)),
                                    static_cast<u32>(s16_at(game, r + 0x20u))));
                    put16(game, node + 0x4Au, mul_sra12(y, static_cast<u32>(s16_at(game, r + 0x22u))));
                }
                put16(game, node + 0x44u, u16_at(game, r + 0x24u));
                put16(game, node + 0x46u, u16_at(game, r + 0x26u));
                u32 b50;
                if (word(game, frame.at(0x10u)) != 0u) {
                    b50 = u8_at(game, r + 0x30u);
                } else {
                    u32 scaled = mul_sra12(static_cast<u32>(s16_at(game, node + 0x4Cu)),
                                       static_cast<u32>(s16_at(game, r + 0x1Eu)));
                    if ((bits & 2u) == 0u) {
                        const u32 arg = word(game, frame.at(0x14u)) - (u8_at(game, r + 0x1Cu) << 7u)
                                        + static_cast<u32>(s8_at(game, r + 0x1Du));
                        const u32 factor = func_08AD986C(game, arg);
                        scaled = mul_sra12(scaled, factor);
                    }
                    put16(game, node + 0x4Cu, scaled);
                    b50 = u8_at(game, r + 0x30u);
                }
                put8(game, node + 0x50u, b50);
                put8(game, node + 0x51u, u8_at(game, r + 0x31u));
                put8(game, node + 0x52u, u8_at(game, r + 0x32u));
                put(game, node + 0x24u, r);
                put8(game, node + 0x53u, u8_at(game, r + 0x33u));
            }
            const u32 step = word(game, r + 8u);
            ++index;
            const bool more = signed_of(index) < signed_of(word(game, frame.at(0u)));
            r += step;
            if (!more) break;
        }
    }
    if (fp != 0u) {
        u32 chain = fp;
        for (;;) {
            const u32 entries = static_cast<u32>(s8_at(game, chain + 0x36u));
            if (signed_of(entries) > 0) {
                u32 at = chain + 0x38u;
                u32 i = 0u;
                for (;;) {
                    const u32 h = static_cast<u32>(s16_at(game, at));
                    ++i;
                    if (signed_of(h) < 0) return report();
                    at += 2u;
                    if (!(signed_of(i) < signed_of(entries))) break;
                }
            }
            const u32 parent = word(game, chain + 4u);
            chain = signed_of(word(game, parent + 8u)) < 0 ? 0u : parent;
            if (chain == 0u) break;
        }
    }
    return finish();
}

} // namespace gt::game
