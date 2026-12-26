// Structured rewrites of functions from 08AE9CD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the text a0 into a1 (limit a2), skipping leading characters accepted by the set t0 and stopping at one accepted
// by t1 or a3, then trims trailing characters of set t0 from the copy. Returns the source past the next run of set t0.
GT_FUNCTION(0x08AEAB24u, func_08AEAB24, Word, (Game &game, u32 source, u32 dest, u32 limit, u32 end_set, u32 skip_set, u32 abort_set)) {
    Frame frame(game, 0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u},
                                       {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    const auto in_set = [&](u32 set, s32 character) {
        return func_08B7BA50(game, set, static_cast<u32>(character)) != 0u;
    };
    s32 c = s8_at(game, source);
    while (c != 0) {
        if (!in_set(skip_set, c)) {
            c = s8_at(game, source);
            break;
        }
        ++source;
        c = s8_at(game, source);
    }
    u32 out = dest;
    s32 written = 0;
    if (c != 0) {
        const s32 room = signed_of(limit - 1u);
        do {
            if (in_set(abort_set, c)) {
                source = 0x08C91D1Cu;
                break;
            }
            if (in_set(end_set, s8_at(game, source))) {
                source += 1u;
                break;
            }
            bool copy = false;
            if (out != 0u) {
                copy = written < room;
                ++written;
            }
            if (copy) {
                const u32 lead = u8_at(game, source);
                if (static_cast<s8>(lead) < 0) {
                    put8(game, out, lead);
                    ++out;
                    ++source;
                }
                put8(game, out, u8_at(game, source));
                ++out;
                ++source;
            } else {
                source += s8_at(game, source) < 0 ? 2u : 1u;
            }
            c = s8_at(game, source);
        } while (c != 0);
    }
    if (dest != 0u) {
        put8(game, out, 0u);
        u32 keep = dest;
        if (s8_at(game, dest) != 0) {
            u32 cursor = dest;
            do {
                const bool trimmed = in_set(skip_set, s8_at(game, cursor));
                const u32 next = cursor + (s8_at(game, cursor) < 0 ? 2u : 1u);
                if (!trimmed) keep = cursor;
                cursor = next;
            } while (s8_at(game, cursor) != 0);
        }
        put8(game, keep + 1u, 0u);
    }
    for (;;) {
        c = s8_at(game, source);
        if (c == 0 || !in_set(skip_set, c)) break;
        ++source;
    }
    return source;
}

// Services the subsystem records under the lock G+0x49C: handles each record's flags (0x1800, 0x3C0, 0x400, bit 1
// mode machine, bit 5), steps the counter, releases the lock, gets a mask (0x08B83C2C when b, else 0x08B83C84),
// clears byte +0 of the selected records and returns 0.
GT_FUNCTION(0x08AEC210u, func_08AEC210, Void, (Game &game, u32 a, u32 b)) {
    constexpr u32 g = 0x08D41AD0u;
    Frame frame(game, 0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    put(game, frame.at(0x0u), a);
    put(game, frame.at(0x4u), b);
    call_address(game, 0x08C7AA20u, {word(game, g + 0x49Cu), 1u, 0u});
    const s32 total = static_cast<s32>(word(game, g + 0x4B4u));
    if (total > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 record = word(game, g + 0x4B0u) + offset;
            u32 flags = word(game, record + 0x38u);
            if (flags != 0u) {
                const u32 state = record + 0x38u;
                put(game, record + 0x38u, 0u);
                if ((flags & 0x1800u) != 0u) {
                    u32 low = word(game, state + 0x2Cu);
                    u32 high = word(game, state + 0x30u);
                    if ((low | high) == 0u) {
                        low = 0x80FFu;
                        high = 0x9FC3u;
                    }
                    func_08B8421C(game, index, low, high);
                }
                if ((flags & 0x3C0u) != 0u) {
                    func_08B83F40(game, index, word(game, state + 0x18u), word(game, state + 0x1Cu), word(game, state + 0x20u), word(game, state + 0x24u));
                }
                if ((flags & 0x400u) != 0u) func_08B83FA4(game, index, word(game, state + 0x28u));
                if ((flags & 2u) != 0u) {
                    const u32 mode = word(game, state + 4u);
                    if (mode == 1u) {
                        if (s8_at(game, record + 1u) != 0) {
                            func_08B83E60(game, index, 0u);
                            put8(game, record + 1u, 0u);
                        }
                        if (s8_at(game, record) != 0) func_08B83E24(game, index);
                        func_08B840AC(game, index, word(game, state + 0x10u));
                        if (static_cast<s32>(func_08B83DE8(game, index)) < 0) {
                            func_08B83E24(game, index);
                            func_08B83DE8(game, index);
                        }
                        put8(game, record, mode);
                    } else if (static_cast<s32>(mode) < 2) {
                        if (mode == 0u) {
                            if (s8_at(game, record + 1u) != 0) {
                                func_08B83E60(game, index, 0u);
                                put8(game, record + 1u, 0u);
                            }
                            if (s8_at(game, record) != 0) func_08B83E24(game, index);
                            func_08B83FF4(game, index, word(game, state + 8u), word(game, state + 0xCu), 1u);
                            if (static_cast<s32>(func_08B83DE8(game, index)) < 0) {
                                func_08B83E24(game, index);
                                func_08B83DE8(game, index);
                            }
                            put8(game, record, 1u);
                        }
                    } else if (mode == 2u) {
                        flags &= ~0x20u;
                        if (s8_at(game, record + 1u) != 0) {
                            func_08B83F40(game, index, 0u, 0u, 0u, 0u);
                            func_08B83E60(game, index, 0u);
                            put8(game, record + 1u, 0u);
                            func_08B83E24(game, index);
                            put8(game, record, 0u);
                        } else {
                            func_08B83E24(game, index);
                        }
                    } else if (mode == 3u) {
                        flags &= ~0x20u;
                        if (s8_at(game, record + 1u) != 0) {
                            func_08B83F40(game, index, 0u, 0u, 0u, 0u);
                            func_08B83E60(game, index, 0u);
                            put8(game, record + 1u, 0u);
                            func_08B83E24(game, index);
                            put8(game, record, 0u);
                        } else {
                            func_08B8421C(game, index, 0x80FFu, 0x9FE6u);
                            func_08B83E24(game, index);
                            put8(game, record, 0u);
                        }
                    }
                }
                if ((flags & 0x20u) != 0u) {
                    const u32 value = word(game, state + 0x14u);
                    if (static_cast<u32>(s8_at(game, record + 1u)) != value) {
                        func_08B83E60(game, index, value);
                        put8(game, record + 1u, value);
                    }
                }
            }
            ++index;
            offset += 0x6Cu;
        } while (static_cast<s32>(index) < static_cast<s32>(word(game, g + 0x4B4u)));
    }
    const u32 counter = word(game, g + 0x4BCu);
    put(game, g + 0x4BCu, counter + 1u);
    put(game, g + 0x4C0u, counter);
    call_address(game, 0x08C7AA08u, {word(game, g + 0x49Cu), 1u, counter});
    u32 mask;
    if (word(game, frame.at(0x4u)) != 0u) {
        mask = func_08B83C2C(game, word(game, frame.at(0x0u)));
        if (static_cast<s32>(mask) < 0 && (word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0x664u, 0x08C920DCu);
        }
    } else {
        mask = func_08B83C84(game, word(game, frame.at(0x0u)), 0x1000u, 0x1000u);
        if (static_cast<s32>(mask) < 0 && (word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0x66Bu, 0x08C920F0u);
        }
    }
    const u32 bits = func_08B84270(game);
    const s32 count = static_cast<s32>(word(game, g + 0x4B4u));
    if (count <= 0) {
        return;
    }
    u32 index = 0u;
    u32 offset = 0u;
    do {
        if (((bits >> (index & 31u)) & 1u) != 0u) put8(game, word(game, g + 0x4B0u) + offset, 0u);
        ++index;
        offset += 0x6Cu;
    } while (static_cast<s32>(index) < static_cast<s32>(word(game, g + 0x4B4u)));
}

} // namespace gt::game
