// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Applies the constant-mode setup selected by the global mode word at 0x08C96698 to `input`, returning the base result or the
// value from func_08B71EC8.
float apply_constant_mode(Game &game, float input) {
    Frame frame(game, 0x50u);
    const float base = func_08B6B238(game, input);
    const u32 mode = word(game, 0x08C96698u);
    if (mode == 0xFFFFFFFFu) return base;
    if (func_08B6ECB0(game, input) != 0u || !(input <= 0.0f)) return base;
    put(game, frame.at(4u), 0x08CB5E6Cu);
    put(game, frame.at(0x20u), 0u);
    const u64 value = func_08B70F28(game, input);
    const u32 low = static_cast<u32>(value);
    const u32 high = static_cast<u32>(value >> 32);
    put(game, frame.at(8u), low);
    put(game, frame.at(0xCu), high);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    if (mode == 0u) {
        put(game, frame.at(0x18u), word(game, 0x08CB6610u));
        put(game, frame.at(0x1Cu), word(game, 0x08CB6614u));
    } else {
        put(game, frame.at(0x18u), word(game, 0x08C96690u));
        put(game, frame.at(0x1Cu), word(game, 0x08C96694u) ^ 0x80000000u);
    }
    u32 code = 0u;
    if (input != 0.0f) {
        put(game, frame.at(0u), 1u);
        if (mode == 2u) code = 0x21u;
    } else {
        put(game, frame.at(0u), 2u);
        if (mode == 2u) code = 0x22u;
    }
    if (code == 0u && func_08B6E524(game) == 0u) code = 0x21u;
    if (code != 0u) put(game, func_08B77D40(game), code);
    if (word(game, frame.at(0x20u)) != 0u) {
        const u32 sink = func_08B77D40(game);
        put(game, sink, word(game, frame.at(0x20u)));
    }
    return func_08B71EC8(game, word(game, frame.at(0x18u)), word(game, frame.at(0x1Cu)));
}

} // namespace

// Sets the constant mode for the float `input` via apply_constant_mode and returns the resulting float.
GT_FUNCTION(0x08B6759Cu, func_08B6759C, Float, (Game &game, float input)) {
    return apply_constant_mode(game, input);
}

} // namespace gt::game
