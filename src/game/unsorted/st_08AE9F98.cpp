// Structured rewrites of functions from 08AE9F98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE9F98 {

using namespace gt::game::structured;

// No arguments. Builds a sorted copy of the (key, value) table at 0x08CE08AC (zero key ends it) into 0x08D41AC4:
// {1, block, n}, allocated with 0x08AD84B4 and sorted by 0x08B7A3BC. Returns 1, or 0 if the allocation fails.
void func_08AE9F98(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kHead = 0x08D41AC4u;
    constexpr u32 kTable = 0x08CE08ACu;
    GuestFrame frame(ctx, 0x10u);
    put(rt, kHead, 1u);
    put(rt, kHead + 4u, 0u);
    put(rt, kHead + 8u, 0u);
    u32 count = 0u;
    if (word(rt, kTable) != 0u) {
        u32 entry = kTable;
        do {
            entry += 8u;
            const u32 key = word(rt, entry);
            put(rt, kHead + 8u, word(rt, kHead + 8u) + 1u);
            ++count;
            if (key == 0u) break;
        } while (true);
    }
    const u32 bytes = count * 8u;
    const u32 block = call(rt, ctx, 0x08AD84B4u, {bytes, 1u});
    put(rt, kHead + 4u, block);
    if (block == 0u) {
        call(rt, ctx, 0x08AEA0A4u);
        give(ctx, 0u);
        return;
    }
    if (word(rt, kTable) != 0u) {
        u32 offset = 0u;
        for (;;) {
            const u32 destination = word(rt, kHead + 4u) + offset;
            put(rt, destination, word(rt, kTable + offset));
            put(rt, destination + 4u, word(rt, kTable + offset + 4u));
            offset += 8u;
            if (word(rt, kTable + offset) == 0u) break;
        }
    }
    call(rt, ctx, 0x08B7A3BCu, {word(rt, kHead + 4u), word(rt, kHead + 8u), 8u, 0x08AE9F78u});
    give(ctx, 1u);
}

// Calls 0x08AEAB24 with the fixed test addresses 0x08C91D18 / 0x08C91D14 and handle 0x08C91D10; if a1 is non-null
// and its first byte is zero, calls 0x08AD89EC(a1, a3, a2) first. Returns the 0x08AEAB24 result.
void func_08AEA178(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 pointer = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 test_a = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 result = call(rt, ctx, 0x08AEAB24u, {text, pointer, size, 0x08C91D18u, 0x08C91D10u, 0x08C91D14u});
    if (pointer != 0u) {
        const s32 first = s8_at(rt, pointer);
        if (first == 0) call(rt, ctx, 0x08AD89ECu, {pointer, test_a, size});
    }
    give(ctx, result);
}

// Looks up an entry by id (a0 >= 0, via 0x08ADC4E0) or by name (a0 < 0, via 0x08ADC764 with a1), dispatches
// type 0x12 to 0x08AEA91C, otherwise logs and returns 0.
void func_08AEAA00(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), id);
    u32 found;
    if (static_cast<s32>(id) >= 0) {
        found = call(rt, ctx, 0x08ADC4E0u, {id, name, frame.at(0x4u), frame.at(0x8u), frame.at(0xCu)});
    } else {
        found = call(rt, ctx, 0x08ADC764u, {name, frame.at(0x0u), frame.at(0x4u), frame.at(0x8u), frame.at(0xCu)});
    }
    if (found != 0u && word(rt, frame.at(0x4u)) == 0x12u) {
        call(rt, ctx, 0x08AEA91Cu, {word(rt, frame.at(0x0u)), word(rt, frame.at(0x8u))});
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91D20u, 0x2E6u, 0x08C91DCCu, name});
    }
    give(ctx, 0u);
}

// Allocates a one-word block (0x08AD84B4(4, 1)), stores 0x08C7A998(handle, 0, 1, 1, 0) in it; on a negative
// result or a failed allocation releases the block and returns null. Returns the block.
void func_08AEB850(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AD84B4u, {4u, 1u});
    if (block != 0u) {
        const u32 answer = call(rt, ctx, 0x08C7A998u, {handle, 0u, 1u, 1u, 0u});
        put(rt, block, answer);
        if (static_cast<s32>(answer) >= 0) {
            give(ctx, block);
            return;
        }
    }
    call(rt, ctx, 0x08AEB8C8u, {block});
    give(ctx, 0u);
}

