// Big function 0x08B114CC (a0 = the dispatcher object, a1 = a request whose type word is at +0x7C, its mutex at +4,
// its state words at +0xA4 / +0xA8 and its flag bytes at +0xE8 / +0xE9).
// 0x08B0DD88 marks the request claimed (it answers non-zero for the first claim only); a request already claimed is
// left alone. The type then picks the handler, through the dispatcher's vtable (slots 0x48 for types 0-1, 0x4C for 2-3,
// 0x50, 0x64, 0x54, 0x58, 0x5C, 0x60 for 4-11 and 0x70 for 13; the jump table at 0x08C92B88) and what follows:
//   * types 0-1 first ask slot 0x48: a non-zero answer takes the request's own slot 0x1C (after 0x08B10B38) and the
//     "queued" path (s4 = 1, s3 = 0); a zero answer, and the types 12 and above (which also store 2 in +0xA8), go to
//     the "finished" path (0x08B114A4, s4 = 0, s3 = 1); the other types call their slot and then take the same path;
//   * both end in the common tail: 0x08B0E31C clears the claim byte under the lock, and under the request's mutex the
//     state at +0xA4 / +0xA8 decides whether the follow-up (0x08B10CC4 when queued, 0x08B11434 otherwise) runs, +0xA8
//     is set to 1 when still zero and 0x08B10A40 runs when the request was queued; after the unlock the request's
//     own slot 0x24 is tail-called unless the request was queued and not completed.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B114CC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` / `jalr`: the argument registers are set as the original sets them (what the call does not pass keeps
// the value the context holds); afterwards v0 / v1 / f0 / a1 are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v0, slot(vtable); jalr v0`: v0 starts as the target (a callee that never writes v0 hands it back).
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}

constexpr u32 kClaim = 0x08B0DD88u;
constexpr u32 kFinish = 0x08B114A4u;
constexpr u32 kQueue = 0x08B10B38u;
constexpr u32 kReleaseLock = 0x08B0E31Cu;
constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kQueuedFollowUp = 0x08B10CC4u;
constexpr u32 kFinishedFollowUp = 0x08B11434u;
constexpr u32 kQueuedComplete = 0x08B10A40u;

// The dispatcher's vtable slot a request type calls before the "finished" path (0 = none).
u32 type_slot(u32 type) {
    switch (type) {
    case 2: case 3: return 0x4Cu;
    case 4: return 0x50u;
    case 5: return 0x64u;
    case 6: return 0x54u;
    case 7: return 0x58u;
    case 8: case 9: return 0x5Cu;
    case 10: case 11: return 0x60u;
    case 13: return 0x70u;
    default: return 0u;
    }
}

// The body under the original's 0x20-byte frame; true when the request's slot 0x24 is tail-called afterwards.
bool dispatch(Runtime &rt, AllegrexContext &ctx, u32 dispatcher, u32 request) {
    GuestFrame frame(ctx, 0x20u);

    if (call(rt, ctx, kClaim, {request}) == 0u) return false;

    const u32 type = word(rt, request + 0x7Cu);
    bool queued;     // s4
    bool completed;  // s3
    if (type == 0u || type == 1u) {
        if (virtual_call(rt, ctx, dispatcher, 0x48u, {dispatcher, request}) != 0u) {
            call(rt, ctx, kQueue, {dispatcher, request});
            virtual_call(rt, ctx, request, 0x1Cu, {request});
            queued = true;
            completed = false;
        } else {
            call(rt, ctx, kFinish, {dispatcher, request});
            queued = false;
            completed = true;
        }
    } else {
        const u32 slot = type < 14u ? type_slot(type) : 0u;
        if (slot == 0u) {
            ctx.gpr[2] = 2u;
            put(rt, request + 0xA8u, 2u);
        } else {
            // v0 holds the vtable here, not the target (`lw v0, 0(s1); lw v1, slot(v0); jalr v1`).
            ctx.gpr[2] = word(rt, dispatcher);
            call(rt, ctx, word(rt, word(rt, dispatcher) + slot), {dispatcher, request});
        }
        call(rt, ctx, kFinish, {dispatcher, request});
        queued = false;
        completed = true;
    }

    call(rt, ctx, kReleaseLock, {request});
    const u32 mutex = request + 4u;
    call(rt, ctx, kLock, {mutex});
    bool follow_up;
    u32 state;
    if (rt.memory().load8(request + 0xE9u) != 0u) {
        state = word(rt, request + 0xA4u);
        follow_up = true;
    } else {
        follow_up = word(rt, request + 0xA8u) != 0u;
        state = word(rt, request + 0xA4u);
    }
    if (follow_up && state != 3u) {
        call(rt, ctx, queued ? kQueuedFollowUp : kFinishedFollowUp, {dispatcher, request});
        // `bnez v0, ...` with `addiu v0, zero, 1` in its delay slot: v0 is 1 either way.
        const bool unset = word(rt, request + 0xA8u) == 0u;
        ctx.gpr[2] = 1u;
        if (unset) put(rt, request + 0xA8u, 1u);
        if (!completed) call(rt, ctx, kQueuedComplete, {request});
        completed = true;
    }
    call(rt, ctx, kUnlock, {mutex});
    return completed;
}

} // namespace

void func_08B114CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 dispatcher = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    if (!dispatch(rt, ctx, dispatcher, request)) return;
    // The tail call (`jr t9` after the epilogue): the frame is gone, v0 holds the request's vtable.
    ctx.gpr[2] = word(rt, request);
    call(rt, ctx, word(rt, word(rt, request) + 0x24u), {request});
}

} // namespace big_08B114CC
} // namespace gt::game

GT_DECOMP(0x08B114CCu, gt::game::big_08B114CC::func_08B114CC, gt::ReturnKind::Word);
