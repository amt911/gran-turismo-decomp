// Functions that share the helpers of this file.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"

#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

void append(Runtime &rt, u32 first, u32 second = 0u, bool two = false) {
    const u32 list = word(rt, hot::kGuListPointer);
    put(rt, list, first);
    if (two) put(rt, list + 4u, second);
    put(rt, hot::kGuListPointer, list + (two ? 8u : 4u));
}

} // namespace

// func_08B555F8(x): state +0x2D8 = x; appends 0x10000000 | (x >> 24) << 16 and 0x01000000 | x & 0xFFFFFF.
GT_FUNCTION(0x08B555F8u, func_08B555F8, Void, (Game &game, u32 x)) {
    put(game, hot::kGuState + 728u, x);
    append(game, render::base_of(x), render::command(Command::Vertices, x), true);
}

GT_FUNCTION(0x08B557E0u, func_08B557E0, Void, (Game &game, float f0, float f1)) {
    append(game, render::command(Command::TextureOffsetU, f0), render::command(Command::TextureOffsetV, f1), true);
}

// func_08B55820(x, y) / func_08B557E0(x, y): append two words, the top bytes 0x48 / 0x49 and 0x4A / 0x4B, each with the float's bits >> 8.
GT_FUNCTION(0x08B55820u, func_08B55820, Void, (Game &game, float f0, float f1)) {
    append(game, render::command(Command::TextureScaleU, f0), render::command(Command::TextureScaleV, f1), true);
}

// func_08B558F8(a, b, c): appends (a + 184) << 24 | c << 8 | b.
GT_FUNCTION(0x08B558F8u, func_08B558F8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    append(game, render::command(Command::TextureSize0 + a0, ((a2 & 0xFFu) << 8) | (a1 & 0xFFu)));
}

// func_08B57750(kind, bit): appends 0x5E000000 | bit & 1 only when kind is 3 (v0 = 3 otherwise, else the old list pointer).
GT_FUNCTION(0x08B57750u, func_08B57750, Void, (Game &game, u32 a0, u32 a1)) {
    if (a0 != 3u) return;
    append(game, render::command(Command::SeparateSpecular, a1 & 1u));
}

// func_08B58388(a, b, c): appends 0xDD000000 | f(c) << 16 | f(b) << 8 | f(a), f(x) = x ? (x >> 4) & 7 : 1.
GT_FUNCTION(0x08B58388u, func_08B58388, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const auto field = [](u32 x) { return x == 0u ? 1u : (x >> 4) & 7u; };
    append(game, render::command(Command::StencilAction, (field(a2) << 16) | (field(a1) << 8) | field(a0)));
}

// func_08B583D0(a, b, c): appends 0xDC000000 | c << 16 | b << 8 | a & 7.
GT_FUNCTION(0x08B583D0u, func_08B583D0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
      // the command stays in v0
    append(game, render::command(Command::StencilTest, ((a2 & 0xFFu) << 16) | ((a1 & 0xFFu) << 8) | (a0 & 7u)));
}

} // namespace gt::game