// Starts the subsystem: opens name (a1) with 0x08B83CE8, sets up 0x08B8443C/0x08B844D0, allocates count records
// of 0x6C bytes and gets a handle from 0x08C7A998. Returns 1, or 0 after cleanup (logs when 0x08CDFB3C & 1).
void func_08AEC030(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kHandle = 0x08D41F6Cu;
    constexpr u32 kRecords = 0x08D41F80u;
    const u32 count = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const auto log = [&](u32 line, u32 message) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message});
    };
    const auto cleanup = [&] {
        if (static_cast<s32>(word(rt, kHandle)) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, kHandle)});
        if (word(rt, kRecords) != 0u) call(rt, ctx, 0x08AD85C8u, {word(rt, kRecords)});
        call(rt, ctx, 0x08B84698u);
        give(ctx, 0u);
    };
    put(rt, kHandle, 0xFFFFFFFFu);
    const u32 opened = call(rt, ctx, 0x08B83CE8u, {name});
    if (static_cast<s32>(opened) < 0) {
        log(0x553u, 0x08C920BCu);
        cleanup();
        return;
    }
    call(rt, ctx, 0x08B8443Cu, {1u, 0u, opened});
    call(rt, ctx, 0x08B844D0u, {0u, 0u});
    put(rt, 0x08D41F84u, count);
    const u32 records = call(rt, ctx, 0x08AD84B4u, {count * 0x6Cu, 1u});
    put(rt, kRecords, records);
    if (records == 0u) {
        cleanup();
        return;
    }
    const u32 handle = call(rt, ctx, 0x08C7A998u, {0x08C92084u, 0u, 1u, 1u, 0u});
    put(rt, kHandle, handle);
    if (static_cast<s32>(handle) < 0) {
        log(0x569u, 0x08C9209Cu);
        cleanup();
        return;
    }
    put(rt, 0x08D41F64u, 1u);
    give(ctx, 1u);
}

