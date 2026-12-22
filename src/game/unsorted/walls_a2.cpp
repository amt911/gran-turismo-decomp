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

// `trunc.w.s`: NaN and out-of-range values saturate like the PSP's FPU.
u32 trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(t));
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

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

void func_08A511E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x1F0u);
    const u32 status = frame.at(0x00u);
    const u32 descriptor = frame.at(0x14u);

    // The common failure exit; v0 / v1 are the release's.
    const auto fail = [&] { (void)call_full(rt, ctx, kUnlock, {kFileLock}); };

    (void)call_full(rt, ctx, kMemset, {descriptor, 0u, 0xA8u});
    (void)call_full(rt, ctx, kLock, {kFileLock});
    const u32 mode = word(rt, kFileMode);
    ctx.gpr[3] = 0xBu;
    if (mode == 0xBu) {
        const u32 made = call_full(rt, ctx, kImportOpenByName, {source, kModeName, 0u, status});
        const u32 error = word(rt, status);
        ctx.gpr[3] = error;
        put(rt, self, made);
        if (error != 0u) put(rt, self, 0u);
    }

    // One find + open pass for the given mode halfword; false = the import reported an error in the status word.
    const auto find = [&](u32 kind) -> u32 {
        put_half(rt, frame.at(0x2Eu), kind);
        put_half(rt, frame.at(0x28u), 0u);
        put_half(rt, frame.at(0x2Au), 0u);
        return call_full(rt, ctx, kImportFind, {source, descriptor, status});
    };

    if (word(rt, self) == 0u) {
        const u32 found = find(1u);
        ctx.gpr[5] = found;
        ctx.gpr[6] = 0u;
        if (word(rt, status) != 0u) {
            fail();
            return;
        }
        const u32 opened = call_full(rt, ctx, kImportOpen, {source, found, 0u, status});
        const u32 error = word(rt, status);
        ctx.gpr[3] = error;
        put(rt, self, opened);
        if (error != 0u) {
            fail();
            return;
        }
    }

    const u32 found = find(3u);
    ctx.gpr[5] = found;
    ctx.gpr[6] = 0u;
    if (word(rt, status) != 0u) {
        fail();
        return;
    }
    const u32 opened = call_full(rt, ctx, kImportOpen, {source, found, 0u, status});
    ctx.gpr[3] = opened;
    const u32 open_error = word(rt, status);
    put(rt, self + 0x04u, opened);
    if (open_error != 0u) {
        fail();
        return;
    }

    u32 handle = word(rt, self);
    if (handle == 0u) handle = opened;
    if (handle != 0u) {
        const u32 read = call_full(rt, ctx, kImportRead, {handle, frame.at(0xBCu)});
        put(rt, status, read);
        if (read != 0u) {
            fail();
            return;
        }
    }
    (void)call_full(rt, ctx, kUnlock, {kFileLock});
    const u32 configured = call_full(rt, ctx, kImportConfigure, {source, 5u});
    put(rt, status, configured);
    if (configured != 0u) return;

    // The descriptor: two truncated floats and two halfwords give the strip geometry.
    const float left = float_at(rt, frame.at(0xECu));
    const float top = -float_at(rt, frame.at(0xF0u));
    const u32 height = half_at(rt, frame.at(0x10Eu));
    const u32 width = half_at(rt, frame.at(0x10Cu));
    const u32 left_word = trunc_to_word(left);
    const u32 top_word = trunc_to_word(top);
    ctx.fpr[0] = std::bit_cast<float>(top_word);
    ctx.fpr[1] = top;
    ctx.fpr[2] = std::bit_cast<float>(left_word);
    const u32 right = left_word + 1u;
    const u32 below = top_word + 1u;
    const u32 box = self + 0x14u;
    put_byte(rt, self + 0x09u, height);
    put_byte(rt, self + 0x08u, width);
    put_byte(rt, self + 0x0Au, right);
    put_byte(rt, self + 0x0Bu, below);
    put_byte(rt, box + 1u, height - below);
    const u32 width_byte = byte_at(rt, self + 0x08u);
    const u32 descriptor_word = word(rt, frame.at(0xDCu));
    put_byte(rt, self + 0x14u, 0u);
    put_byte(rt, box + 2u, width_byte);
    const u32 height_byte = byte_at(rt, self + 0x09u);
    put_half(rt, box + 4u, descriptor_word);
    put_byte(rt, box + 3u, height_byte);
    put_half(rt, box + 6u, 0u);

    u32 stride = byte_at(rt, self + 0x08u);
    if ((stride & 3u) != 0u) {
        do {
            stride = (stride + 1u) & 0xFFu;
        } while ((stride & 3u) != 0u);
        put_byte(rt, self + 0x08u, stride);
    }
    const u32 stride_rows = byte_at(rt, self + 0x09u);

    const u32 lines = half_at(rt, self + 0x1Cu);
    const u32 row_bytes = ((stride >> 1) * stride_rows + 0xFu) & 0xFFF0u;
    ctx.gpr[3] = stride_rows;
    put_half(rt, self + 0x1Eu, row_bytes);
    const u32 strip = call_full(rt, ctx, kAllocate, {0x10u, row_bytes * lines});
    put(rt, self + 0x0Cu, strip);
    if (strip == 0u) return;

    const u32 table = call_full(rt, ctx, kAllocate, {0x10u, half_at(rt, self + 0x1Cu) << 1});
    put(rt, self + 0x10u, table);
    if (table == 0u) return;
    (void)call_full(rt, ctx, kMemset, {table, 0u, half_at(rt, self + 0x1Cu) << 1});

    const u32 count = half_at(rt, self + 0x1Cu);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, count - 1u);
    const u32 flags = call_full(rt, ctx, kAllocate, {0x10u, count});
    put(rt, self + 0x28u, flags);
    if (flags == 0u) return;
    (void)call_full(rt, ctx, kMemset, {flags, 1u, half_at(rt, self + 0x1Cu)});

    ctx.gpr[3] = 0x4000u;
    put(rt, frame.at(0x08u), 0x4000u);
    put(rt, frame.at(0x0Cu), kWorkerEntry);
    put(rt, frame.at(0x10u), self);
    put(rt, frame.at(0x04u), 0u);
    const u32 priority_class = call_full(rt, ctx, 0x08B2E314u, {1u, 0u});
    const u32 priority = call_full(rt, ctx, 0x08B2E134u, {priority_class});
    const u32 worker = call_full(rt, ctx, 0x08B2E7DCu, {frame.at(0x0Cu), frame.at(0x04u), priority});
    put(rt, self + 0x2Cu, worker);
    (void)call_full(rt, ctx, 0x08B2E214u, {worker});
}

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

