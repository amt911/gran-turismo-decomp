// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_block(Game &game, u32 source, u32 target) {
    const u32 end = source + 0x90u;
    if (((source | target) & 3u) == 0u) {
        do {
            u32 words[4];
            for (u32 index = 0u; index < 4u; ++index) words[index] = word(game, source + index * 4u);
            for (u32 index = 0u; index < 4u; ++index) put(game, target + index * 4u, words[index]);
            source += 0x10u;
            target += 0x10u;
        } while (source != end);
    } else {
        do {
            u32 halves[4];
            for (u32 index = 0u; index < 4u; ++index) halves[index] = u16_at(game, source + index * 2u);
            for (u32 index = 0u; index < 4u; ++index) put16(game, target + index * 2u, halves[index]);
            source += 8u;
            target += 8u;
        } while (source != end);
    }
    put16(game, target, u16_at(game, source));
}

} // namespace

GT_FUNCTION(0x088EFA1Cu, Class_08CC3A50_initialize_from_block, Word, (Game &game, Ptr<Object_088DB5CC_1> self, u32, u32 block)) {
    constexpr u32 kDefaultBlock = &g_default_block_table;
    constexpr u32 kRecordFunctor = 0x088F12E0u;
    constexpr u32 kPairFunctor = 0x088F0F08u;
    GT_FRAME(0x40u);
    self->fC8 = 8u;
    self->fC9 = 0u;
    self->fCA = 0u;
    put8(game, self + 0xCBu, 0u);
    copy_block(game, block != 0u ? block : kDefaultBlock, self + 0x24u);
    const Ptr<Object_088EF814> state = address_of(self->state);
    func_088EF8B0(game, address_of(state->f0));
    const Ptr<Object_088EF814_1> flag = self->f20;
    if (flag != 0u) func_088EF814(game, state, flag);
    self->fC9 = self->state.f1;
    const Ptr<Object_088EFA1C_pairs> records = word(game, self + 0xCCu);
    const u32 record_count = records->count;
    const Ptr<Object_088F1268> record_begin = records->records;
    put(game, frame.at(0x10u), kRecordFunctor);
    put(game, frame.at(0x14u), 0u);
    const u64 first = call_record_member_function(game, record_begin, record_begin + record_count * 0x54u, frame.at(0x10u));
    high_word_before(game, static_cast<u32>(first >> 32));
    const Ptr<Object_088EFA1C_pairs> pairs = word(game, self + 0xCCu);
    put(game, frame.at(0x18u), static_cast<u32>(first));
    put(game, frame.at(0x20u), static_cast<u32>(first));
    put(game, frame.at(0x1Cu), static_cast<u32>(first >> 32));
    put(game, frame.at(0x24u), static_cast<u32>(first >> 32));
    const u32 pair_count = pairs->pair_count;
    const Ptr<Object_088F0EF4> pair_begin = pairs->pairs;
    put(game, frame.at(0u), kPairFunctor);
    put(game, frame.at(4u), 0u);
    return static_cast<u32>(call_pair_member_function(game, pair_begin, pair_begin + (pair_count << 3), frame.at(0u)));
}

} // namespace gt::game