// Services the subsystem records under the lock G+0x49C: handles each record's flags (0x1800, 0x3C0, 0x400, bit 1
// mode machine, bit 5), steps the counter, releases the lock, gets a mask (0x08B83C2C when b, else 0x08B83C84),
// clears byte +0 of the selected records and returns 0.
void func_08AEC210(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 g = 0x08D41AD0u;
    const u32 a = argument(ctx, 0);
    const u32 b = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x0u), a);
    put(rt, frame.at(0x4u), b);
    call(rt, ctx, 0x08C7AA20u, {word(rt, g + 0x49Cu), 1u, 0u});
    const s32 total = static_cast<s32>(word(rt, g + 0x4B4u));
    if (total > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 record = word(rt, g + 0x4B0u) + offset;
            const u32 flags = word(rt, record + 0x38u);
            if (flags != 0u) {
                const u32 state = record + 0x38u;
                put(rt, record + 0x38u, 0u);
                if ((flags & 0x1800u) != 0u) {
                    u32 low = word(rt, state + 0x2Cu);
                    u32 high = word(rt, state + 0x30u);
                    if ((low | high) == 0u) {
                        low = 0x80FFu;
                        high = 0x9FC3u;
                    }
                    call(rt, ctx, 0x08B8421Cu, {index, low, high});
                }
                if ((flags & 0x3C0u) != 0u) {
                    call(rt, ctx, 0x08B83F40u, {index, word(rt, state + 0x18u), word(rt, state + 0x1Cu),
                                                  word(rt, state + 0x20u), word(rt, state + 0x24u)});
                }
                if ((flags & 0x400u) != 0u) call(rt, ctx, 0x08B83FA4u, {index, word(rt, state + 0x28u)});
                if ((flags & 2u) != 0u) {
                    const u32 mode = word(rt, state + 4u);
                    if (mode == 1u) {
                        if (s8_at(rt, record + 1u) != 0) {
                            call(rt, ctx, 0x08B83E60u, {index, 0u});
                            put8(rt, record + 1u, 0u);
                        }
                        if (s8_at(rt, record) != 0) call(rt, ctx, 0x08B83E24u, {index});
                        call(rt, ctx, 0x08B840ACu, {index, word(rt, state + 0x10u)});
                        if (static_cast<s32>(call(rt, ctx, 0x08B83DE8u, {index})) < 0) {
                            call(rt, ctx, 0x08B83E24u, {index});
                            call(rt, ctx, 0x08B83DE8u, {index});
                        }
                        put8(rt, record, mode);
                    } else if (static_cast<s32>(mode) < 2) {
                        if (mode == 0u) {
                            if (s8_at(rt, record + 1u) != 0) {
                                call(rt, ctx, 0x08B83E60u, {index, 0u});
                                put8(rt, record + 1u, 0u);
                            }
                            if (s8_at(rt, record) != 0) call(rt, ctx, 0x08B83E24u, {index});
                            call(rt, ctx, 0x08B83FF4u, {index, word(rt, state + 8u), word(rt, state + 0xCu), 1u});
                            if (static_cast<s32>(call(rt, ctx, 0x08B83DE8u, {index})) < 0) {
                                call(rt, ctx, 0x08B83E24u, {index});
                                call(rt, ctx, 0x08B83DE8u, {index});
                            }
                            put8(rt, record, 1u);
                        }
                    } else if (mode == 2u) {
                        if (s8_at(rt, record + 1u) != 0) {
                            call(rt, ctx, 0x08B83F40u, {index, 0u, 0u, 0u, 0u});
                            call(rt, ctx, 0x08B83E60u, {index, 0u});
                            put8(rt, record + 1u, 0u);
                            call(rt, ctx, 0x08B83E24u, {index});
                            put8(rt, record, 0u);
                        } else {
                            call(rt, ctx, 0x08B83E24u, {index});
                        }
                    } else if (mode == 3u) {
                        if (s8_at(rt, record + 1u) != 0) {
                            call(rt, ctx, 0x08B83F40u, {index, 0u, 0u, 0u, 0u});
                            call(rt, ctx, 0x08B83E60u, {index, 0u});
                            put8(rt, record + 1u, 0u);
                            call(rt, ctx, 0x08B83E24u, {index});
                            put8(rt, record, 0u);
                        } else {
                            call(rt, ctx, 0x08B8421Cu, {index, 0x80FFu, 0x9FE6u});
                            call(rt, ctx, 0x08B83E24u, {index});
                            put8(rt, record, 0u);
                        }
                    }
                }
                if ((flags & 0x20u) != 0u) {
                    const u32 value = word(rt, state + 0x14u);
                    if (static_cast<u32>(s8_at(rt, record + 1u)) != value) {
                        call(rt, ctx, 0x08B83E60u, {index, value});
                        put8(rt, record + 1u, value);
                    }
                }
            }
            ++index;
            offset += 0x6Cu;
        } while (static_cast<s32>(index) < static_cast<s32>(word(rt, g + 0x4B4u)));
    }
    const u32 counter = word(rt, g + 0x4BCu);
    put(rt, g + 0x4BCu, counter + 1u);
    put(rt, g + 0x4C0u, counter);
    call(rt, ctx, 0x08C7AA08u, {word(rt, g + 0x49Cu), 1u, counter});
    u32 mask;
    if (b != 0u) {
        mask = call(rt, ctx, 0x08B83C2Cu, {a});
        if (static_cast<s32>(mask) < 0 && (word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x664u, 0x08C920DCu});
        }
    } else {
        mask = call(rt, ctx, 0x08B83C84u, {a, 0x1000u, 0x1000u});
        if (static_cast<s32>(mask) < 0 && (word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x66Bu, 0x08C920F0u});
        }
    }
    const u32 bits = call(rt, ctx, 0x08B84270u);
    const s32 count = static_cast<s32>(word(rt, g + 0x4B4u));
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    u32 index = 0u;
    u32 offset = 0u;
    do {
        if (((bits >> (index & 31u)) & 1u) != 0u) put8(rt, word(rt, g + 0x4B0u) + offset, 0u);
        ++index;
        offset += 0x6Cu;
    } while (static_cast<s32>(index) < static_cast<s32>(word(rt, g + 0x4B4u)));
    give(ctx, 0u);
}

} // namespace st_08AE9F98
} // namespace gt::game

GT_DECOMP(0x08AE9F98u, gt::game::st_08AE9F98::func_08AE9F98, gt::ReturnKind::Word);
GT_DECOMP(0x08AEA178u, gt::game::st_08AE9F98::func_08AEA178, gt::ReturnKind::Word);
GT_DECOMP(0x08AEAA00u, gt::game::st_08AE9F98::func_08AEAA00, gt::ReturnKind::Word);
GT_DECOMP(0x08AEB850u, gt::game::st_08AE9F98::func_08AEB850, gt::ReturnKind::Word);
GT_DECOMP(0x08AEC030u, gt::game::st_08AE9F98::func_08AEC030, gt::ReturnKind::Word);
GT_DECOMP(0x08AEC210u, gt::game::st_08AE9F98::func_08AEC210, gt::ReturnKind::Word);
