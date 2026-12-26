// Functions behind imports that block or have side effects (scripted-import tier, see scripted_pilots.cpp). Hand-written
// from `tools.disasm`; every call is written in the asm's order with the argument registers the asm sets.
// No names: none has evidence.
//
// 0x08A511E0 (a0 = object, a1 = handle for the file imports): fills the object from a 0xA8-byte descriptor read into the
// frame at +0x14 (import status word at +0x0, a second output block at +0xBC). Every import failure calls
// 0x08B3457C(0x08CF6D34) and returns. Then it allocates two strips and the row flags (0x08B35840), and builds and starts
// the worker whose entry is 0x08A5176C.
//
// 0x08AEE144(owner = a0, count = a1): registers two tables with 0x08AD8960, resets the state block at 0x08D41AD0, allocates
// count << 5 bytes into +0x500 and creates the kernel objects (+0x4F0, +0x4F4, +0x4F8, +0x4FC, the thread at +0x4EC) and
// starts the thread. Success: +0x4DC = 1, v0 = 1. Any failure logs (only when bit 0 of 0x08CDFB3C is set), deletes every
// non-negative handle, frees +0x500 and returns 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_a2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: the listed values go in a0.. (a0-a3, t0-t1); v0 / v1 / f0 afterwards are the callee's.
u32 call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

constexpr u32 kFileLock = 0x08CF6D34u;
constexpr u32 kFileMode = 0x08D69524u;
constexpr u32 kModeName = 0x08CAF38Cu;
constexpr u32 kWorkerEntry = 0x08A5176Cu;

constexpr u32 kMemset = 0x08B36018u;
constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kAllocate = 0x08B35840u;
constexpr u32 kImportOpenByName = 0x08C7AC90u;
constexpr u32 kImportFind = 0x08C7AC70u;
constexpr u32 kImportOpen = 0x08C7ACA0u;
constexpr u32 kImportRead = 0x08C7AC78u;
constexpr u32 kImportConfigure = 0x08C7ACB8u;

constexpr u32 kTables = 0x08D41FB0u;
constexpr u32 kState = 0x08D41AD0u;
constexpr u32 kLogFlag = 0x08CDFB3Cu;
constexpr u32 kLogger = 0x08CDFB40u;
constexpr u32 kFlagHigh = 0x08CE0000u;  // the `lui` that addresses the flag, left in v1
constexpr u32 kSourceFile = 0x08C91F50u;

constexpr u32 kRegisterTable = 0x08AD8960u;
constexpr u32 kPoolAllocate = 0x08AD84B4u;
constexpr u32 kPoolFree = 0x08AD85C8u;
constexpr u32 kLog = 0x08AD83B8u;
constexpr u32 kCreateSema = 0x08C7A998u;
constexpr u32 kCreateFlag = 0x08C7AA30u;
constexpr u32 kCreateThread = 0x08C7AA18u;
constexpr u32 kStartThread = 0x08C7A9D0u;
constexpr u32 kDeleteThread = 0x08C7AAA0u;
constexpr u32 kDeleteFlag = 0x08C7A9C8u;
constexpr u32 kDeleteSema = 0x08C7A9E0u;

// Creates the kernel objects and starts the thread; false after logging the first failure.
bool start_objects(Runtime &rt, AllegrexContext &ctx) {
    const auto log = [&](u32 line, u32 message) {
        ctx.gpr[3] = kFlagHigh;
        if ((word(rt, kLogFlag) & 1u) != 0u) (void)call_full(rt, ctx, kLog, {word(rt, kLogger), kSourceFile, line, message});
    };
    const auto failed = [](u32 handle) { return static_cast<s32>(handle) < 0; };

    u32 handle = call_full(rt, ctx, kCreateSema, {0x08C923CCu, 0u, 0u, word(rt, kState + 0x504u) + 1u, 0u});
    put(rt, kState + 0x4F0u, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    const u32 slots = word(rt, kState + 0x504u);
    handle = call_full(rt, ctx, kCreateSema, {0x08C923E4u, 0u, slots, slots, 0u});
    put(rt, kState + 0x4F4u, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    handle = call_full(rt, ctx, kCreateSema, {0x08C923FCu, 0u, 1u, 1u, 0u});
    put(rt, kState + 0x4F8u, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    handle = call_full(rt, ctx, kCreateFlag, {0x08C92414u, 0x200u, 0u, 0u});
    put(rt, kState + 0x4FCu, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    handle = call_full(rt, ctx, kCreateThread,
                       {0x08C9242Cu, 0x08AEEB08u, word(rt, kState + 0x4E0u), word(rt, kState + 0x4E4u), 0u, 0u});
    put(rt, kState + 0x4ECu, handle);
    if (failed(handle)) {
        log(0xB3Fu, 0x08C92468u);
        return false;
    }
    if (failed(call_full(rt, ctx, kStartThread, {handle, 0u, 0u}))) {
        log(0xB45u, 0x08C92440u);
        return false;
    }
    return true;
}

}  // namespace
}  // namespace walls_a2
}  // namespace gt::game

