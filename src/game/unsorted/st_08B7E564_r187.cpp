// Structured rewrites of functions from 08B7E564 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7E564_r187 {

using namespace gt::game::structured;

// The sound mixer thread: while the gate at 0x08D72E50 is zero it mixes 8 channels into one of two 16-row buffers and queues it.
// a1 is the output object (its queue at +4). Returns 0.
void func_08B83234(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0u), output);
    u32 pass = 0u;
    put(rt, frame.at(4u), pass);
    while (word(rt, 0x08D72E50u) == 0u) {
        const u32 buffer = 0x08D72ED4u + pass * 0x700u;
        put(rt, frame.at(0x18u), buffer);
        u32 any_playing = 0u;
        put(rt, frame.at(8u), any_playing);
        for (u32 row_index = 0u; row_index < 16u; ++row_index) {
            put(rt, frame.at(0xCu), row_index);
            const u32 row = buffer + row_index * 0x70u;
            put(rt, frame.at(0x14u), row_index * 8u);
            u32 playing = 0u;
            put(rt, frame.at(0x10u), playing);
            for (u32 i = 0u; i < 0x70u; ++i) put8(rt, row + i, 0u);
            u32 channel_address = 0x08D73CD4u;
            put(rt, frame.at(0x1Cu), channel_address);
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const u32 channel = 0x08D73CD4u + slot * 0x40u;
                if (word(rt, channel + 0x1Cu) == 0u) continue;
                const u32 flags = word(rt, channel + 0x18u);
                ++playing;
                put(rt, frame.at(0x10u), playing);
                if ((flags & 0x400u) == 0u) {
                    const u32 source = word(rt, channel);
                    if ((flags & 0x100u) != 0u) {
                        if (source != 0u) {
                            call(rt, ctx, 0x08B83B00u, {channel, source, flags, (flags & 0x200u) != 0u ? 0x70u : 0x38u});
                        }
                    } else if (source != 0u) {
                        call(rt, ctx, 0x08B83B24u, {slot, source});
                    }
                }
                call(rt, ctx, 0x08B83B50u, {slot, row});
                channel_address += 0x40u;
                put(rt, frame.at(0x1Cu), channel_address);
            }
            any_playing |= playing;
            put(rt, frame.at(8u), any_playing);
        }
        if (any_playing == 0u) call(rt, ctx, 0x08C7AA10u, {word(rt, 0x08D740E8u), 1u, 0x20u, 0u, 0u});
        call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0x8000u, buffer});
        pass ^= 1u;
        put(rt, frame.at(4u), pass);
    }
    call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0u, 0u});
    call(rt, ctx, 0x08C7AAA8u, {0u});
    give(ctx, 0u);
}

} // namespace st_08B7E564_r187
} // namespace gt::game

GT_DECOMP(0x08B83234u, gt::game::st_08B7E564_r187::func_08B83234, gt::ReturnKind::Word);
