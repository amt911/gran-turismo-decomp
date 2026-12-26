// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 bswap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24);
}

} // namespace

// 0x08890A1C: looks up a word-swapped field through the table at +0xDC of the record a0 holds; the result is that value
// plus (a2 << 4). The branches add the object's own word at +0 when the record's first table entry is zero.
GT_FUNCTION(0x08890A1Cu, func_08890A1C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 r = func_0888F548(game, self);
    const u32 first = bswap32(word(game, r + 4u));
    const u32 a2v = (first == 0u) ? bswap32(word(game, r + 0xDCu)) + word(game, self)
                                  : bswap32(word(game, r + 0xDCu));
    const u32 a3v = a2v + (a1 << 5);
    const u32 second = bswap32(word(game, r + 4u));
    const u32 v1 = (second == 0u) ? bswap32(word(game, a3v + 0x14u)) + word(game, self)
                                  : bswap32(word(game, a3v + 0x14u));
    return v1 + (a2 << 4);
}

} // namespace gt::game