void func_08AEE144(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    (void)call_full(rt, ctx, kRegisterTable, {owner, 0x08C92378u, kTables, 0x10u});
    (void)call_full(rt, ctx, kRegisterTable, {owner, 0x08C9238Cu, kTables + 4u, 0x4000u});

    const u32 record = kState + 0x514u;  // the last-event record, addressed from its own base
    put(rt, record + 0x1Cu, 0u);
    put(rt, kState + 0x518u, 0xFFFFFFFFu);
    put(rt, kState + 0x4E8u, 1u);
    for (u32 offset = 0x4ECu; offset <= 0x4FCu; offset += 4u) put(rt, kState + offset, 0xFFFFFFFFu);
    put(rt, kState + 0x500u, 0u);
    put(rt, kState + 0x504u, count);
    put(rt, kState + 0x508u, 0u);
    put(rt, kState + 0x50Cu, 0u);
    put(rt, kState + 0x510u, 0u);
    for (u32 offset = 0x8u; offset <= 0x18u; offset += 4u) put(rt, record + offset, 0u);
    put(rt, record, 0xFFFFFFFFu);
    ctx.gpr[3] = record;
    const u32 ring = call_full(rt, ctx, kPoolAllocate, {count << 5, 1u});
    put(rt, kState + 0x500u, ring);

    if (ring != 0u) {
        if (start_objects(rt, ctx)) {
            put(rt, kState + 0x4DCu, 1u);
            ctx.gpr[2] = 1u;
            return;
        }
    } else {
        ctx.gpr[3] = kFlagHigh;
        if ((word(rt, kLogFlag) & 1u) != 0u) {
            (void)call_full(rt, ctx, kLog,
                            {word(rt, kLogger), kSourceFile, 0xB2Cu, 0x08C923A0u, word(rt, kState + 0x504u)});
        }
    }

    // Cleanup: each live handle is deleted and reset to -1 (which v1 keeps).
    const auto drop = [&](u32 offset, u32 destroy) {
        const u32 handle = word(rt, kState + offset);
        if (static_cast<s32>(handle) < 0) return;
        (void)call_full(rt, ctx, destroy, {handle});
        ctx.gpr[3] = 0xFFFFFFFFu;
        put(rt, kState + offset, 0xFFFFFFFFu);
    };
    drop(0x4ECu, kDeleteThread);
    drop(0x4FCu, kDeleteFlag);
    drop(0x4F8u, kDeleteSema);
    drop(0x4F4u, kDeleteSema);
    drop(0x4F0u, kDeleteSema);
    const u32 pool = word(rt, kState + 0x500u);
    if (pool != 0u) {
        (void)call_full(rt, ctx, kPoolFree, {pool});
        put(rt, kState + 0x500u, 0u);
    }
    ctx.gpr[2] = 0u;
}

}  // namespace
}  // namespace walls_a2
}  // namespace gt::game

GT_DECOMP(0x08A511E0u, gt::game::walls_a2::func_08A511E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE144u, gt::game::walls_a2::func_08AEE144, gt::ReturnKind::Word);
