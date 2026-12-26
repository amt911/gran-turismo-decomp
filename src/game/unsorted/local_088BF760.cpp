// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Answers a request for `self`: when the flag byte of the request's owner (+4, byte 0x69E) is set and virtual slot 0x18 (self, 3) is
// non-zero the answer is 3; otherwise the point of 0x088DF13C(+8, +0xC) and the request's floats go to 088BBED4 (flag set) or 088BDC24.
GT_FUNCTION(0x088BF760u, func_088BF760, Word, (Game &game, u32 self, u32 request)) {
    Frame frame(game, 0x10u);
    const bool flagged = u8_at(game, word(game, request + 4u) + 0x69Eu) != 0u;
    if (flagged && call_virtual(game, self, 0x18u, {self, 3u}).v0 != 0u) return 3u;
    const u32 point = func_088DF13C(game, word(game, request + 8u), word(game, request + 0xCu));
    const u32 first = flagged ? 0u : word(game, request);
    const u32 owner = word(game, request + 4u);
    const float x = float_at(game, point);
    const float limit = flagged ? 0.0f : float_at(game, first + 8u);
    const float z = float_at(game, owner + 0x14u);
    const float y = float_at(game, owner + 0x10u);
    frame.close();
    if (flagged) return func_088BBED4(game, self, 0u, x, y, z);
    return func_088BDC24(game, self, 0u, x, y, z, limit);
}

// Blends the four floats of `first` and `second` with the per-element factors and one strength, through 089C1FDC on each pair;
// nothing is done when the two vectors are already equal.
GT_FUNCTION(0x089C2024u, func_089C2024, Void, (Game &game, u32 first, u32 second, u32 factors, float strength)) {
    Frame frame(game, 0x20u);
    if (float_at(game, first) == float_at(game, second) && float_at(game, first + 4u) == float_at(game, second + 4u)
        && float_at(game, first + 8u) == float_at(game, second + 8u) && float_at(game, first + 0xCu) == float_at(game, second + 0xCu)) {
        return;
    }
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        func_089C1FDC(game, first + offset, second + offset, float_at(game, factors + offset), strength);
    }
    const float factor = float_at(game, factors + 0xCu);
    frame.close();
    func_089C1FDC(game, first + 0xCu, second + 0xCu, factor, strength);
}

// sceSasSetEffectType(core, type) behind the guard of the sound library: nothing is called without its state, or when the
// state is 1 and 0x08C7B0D8 answers 1.
GT_FUNCTION(0x08B84564u, func_08B84564, Void, (Game &game, u32 type)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, 0x08D740F8u);
    if (state == 0u) return;
    if (state == 1u && call_address(game, 0x08C7B0D8u, {0x08D74100u, 1u}).v0 == 1u) return;
    call_address(game, 0x08C7B040u, {0x08D74100u, type});
}

} // namespace gt::game
