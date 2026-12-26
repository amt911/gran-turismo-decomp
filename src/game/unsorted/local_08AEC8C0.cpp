// Functions that share the helpers of this file.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Closes the session: releases each active voice's thread and semaphores, frees the record table and the block semaphore.
static void close_voices(Game &game) {
    constexpr u32 kBlock = 0x08D41AD0u;
    if (word(game, kBlock + 0x478u) != 0u) {
        for (s32 index = 0; index < s32_at(game, kBlock + 0x47Cu); ++index) {
            const u32 record = word(game, kBlock + 0x478u) + static_cast<u32>(index) * 0x60B0u;
            if (word(game, record) != 0u) {
                if (s32_at(game, record + 0x14u) >= 0)
                    call_address(game, 0x08C7AAA0u, {word(game, record + 0x14u)});
                if (s32_at(game, record + 0x1Cu) >= 0)
                    call_address(game, 0x08C7A9E0u, {word(game, record + 0x1Cu)});
                if (s32_at(game, record + 0x18u) >= 0)
                    call_address(game, 0x08C7A9E0u, {word(game, record + 0x18u)});
            }
        }
        func_08AD85C8(game, word(game, kBlock + 0x478u));
    }
    if (s32_at(game, kBlock + 0x474u) >= 0) call_address(game, 0x08C7A9E0u, {word(game, kBlock + 0x474u)});
}

} // namespace

// Opens a session (count, first, second), allocates `count` 0x60B0-byte voice records at 0x08D41AD0 + 0x478 and, for each,
// creates its two semaphores and its worker thread (0x08AED0AC) and starts it. Sets +0x464 to 1 and returns 1, or 0 on failure.
GT_FUNCTION(0x08AEC8C0u, func_08AEC8C0, Word, (Game &game, u32 count, u32 first, u32 second)) {
    constexpr u32 kBlock = 0x08D41AD0u;
    constexpr u32 kRecordSize = 0x60B0u;
    Frame frame(game, 0x40u);
    put(game, kBlock + 0x474u, 0xFFFFFFFFu);
    if (first != 2u && second != 2u) {
        const u32 opened = call_address(game, 0x08C7AB20u, {first, second}).v0;
        if (signed_of(opened) < 0) {
            if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
                func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0x704u, 0x08C92228u, opened, first, second);
            close_voices(game);
            return 0u;
        }
        if ((word(game, 0x08CDFB3Cu) & 4u) != 0u) func_08AD8464(game, 0x08C9210Cu, first, second);
    }
    put(game, kBlock + 0x480u, first);
    put(game, kBlock + 0x484u, second);
    put(game, kBlock + 0x47Cu, count);
    const u32 table = func_08AD84B4(game, count * kRecordSize, 1u);
    put(game, kBlock + 0x478u, table);
    if (table == 0u) {
        close_voices(game);
        return 0u;
    }
    const u32 block_sema = call_address(game, 0x08C7A998u, {0x08C9213Cu, 0u, 1u, 1u, 0u}).v0;
    put(game, kBlock + 0x474u, block_sema);
    if (signed_of(block_sema) < 0) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0x71Du, 0x08C92208u);
        close_voices(game);
        return 0u;
    }
    const u32 slot = frame.at(0u);
    // Logs the failure of one voice, releases what it had created and closes the session.
    const auto fail = [&](bool logged, u32 line, u32 message) {
        if (logged) func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, line, message);
        if (s32_at(game, word(game, slot) + 0x14u) >= 0)
            call_address(game, 0x08C7AAA0u, {word(game, word(game, slot) + 0x14u)});
        if (s32_at(game, word(game, slot) + 0x1Cu) >= 0)
            call_address(game, 0x08C7A9E0u, {word(game, word(game, slot) + 0x1Cu)});
        if (s32_at(game, word(game, slot) + 0x18u) >= 0)
            call_address(game, 0x08C7A9E0u, {word(game, word(game, slot) + 0x18u)});
        close_voices(game);
    };
    const auto logging = [&]() { return (word(game, 0x08CDFB3Cu) & 1u) != 0u; };
    for (s32 index = 0; index < s32_at(game, kBlock + 0x47Cu); ++index) {
        const u32 record = word(game, kBlock + 0x478u) + static_cast<u32>(index) * kRecordSize;
        put(game, slot, record);
        put(game, record + 4u, static_cast<u32>(index));
        put(game, record + 0x10u, 1u);
        put(game, record + 0x2Cu, 0xFFFFFFFFu);
        put(game, record + 0x18u, 0xFFFFFFFFu);
        put(game, record + 0x1Cu, 0xFFFFFFFFu);
        put(game, record + 0x14u, 0xFFFFFFFFu);
        const u32 first_sema = call_address(game, 0x08C7A998u, {0x08C92164u, 0u, 0u, 1u, 0u}).v0;
        put(game, record + 0x18u, first_sema);
        if (signed_of(first_sema) < 0) {
            fail(logging(), 0x738u, 0x08C921E8u);
            return 0u;
        }
        const u32 current = word(game, slot);
        const u32 second_sema = call_address(game, 0x08C7A998u, {0x08C92178u, 0u, 1u, 1u, 0u}).v0;
        put(game, current + 0x1Cu, second_sema);
        if (signed_of(second_sema) < 0) {
            fail(logging(), 0x743u, 0x08C921C8u);
            return 0u;
        }
        const u32 priority = word(game, kBlock + 0x46Cu);
        const u32 stack_size = word(game, kBlock + 0x470u);
        const u32 worker = word(game, slot);
        const u32 thread = call_address(game, 0x08C7AA18u, {0x08C92154u, 0x08AED0ACu, priority, stack_size, 0u, 0u}).v0;
        put(game, worker + 0x14u, thread);
        if (signed_of(thread) < 0) {
            fail(logging(), 0x751u, 0x08C921A8u);
            return 0u;
        }
        const u32 started = call_address(game, 0x08C7A9D0u, {word(game, word(game, slot) + 0x14u), 4u, slot}).v0;
        if (signed_of(started) < 0) {
            fail(logging(), 0x757u, 0x08C9218Cu);
            return 0u;
        }
        put(game, word(game, slot), 1u);
    }
    put(game, kBlock + 0x464u, 1u);
    return 1u;
}

} // namespace gt::game
