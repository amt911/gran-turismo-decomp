// Structured rewrites of functions from 088D57A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D57A0_r277 {

using namespace gt::game::structured;

// (holder, source): copies 0x60 bytes from source to *holder, re-reads *holder and copies 0x20 bytes from source + 0x60 and the
// two bytes at source + 0x80; 0x088EF51C(*holder + 0x82) runs and 0x088D4800() answers the length; v0 = source + length.
void func_088D57A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 destination = word(rt, holder);
    // The source may sit at any address; blocks of four words are read whole before they are written.
    for (u32 offset = 0u; offset < 0x60u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(rt, source + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(rt, destination + offset + i * 4u, block[i]);
    }
    destination = word(rt, holder);
    // Here the destination may be unaligned too.
    const bool aligned = ((source + 0x60u) | (destination + 0x60u)) % 4u == 0u;
    for (u32 offset = 0x60u; offset < 0x80u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(rt, source + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            if (aligned) put(rt, destination + offset + i * 4u, block[i]);
            else put_unaligned(rt, destination + offset + i * 4u, block[i]);
        }
    }
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    call(rt, ctx, 0x088EF51Cu, {word(rt, holder) + 0x82u});
    const u32 length = call(rt, ctx, 0x088D4800u);
    give(ctx, source + length);
}

} // namespace st_088D57A0_r277
} // namespace gt::game

GT_DECOMP(0x088D57A0u, gt::game::st_088D57A0_r277::func_088D57A0, gt::ReturnKind::Word);
