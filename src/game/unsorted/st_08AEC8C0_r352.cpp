// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEC8C0_r352 {

using namespace gt::game::structured;

namespace {

// Undoes a failed 08AEC8C0: ends the threads and semaphores of the records marked as running, frees the record table,
// deletes the block's semaphore and leaves v0 = 0.
static void close_voices_r352(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    if (word(rt, kBlock + 0x478u) != 0u) {
        for (s32 index = 0; index < s32_at(rt, kBlock + 0x47Cu); ++index) {
            const u32 record = word(rt, kBlock + 0x478u) + static_cast<u32>(index) * 0x60B0u;
            if (word(rt, record) != 0u) {
                if (s32_at(rt, record + 0x14u) >= 0) call(rt, ctx, 0x08C7AAA0u, {word(rt, record + 0x14u)});
                if (s32_at(rt, record + 0x1Cu) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, record + 0x1Cu)});
                if (s32_at(rt, record + 0x18u) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, record + 0x18u)});
            }
        }
        call(rt, ctx, 0x08AD85C8u, {word(rt, kBlock + 0x478u)});
    }
    if (s32_at(rt, kBlock + 0x474u) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x474u)});
    give(ctx, 0u);
}

} // namespace

// Opens a session (count, first, second), allocates `count` 0x60B0-byte voice records at 0x08D41AD0 + 0x478 and, for each,
// creates its two semaphores and its worker thread (0x08AED0AC) and starts it. Sets +0x464 to 1 and returns 1, or 0 on failure.
void func_08AEC8C0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    constexpr u32 kRecordSize = 0x60B0u;
    const u32 count = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    put(rt, kBlock + 0x474u, 0xFFFFFFFFu);
    if (first != 2u && second != 2u) {
        const u32 opened = call(rt, ctx, 0x08C7AB20u, {first, second});
        if (signed_of(opened) < 0) {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
                call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x704u, 0x08C92228u, opened, first, second});
            close_voices_r352(rt, ctx);
            return;
        }
        if ((word(rt, 0x08CDFB3Cu) & 4u) != 0u) call(rt, ctx, 0x08AD8464u, {0x08C9210Cu, first, second});
    }
    put(rt, kBlock + 0x480u, first);
    put(rt, kBlock + 0x484u, second);
    put(rt, kBlock + 0x47Cu, count);
    const u32 table = call(rt, ctx, 0x08AD84B4u, {count * kRecordSize, 1u});
    put(rt, kBlock + 0x478u, table);
    if (table == 0u) {
        close_voices_r352(rt, ctx);
        return;
    }
    const u32 block_sema = call(rt, ctx, 0x08C7A998u, {0x08C9213Cu, 0u, 1u, 1u, 0u});
    put(rt, kBlock + 0x474u, block_sema);
    if (signed_of(block_sema) < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x71Du, 0x08C92208u});
        close_voices_r352(rt, ctx);
        return;
    }
    const u32 slot = frame.at(0u);
    // Logs the failure of one voice, releases what it had created and closes the session.
    const auto fail = [&](bool logged, u32 line, u32 message) {
        if (logged) call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message});
        if (s32_at(rt, word(rt, slot) + 0x14u) >= 0) call(rt, ctx, 0x08C7AAA0u, {word(rt, word(rt, slot) + 0x14u)});
        if (s32_at(rt, word(rt, slot) + 0x1Cu) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, word(rt, slot) + 0x1Cu)});
        if (s32_at(rt, word(rt, slot) + 0x18u) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, word(rt, slot) + 0x18u)});
        close_voices_r352(rt, ctx);
    };
    const auto logging = [&]() { return (word(rt, 0x08CDFB3Cu) & 1u) != 0u; };
    for (s32 index = 0; index < s32_at(rt, kBlock + 0x47Cu); ++index) {
        const u32 record = word(rt, kBlock + 0x478u) + static_cast<u32>(index) * kRecordSize;
        put(rt, slot, record);
        put(rt, record + 4u, static_cast<u32>(index));
        put(rt, record + 0x10u, 1u);
        put(rt, record + 0x2Cu, 0xFFFFFFFFu);
        put(rt, record + 0x18u, 0xFFFFFFFFu);
        put(rt, record + 0x1Cu, 0xFFFFFFFFu);
        put(rt, record + 0x14u, 0xFFFFFFFFu);
        const u32 first_sema = call(rt, ctx, 0x08C7A998u, {0x08C92164u, 0u, 0u, 1u, 0u});
        put(rt, record + 0x18u, first_sema);
        if (signed_of(first_sema) < 0) {
            fail(logging(), 0x738u, 0x08C921E8u);
            return;
        }
        const u32 current = word(rt, slot);
        const u32 second_sema = call(rt, ctx, 0x08C7A998u, {0x08C92178u, 0u, 1u, 1u, 0u});
        put(rt, current + 0x1Cu, second_sema);
        if (signed_of(second_sema) < 0) {
            fail(logging(), 0x743u, 0x08C921C8u);
            return;
        }
        const u32 priority = word(rt, kBlock + 0x46Cu);
        const u32 stack_size = word(rt, kBlock + 0x470u);
        const u32 worker = word(rt, slot);
        const u32 thread = call(rt, ctx, 0x08C7AA18u, {0x08C92154u, 0x08AED0ACu, priority, stack_size, 0u, 0u});
        put(rt, worker + 0x14u, thread);
        if (signed_of(thread) < 0) {
            fail(logging(), 0x751u, 0x08C921A8u);
            return;
        }
        const u32 started = call(rt, ctx, 0x08C7A9D0u, {word(rt, word(rt, slot) + 0x14u), 4u, slot});
        if (signed_of(started) < 0) {
            fail(logging(), 0x757u, 0x08C9218Cu);
            return;
        }
        put(rt, word(rt, slot), 1u);
    }
    put(rt, kBlock + 0x464u, 1u);
    give(ctx, 1u);
}

