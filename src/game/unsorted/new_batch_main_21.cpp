// Main-session batch 21: emitted functions of 124-133 instructions, written by hand as structured C from
// `tools.disasm` (drafts — Claude runs the gate). No name has evidence, so they keep the recompiler's
// func_XXXXXXXX names. Every exit path leaves v0 as the asm does: a call's result where the asm ends with a
// call, the loaded word where it loads one before returning, and 0 on an early return through a beqz of a 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (or whatever the caller
// left in v0), and a callee that never writes v0 returns that.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = v0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The callee-saved registers (s0-s7, fp) the original saves in its prologue and restores before returning.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// --- 0x08B01B2C ---
// --- 0x08B01D1C ---
// a0 = a pointer to the container, a1 = where the result goes, a2..a3, t0..t3 and four stack words (sp+0x40,
// 0x44, 0x48, 0x4C) complete the element description. Looks the element up or inserts it, then stamps the new
// element (its index in the half at +4 of the container's base, the three structs' first three words at
// +0x00/+0x0C and +0x18/+0x20). v0 = the element, or 0 when it could not be made.

// --- 0x08C70A50 ---
// --- 0x089C9F24 ---

// --- 0x08AF5D60 ---
// a0 = owner (word at +0x9C is the table), a1 = index, a2 = first 4-float destination, a3 = second 3-float
// destination, t0/t1 = two tables. Reads the 0x20-byte entry at table + index*0x80 (+0x1C is a flag): the flag
// clear copies the entry's two vectors and runs 0x08B4BAA8 / 0x08B4AA34 / 0x08B4B858, otherwise copies them
// directly; then 0x08C3FBBC and 0x08C3FB94 publish the two pointers, and the halves at +8 (with the same two
// vectors) and +6 (the results) recurse into this function itself.

// --- 0x088CFEB0 ---
// a0 = object, a1 = a source object: reads the vectors at sp+0x28/+0 through 0x088FAB84 / 0x088FAC80, takes the
// heading from 0x088D390C into +0x148/+0x14C, asks the object's +0x14C holder for the +0x150 value (its virtual
// +0x1C), then stores the path distance through 0x088D2DE0 at +0x140 (as a magnitude) and +0x144, the height
// difference through 0x088FB100 at +0x154 (floored at 0) and the source's +0xC at +0x158.
// v0 = 0x088FB100's result.

// --- 0x088E4168 ---
// a0 = object, a1 = a 0x200-byte area: asks the object's virtual +0x44 to fill sp+0 (five bytes become parameters
// 0x34..0x38 through 0x088EF438), clears the area (0x08B36018) and, when virtual +0x48 answers a positive count,
// formats each 0x10-byte record's three words at +0, +0x100 and +0x200 (0x08B35F60 gives each length, 0x08B37640
// appends through 0x08CA0AB8), terminates the three strings and hands them over as 0x2B/0x2C/0x2D through
// 0x088EF430. v0 = the last call's result.

} // namespace
} // namespace new_batch_main_21
} // namespace gt::game

#define MAIN21(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_21::name, gt::ReturnKind::kind)

// ---- second slice: fifteen more functions of the batch list (drafted in a parallel pass) ----
// // Main-session batch 21b: fifteen emitted functions written by hand as structured C from `tools.disasm` (drafts —
// // the main session runs the gate). No name has evidence, so they keep the recompiler's func_XXXXXXXX names. Every
// // exit path leaves v0 as the asm does: a call's result where the asm ends with a call, the word it loads before
// // returning, the constant it leaves in v0, and the leftover of the last call where the asm never writes v0 (those
// // register themselves as Void). ReturnKind::Float is used where the result leaves in $f0.
// #include "decomp_registry.hpp"
// #include "gt/game/hot_common.hpp"
// #include "guest_call.hpp"
// 
// #include <cstdint>
// #include <initializer_list>
namespace gt::game {
namespace new_batch_main_21b {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The $f0 a `callf` leaves, for the callees whose answer is a float.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    callf(rt, ctx, target, arguments, floats);
    return ctx.fpr[0];
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (or whatever the caller
// left in v0), and a callee that never writes v0 returns that.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = v0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The callee-saved registers (s0-s7, fp) the original saves in its prologue and restores before returning.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// --- 0x08BDF848 ---

// --- 0x08C7125C ---
// a0 = object, a1 unused by the body, a2 and a3 = two more arguments for the virtual call: builds a temporary at
// sp+0x20 (08C70314) and, through vtable slot 0x14 (slot 0x18 when the sub-object's flag word masked with 0x4A is
// 0x40 or 8) of the holder at sub+0x80, hands the holder the temporary, the sub-object, its selector byte and a2/a3.
// A non-zero low byte of the answer's v1 sets bit 0 of the sub-object's +0x14 (08C54CFC). The tail clears the
// +0x2000 flag path through 08B62318. v0 = a0.

// --- 0x08A3C930 ---
// a0 and a1 unused by the body, a2 = 1, 2 or 3 (which of a3's three objects take part), a3 = three object pointers:
// builds a temporary at sp+0xC (08A3A9D0) and takes the code from 08A3A318 (kind 1, with 08A3A320's float) or from
// the slot 0x30 code of a3+4 masked to a byte (kinds 2 and 3, kind 3 also reading the slot 0x54 float of a3+8), then
// calls 08A3A520 with the temporary's object, the word at sp+8 and that code. Two reference-counted temporaries
// (sp+4, sp+8) are released and the temporary destroyed; v0 is never written.

// --- 0x08ACFAF0, 0x08ACFCF8 ---

// --- 0x08C4D2E4 ---
} // namespace
} // namespace new_batch_main_21b
} // namespace gt::game

#define MAIN21B(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_21b::name, gt::ReturnKind::kind)
