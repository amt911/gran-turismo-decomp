// Structured rewrites of functions from 08C74D38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// String fill-and-copy: runs 0x08C74B68(destination, offset, length, count), then copies `count` bytes from source to
// word(destination)+offset (a single byte when count is 1); returns destination.
GT_FUNCTION(0x08C74D38u, func_08C74D38, Word, (Game &game, u32 self, u32 offset, u32 length, u32 source, u32 count)) {
    Frame frame(game, 0x20u);
    func_08C74B68(game, self, offset, length, count);
    if (count == 0u) {
        return self;
    }
    const u32 destination = word(game, self) + offset;
    if (count == 1u) {
        put8(game, destination, u8_at(game, source));
        return self;
    }
    gt_libc_memcpy(game, destination, source, count);
    return self;
}

// String member (a0 = string, a1 = value, a2 = a signed byte): tail-calls 0x08C74FAC(a0, 0, length, value, (s32)(s8)a2).
GT_FUNCTION(0x08C75158u, func_08C75158, Word, (Game &game, u32 string, u32 value, u32 a2)) {
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(a2)));
    const u32 length = word(game, word(game, string) - 0xCu);
    return func_08C74FAC(game, string, 0u, length, value, filler);
}

// String member (a0 = string, a1 = end position, a2 = value, a3 = a signed byte): tail-calls 0x08C74FAC(a0, a1 - data, 0,
// value, (s32)(s8)a3) with the string data.
GT_FUNCTION(0x08C751B0u, func_08C751B0, Word, (Game &game, u32 string, u32 end, u32 value, u32 a3)) {
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(a3)));
    const u32 data = word(game, string);
    return func_08C74FAC(game, string, end - data, 0u, value, filler);
}

// String member (a0 = string): if the signed word before the data is non-negative, calls 0x08C75524(string); returns word(string).
GT_FUNCTION(0x08C75648u, func_08C75648, Word, (Game &game, u32 self)) {
    const u32 data = word(game, self);
    Frame frame(game, 0x10u);
    if (s32_at(game, data - 4u) >= 0) {
        func_08C75524(game, self);
        return word(game, self);
    }
    return data;
}

// String assign (a0 = string, a1 = source): length = strlen(source), then tail-calls 0x08C75AF8(a0, source, length).
GT_FUNCTION(0x08C75C14u, func_08C75C14, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 length = gt_libc_strlen(game, source);
    frame.close();
    return func_08C75AF8(game, self, source, length);
}

// String append (a0 = string, a1 = source): length = strlen(source), then tail-calls 0x08C75AF8(a0, source, length).
GT_FUNCTION(0x08C75C54u, func_08C75C54, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 length = gt_libc_strlen(game, source);
    frame.close();
    return func_08C75AF8(game, self, source, length);
}

} // namespace gt::game