// a0 = object, a1 = case 0..7, a2/a3 = values: updates the 0x6C-byte entry selected by the word at object + 0x1C in the
// table whose pointer is at 0x08D41AD0 + 0x4B0, setting flag bits at entry + 4 (the jump table is at 0x08C92554).
void func_08AEF484(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 which = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    if (which >= 8u) {
        give(ctx, 0u);
        return;
    }
    const u32 index = word(rt, object + 0x1Cu);
    const u32 offset = index * 0x6Cu;
    auto entry = [&]() { return word(rt, 0x08D41AD0u + 0x4B0u) + offset; };
    switch (which) {
    case 0: {
        if (word(rt, first + 0x18u) == 2u) {
            const u32 member = word(rt, first + 0x24u);
            u32 at = entry();
            const u32 flags = word(rt, at + 4u);
            put(rt, at + 0x14u, member);
            put(rt, at + 4u, flags | 0x10u);
            at = entry();
            put(rt, at + 8u, 1u);
            put(rt, at + 4u, word(rt, at + 4u) | 2u);
        } else {
            const u32 holder = word(rt, first + 0x48u);
            const u32 member_offset = word(rt, first + 0x2Cu);
            const u32 sum = word(rt, holder + 8u) + member_offset;
            u32 at = entry();
            put(rt, at + 4u, word(rt, at + 4u) | 4u);
            put(rt, at + 0xCu, sum);
            at = entry();
            put(rt, at + 0x10u, word(rt, first + 0x44u));
            put(rt, at + 4u, word(rt, at + 4u) | 8u);
            at = entry();
            put(rt, at + 0x30u, 0u);
            put(rt, at + 4u, word(rt, at + 4u) | 0x800u);
            at = entry();
            put(rt, at + 0x34u, 0u);
            put(rt, at + 4u, word(rt, at + 4u) | 0x1000u);
            at = entry();
            put(rt, at + 8u, 0u);
            put(rt, at + 4u, word(rt, at + 4u) | 2u);
        }
        const u32 state = with_bit_field(u8_at(rt, object + 4u) | 2u, 0u, 4u, 1u);
        put8(rt, object + 5u, 1u);
        put8(rt, object + 4u, state);
        give(ctx, state);
        return;
    }
    case 2: {
        const u32 at = entry();
        put(rt, at + 8u, 2u);
        put(rt, at + 4u, word(rt, at + 4u) | 2u);
        give(ctx, 2u);
        return;
    }
    case 3: {
        const u32 at = entry();
        put(rt, at + 8u, 3u);
        put(rt, at + 4u, word(rt, at + 4u) | 2u);
        const u32 state = with_bit_field(u8_at(rt, object + 4u), 0u, 1u, 1u);
        put8(rt, object + 5u, 1u);
        put8(rt, object + 4u, state);
        give(ctx, state);
        return;
    }
    case 4:
        call(rt, ctx, 0x08AEF1D0u, {object, first});
        return;
    case 5: {
        const u32 at = entry();
        put16(rt, 0x08D41AD0u + index * 2u + 0x3E4u, first);
        const u32 flags = word(rt, at + 4u);
        put(rt, at + 0x2Cu, first);
        put(rt, at + 4u, flags | 0x400u);
        give(ctx, flags | 0x400u);
        return;
    }
    case 6: {
        const u32 at = entry();
        const u32 flags = word(rt, at + 4u);
        put(rt, at + 0x18u, first);
        put(rt, at + 4u, flags | 0x20u);
        put8(rt, object + 5u, 1u);
        give(ctx, flags | 0x20u);
        return;
    }
    case 7: {
        u32 at = entry();
        u32 flags = word(rt, at + 4u);
        put(rt, at + 0x30u, first);
        put(rt, at + 4u, flags | 0x800u);
        at = entry();
        flags = word(rt, at + 4u);
        put(rt, at + 0x34u, second);
        put(rt, at + 4u, flags | 0x1000u);
        give(ctx, flags | 0x1000u);
        return;
    }
    default:  // case 1 does nothing: v0 is still the address of its jump table slot
        give(ctx, 0x08C92554u + which * 4u);
        return;
    }
}

} // namespace st_08AEC8C0_r352
} // namespace gt::game

GT_DECOMP(0x08AEC8C0u, gt::game::st_08AEC8C0_r352::func_08AEC8C0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEF484u, gt::game::st_08AEC8C0_r352::func_08AEF484, gt::ReturnKind::Word);
