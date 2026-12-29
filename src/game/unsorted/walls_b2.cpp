// Functions behind imports that block or have side effects (semaphores, thread exit, file access). The synthetic gate answers
// those imports itself and compares the order of the calls and their argument registers, so every call is written as the asm
// makes it. Hand-written from `tools.disasm`.
//
// 0x08AED0AC (a1 = holder of the player pointer): the streaming thread body. While the player's word +0x10 is non-zero it takes
// and releases the semaphore at +0x18 and runs one feeding step, with a 10 ms delay after the steps that had nothing to do.
// v0 = 0.
//
// 0x08B2E620 (a1 = thread parameter record): the entry of a thread. It builds the per-thread block on its own stack, records
// that stack pointer at $k0 + 4, runs the callback at a1 + 4 with a1 + 8 and tears down. v0 = 0, or -1 after the exit path.
//
// 0x08B13388 (a0 = archive object): opens the file whose path the object holds, reads and byte-swaps its header (two magics)
// and loads the table that follows.
//
// 0x08B14188 (a0 = save object): copies the file to storage in 128 KiB chunks and checks the trailing 64-byte key block.
// The result word is at +0x278; v0 = v1 = (that word == 0) on the last path, 0 otherwise.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/platform/modules.hpp"
#include "gt/platform/threads.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_b2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// A guest `jal`: v0 / v1 / a1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_full(rt, ctx, address, arguments).v0;
}

// ---------------------------------------------------------------------------------------------------------
void func_08B2E620(Runtime &rt, AllegrexContext &ctx) {
    const u32 parameters = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u + 0x390u);
    const u32 block = frame.at(0u);
    (void)call(rt, ctx, 0x08B7A13Cu, {block});
    put(rt, block + 0x37Cu, call(rt, ctx, platform::stub::get_module_id, {}));
    put(rt, ctx.gpr[26] + 4u, block);
    (void)call(rt, ctx, 0x08B2E434u, {});
    ctx.fcr31 = 0u;
    const u32 callback = word(rt, parameters + 4u);
    ctx.gpr[2] = callback;
    (void)call(rt, ctx, callback, {word(rt, parameters + 8u)});
    (void)call(rt, ctx, 0x08B1B87Cu, {});
    (void)call(rt, ctx, 0x08B2E55Cu, {});
    (void)call(rt, ctx, platform::stub::change_thread_priority, {word(rt, parameters), 1u});
    if (rt.memory().load8(parameters + 0xCu) != 0u) {
        (void)call(rt, ctx, 0x08B2E1ACu, {parameters, 1u});
        (void)call(rt, ctx, platform::stub::exit_delete_thread, {0u});
        ctx.gpr[2] = 0xFFFFFFFFu;
    } else {
        ctx.gpr[2] = 0u;
    }
}

}  // namespace
}  // namespace walls_b2
}  // namespace gt::game

GT_DECOMP(0x08B2E620u, gt::game::walls_b2::func_08B2E620, gt::ReturnKind::Word);
