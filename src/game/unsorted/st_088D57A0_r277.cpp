// Structured rewrites of functions from 088D57A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (holder, source): copies 0x60 bytes from source to *holder, re-reads *holder and copies 0x20 bytes from source + 0x60 and the
// two bytes at source + 0x80; 0x088EF51C(*holder + 0x82) runs and 0x088D4800() answers the length; v0 = source + length.
GT_FUNCTION(0x088D57A0u, read_front_part_from_buffer, Void, (Game &game, Ptr<Object_08861CB0_1> holder, Ptr<Object_088D57A0_1> source)) {
    GT_FRAME(0x10u);
    Ptr<Object_088D57A0_destination> destination = pointer_cast<Object_088D57A0_destination>(holder->inner);
    // The source may sit at any address; blocks of four words are read whole before they are written.
    for (u32 offset = 0u; offset < 0x60u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(game, source + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(game, destination + offset + i * 4u, block[i]);
    }
    destination = pointer_cast<Object_088D57A0_destination>(holder->inner);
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
    destination->f80 = source->f80;
    destination->f81 = source->f81;
    func_088EF51C(game, address_of(holder->inner->f82));
    func_088D4800(game);
}

} // namespace gt::game
