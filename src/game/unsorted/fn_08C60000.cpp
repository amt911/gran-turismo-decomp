// Functions from 08C60000 on, in address order.
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Batch 155 rows (tools.family_rows).
GT_FUNCTION(0x08C61238u, func_08C61238, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x8u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61274u, func_08C61274, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x14u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C612B0u, func_08C612B0, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x1Cu), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C612ECu, func_08C612EC, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x24u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61328u, func_08C61328, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x8u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61364u, func_08C61364, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x14u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C613A0u, func_08C613A0, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x1Cu), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C613DCu, func_08C613DC, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x24u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61418u, func_08C61418, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x8u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61454u, func_08C61454, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x14u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61490u, func_08C61490, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x1Cu), frame.at(0u));
    return self;
}

// Sets the vtable at +0 to 0x08D77498 + 0xC; returns a0.
GT_FUNCTION(0x08C614CCu, func_08C614CC, Word, (Game &game, u32 self)) {
    put(game, self + 0x0u, 0x08D774A4u);
    return self;
}

} // namespace gt::game
