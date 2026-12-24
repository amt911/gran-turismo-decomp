// Structured rewrites of functions from 0889C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889C2C0 {

using namespace gt::game::structured;

// Builds a 0xBA0-byte object into the shared pointer at out, from host, block_a, block_b, a flag byte and user, then
// creates its named sub-objects (kinds 4/5, 6/7, 10 and, if host's virtual +0xFC says so, 3).
// When the control block cannot be allocated, the new object is destroyed first.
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
    put(rt, out, object);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC23B8u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    if (control == 0u && object != 0u) {
        const u32 entry = word(rt, object + 0x68u);
        if (entry != 0u) {
            const u32 owner = word(rt, object + 0x20u);
            if (owner != 0u) {
                const u32 other = word(rt, owner + 8u);
                if (other != 0u && word(rt, entry + 0x48u) == word(rt, other + 0x48u)) put(rt, entry + 0x48u, 0u);
            }
        }
        for (const u32 offset : {0xB74u, 0xB68u, 0xB58u, 0xB4Cu, 0xB40u, 0xB30u, 0xB20u}) {
            put(rt, object + offset, 0x08CC1730u);
            call(rt, ctx, 0x08AF20E8u, {object + offset});
        }
        put(rt, object + 0xB14u, 0x08CC22B0u);
        call(rt, ctx, 0x08AF86DCu, {object + 0xB14u});
        put(rt, object + 0xB0Cu, 0x08CC2288u);
        call(rt, ctx, 0x08AF86DCu, {object + 0xB0Cu});
        call(rt, ctx, 0x08BAC238u, {word(rt, object + 0x8E0u), word(rt, object + 0x8E4u), frame.at(0u)});
        const u32 memory = word(rt, object + 0x8E0u);
        if (memory != 0u) call(rt, ctx, guest::free, {memory});
        call(rt, ctx, 0x08909D98u, {object + 0x60u});
        release_block(rt, ctx, word(rt, object + 0x5Cu));
        for (u32 entry_offset = 0x48u; entry_offset >= 0x38u; entry_offset -= 0x10u) {
            call(rt, ctx, 0x08909D98u, {object + entry_offset});
        }
        call(rt, ctx, 0x08909D98u, {object + 0x28u});
        for (const u32 offset : {0x24u, 0x1Cu, 0x14u, 0xCu, 4u}) release_block(rt, ctx, word(rt, object + offset));
        call(rt, ctx, 0x08B64654u, {object});
    }
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});

    const u32 name_owner = call_virtual(rt, ctx, host, 0x104u, {host});
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u});
    u32 made = word(rt, out);
    u32 block = word(rt, out + 4u);
    put(rt, frame.at(0x1Cu), made);
    put(rt, frame.at(0x20u), block);
    retain_block(rt, ctx, block);
    call(rt, ctx, 0x0890A188u, {made + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu)});
    release_block(rt, ctx, word(rt, frame.at(0x20u)));

    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u});
    made = word(rt, out);
    block = word(rt, out + 4u);
    put(rt, frame.at(0x14u), made);
    put(rt, frame.at(0x18u), block);
    retain_block(rt, ctx, block);
    call(rt, ctx, 0x0890A78Cu, {made + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u)});
    release_block(rt, ctx, word(rt, frame.at(0x18u)));

    call(rt, ctx, 0x088A0DD4u, {0xAu, 0u, name_owner, buffer, 0x20u});
    const u32 target = word(rt, out) + 0x58u;
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08BAC9ECu, {target, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u, frame.at(0xCu)});
    release_block(rt, ctx, word(rt, frame.at(0x10u)));

    if (call_virtual(rt, ctx, host, 0xFCu, {host}) == 0u) return;
    call(rt, ctx, 0x088A0DD4u, {3u, 0u, name_owner, buffer, 0x20u});
    made = word(rt, out);
    block = word(rt, out + 4u);
    put(rt, frame.at(8u), block);
    put(rt, frame.at(4u), made);
    retain_block(rt, ctx, block);
    call(rt, ctx, 0x0890A78Cu, {made + 0x60u, block_b, buffer, 0u, user, frame.at(4u)});
    release_block(rt, ctx, word(rt, frame.at(8u)));
}

} // namespace st_0889C2C0
} // namespace gt::game

GT_DECOMP(0x0889C2C0u, gt::game::st_0889C2C0::func_0889C2C0, gt::ReturnKind::Word);
