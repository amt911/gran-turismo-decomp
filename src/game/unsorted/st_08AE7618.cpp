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

// (owner, param_1, mode, param_3, t0, t1, t2, t3, stack_arg): takes the first free 0x60B0-byte entry (byte +0x38 clear) from the 0x08D41AD0
// table, initialises it from the arguments and the mode's flag pair (0x1001/0x2000 for 0x34/0x42/0x69/0x84, else 0x1000/0x4000),
// and answers its +4 word; an unknown mode or a full table reports through 0x08AD83B8 and answers -1.
void func_08AED688(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 param_1 = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 param_3 = argument(ctx, 3);
    const u32 value_t0 = argument(ctx, 4);
    const u32 value_t1 = argument(ctx, 5);
    const u32 value_t2 = argument(ctx, 6);
    const u32 value_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    const u32 stack_arg = word(rt, frame.at(0x40u));
    const auto fail = [&](u32 line, u32 message) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message, mode, 0u});
        }
        give(ctx, 0xFFFFFFFFu);
    };
    u32 flags;
    u32 extra;
    if (mode == 0x34u || mode == 0x42u || mode == 0x69u || mode == 0x84u) {
        flags = 0x1001u;
        extra = 0x2000u;
    } else if (mode == 0x20u || mode == 0x30u || mode == 0x40u || mode == 0x60u || mode == 0x80u || mode == 0xA0u ||
               mode == 0xC0u || mode == 0x100u || mode == 0x140u || mode == 0x160u) {
        flags = 0x1000u;
        extra = 0x4000u;
    } else {
        fail(0x968u, 0x08C92304u);
        return;
    }
    const u32 flags_at = frame.at(0u);
    const u32 extra_at = frame.at(4u);
    put(rt, flags_at, flags);
    put(rt, extra_at, extra);
    const u32 count = word(rt, 0x08D41AD0u + 0x47Cu);
    if (signed_of(count) <= 0) {
        fail(0x975u, 0x08C92320u);
        return;
    }
    u32 entry = word(rt, 0x08D41AD0u + 0x478u);
    u32 found = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 occupied = u8_at(rt, entry + 0x38u);
        found = entry;
        entry += 0x60B0u;
        if (occupied == 0u) break;
        if (index + 1u == count) {
            fail(0x975u, 0x08C92320u);
            return;
        }
    }
    put(rt, found + 8u, owner);
    call(rt, ctx, 0x08AE0BACu, {owner, 0u, 0u, 0u, found + 0xCu, found + 0xCu});
    put(rt, found + 0x20u, value_t0);
    put(rt, found + 0x24u, value_t1);
    put(rt, found + 0x28u, value_t2);
    put8(rt, found + 0x38u, 0u);
    put16(rt, found + 0x30u, word(rt, flags_at));
    put16(rt, found + 0x32u, mode);
    put8(rt, found + 0x35u, param_3);
    put8(rt, found + 0x36u, param_1);
    put8(rt, found + 0x3Eu, value_t3);
    put16(rt, found + 0x42u, 0x1000u);
    put(rt, found + 0x2Cu, 0xFFFFFFFFu);
    put8(rt, found + 0x34u, 0xFFu);
    put8(rt, found + 0x37u, 0u);
    put8(rt, found + 0x39u, 0u);
    put8(rt, found + 0x3Au, 0u);
    put8(rt, found + 0x3Bu, 0u);
    put8(rt, found + 0x3Cu, 0u);
    put8(rt, found + 0x3Du, 0u);
    put16(rt, found + 0x40u, 0x1000u);
    if (signed_of(stack_arg) < 0) {
        put(rt, found + 0x2084u, (found + 0x83u) & ~0x3Fu);
        put(rt, found + 0x2088u, 0x2000u);
        put(rt, found + 0x208Cu, 0xFFFFFFFFu);
    } else {
        call(rt, ctx, 0x08ADA4D8u, {stack_arg});
        put(rt, found + 0x208Cu, stack_arg);
        call(rt, ctx, 0x08ADA644u, {stack_arg, 0x40u, 0x40u});
        const u32 first = call(rt, ctx, 0x08ADA6E8u, {stack_arg});
        put(rt, found + 0x2084u, first);
        const u32 second = call(rt, ctx, 0x08ADA718u, {stack_arg});
        put(rt, found + 0x2088u, second);
    }
    put(rt, found + 0x209Cu, 0u);
    put(rt, found + 0x2098u, word(rt, extra_at));
    put(rt, found + 0x60A8u, 0u);
    put(rt, found + 0x60ACu, 0u);
    put16(rt, found + 0x60A4u, 0x1000u);
    put8(rt, found + 0x38u, 1u);
    put(rt, found + 0x2090u, 0u);
    put(rt, found + 0x2094u, 0u);
    put16(rt, found + 0x60A6u, 0u);
    call(rt, ctx, 0x08C7AA08u, {word(rt, found + 0x18u), 1u});
    give(ctx, word(rt, found + 4u));
}

