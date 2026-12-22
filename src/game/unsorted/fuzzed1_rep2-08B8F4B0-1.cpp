// New batch main-3479 (draft, for formal proof with tools.equiv). Structured C from tools.disasm.
// Skipped (not drafted): 0892FDA0 (jump table), 08B57F2C (VFPU), 088809E8 (ll/sc atomics),
// 08A09DD0 and 08A09648 (container loops with movz), 08B46AA0 (long call sequence with stack buffers).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3479_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// 08873634: constructor. Sets the vtables, builds a 0x170-byte object, installs it at self+0x5C,
// runs the once-only init of the shared table at 0x08D75398, then tail-calls 08872548(object, self+0xC).

// 08B8F4B0: once-only setup of six guarded static tables (guard bytes at 0x08D75148, 0x08D75158, 0x08D74FF0,
// 0x08D75150, 0x08D75138, 0x08D75140; init = 0x08B6441C, register = 0x08B64494). Returns the
// last table's address (kZ) on every path, including a flag already set or a failed init (asm delay slot).
void func_08B8F4B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 kInit = 0x08B6441Cu;
    constexpr u32 kRegister = 0x08B64494u;
    constexpr u32 kG1 = 0x08D75148u;
    constexpr u32 kG2 = 0x08D75158u;
    constexpr u32 kG3 = 0x08D75140u;
    constexpr u32 kG4 = 0x08D75150u;
    constexpr u32 kG5 = 0x08D74FF0u;
    constexpr u32 kG6 = 0x08D75138u;
    constexpr u32 kX = 0x08D7524Cu;
    constexpr u32 kY = 0x08D75240u;
    constexpr u32 kW = 0x08D75264u;
    constexpr u32 kZ = 0x08D7527Cu;
    constexpr u32 kSlot270 = 0x08D75270u;
    constexpr u32 kSlot288 = 0x08D75288u;

    // a1 as the asm holds it at each call: the entry value, or the table address written by the
    // last success block (G5, then G4, then G3). Every call passes it, so the callee sees it.
    u32 a1 = ctx.gpr[5];

    if (signed_byte(rt, kG1) == 0 && call(rt, ctx, kInit, {kG1, a1}) != 0) {
        if (signed_byte(rt, kG2) == 0 && call(rt, ctx, kInit, {kG2, a1}) != 0) {
            // G5 block
            if (signed_byte(rt, kG5) == 0 && call(rt, ctx, kInit, {kG5, a1}) != 0) {
                put(rt, kX + 8u, 0x08CBF5C0u);
                put(rt, kX + 4u, 0x08D75258u);
                put(rt, kX, 0u);
                a1 = 0x08D75258u;
                call(rt, ctx, kRegister, {kG5, a1});
            }
            // G6 block
            put(rt, kSlot270, kX);
            if (signed_byte(rt, kG6) == 0 && call(rt, ctx, kInit, {kG6, a1}) != 0) {
                put(rt, kY + 8u, 0u);
                put(rt, kY + 4u, 0u);
                put(rt, kY, 0u);
                call(rt, ctx, kRegister, {kG6, a1});
            }
            // release G2 with the slot pointing at Y
            put(rt, kSlot270 + 4u, kY);
            call(rt, ctx, kRegister, {kG2, a1});
        }
        // G4 block, then release G1
        if (signed_byte(rt, kG4) == 0 && call(rt, ctx, kInit, {kG4, a1}) != 0) {
            put(rt, kW + 8u, 0x08CBF5C0u);
            put(rt, kW + 4u, kSlot270);
            put(rt, kW, 0u);
            a1 = kSlot270;
            call(rt, ctx, kRegister, {kG4, a1});
        }
        put(rt, kSlot288, kW);
        call(rt, ctx, kRegister, {kG1, a1});
    }

    // G3 block: runs only when its flag is clear and its init succeeds; v0 = kZ on every exit.
    // The asm reads the flag into v1 (lb v1, then bnez v1): on an exit with the flag set, v1 stays
    // that byte, and on the init call the callee sees it too.
    const s32 flag3 = signed_byte(rt, kG3);
    ctx.gpr[3] = static_cast<u32>(flag3);
    if (flag3 == 0 && call(rt, ctx, kInit, {kG3, a1}) != 0) {
        put(rt, kZ + 8u, 0x08CBF5C8u);
        put(rt, kZ + 4u, kSlot288);
        put(rt, kZ, 0u);
        a1 = kSlot288;
        call(rt, ctx, kRegister, {kG3, a1});
    }
    ctx.gpr[2] = kZ;
}
// func_08B8F4B0 with other constants:
void func_08BA5A54(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 kInit = 0x08B6441Cu;
    constexpr u32 kRegister = 0x08B64494u;
    constexpr u32 kG1 = 0x08D75148u;
    constexpr u32 kG2 = 0x08D75158u;
    constexpr u32 kG3 = 0x08D75140u;
    constexpr u32 kG4 = 0x08D75150u;
    constexpr u32 kG5 = 0x08D74FF0u;
    constexpr u32 kG6 = 0x08D75138u;
    constexpr u32 kX = 0x08D7524Cu;
    constexpr u32 kY = 0x08D75240u;
    constexpr u32 kW = 0x08D75264u;
    constexpr u32 kZ = 0x08D7527Cu;
    constexpr u32 kSlot270 = 0x08D75270u;
    constexpr u32 kSlot288 = 0x08D75288u;

    // a1 as the asm holds it at each call: the entry value, or the table address written by the
    // last success block (G5, then G4, then G3). Every call passes it, so the callee sees it.
    u32 a1 = ctx.gpr[5];

    if (signed_byte(rt, kG1) == 0 && call(rt, ctx, kInit, {kG1, a1}) != 0) {
        if (signed_byte(rt, kG2) == 0 && call(rt, ctx, kInit, {kG2, a1}) != 0) {
            // G5 block
            if (signed_byte(rt, kG5) == 0 && call(rt, ctx, kInit, {kG5, a1}) != 0) {
                put(rt, kX + 8u, 0x08CBF5C0u);
                put(rt, kX + 4u, 0x08D75258u);
                put(rt, kX, 0u);
                a1 = 0x08D75258u;
                call(rt, ctx, kRegister, {kG5, a1});
            }
            // G6 block
            put(rt, kSlot270, kX);
            if (signed_byte(rt, kG6) == 0 && call(rt, ctx, kInit, {kG6, a1}) != 0) {
                put(rt, kY + 8u, 0u);
                put(rt, kY + 4u, 0u);
                put(rt, kY, 0u);
                call(rt, ctx, kRegister, {kG6, a1});
            }
            // release G2 with the slot pointing at Y
            put(rt, kSlot270 + 4u, kY);
            call(rt, ctx, kRegister, {kG2, a1});
        }
        // G4 block, then release G1
        if (signed_byte(rt, kG4) == 0 && call(rt, ctx, kInit, {kG4, a1}) != 0) {
            put(rt, kW + 8u, 0x08CBF5C0u);
            put(rt, kW + 4u, kSlot270);
            put(rt, kW, 0u);
            a1 = kSlot270;
            call(rt, ctx, kRegister, {kG4, a1});
        }
        put(rt, kSlot288, kW);
        call(rt, ctx, kRegister, {kG1, a1});
    }

    // G3 block: runs only when its flag is clear and its init succeeds; v0 = kZ on every exit.
    // The asm reads the flag into v1 (lb v1, then bnez v1): on an exit with the flag set, v1 stays
    // that byte, and on the init call the callee sees it too.
    const s32 flag3 = signed_byte(rt, kG3);
    ctx.gpr[3] = static_cast<u32>(flag3);
    if (flag3 == 0 && call(rt, ctx, kInit, {kG3, a1}) != 0) {
        put(rt, kZ + 8u, 0x08CBF5C8u);
        put(rt, kZ + 4u, kSlot288);
        put(rt, kZ, 0u);
        a1 = kSlot288;
        call(rt, ctx, kRegister, {kG3, a1});
    }
    ctx.gpr[2] = kZ;
}

}  // namespace
}  // namespace new_batch_main_3479_f1
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3479_f1::name, gt::ReturnKind::kind)
NEW3(0x08B8F4B0u, func_08B8F4B0, Word);
NEW3(0x08BA5A54u, func_08BA5A54, Word);
