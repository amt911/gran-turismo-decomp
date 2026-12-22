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

// Closes every complete record, frees the table and deletes the block's semaphore; answers 0.
void abandon_records(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[3] = kBlock;
    if (word(rt, kBlock + 0x478u) != 0u) {
        for (s32 index = 0; index < static_cast<s32>(word(rt, kBlock + 0x47Cu)); ++index) {
            const u32 record = word(rt, kBlock + 0x478u) + static_cast<u32>(index) * kRecordSize;
            if (word(rt, record) != 0u) close_record(rt, ctx, [&] { return record; });
        }
        ctx.gpr[3] = kBlock;
        (void)call_full(rt, ctx, 0x08AD85C8u, {word(rt, kBlock + 0x478u)});
    }
    const u32 sema = word(rt, kBlock + 0x474u);
    if (!negative(sema)) (void)call_full(rt, ctx, kDeleteSema, {sema});
    ctx.gpr[2] = 0u;
}

void func_08AEC8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    put(rt, kBlock + 0x474u, 0xFFFFFFFFu);

    if (first != 2u && second != 2u) {
        const u32 opened = call_full(rt, ctx, kOpenImport, {first, second});
        if (negative(opened)) {
            if ((word(rt, kDebugFlags) & 1u) != 0u) {
                // The variadic logger also saves t0-t2.
                (void)call_full(rt, ctx, 0x08AD83B8u,
                                {word(rt, kDebugContext), kDebugFile, 0x704u, 0x08C92228u, opened, first, second});
            }
            abandon_records(rt, ctx);
            return;
        }
        ctx.gpr[8] = opened;
        if ((word(rt, kDebugFlags) & 4u) != 0u) (void)call_full(rt, ctx, 0x08AD8464u, {0x08C9210Cu, first, second});
    }

    put(rt, kBlock + 0x480u, first);
    put(rt, kBlock + 0x484u, second);
    put(rt, kBlock + 0x47Cu, count);
    const u32 table = call_full(rt, ctx, 0x08AD84B4u, {count * kRecordSize, 1u});
    put(rt, kBlock + 0x478u, table);
    if (table == 0u) {
        abandon_records(rt, ctx);
        return;
    }

    const u32 block_sema = call_full(rt, ctx, kCreateSema, {0x08C9213Cu, 0u, 1u, 1u, 0u});
    put(rt, kBlock + 0x474u, block_sema);
    if (negative(block_sema)) {
        report(rt, ctx, 0x71Du, 0x08C92208u);
        abandon_records(rt, ctx);
        return;
    }

    // The record pointer lives in the frame word 0: the new thread receives its address.
    const u32 slot = frame.at(0u);
    const auto record = [&] { return word(rt, slot); };
    const auto abandon = [&](u32 line, u32 message) {
        report(rt, ctx, line, message);
        close_record(rt, ctx, record);
        abandon_records(rt, ctx);
    };
    for (s32 index = 0; index < static_cast<s32>(word(rt, kBlock + 0x47Cu)); ++index) {
        put(rt, slot, word(rt, kBlock + 0x478u) + static_cast<u32>(index) * kRecordSize);
        put(rt, record() + 4u, static_cast<u32>(index));
        put(rt, record() + 0x10u, 1u);
        put(rt, record() + 0x2Cu, 0xFFFFFFFFu);
        put(rt, record() + 0x18u, 0xFFFFFFFFu);
        put(rt, record() + 0x1Cu, 0xFFFFFFFFu);
        put(rt, record() + 0x14u, 0xFFFFFFFFu);

        u32 current = record();
        const u32 first_sema = call_full(rt, ctx, kCreateSema, {0x08C92164u, 0u, 0u, 1u, 0u});
        put(rt, current + 0x18u, first_sema);
        if (negative(first_sema)) {
            abandon(0x738u, 0x08C921E8u);
            return;
        }
        current = record();
        const u32 second_sema = call_full(rt, ctx, kCreateSema, {0x08C92178u, 0u, 1u, 1u, 0u});
        put(rt, current + 0x1Cu, second_sema);
        if (negative(second_sema)) {
            abandon(0x743u, 0x08C921C8u);
            return;
        }
        const u32 priority = word(rt, kBlock + 0x46Cu);
        const u32 stack_size = word(rt, kBlock + 0x470u);
        current = record();
        const u32 thread = call_full(rt, ctx, kCreateThread, {0x08C92154u, 0x08AED0ACu, priority, stack_size, 0u, 0u});
        put(rt, current + 0x14u, thread);
        if (negative(thread)) {
            abandon(0x751u, 0x08C921A8u);
            return;
        }
        if (negative(call_full(rt, ctx, kStartThread, {word(rt, record() + 0x14u), 4u, slot}))) {
            abandon(0x757u, 0x08C9218Cu);
            return;
        }
        put(rt, record(), 1u);
    }
    put(rt, kBlock + 0x464u, 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = kBlock;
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

void func_08AEAD38(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    // Setting slots in the frame.
    const u32 list_count = frame.at(0x0u);
    const u32 stream_count = frame.at(0x4u);
    const u32 voices_a = frame.at(0x8u);
    const u32 voices_b = frame.at(0xCu);
    const u32 extra_count = frame.at(0x10u);
    const u32 list_size = frame.at(0x14u);
    const u32 first_size = frame.at(0x18u);
    const u32 second_size = frame.at(0x1Cu);
    const u32 two_lists = frame.at(0x20u);
    const u32 second_rate = frame.at(0x24u);

    put(rt, stream_count, 0x100u);
    put(rt, list_size, 0x10u);
    put(rt, second_rate, 0x3E8u);
    put(rt, list_count, 0u);
    put(rt, extra_count, 0u);
    put(rt, two_lists, 1u);
    (void)call_full(rt, ctx, 0x08B36018u, {kBlock, 0u, 0x568u});
    put(rt, kBlock + 0x4BCu, 1u);
    put(rt, kBlock + 0xCu, 0xFFFFFFFFu);

    const auto setting = [&](u32 name, u32 destination, u32 fallback) {
        (void)call_full(rt, ctx, 0x08AD8960u, {handle, name, destination, fallback});
    };
    setting(0x08C91DECu, kBlock + 0x4u, 1u);
    setting(0x08C91E00u, kBlock + 0x498u, 1u);
    setting(0x08C91E10u, list_count, 0x20u);
    setting(0x08C91E24u, stream_count, 0x100u);
    setting(0x08C91E38u, voices_a, 2u);
    setting(0x08C91E4Cu, voices_b, 2u);
    setting(0x08C91E60u, extra_count, word(rt, voices_a) + word(rt, voices_b));
    setting(0x08C91E74u, kBlock + 0x46Cu, 0x10u);
    setting(0x08C91E84u, kBlock + 0x468u, 1u);
    setting(0x08C91E94u, kBlock + 0x470u, 0xC000u);
    setting(0x08C91EA8u, kBlock + 0x4D8u, 0u);
    setting(0x08C91EB8u, list_size, 0x10u);
    setting(0x08C91EC8u, first_size, 0u);
    setting(0x08C91ED8u, second_size, 1u);
    setting(0x08C91EE8u, two_lists, 0u);
    setting(0x08C91EFCu, second_rate, 0x3E8u);
    setting(0x08C91F10u, kBlock + 0x94u, 0x4000u);
    setting(0x08C91F24u, kBlock + 0x30u, 1u);

    const s32 wanted = static_cast<s32>(word(rt, list_count));
    put(rt, list_count, wanted < 0 ? 0u : static_cast<u32>(wanted < 0x20 ? wanted : 0x20));

    const s32 mode = static_cast<s32>(word(rt, kBlock + 0x30u));
    if (mode == 0) {
        put(rt, kBlock + 0x38u, 0x08AEB734u);
        put(rt, kBlock + 0x34u, 0x08AEB6ECu);
    } else if (mode == 1) {
        put(rt, kBlock + 0x38u, 0x08AEB798u);
        put(rt, kBlock + 0x34u, 0x08AEB770u);
    } else if (mode == 2) {
        put(rt, kBlock + 0x38u, 0x08AEB7E4u);
        put(rt, kBlock + 0x34u, 0x08AEB7BCu);
    }

    const u32 sema = call_full(rt, ctx, kCreateSema, {0x08C91F34u, 0u, 1u, 1u, 0u});
    put(rt, kBlock + 0xCu, sema);
    if (negative(sema)) {
        report(rt, ctx, 0x20Fu, 0x08C91F90u);
        teardown_block(rt, ctx);
        return;
    }
    if (negative(call_full(rt, ctx, kCreateLwMutex, {kBlock + 0x10u, 0x08C91F40u, 0u, 0u, 0u}))) {
        report(rt, ctx, 0x21Cu, 0x08C91F70u);
        teardown_block(rt, ctx);
        return;
    }
    if (call_full(rt, ctx, 0x08B82420u, {}) != 0u) {
        report(rt, ctx, 0x224u, 0x08C91F5Cu);
        teardown_block(rt, ctx);
        return;
    }
    if (call_full(rt, ctx, 0x08AEE144u, {handle, word(rt, extra_count)}) == 0u ||
        call_full(rt, ctx, 0x08AEFE28u, {handle}) == 0u) {
        teardown_block(rt, ctx);
        return;
    }
    if (word(rt, kBlock + 0x498u) != 0u &&
        call_full(rt, ctx, 0x08AEC030u, {word(rt, list_count), word(rt, stream_count)}) == 0u) {
        teardown_block(rt, ctx);
        return;
    }
    if (word(rt, kBlock + 0x468u) != 0u &&
        call_full(rt, ctx, 0x08AEC8C0u, {word(rt, extra_count), word(rt, voices_a), word(rt, voices_b)}) == 0u) {
        teardown_block(rt, ctx);
        return;
    }
    if (call_full(rt, ctx, 0x08AE942Cu, {word(rt, list_count) + word(rt, extra_count)}) == 0u) {
        teardown_block(rt, ctx);
        return;
    }

    const u32 first_end = call_full(rt, ctx, 0x08AE9540u, {0u, 0u, 0u});
    const u32 second_end = first_end + call_full(rt, ctx, 0x08AE9540u, {1u, first_end, word(rt, list_count)});
    (void)call_full(rt, ctx, 0x08AE9540u, {2u, second_end, word(rt, extra_count)});
    put(rt, kBlock + 0x9Cu, call_full(rt, ctx, 0x08AE9528u, {}));
    put(rt, kBlock + 0xA0u, call_full(rt, ctx, 0x08AE9534u, {}));
    for (s32 index = 0; index < static_cast<s32>(word(rt, list_count)); ++index) {
        const u32 entry = static_cast<u32>(index) * 0x38u + word(rt, kBlock + 0x9Cu);
        put(rt, entry + 0x1Cu, static_cast<u32>(index));
    }
    put(rt, kBlock + 0x90u, 1u);

    if (word(rt, two_lists) != 0u) {
        if (call_full(rt, ctx, 0x08AEBB0Cu,
                      {kBlock + 0x3Cu, 1u, word(rt, list_size), word(rt, first_size), word(rt, stream_count), 0u, 0u}) == 0u ||
            call_full(rt, ctx, 0x08AEBB0Cu,
                      {kBlock + 0x64u, 2u, word(rt, list_size), word(rt, second_size), 0x400u, 1u, word(rt, second_rate)}) == 0u) {
            teardown_block(rt, ctx);
            return;
        }
        put(rt, kBlock + 0x8Cu, 2u);
    } else {
        if (call_full(rt, ctx, 0x08AEBB0Cu,
                      {kBlock + 0x3Cu, 0u, word(rt, list_size), word(rt, first_size), word(rt, stream_count), 0u, 0u}) == 0u) {
            teardown_block(rt, ctx);
            return;
        }
        put(rt, kBlock + 0x8Cu, 1u);
    }
    put(rt, kBlock, 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = 1u;
}

}  // namespace
}  // namespace walls_a3
}  // namespace gt::game

GT_DECOMP(0x08AEC8C0u, gt::game::walls_a3::func_08AEC8C0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEAD38u, gt::game::walls_a3::func_08AEAD38, gt::ReturnKind::Word);
