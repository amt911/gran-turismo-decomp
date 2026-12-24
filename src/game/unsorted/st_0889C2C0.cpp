// Structured rewrites of functions from 0889C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889C2C0 {

using namespace gt::game::structured;

// Creates an object (0xBA0 bytes, configured with block_a, block_b, tables and shared pointers) into *out; host->vtable[0x104]
// gives a name owner, 088A0DD4 formats names into the 0x20-byte buffer, and by flag the host's 0xFC / 0x104 slots add the sub-objects to host.
void func_0889C2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 host = argument(ctx, 1);
    const u32 block_a = argument(ctx, 2);
    const u32 block_b = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 user = argument(ctx, 5);
    GuestFrame frame(ctx, 0x80u);
    const u32 buffer = frame.at(0x24u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xBA0u});
    call(rt, ctx, 0x08BACF7Cu, {object, block_a, block_b});
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, out, object);
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC23B8u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    const u32 name_owner = call_virtual(rt, ctx, host, 0x104u, {host});
    put(rt, frame.at(0x1Cu), word(rt, out));
    put(rt, frame.at(0x20u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A188u, {word(rt, out) + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu)});
    release_block(rt, ctx, word(rt, frame.at(0x20u)));
    put(rt, frame.at(0x14u), word(rt, out));
    put(rt, frame.at(0x18u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u)});
    release_block(rt, ctx, word(rt, frame.at(0x18u)));
    call(rt, ctx, 0x088A0DD4u, {0xAu, 0u, name_owner, buffer, 0x20u});
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08BAC9ECu, {word(rt, out) + 0x58u, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u, frame.at(0xCu)});
    release_block(rt, ctx, word(rt, frame.at(0x10u)));
    if (call_virtual(rt, ctx, host, 0xFCu, {host}) == 0u) return;
    put(rt, frame.at(4u), word(rt, out));
    put(rt, frame.at(8u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {3u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x60u, block_b, buffer, 0u, user, frame.at(4u)});
    release_block(rt, ctx, word(rt, frame.at(8u)));
}

} // namespace st_0889C2C0
} // namespace gt::game

GT_DECOMP(0x0889C2C0u, gt::game::st_0889C2C0::func_0889C2C0, gt::ReturnKind::Word);