// Reads `length` bytes at `offset` of the file in *handle_slot into `buffer`, retrying (and reopening the file `path` when the drive
// allows it) until all of it arrives or *stop turns non-zero.
void func_08AEE934(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = argument(ctx, 0);
    const u32 handle_slot = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 buffer = argument(ctx, 3);
    const u32 length = argument(ctx, 4);
    const u32 stop = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    const u32 stopped = word(rt, stop);
    const bool has_data = signed_of(length) > 0;
    give(ctx, has_data ? 1u : 0u);
    if (stopped != 0u) return;
    put(rt, frame.at(4u), has_data ? 1u : 0u);
    for (;;) {
        if (call(rt, ctx, 0x08AEE5A0u, {path}) != 0u) {
            call(rt, ctx, 0x08AEE608u);
            if (given(ctx) == 0u) return;
        }
        const u32 handle = word(rt, handle_slot);
        u32 moved = call(rt, ctx, 0x08C7A880u, {handle, 0u, offset, static_cast<u32>(signed_of(offset) >> 31), 0u});
        if (signed_of(given_high(ctx)) >= 0) {
            if (!has_data) {
                moved = 0u;
                give(ctx, 0u);
            } else {
                u32 done = 0u;
                for (;;) {
                    const u32 got = call(rt, ctx, 0x08C7A830u, {handle, buffer + done, length - done});
                    done += got;
                    if (signed_of(got) < 0) {
                        moved = got;
                        break;
                    }
                    if (signed_of(done) >= signed_of(length)) {
                        moved = done;
                        give(ctx, length - done);
                        break;
                    }
                }
            }
        }
        if (moved == length) return;
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xC28u, 0x08C92524u, path, moved});
        }
        bool reopened = false;
        if (signed_of(moved) < 0) {
            if (call(rt, ctx, 0x08AEE5C8u, {path}) != 0u) {
                call(rt, ctx, 0x08AEE8C0u, {path, word(rt, handle_slot), stop});
                call(rt, ctx, 0x08C7A988u, {10000u});
                const u32 old_handle = word(rt, handle_slot);
                put(rt, handle_slot, 0xFFFFFFFFu);
                call(rt, ctx, 0x08AEE744u, {path, handle_slot, frame.at(0u), stop});
                if ((word(rt, 0x08CDFB3Cu) & 4u) != 0u) {
                    call(rt, ctx, 0x08AD8464u, {0x08C92510u, old_handle, word(rt, handle_slot)});
                }
                reopened = true;
            }
        }
        if (!reopened) call(rt, ctx, 0x08AEE6E0u, {stop});
        const u32 stop_now = word(rt, stop);
        give(ctx, stop_now);
        if (stop_now != 0u) return;
    }
}

} // namespace st_08AE7618
} // namespace gt::game

GT_DECOMP(0x08AE7618u, gt::game::st_08AE7618::func_08AE7618, gt::ReturnKind::Word);
GT_DECOMP(0x08AED688u, gt::game::st_08AE7618::func_08AED688, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE934u, gt::game::st_08AE7618::func_08AEE934, gt::ReturnKind::Word);
