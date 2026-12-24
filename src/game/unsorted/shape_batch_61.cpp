// shape_batch_61: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_61 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace


// ---- 0x08B17104 ---- Calls 0x08B7B34C on the member at +0x2C; it does not return.
void func_08B17104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    gt::throw_call(frame, ctx, 0x08B7B34Cu, 0x08B17118u, {self + 0x2Cu, 1u});  // longjmp: never back, so no host frame of this call is left
}

// ---- 0x08B6459C ---- Runs 0x08B64564 on the global at 0x08CE0E54; it does not return.
void func_08B6459C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08B64564u, {word(rt, 0x08CE0E54u)});
}

// ---- 0x08B645B4 ---- Calls the handler in a0, then 0x08B6459C.
void func_08B645B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 handler = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, handler);
    (void)call(rt, ctx, 0x08B6459Cu);
}

// ---- 0x08B645CC ---- Runs 0x08B645B4 with the handler held at 0x08CE0E08.
void func_08B645CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08B645B4u, {word(rt, 0x08CE0E08u)});
}

// ---- 0x08B77B04 ---- Calls 0x08B35530(6), then 0x08B77654(1), which does not return.
void func_08B77B04(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08B35530u, {6u});
    (void)call(rt, ctx, 0x08B77654u, {1u});
}

// ---- 0x08B52A48 ---- Calls itself without any exit condition.
void func_08B52A48(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08B52A48u);
}

// ---- 0x08AD093C ---- Final shutdown: tears things down, then keeps calling 0x08C7A8B8 for ever.
void func_08AD093C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08B2E0B0u);
    const u32 handle = call(rt, ctx, 0x08B35214u);
    (void)call(rt, ctx, 0x08B344E0u, {handle});
    for (;;) (void)call(rt, ctx, 0x08C7A8B8u);
}

// ---- 0x08B77D5C ---- exit(): runs the registered exit handlers, newest first, then calls 0x08B77654 with the status.
// ---- 0x08804220 ---- The main thread: splits the argument block, sets up the C library's per-thread data and the
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    for (u32 block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        const s32 count = static_cast<s32>(word(rt, block + 4u));
        s32 index = count - 1;
        if (index < 0) continue;
        const u32 arguments = block + 0x88u;
        u32 slot = block + 8u + static_cast<u32>(index) * 4u;
        u32 argument = arguments + static_cast<u32>(index) * 4u;
        s32 bit = static_cast<s32>(1u << (static_cast<u32>(index) & 31u));
        ctx.gpr[4] = static_cast<u32>(index);  // a0 as the first handler without an argument sees it
        for (s32 done = 0; done != count;) {
            if ((word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u) {
                const u32 handler = word(rt, slot);
                (void)call(rt, ctx, handler, {status, word(rt, argument)});
            } else {
                const u32 handler = word(rt, slot);
                (void)call(rt, ctx, handler);
            }
            ++done;
            bit >>= 1;
            slot -= 4u;
            argument -= 4u;
        }
    }
    (void)call(rt, ctx, 0x08B77654u, {status});
}

