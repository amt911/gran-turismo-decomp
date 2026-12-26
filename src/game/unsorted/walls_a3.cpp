// Two functions behind blocking / side-effecting imports (docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md),
// hand-written from `tools.disasm`; unverified drafts. Both work on the channel block at 0x08D41AD0.
//
// 0x08AEC8C0 (a0 = record count, a1, a2) -> 1, or 0 when any step fails (started from the draft of commit e7761d9, re-read
// against the asm: the record table, its count and the loop bounds are re-read from the block as the original does).
// The block gets a1 / a2 / a0 at +0x480 / +0x484 / +0x47C and a0 records of 0x60B0 bytes at +0x478; a descriptor at
// +0x474. Each record gets two semaphores (+0x18, +0x1C) and a started thread (+0x14) that receives the record's
// address through the frame word 0. Any failure closes what the failing record opened, then every complete record.
//
// 0x08AEAD38 (a0 = config reader handle) -> 1, or 0 after tearing the block down. Clears the block, reads eighteen
// settings through 0x08AD8960(handle, name, slot, default), installs a handler pair chosen by block +0x30, creates a
// semaphore and a lightweight mutex, runs the sub-initialisers and builds one or two lists.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_a3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's. Returns v0.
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

bool negative(u32 value) { return static_cast<s32>(value) < 0; }

constexpr u32 kBlock = 0x08D41AD0u;
constexpr u32 kRecordSize = 0x60B0u;
constexpr u32 kDebugFlags = 0x08CDFB3Cu;
constexpr u32 kDebugContext = 0x08CDFB40u;
constexpr u32 kDebugFile = 0x08C91F50u;

// Import stubs.
constexpr u32 kCreateSema = 0x08C7A998u;
constexpr u32 kDeleteSema = 0x08C7A9E0u;
constexpr u32 kStartThread = 0x08C7A9D0u;
constexpr u32 kCreateThread = 0x08C7AA18u;
constexpr u32 kDeleteThread = 0x08C7AAA0u;
constexpr u32 kCreateLwMutex = 0x08C7AAB0u;
constexpr u32 kDeleteLwMutex = 0x08C7AA38u;
constexpr u32 kOpenImport = 0x08C7AB20u;

// The failure report of both functions, printed only with bit 0 of the debug flags.
void report(Runtime &rt, AllegrexContext &ctx, u32 line, u32 message) {
    if ((word(rt, kDebugFlags) & 1u) != 0u) {
        (void)call_full(rt, ctx, 0x08AD83B8u, {word(rt, kDebugContext), kDebugFile, line, message});
    }
}

// Deletes a record's thread and its two semaphores; `record` is re-read from its source before each step.
template <typename Source>
void close_record(Runtime &rt, AllegrexContext &ctx, Source record) {
    const u32 thread = word(rt, record() + 0x14u);
    if (!negative(thread)) (void)call_full(rt, ctx, kDeleteThread, {thread});
    const u32 second_sema = word(rt, record() + 0x1Cu);
    if (!negative(second_sema)) (void)call_full(rt, ctx, kDeleteSema, {second_sema});
    const u32 first_sema = word(rt, record() + 0x18u);
    if (!negative(first_sema)) (void)call_full(rt, ctx, kDeleteSema, {first_sema});
}

void teardown_block(Runtime &rt, AllegrexContext &ctx) {
    put(rt, kBlock + 0x90u, 0u);
    (void)call_full(rt, ctx, 0x08AEBCB8u, {kBlock + 0x64u});
    (void)call_full(rt, ctx, 0x08AEBCB8u, {kBlock + 0x3Cu});
    (void)call_full(rt, ctx, 0x08AE94DCu, {});
    (void)call_full(rt, ctx, 0x08AECD60u, {});
    if (word(rt, kBlock + 0x498u) != 0u) (void)call_full(rt, ctx, 0x08AEC1A4u, {});
    (void)call_full(rt, ctx, 0x08AEFF5Cu, {});
    (void)call_full(rt, ctx, 0x08AEE490u, {});
    (void)call_full(rt, ctx, 0x08B82FFCu, {});
    (void)call_full(rt, ctx, kDeleteLwMutex, {kBlock + 0x10u});
    const u32 sema = word(rt, kBlock + 0xCu);
    if (!negative(sema)) (void)call_full(rt, ctx, kDeleteSema, {sema});
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
}

}  // namespace
}  // namespace walls_a3
}  // namespace gt::game

