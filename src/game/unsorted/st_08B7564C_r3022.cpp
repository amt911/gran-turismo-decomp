// Structured rewrites of functions from 08B7564C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7564C_r3022 {

using namespace gt::game::structured;

namespace {

// The s-registers set for the callees and the frame; restore() puts both back. The end of the scope does not.
union KeptFrame_r3022 {
    struct State {
        VisibleRegisters registers;
        GuestFrame frame;
        State(AllegrexContext &ctx, u32 size) : registers(ctx), frame(ctx, size) {}
    } state;
    KeptFrame_r3022(AllegrexContext &ctx, u32 size) : state(ctx, size) {}
    ~KeptFrame_r3022() {}
    void restore() { state.~State(); }
};

} // namespace

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8 (7 is returned as is); else 0x08B77B04(target),
// then 0x08B75710, which runs with this frame and these registers still live (neither is put back on that path).
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    KeptFrame_r3022 kept(ctx, 0x9F0u);
    VisibleRegisters &registers = kept.state.registers;
    GuestFrame &frame = kept.state.frame;
    const Saved callers(rt, ctx, frame,
                        {{16u, 0x9D0u}, {17u, 0x9D4u}, {18u, 0x9D8u}, {19u, 0x9DCu}, {20u, 0x9E0u}, {31u, 0x9E4u}});
    registers.set(4u, 7u);
    registers.set(3u, 8u);
    registers.set(2u, source);
    registers.set(1u, target);
    u32 mode;
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        mode = word(rt, target + 0x4D0u) != word(rt, source + 0x10u) ? 0u : 4u;
        registers.set(0u, mode);
        if (failed != 0u) {
            give(ctx, 2u);
            kept.restore();
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer == 7u) {
                kept.restore();
                return;
            }
            give(ctx, 2u);
            if (answer != 8u) {
                kept.restore();
                return;
            }
        }
        if (mode != 0u) break;
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
    call(rt, ctx, 0x08B77B04u, {target});
    {
        // ra as the original's last `jal` left it (the callee's own address), loaded through a slot below the frame.
        GuestFrame scratch(ctx, 0x10u);
        const SavedAndReloaded return_address(rt, ctx, scratch, {{31u, 0u}});
        put(rt, scratch.at(0u), 0x08B75710u);
    }
    tail_call(ctx, 0x08B75710u, {});
}

} // namespace st_08B7564C_r3022
} // namespace gt::game

GT_DECOMP(0x08B7564Cu, gt::game::st_08B7564C_r3022::func_08B7564C, gt::ReturnKind::Word);
