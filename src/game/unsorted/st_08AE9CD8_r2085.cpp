// Structured rewrites of functions from 08AE9CD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE9CD8_r2085 {

using namespace gt::game::structured;

// (group, index, column, key, sub, t1, t2, flag): finds (0x08AE991C when sub and flag == 0 and key >= 0, else 0x08AE9798) and fills
// the 56-byte table entry (pointer at 0x08D40A3C) for the header at 0x08D40AC4 + (group*32 + column)*16; -1 when the index is negative.
void func_08AE9CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 group = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 sub_id = argument(ctx, 4);
    const u32 extra5 = argument(ctx, 5);
    const u32 extra6 = argument(ctx, 6);
    const u32 flag = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u},
                                       {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {30u, 0x20u}, {31u, 0x24u}});
    const u32 header = ((group * 32u) + column) * 16u + 0x08D40AC4u;
    u32 sub = sub_id;
    if (flag != 0u || signed_of(key) < 0) sub = 0u;
    u32 found;
    if (sub != 0u) {
        found = call(rt, ctx, 0x08AE991Cu, {header, key, sub, extra5, extra6});
    } else {
        found = call(rt, ctx, 0x08AE9798u, {header, key, column, extra5, extra6});
    }
    if (signed_of(found) < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = word(rt, 0x08D40A3Cu);
    u32 entry = table + (found * 8u - found) * 8u;
    const u32 id = word(rt, entry);
    put(rt, header + 0xCu, signed_of(word(rt, header + 4u)) < signed_of(id + 1u) ? word(rt, header) : id + 1u);
    u32 flags = u8_at(rt, entry + 4u);
    u32 merged = flags | 1u;
    if ((flags & 1u) != 0u) {
        u32 function = word(rt, entry + 0x10u);
        if (function != 0u) {
            s32 replacement = -1;
            if (sub != 0u) {
                replacement = signed_of(call(rt, ctx, 0x08AE9798u, {header, key}));
                function = word(rt, entry + 0x10u);
            }
            call_pointer(rt, ctx, function, {word(rt, entry), word(rt, entry + 0x14u), static_cast<u32>(~replacement) >> 31});
            if (replacement >= 0) entry = word(rt, 0x08D40A3Cu) + (static_cast<u32>(replacement) * 8u - static_cast<u32>(replacement)) * 8u;
            flags = u8_at(rt, entry + 4u);
            merged = flags | 1u;
        }
    }
    put8(rt, entry + 4u, merged);
    put(rt, entry + 0x28u, 0u);
    put(rt, entry + 0x2Cu, 0u);
    put(rt, entry + 0x30u, 0u);
    put(rt, entry + 0x34u, 0u);
    put16(rt, entry + 6u, key);
    put(rt, entry + 8u, sub);
    put(rt, entry + 0x18u, group);
    put16(rt, entry + 0x20u, index);
    put16(rt, entry + 0x22u, flag);
    put(rt, entry + 0xCu, 0u);
    put(rt, entry + 0x10u, 0u);
    put(rt, entry + 0x14u, 0u);
    give(ctx, word(rt, entry));
}

// Copies the text a0 into a1 (limit a2), skipping leading characters accepted by the set t0 and stopping at one accepted
// by t1 or a3, then trims trailing characters of set t0 from the copy. Returns the source past the next run of set t0.
void func_08AEAB24(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 dest = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    const u32 end_set = argument(ctx, 3);
    const u32 skip_set = argument(ctx, 4);
    const u32 abort_set = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u},
                                       {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    const auto in_set = [&](u32 set, s32 character) {
        return call(rt, ctx, 0x08B7BA50u, {set, static_cast<u32>(character)}) != 0u;
    };
    s32 c = s8_at(rt, source);
    while (c != 0) {
        if (!in_set(skip_set, c)) {
            c = s8_at(rt, source);
            break;
        }
        ++source;
        c = s8_at(rt, source);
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
            if (in_set(end_set, s8_at(rt, source))) {
                source += 1u;
                break;
            }
            bool copy = false;
            if (out != 0u) {
                copy = written < room;
                ++written;
            }
            if (copy) {
                const u32 lead = u8_at(rt, source);
                if (static_cast<s8>(lead) < 0) {
                    put8(rt, out, lead);
                    ++out;
                    ++source;
                }
                put8(rt, out, u8_at(rt, source));
                ++out;
                ++source;
            } else {
                source += s8_at(rt, source) < 0 ? 2u : 1u;
            }
            c = s8_at(rt, source);
        } while (c != 0);
    }
    if (dest != 0u) {
        put8(rt, out, 0u);
        u32 keep = dest;
        if (s8_at(rt, dest) != 0) {
            u32 cursor = dest;
            do {
                const bool trimmed = in_set(skip_set, s8_at(rt, cursor));
                const u32 next = cursor + (s8_at(rt, cursor) < 0 ? 2u : 1u);
                if (!trimmed) keep = cursor;
                cursor = next;
            } while (s8_at(rt, cursor) != 0);
        }
        put8(rt, keep + 1u, 0u);
    }
    for (;;) {
        c = s8_at(rt, source);
        if (c == 0 || !in_set(skip_set, c)) break;
        ++source;
    }
    give(ctx, source);
}

// Services the subsystem records under the lock G+0x49C: handles each record's flags (0x1800, 0x3C0, 0x400, bit 1
// mode machine, bit 5), steps the counter, releases the lock, gets a mask (0x08B83C2C when b, else 0x08B83C84),
// clears byte +0 of the selected records and returns 0.
void func_08AEC210(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 g = 0x08D41AD0u;
    const u32 a = argument(ctx, 0);
    const u32 b = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    put(rt, frame.at(0x0u), a);
    put(rt, frame.at(0x4u), b);
    call(rt, ctx, 0x08C7AA20u, {word(rt, g + 0x49Cu), 1u, 0u});
    const s32 total = static_cast<s32>(word(rt, g + 0x4B4u));
    if (total > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 record = word(rt, g + 0x4B0u) + offset;
            u32 flags = word(rt, record + 0x38u);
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
                        flags &= ~0x20u;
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
                        flags &= ~0x20u;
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
    if (word(rt, frame.at(0x4u)) != 0u) {
        mask = call(rt, ctx, 0x08B83C2Cu, {word(rt, frame.at(0x0u))});
        if (static_cast<s32>(mask) < 0 && (word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x664u, 0x08C920DCu});
        }
    } else {
        mask = call(rt, ctx, 0x08B83C84u, {word(rt, frame.at(0x0u)), 0x1000u, 0x1000u});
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

} // namespace st_08AE9CD8_r2085
} // namespace gt::game

GT_DECOMP(0x08AE9CD8u, gt::game::st_08AE9CD8_r2085::func_08AE9CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08AEAB24u, gt::game::st_08AE9CD8_r2085::func_08AEAB24, gt::ReturnKind::Word);
GT_DECOMP(0x08AEC210u, gt::game::st_08AE9CD8_r2085::func_08AEC210, gt::ReturnKind::Word);
