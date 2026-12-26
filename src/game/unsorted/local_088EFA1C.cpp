// Functions that share the helpers of this file.
#include "gt/functions/088E.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_block(Runtime &rt, u32 source, u32 target) {
    const u32 end = source + 0x90u;
    if (((source | target) & 3u) == 0u) {
        do {
            u32 words[4];
            for (u32 index = 0u; index < 4u; ++index) words[index] = word(rt, source + index * 4u);
            for (u32 index = 0u; index < 4u; ++index) put(rt, target + index * 4u, words[index]);
            source += 0x10u;
            target += 0x10u;
        } while (source != end);
    } else {
        do {
            u32 halves[4];
            for (u32 index = 0u; index < 4u; ++index) halves[index] = u16_at(rt, source + index * 2u);
            for (u32 index = 0u; index < 4u; ++index) put16(rt, target + index * 2u, halves[index]);
            source += 8u;
            target += 8u;
        } while (source != end);
    }
    put16(rt, target, u16_at(rt, source));
}

} // namespace

GT_FUNCTION(0x088EFA1Cu, func_088EFA1C, Word, (Game &game, u32 self, u32, u32 block)) {
    constexpr u32 kDefaultBlock = 0x08CDD650u;
    constexpr u32 kRecordFunctor = 0x088F12E0u;
    constexpr u32 kPairFunctor = 0x088F0F08u;
    Frame frame(game, 0x40u);
    put8(game, self + 0xC8u, 8u);
    put8(game, self + 0xC9u, 0u);
    put8(game, self + 0xCAu, 0u);
    put8(game, self + 0xCBu, 0u);
    copy_block(game, block != 0u ? block : kDefaultBlock, self + 0x24u);
    const u32 state = self + 0xB6u;
    func_088EF8B0(game, state);
    const u32 flag = word(game, self + 0x20u);
    if (flag != 0u) func_088EF814(game, state, flag);
    put8(game, self + 0xC9u, u8_at(game, self + 0xB7u));
    const u32 records = word(game, self + 0xCCu);
    const u32 record_count = word(game, records + 4u);
    const u32 record_begin = word(game, records);
    put(game, frame.at(0x10u), kRecordFunctor);
    put(game, frame.at(0x14u), 0u);
    const u64 first = func_08BB8784(game, record_begin, record_begin + record_count * 0x54u, frame.at(0x10u));
    high_word_before(game, static_cast<u32>(first >> 32));
    const u32 pairs = word(game, self + 0xCCu);
    put(game, frame.at(0x18u), static_cast<u32>(first));
    put(game, frame.at(0x20u), static_cast<u32>(first));
    put(game, frame.at(0x1Cu), static_cast<u32>(first >> 32));
    put(game, frame.at(0x24u), static_cast<u32>(first >> 32));
    const u32 pair_count = word(game, pairs + 0xCu);
    const u32 pair_begin = word(game, pairs + 8u);
    put(game, frame.at(0u), kPairFunctor);
    put(game, frame.at(4u), 0u);
    return static_cast<u32>(func_08BB8838(game, pair_begin, pair_begin + (pair_count << 3), frame.at(0u)));
}

} // namespace gt::game