// constructors, runs main and exits with its result.
void func_08804220(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    GuestFrame frame(ctx, 0x3F0u);
    const u32 argv = frame.at(0u);
    const u32 reent = frame.at(0x50u);
    const u32 exit_hook = 0u;  // weak symbol, absent in this file
    if (exit_hook == 0u || word(rt, 0u) == 0u) (void)call(rt, ctx, 0x08B7771Cu, {0u, block, exit_hook});

    u32 argc = 0u;
    if (static_cast<s32>(size) > 0) {
        u32 text = block;
        do {
            put(rt, argv + argc * 4u, text);
            const u32 length = call(rt, ctx, 0x08B35F60u, {text});
            ++argc;
            text = text + length + 1u;
        } while (static_cast<s32>(argc) < 20 && static_cast<s32>(text - block) < static_cast<s32>(size));
    }
    put(rt, argv + argc * 4u, 0u);

    const u32 init_reent = 0x08B7A13Cu;
    if (init_reent != 0u) {
        (void)call(rt, ctx, 0x08B7A13Cu, {reent});
        const u32 thread = call(rt, ctx, 0x08C7A8D8u, {0x0880410Cu});
        if (static_cast<s32>(call(rt, ctx, 0x08B79F58u, {thread, reent})) < 0) {
            (void)call(rt, ctx, 0x08C7AAA8u, {1u});
            ctx.gpr[2] = 1u;
            return;
        }
    } else {
        put(rt, reent + 8u, reent + 0x2C4u);
        put(rt, reent + 0xCu, reent + 0x320u);
        put(rt, reent, 0u);
        put(rt, reent + 4u, reent + 0x268u);
        put(rt, reent + 0x10u, 0u);
        for (u32 i = 0u; i < 25u; ++i) rt.memory().store8(reent + 0x14u + i, 0u);
        put(rt, reent + 0x34u, 0x08C87C84u);
        put(rt, reent + 0x30u, 0u);
        for (u32 offset = 0x38u; offset <= 0x5Cu; offset += 4u) put(rt, reent + offset, 0u);
        rt.memory().store8(reent + 0x60u, 0u);
        for (u32 i = 0u; i < 36u; ++i) rt.memory().store8(reent + 0x7Cu + i, 0u);
        put(rt, reent + 0xA8u, 1u);
        put(rt, reent + 0xACu, 0u);
        rt.memory().store16(reent + 0xB0u, 0x330Eu);
        rt.memory().store16(reent + 0xB2u, 0xABCDu);
        rt.memory().store16(reent + 0xB4u, 0x1234u);
        rt.memory().store16(reent + 0xB6u, 0xE66Du);
        rt.memory().store16(reent + 0xB8u, 0xDEECu);
        rt.memory().store16(reent + 0xBAu, 5u);
        rt.memory().store16(reent + 0xBCu, 0xBu);
        put(rt, reent + 0xA0u, 0u);
        for (u32 offset = 0xC0u; offset <= 0xD4u; offset += 4u) put(rt, reent + offset, 0u);
        for (u32 offset = 0xFCu; offset <= 0x120u; offset += 4u) put(rt, reent + offset, 0u);
        rt.memory().store8(reent + 0xD8u, 0u);
        rt.memory().store8(reent + 0xE0u, 0u);
        put(rt, reent + 0xF8u, 0u);
        for (u32 offset = 0x148u; offset <= 0x154u; offset += 4u) put(rt, reent + offset, 0u);
        put(rt, reent + 0x254u, 0u);
        put(rt, reent + 0x1D4u, 0u);
        for (u32 offset = 0x258u; offset <= 0x264u; offset += 4u) put(rt, reent + offset, 0u);
        (void)call(rt, ctx, 0x08B36018u, {reent + 0x268u, 0u, 0x114u});
        put(rt, reent + 0x37Cu, 0u);
    }

    put(rt, ctx.gpr[26] + 4u, reent);  // k0: the running thread's control block
    (void)call(rt, ctx, 0x08B77B1Cu, {0x08C7A7DCu});  // atexit(destructors)
    (void)call(rt, ctx, 0x08804000u);

    const u32 init_hook = 0u;  // weak symbols, absent in this file
    const u32 fini_hook = 0u;
    if (init_hook != 0u && fini_hook != 0u) {
        (void)call(rt, ctx, 0x08B77B1Cu, {fini_hook});
        (void)call(rt, ctx, 0x08804000u);
    }
    for (;;) {
        const u32 result = call(rt, ctx, 0x08804628u, {argc, argv});
        (void)call(rt, ctx, 0x08B77D5Cu, {result});  // exit: does not return
        (void)call(rt, ctx, 0x08B77B1Cu);
        (void)call(rt, ctx, 0x08804000u);
    }
}

} // namespace shape_batch_61
} // namespace gt::game

#define SHAPE61(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_61::name, gt::ReturnKind::kind)

SHAPE61(0x08B17104u, func_08B17104, Void);
SHAPE61(0x08B6459Cu, func_08B6459C, Void);
SHAPE61(0x08B645B4u, func_08B645B4, Void);
SHAPE61(0x08B645CCu, func_08B645CC, Void);
SHAPE61(0x08B77B04u, func_08B77B04, Void);
SHAPE61(0x08B52A48u, func_08B52A48, Void);
SHAPE61(0x08AD093Cu, func_08AD093C, Void);
SHAPE61(0x08B77D5Cu, func_08B77D5C, Void);
SHAPE61(0x08804220u, func_08804220, Word);
