// Structured rewrites of functions from 088D57A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (holder, source): copies 0x60 bytes from source to *holder, re-reads *holder and copies 0x20 bytes from source + 0x60 and the
// two bytes at source + 0x80; 0x088EF51C(*holder + 0x82) runs and 0x088D4800() answers the length; v0 = source + length.
GT_FUNCTION(0x088D57A0u, func_088D57A0, Void, (Game &game, u32 holder, u32 source)) {
    Frame frame(game, 0x10u);
    u32 destination = word(game, holder);
    // The source may sit at any address; blocks of four words are read whole before they are written.
    for (u32 offset = 0u; offset < 0x60u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(game, source + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(game, destination + offset + i * 4u, block[i]);
    }
    destination = word(game, holder);
    // Here the destination may be unaligned too.
    const bool aligned = ((source + 0x60u) | (destination + 0x60u)) % 4u == 0u;
    for (u32 offset = 0x60u; offset < 0x80u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(game, source + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            if (aligned) put(game, destination + offset + i * 4u, block[i]);
            else put_unaligned(game, destination + offset + i * 4u, block[i]);
        }
    }
    put8(game, destination + 0x80u, u8_at(game, source + 0x80u));
    put8(game, destination + 0x81u, u8_at(game, source + 0x81u));
    func_088EF51C(game, word(game, holder) + 0x82u);
    func_088D4800(game);
}

} // namespace gt::game
