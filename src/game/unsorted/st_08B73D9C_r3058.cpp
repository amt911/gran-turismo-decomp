// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C_r3058 {

using namespace gt::game::structured;

// (scene, holder): copies through memcpy each pair of differing non-zero words of holder and scene, sizes from the byte table
// at 0x08D72BB4. An empty holder+0x74 is first pointed at a stack copy of holder+0x4CC. Gives 0 if scene+0x74 is set, else
// *holder->+0x74 - scene->+0x4CC + holder->+0x4E4.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    // The abort paths run on into 0x08B73ED0 with the frame open and the s-registers never restored, so only the returns below destroy these.
    alignas(VisibleRegisters) unsigned char storage[sizeof(VisibleRegisters)];
    VisibleRegisters &registers = *new (storage) VisibleRegisters(ctx);
    alignas(GuestFrame) unsigned char frame_storage[sizeof(GuestFrame)];
    GuestFrame &frame = *new (frame_storage) GuestFrame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame,
                        {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}});
    const SavedAndReloaded return_address(rt, ctx, frame, {{31u, 0x2Cu}});
    registers.set(6, 0x08D70000u);
    registers.set(5, scene);
    registers.set(4, holder);
    if (word(rt, holder + 0x74u) == 0u) {
        if (u8_at(rt, sizes + 0x1Du) != 4u) {
            give(ctx, 4u);
            call(rt, ctx, 0x08B77B04u, {word(rt, holder + 0x4CCu)});
            call(rt, ctx, 0x08B73ED0u);
            put(rt, frame.at(0x2Cu), 0x08B73ED0u);  // ra stays as the call to 0x08B77B04 set it
            return;
        }
        put(rt, frame.at(0u), word(rt, holder + 0x4CCu));
        put(rt, holder + 0x74u, frame.at(0u));
    }
    registers.set(3, sizes_end);
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size, target += 4u, source += 4u) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) {
            registers.set(0, source);
            registers.set(1, target);
            registers.set(2, size);
            call(rt, ctx, guest::memcpy, {to, from, u8_at(rt, size)});
        }
    }
    registers.set(0, source);
    registers.set(1, target);
    registers.set(2, sizes_end);
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        frame.~GuestFrame();
        registers.~VisibleRegisters();
        return;
    }
    if (u8_at(rt, sizes + 0x1Du) != 4u) {
        give(ctx, 4u);
        call(rt, ctx, 0x08B77B04u, {word(rt, holder + 0x74u)});
        call(rt, ctx, 0x08B73ED0u);
        put(rt, frame.at(0x2Cu), 0x08B73ED0u);
        return;
    }
    give(ctx, word(rt, word(rt, holder + 0x74u)) - word(rt, scene + 0x4CCu) + word(rt, holder + 0x4E4u));
    frame.~GuestFrame();
    registers.~VisibleRegisters();
}

} // namespace st_08B73D9C_r3058
} // namespace gt::game

GT_DECOMP(0x08B73D9Cu, gt::game::st_08B73D9C_r3058::func_08B73D9C, gt::ReturnKind::Word);
