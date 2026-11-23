// Batch 700 (main session): three functions written by hand from `tools.disasm`.
//
// 0x08C7ACB8 .. 0x08C7B210 (27 of the batch's addresses) are NOT decompiled: each one is an 8-byte
// `.sceStub.text` placeholder (`jr $ra; nop`) that the loader replaces with its HLE import wrapper
// (recomp/generated/generated_registry.cpp registers them: sceLibFont, sceMp3, sceMpeg, sceNetAdhoc,
// sceNetAdhocctl, sceNetAdhocMatching, sceSasCore, scesupPreAcc). Registering a native body there would
// shadow the import and no case could ever compare it. Batch 699 hit the same region and skipped it the
// same way; the per-address list is in gt-ops/shapes/shapes_main700.txt.
//
// What is here:
//  - 0x08B99E48: the libstdc++ guard behind a `std::string` fill/assign of `count` copies of a character
//    (`self->+0` is the data pointer, the word 0xC bytes before it is the current length in that layout);
//  - 0x08B987B8 and 0x08B99ED0: a destructor that stores vtable 0x08CC2F78 over its object and releases the
//    four reference-counted members at +0x28, +0x20, +0x14, +0x0C in that order (the two bodies are
//    instruction-for-instruction identical). The fourth member's last release is the function's tail call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_700 {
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

// --- 0x08B99E48 ---
// a0 = a std::string-shaped object (its +0 is the data pointer, the length word at -0xC), a1 = count,
// a2 = character (the asm sign-extends it into t0). Over 0x3FFFFFFC the length error 0x08C9FFE4 is raised; a
// full buffer hands (count - length, signed character) to 0x08B99D6C, a non-full one
// (count, length - count, 0) to 0x08B943A0, both as tail jumps; an exact fit answers 0.
void func_08B99E48(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 character = ctx.gpr[6];
    const u32 sign_extended = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(character)));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        length = word(rt, word(rt, ctx.gpr[4]) - 0xCu);  // `lw v1, 0(a0); lw a2, -0xC(v1)`, the caller's delay slot
        if (count > 0x3FFFFFFCu) call(rt, ctx, 0x08B5ADDCu, {0x08C9FFE4u});
    }
    if (length < count) {
        // 08B99E84..08B99E94: a1 = count - length, a2 = the signed character, then `j 08B99D6C` with sp restored.
        tail_call(ctx, 0x08B99D6Cu, {ctx.gpr[4], count - length, sign_extended});
        return;
    }
    if (length == count) {
        // 08B99EC4: v0 = sltu(a2, a1) with a2 == a1.
        ctx.gpr[2] = 0u;
        return;
    }
    // 08B99EB4: a2 = length - count, a3 = 0. The `jal 08B5AEDC` at 08B99EAC is unreachable: the branch at
    // 08B99EA0 tests the sltu its delay slot has just recomputed, (length < count), which is false on every
    // path that reaches it, so its not-taken arm never runs.
    tail_call(ctx, 0x08B943A0u, {ctx.gpr[4], count, length - count, 0u});
}

// --- 0x08B987B8, 0x08B99ED0 ---
// a0 = the object. The vtable is stored at +0 first (it sits in the `beqz` branch delay slot), then each member
// whose word is non-zero has its count at +4 dropped; when that was the last one its vtable slot +8 runs, its
// count at +8 drops, and at zero its slot +0xC runs — except for the fourth member, where that slot is a tail
// call with v0 = the member's vtable word (`lw v0, 0(s0)` right before `jr t9`). v0 is the vtable constant when
// nothing was released, 1 whenever a count was not the last one, else the last slot's answer.
u32 drop_refcount(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);  // the asm's ll/sc pair: a dropped count, the old value compared with 1
    put(rt, address, old - 1u);
    return old;
}
void destroy_reference_members(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 object = ctx.gpr[4];
    u32 result = vtable;
    u32 tail_target = 0u;
    u32 tail_v0 = 0u;
    u32 tail_argument = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, vtable);
        const u32 offsets[4] = {0x28u, 0x20u, 0x14u, 0x0Cu};
        for (unsigned i = 0u; i < 4u; ++i) {
            // The asm reloads the next member in the branch delay slots after the calls; reading it here only
            // differs if a virtual release writes its own holder's member word, which none of them does.
            const u32 member = word(rt, object + offsets[i]);
            if (member == 0u) continue;
            if (drop_refcount(rt, member + 4u) != 1u) {
                result = 1u;
                continue;
            }
            const u32 member_vtable = word(rt, member);
            result = call_indirect(rt, ctx, word(rt, member_vtable + 8u), {member});
            if (drop_refcount(rt, member + 8u) != 1u) {
                result = 1u;
                continue;
            }
            const u32 target = word(rt, member_vtable + 0xCu);
            if (i != 3u) {
                result = call_indirect(rt, ctx, target, {member});
                continue;
            }
            tail = true;
            tail_target = target;
            tail_v0 = member_vtable;
            tail_argument = member;
        }
    }
    if (tail) {
        // The frame is popped before the jump (its `addiu sp, sp, 0x10` is the `jr t9` delay slot) and ra/s0-s2
        // are already the caller's: this function never writes a callee-saved register.
        ctx.gpr[2] = tail_v0;
        tail_call(ctx, tail_target, {tail_argument});
        return;
    }
    ctx.gpr[2] = result;
}
void func_08B987B8(Runtime &rt, AllegrexContext &ctx) { destroy_reference_members(rt, ctx, 0x08CC2F78u); }
void func_08B99ED0(Runtime &rt, AllegrexContext &ctx) { destroy_reference_members(rt, ctx, 0x08CC2F78u); }

} // namespace
} // namespace new_batch_main_700
} // namespace gt::game

#define NEW700(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_700::name, gt::ReturnKind::kind)
NEW700(0x08B99E48u, func_08B99E48, Word);
NEW700(0x08B987B8u, func_08B987B8, Word);
NEW700(0x08B99ED0u, func_08B99ED0, Word);
