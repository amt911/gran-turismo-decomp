// Structured rewrites of functions from 0889CA80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889CA80_r3220 {

using namespace gt::game::structured;

namespace {

// Writes a {object, control} pair of the shared pointer `out` at frame + at, retains the control block, and returns the
// object address. Shared by the sub-task registrations of 0x0889CA80.
static u32 hold_pointer_r3220(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 out, u32 at) {
    const u32 object = word(rt, out);
    const u32 control = word(rt, out + 4u);
    put(rt, frame.at(at), object);
    put(rt, frame.at(at + 4u), control);
    retain_block(rt, ctx, control);
    return object;
}

} // namespace

// Builder (out = {object, control block}, host with virtuals +0xFC and +0x104, block_a / block_b copied into the object,
// flag byte, user word): allocates the 0xBA0-byte object, links its shared pointer and registers its sub-tasks by name.
void func_0889CA80(Runtime &rt, AllegrexContext &ctx) {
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
    if (control == 0u) {
        if (object != 0u) {
            const u32 field_68 = word(rt, object + 0x68u);
            if (field_68 != 0u) {
                const u32 field_20 = word(rt, object + 0x20u);
                if (field_20 != 0u) {
                    const u32 inner = word(rt, field_20 + 8u);
                    if (inner != 0u && word(rt, inner + 0x48u) == word(rt, field_68 + 0x48u))
                        put(rt, field_68 + 0x48u, 0u);
                }
            }
            const u32 vtable = 0x08CC1730u;
            for (const u32 offset : {0xB74u, 0xB68u, 0xB58u, 0xB4Cu, 0xB40u, 0xB30u, 0xB20u}) {
                put(rt, object + offset, vtable);
                call(rt, ctx, 0x08AF20E8u, {object + offset});
            }
            put(rt, object + 0xB14u, 0x08CC22B0u);
            call(rt, ctx, 0x08AF86DCu, {object + 0xB14u});
            put(rt, object + 0xB0Cu, 0x08CC2288u);
            call(rt, ctx, 0x08AF86DCu, {object + 0xB0Cu});
            call(rt, ctx, 0x08BAC238u, {word(rt, object + 0x8E0u), word(rt, object + 0x8E4u), frame.at(0u)});
            const u32 owner = word(rt, object + 0x8E0u);
            if (owner != 0u) call(rt, ctx, 0x08B35254u, {owner});
            call(rt, ctx, 0x08909D98u, {object + 0x60u});
            release_block(rt, ctx, word(rt, object + 0x5Cu));
            call(rt, ctx, 0x08909D98u, {object + 0x48u});
            call(rt, ctx, 0x08909D98u, {object + 0x38u});
            call(rt, ctx, 0x08909D98u, {object + 0x28u});
            const u32 block_24 = word(rt, object + 0x24u);
            release_block(rt, ctx, block_24);
            const u32 block_1c = word(rt, object + 0x1Cu);
            release_block(rt, ctx, block_1c);
            const u32 block_14 = word(rt, object + 0x14u);
            release_block(rt, ctx, block_14);
            const u32 block_0c = word(rt, object + 0x0Cu);
            release_block(rt, ctx, block_0c);
            const u32 block_04 = word(rt, object + 4u);
            release_block(rt, ctx, block_04);
            call(rt, ctx, 0x08B64654u, {object});
        }
    }
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});

    const u32 name_owner = call_virtual(rt, ctx, host, 0x104u, {host});

    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u});
    u32 part = hold_pointer_r3220(rt, ctx, frame, out, 0x1Cu);
    call(rt, ctx, 0x0890A188u, {part + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu)});
    release_block(rt, ctx, word(rt, frame.at(0x20u)));

    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u});
    part = hold_pointer_r3220(rt, ctx, frame, out, 0x14u);
    call(rt, ctx, 0x0890A78Cu, {part + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u)});
    release_block(rt, ctx, word(rt, frame.at(0x18u)));

    call(rt, ctx, 0x088A0DD4u, {0xAu, 0u, name_owner, buffer, 0x20u});
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08BAC9ECu, {word(rt, out) + 0x58u, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u,
                                 frame.at(0xCu)});
    release_block(rt, ctx, word(rt, frame.at(0x10u)));

    if (call_virtual(rt, ctx, host, 0xFCu, {host}) == 0u) return;
    call(rt, ctx, 0x088A0DD4u, {3u, 0u, name_owner, buffer, 0x20u});
    part = hold_pointer_r3220(rt, ctx, frame, out, 4u);
    call(rt, ctx, 0x0890A78Cu, {part + 0x60u, block_b, buffer, 0u, user, frame.at(4u)});
    release_block(rt, ctx, word(rt, frame.at(8u)));
}

} // namespace st_0889CA80_r3220
} // namespace gt::game

GT_DECOMP(0x0889CA80u, gt::game::st_0889CA80_r3220::func_0889CA80, gt::ReturnKind::Word);
