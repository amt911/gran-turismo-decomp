// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Copies the section's fields from `buffer` to `out` (+0xE / +0x10 with 0x7C added; +0x1A / +0x1B plus source+0x15E); when
// func_08932D40(source) / func_08932DA0(source) answer 6..10, bytes +0x18 / +0x19 also go to out+0x1E2 / +0x1E4,
// respectively out+0x1E3 / +0x1E5.
GT_FUNCTION(0x0892DC20u, func_0892DC20, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    Frame frame(game, 0x10u);
    put8(game, out + 0x22u, u8_at(game, buffer + 0x14u));
    put8(game, out + 0x2Au, u8_at(game, buffer + 0xEu) + 0x7Cu);
    put8(game, out + 0x2Bu, u8_at(game, buffer + 0x10u) + 0x7Cu);
    put16(game, out + 0x1Au, u16_at(game, buffer + 4u));
    put16(game, out + 0x20u, u16_at(game, buffer + 6u));
    put8(game, out + 0x24u, u8_at(game, buffer + 0x15u));
    put8(game, out + 0x27u, u8_at(game, buffer + 0x16u));
    put16(game, out + 0x10u, u16_at(game, buffer));
    put16(game, out + 0x1Au, u16_at(game, buffer + 4u));
    put16(game, out + 0x20u, u16_at(game, buffer + 6u));
    put16(game, out + 0x3Au, u16_at(game, buffer + 6u));
    put8(game, out + 0x27u, u8_at(game, buffer + 0x16u));
    put16(game, out + 0x10u, u16_at(game, buffer));
    put8(game, out + 2u, u8_at(game, buffer + 0x17u));
    put8(game, out + 0x38u, u8_at(game, buffer + 0x1Au) + u8_at(game, source + 0x15Eu));
    put8(game, out + 0x39u, u8_at(game, buffer + 0x1Bu) + u8_at(game, source + 0x15Eu));
    if (func_08932D40(game, source) - 6u < 5u) {
        put8(game, out + 0x1E2u, u8_at(game, buffer + 0x18u));
        put8(game, out + 0x1E4u, u8_at(game, buffer + 0x19u));
    }
    if (func_08932DA0(game, source) - 6u < 5u) {
        put8(game, out + 0x1E3u, u8_at(game, buffer + 0x18u));
        put8(game, out + 0x1E5u, u8_at(game, buffer + 0x19u));
    }
}

} // namespace gt::game
