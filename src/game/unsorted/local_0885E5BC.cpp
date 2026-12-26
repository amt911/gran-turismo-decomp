// Functions that share the helpers of this file.
#include "gt/functions/0885.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// Leaf table lookup: record = word(a0) + a1 * 80 + 0x4120 (v1). When its byte +0x18 is zero, the result is +0x2C of the record at
// word(word(a0 + 0x3F50)) + sext(half +0x1E) * 392 (or its +0x1C when that is -1), and v1 is that record; otherwise the result is -1.
GT_FUNCTION(0x0885E5BCu, func_0885E5BC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0);
    const u32 entry = table + a1 * 80u + 0x4120u;
    u32 result = 0xFFFFFFFFu;
    if (u8_at(game, entry + 0x18u) == 0u) {
        const u32 index = sext(u16_at(game, entry + 0x1Eu), 16u);
        const u32 records = word(game, table + 0x3F50u);
        const u32 record = word(game, records) + index * 392u;
        result = word(game, record + 0x2Cu);
        if (result == 0xFFFFFFFFu) result = word(game, record + 0x1Cu);
    }
    return result;
}

GT_FUNCTION(0x088FFFF8u, func_088FFFF8, Void, (Game &game, u32 object, u32 record)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    Frame frame(game, 0x20u);
    put(game, frame.at(4u), word(game, record + 4u));
    func_08BD2A80(game, object, frame.at(4u));
    put(game, frame.at(0u), word(game, record + 8u));
    func_08BD2A58(game, object + 0x10u, frame.at(0u));
    answer = sext(u16_at(game, record), 16u);
    put16(game, object + 0x1Cu, answer);
    kept_v1 = u16_at(game, record + 2u);
    put16(game, object + 0x1Eu, kept_v1);
}

} // namespace gt::game
