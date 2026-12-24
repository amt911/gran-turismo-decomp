// Structured rewrites of functions from 08AE7618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE7618 {

using namespace gt::game::structured;

// Creates a voice group from the record 0x08ADBE98(kind, mode) finds: builds a parameter block on the stack, lets
// 0x08AE70C0 allocate the result, starts each of its voices and fills in the result. Returns it, or 0.
// a0 = object, a1 = context, a2 = kind, a3 = mode, t0 = first, t1 = count, t2 = second, t3 = third.
void func_08AE7618(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 kind = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 count = argument(ctx, 5);
    const u32 second = argument(ctx, 6);
    const u32 third = argument(ctx, 7);
    GuestFrame frame(ctx, 0xA0u);
    put(rt, frame.at(0x64u), object);
    put(rt, frame.at(0x68u), context);
    put(rt, frame.at(0x6Cu), mode);
    const u32 record = call(rt, ctx, 0x08ADBE98u, {kind, mode, frame.at(0x60u), mode});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 source_step = 0u;  // added to the record's word index for every voice
    u32 layer_step = 1u;   // added to the block's word +0x1C for every voice
    s32 value;             // the block's word +0x20
    s32 voices;
    if ((word(rt, record) & 1u) != 0u) {
        voices = s8_at(rt, record + 9u);
        value = 1;
        source_step = 1u;
        layer_step = 0u;
    } else if (s8_at(rt, record + 8u) == 4) {
        value = s8_at(rt, record + 9u);
        voices = 1;
    } else {
        voices = s8_at(rt, record + 9u);
        value = voices;
    }

    const u32 node = word(rt, object + 0x10u);
    put(rt, frame.at(4u), first);
    put(rt, frame.at(0u), word(rt, node + 8u));
    if (signed_of(count) >= 0x80) {
        put(rt, frame.at(8u), count | 0x08000000u);
    } else if (signed_of(count) <= 0) {
        put(rt, frame.at(8u), 0u);
    } else {
        put(rt, frame.at(8u), (kind << 16) | count | 0x04000000u);
    }
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0x10u), third);
    put(rt, frame.at(0x14u), static_cast<u32>(s16_at(rt, node + 0x20u)));
    const u32 type = static_cast<u32>(s8_at(rt, record + 8u));
    put(rt, frame.at(0x20u), static_cast<u32>(value));
    put(rt, frame.at(0x18u), type);
    put(rt, frame.at(0x24u), word(rt, record + 0x10u));
    put(rt, frame.at(0x28u), word(rt, record + 0x14u));
    put(rt, frame.at(0x30u), word(rt, record + 0x1Cu));
    const u32 loop_value = word(rt, record + 0x20u);
    put(rt, frame.at(0x34u), loop_value);
    put(rt, frame.at(0x38u), word(rt, record + 0x24u));
    const u32 field_28 = word(rt, record + 0x28u);
    put(rt, frame.at(0x40u), 0u);
    put(rt, frame.at(0x3Cu), field_28);
    const u32 looked_up = word(rt, frame.at(0x60u));
    const u32 field_2C = word(rt, record + 0x2Cu);
    put(rt, frame.at(0x48u), looked_up);
    put(rt, frame.at(0x44u), field_2C);
    put(rt, frame.at(0x4Cu), static_cast<u32>(s16_at(rt, node + 0x22u)));
    if ((u8_at(rt, node + 0x11u) & 0x10u) != 0u) {
        put(rt, frame.at(0x3Cu), loop_value);
        put(rt, frame.at(0x38u), 0u);
    }
    if ((u8_at(rt, node + 0x11u) & 0x20u) != 0u) {
        put(rt, frame.at(0x3Cu), 0xFFFFFFFFu);
        put(rt, frame.at(0x38u), 0xFFFFFFFFu);
    }
    put(rt, frame.at(0x50u), bit_field(u8_at(rt, node + 0x11u), 6u, 1u));

    const u32 result = call(rt, ctx, 0x08AE70C0u, {object, context, kind, static_cast<u32>(voices), frame.at(0u)});
    if (result == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, result + 0x3Cu, word(rt, frame.at(0x30u)));
    u32 layer = 0u;
    u32 source = 0u;
    for (s32 remaining = voices; remaining > 0; --remaining) {
        const u32 voice = result + 0x38u + static_cast<u32>(voices - remaining) * 2u;
        put(rt, frame.at(0x1Cu), layer);
        put(rt, frame.at(0x2Cu), word(rt, record + 0x30u + source * 4u));
        const u32 id = static_cast<u32>(s16_at(rt, voice));
        layer += layer_step;
        source += source_step;
        call(rt, ctx, 0x08AEF874u, {id, 0u, frame.at(0u), 0u});
        call(rt, ctx, 0x08AEF874u, {static_cast<u32>(s16_at(rt, voice)), 7u, 0u, 0u});
    }
    put16(rt, result + 0x48u, u16_at(rt, record + 0x18u));
    put16(rt, result + 0x4Au, u16_at(rt, record + 0x1Au));
    const s32 samples = signed_of(word(rt, record + 0xCu) << 12);
    put16(rt, result + 0x4Cu, static_cast<u32>(samples / 44100));
    if ((word(rt, record) & 4u) != 0u) {
        const u32 converted = call(rt, ctx, 0x08ADCEC4u, {kind, mode, result + 0x30u});
        put(rt, result + 0x2Cu, converted);
    }
    put(rt, result + 0x54u, word(rt, frame.at(0x38u)));
    const u32 loop_end = word(rt, frame.at(0x3Cu));
    put(rt, result + 0x28u, record);
    put(rt, result + 0x58u, loop_end);
    give(ctx, result);
}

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
        const u32 function = word(rt, entry + 0x10u);
        if (function != 0u) {
            s32 replacement = -1;
            if (sub != 0u) replacement = signed_of(call(rt, ctx, 0x08AE9798u, {header, key}));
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

} // namespace st_08AE7618
} // namespace gt::game

GT_DECOMP(0x08AE7618u, gt::game::st_08AE7618::func_08AE7618, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9CD8u, gt::game::st_08AE7618::func_08AE9CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08AEC210u, gt::game::st_08AE7618::func_08AEC210, gt::ReturnKind::Word);
