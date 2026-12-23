// Structured rewrites of functions from 08AE85E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE85E8 {

using namespace gt::game::structured;

// (self, message): looks up the node for message[0] through 0x08AE655C and calls the handler table entry D_08CDFDBC + kind*4 for the
// kind message[0] when kind < 0x16; v1 = (kind < 0x16), v0 = 0 without a node, the entry address for a kind >= 0x16, else the call's.
void func_08AE85E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 message = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 kind = word(rt, message);
    const u32 node = call(rt, ctx, 0x08AE655Cu, {self, 0x08C91A1Cu});
    const u32 entry = 0x08CDFDBCu + kind * 4u;
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, entry);
    if (kind >= 0x16u) return;
    call(rt, ctx, word(rt, entry), {node, message});
}

// (self, amount): walks the parent chain from self+4's node, adds amount to each node's float +0x1C and calls 0x08AE6DCC on it when
// the new sum exceeds its float +0x20, else 0x08AE6920 with the interpolated point. Answers 1 without a chain.
void func_08AE86F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = word(rt, self + 4u);
    u32 node = signed_of(word(rt, first + 8u)) < 0 ? 0u : first;
    if (node == 0u) {
        give(ctx, 1u);
        return;
    }
    do {
        const float sum = float_at(rt, node + 0x1Cu) + amount;
        const u32 parent = word(rt, node + 4u);
        const u32 next = signed_of(word(rt, parent + 8u)) < 0 ? 0u : parent;
        const float limit = float_at(rt, node + 0x20u);
        if (limit < sum) {
            put_float(rt, node + 0x1Cu, sum);
            call(rt, ctx, 0x08AE6DCCu, {node});
        } else {
            put_float(rt, node + 0x1Cu, sum);
            const float start = static_cast<float>(s16_at(rt, node + 0x18u));
            const float end = static_cast<float>(s16_at(rt, node + 0x16u));
            const float factor = float_at(rt, node + 0x24u);
            const float point = start + psp_mul(psp_mul(end - start, sum), factor);
            const u32 field = word(rt, node + 0x10u);
            const u32 half = static_cast<u32>(s16_at(rt, node + 0x14u));
            const u32 rounded = static_cast<u32>(gt::trunc_word(point));
            call(rt, ctx, 0x08AE6920u, {field, half, rounded});
        }
        node = next;
    } while (node != 0u);
}

// (object): collects the flags of the object's entries (+0x38, 2 bytes apart, signed byte count at +0x36) through 0x08AE9EB8 into a frame
// word, adds 0x40 to it when bit 1 is set, and with a non-negative first entry and +0x28 set runs 0x08AE9EFC and 0x08AE1D6C to
// update +0x3C. Answers the frame word.
void func_08AE8EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 flags_at = frame.at(0u);
    put(rt, flags_at, 0u);
    u32 count = 0u;
    if (static_cast<s32>(s8_at(rt, object + 0x36u)) > 0) {
        u32 entry = object + 0x38u;
        s32 value = s16_at(rt, entry);
        for (;;) {
            count += 1u;
            entry += 2u;
            if (value >= 0) {
                call(rt, ctx, 0x08AE9EB8u, {static_cast<u32>(value), u8_at(rt, object + 0x36u)});
                put(rt, flags_at, word(rt, flags_at) | given(ctx));
            }
            if (static_cast<s32>(count) >= static_cast<s32>(s8_at(rt, object + 0x36u))) break;
            value = s16_at(rt, entry);
        }
    }
    const u32 flags = word(rt, flags_at);
    if ((flags & 2u) != 0u) put(rt, flags_at, flags | 0x40u);
    if (static_cast<s32>(s8_at(rt, object + 0x36u)) > 0) {
        const s32 first = s16_at(rt, object + 0x38u);
        if (first >= 0 && word(rt, object + 0x28u) != 0u) {
            call(rt, ctx, 0x08AE9EFCu, {static_cast<u32>(first)});
            const u32 link = word(rt, object + 0x10u);
            const u32 owner = word(rt, link + 0x10u);
            const u32 context = word(rt, owner + 8u);
            const u32 value54 = word(rt, object + 0x54u);
            const u32 value58 = word(rt, object + 0x58u);
            const u32 value2c = word(rt, object + 0x2Cu);
            const u32 value30 = word(rt, object + 0x30u);
            const u32 value3c = word(rt, object + 0x3Cu);
            const u32 extra = given(ctx);
            call(rt, ctx, 0x08AE1D6Cu, {context, value54, value58, value2c, value30, value3c, extra, flags_at});
            put(rt, object + 0x3Cu, given(ctx));
        }
    }
    give(ctx, word(rt, flags_at));
}

// (array, text, fallback): index of the first null-terminated pointer array element whose guest::strcmp(element, text) is 0,
// or fallback when none matches or the array is empty.
void func_08AEA0F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 fallback = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 index = 0u;
    if (word(rt, array) != 0u) {
        for (;;) {
            const u32 element = word(rt, array + index * 4u);
            const u32 result = call(rt, ctx, guest::strcmp, {element, text});
            const u32 current = index;
            index += 1u;
            if (result == 0u) {
                give(ctx, current);
                return;
            }
            if (word(rt, array + index * 4u) == 0u) break;
        }
    }
    give(ctx, fallback);
}

// (a0, target, value): runs 0x08AEA178(a0, frame[0x20], 0x20, 0x08C91D1C) and, when target is not null, stores value there, or the
// result of 0x08B77BFC(frame[0x20]) when the frame byte is set. Answers the result of 0x08AEA178.
void func_08AEA204(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 result = call(rt, ctx, 0x08AEA178u, {arg, frame.at(0u), 0x20u, 0x08C91D1Cu});
    if (target != 0u) {
        u32 stored = value;
        if (s8_at(rt, frame.at(0u)) != 0) stored = call(rt, ctx, 0x08B77BFCu, {frame.at(0u)});
        put(rt, target, stored);
    }
    give(ctx, result);
}

// Tears down the game-state block 0x08D41AD0 when its first word is set: 0x08AE94DC, the +0x8C entries at +0x3C (stride 0x28)
// through 0x08AEBCB8, 0x08AECD60 / 0x08AEC1A4 per +0x468 / +0x498, 0x08AEFF5C, 0x08AEE490, 0x08B82FFC, closes +0x10 and the +0xC
// handle, and zeroes the 0x568 bytes with guest::memset.
void func_08AEB3BC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBase = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, kBase) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08AE94DCu);
    put(rt, kBase + 0x90u, 0u);
    if (signed_of(word(rt, kBase + 0x8Cu)) > 0) {
        u32 index = 0u;
        u32 entry = kBase + 0x3Cu;
        do {
            call(rt, ctx, 0x08AEBCB8u, {entry});
            index += 1u;
            entry += 0x28u;
        } while (signed_of(index) < signed_of(word(rt, kBase + 0x8Cu)));
    }
    if (word(rt, kBase + 0x468u) != 0u) call(rt, ctx, 0x08AECD60u);
    if (word(rt, kBase + 0x498u) != 0u) call(rt, ctx, 0x08AEC1A4u);
    call(rt, ctx, 0x08AEFF5Cu);
    call(rt, ctx, 0x08AEE490u);
    call(rt, ctx, 0x08B82FFCu);
    call(rt, ctx, 0x08C7AA38u, {kBase + 0x10u});
    const s32 handle = signed_of(word(rt, kBase + 0xCu));
    if (handle >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {static_cast<u32>(handle)});
        put(rt, kBase + 0xCu, 0xFFFFFFFFu);
    }
    call(rt, ctx, guest::memset, {kBase, 0u, 0x568u});
}

// Calls 0x08C7A8B0(0x08D41AE0, 1, 0).
void func_08AEB7BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7A8B0u, {0x08D41AE0u, 1u, 0u});
}

// (record, handle, name, value, count, t1, t2): fills the task record, allocates its buffer (count*8 + 0x40 through 0x08AD84B4), creates
// the thread 0x08C7AA18 and starts it with 0x08C7A9D0(thread, 0x28, record); answers 1 when started, else reports and cleans up.
void func_08AEBB0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 handle_in = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 value_a3 = argument(ctx, 3);
    const u32 count = argument(ctx, 4);
    const u32 value_t1 = argument(ctx, 5);
    const u32 value_t2 = argument(ctx, 6);
    GuestFrame frame(ctx, 0x10u);
    put(rt, record + 4u, handle_in);
    put(rt, record + 0xCu, 0xFFFFFFFFu);
    put(rt, record + 0x14u, value_a3);
    put(rt, record + 0x18u, value_t1);
    put(rt, record + 0x1Cu, value_t2);
    put(rt, record + 8u, name);
    put(rt, record + 0x10u, count);
    const auto report = [&](u32 line, u32 message) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message});
        }
    };
    const u32 buffer = call(rt, ctx, 0x08AD84B4u, {(count << 3) + 0x40u, 1u});
    put(rt, record + 0x20u, buffer);
    if (buffer != 0u) {
        put(rt, record + 0x24u, (buffer + 0x3Fu) & ~0x3Fu);
        const u32 thread = call(rt, ctx, 0x08C7AA18u, {0x08C91FC8u, 0x08AEBD10u, name, word(rt, 0x08D41B64u), 0u, 0u});
        put(rt, record + 0xCu, thread);
        if (signed_of(thread) < 0) {
            report(0x43Au, 0x08C91FF4u);
        } else {
            if (call(rt, ctx, 0x08C7A9D0u, {thread, 0x28u, record}) == 0u) {
                put(rt, record, 1u);
                give(ctx, 1u);
                return;
            }
            report(0x440u, 0x08C91FD8u);
        }
    } else {
        report(0x42Au, 0x08C91FACu);
    }
    if (word(rt, record + 0x20u) != 0u) {
        call(rt, ctx, 0x08AD85C8u, {word(rt, record + 0x20u)});
        put(rt, record + 0x24u, 0u);
        put(rt, record + 0x20u, 0u);
    }
    const u32 thread = word(rt, record + 0xCu);
    if (signed_of(thread) >= 0) {
        call(rt, ctx, 0x08C7AAA0u, {thread});
        put(rt, record + 0xCu, 0xFFFFFFFFu);
    }
    give(ctx, 0u);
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
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message, mode});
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
    u32 index = 0u;
    for (;;) {
        const u32 occupied = u8_at(rt, entry + 0x38u);
        index += 1u;
        found = entry;
        entry += 0x60B0u;
        if (occupied == 0u) break;
        if (index >= count) {
            fail(0x975u, 0x08C92320u);
            return;
        }
    }
    put(rt, found + 8u, owner);
    call(rt, ctx, 0x08AE0BACu, {owner, 0u, 0u, 0u, 0u, found + 0xCu});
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

// (owner, param_1..t3): shifts the arguments up one register (a1 = 1, t3 on the stack) and calls 0x08AED688(owner, 1, a1, a2, a3, t0, t1, t2).
void func_08AED9D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 param_1 = argument(ctx, 1);
    const u32 param_2 = argument(ctx, 2);
    const u32 param_3 = argument(ctx, 3);
    const u32 value_t0 = argument(ctx, 4);
    const u32 value_t1 = argument(ctx, 5);
    const u32 value_t2 = argument(ctx, 6);
    const u32 value_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), value_t3);
    call(rt, ctx, 0x08AED688u, {owner, 1u, param_1, param_2, param_3, value_t0, value_t1, value_t2});
}

} // namespace st_08AE85E8
} // namespace gt::game

GT_DECOMP(0x08AE85E8u, gt::game::st_08AE85E8::func_08AE85E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE86F8u, gt::game::st_08AE85E8::func_08AE86F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE8EACu, gt::game::st_08AE85E8::func_08AE8EAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AEA0F0u, gt::game::st_08AE85E8::func_08AEA0F0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEA204u, gt::game::st_08AE85E8::func_08AEA204, gt::ReturnKind::Word);
GT_DECOMP(0x08AEB3BCu, gt::game::st_08AE85E8::func_08AEB3BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AEB7BCu, gt::game::st_08AE85E8::func_08AEB7BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AEBB0Cu, gt::game::st_08AE85E8::func_08AEBB0C, gt::ReturnKind::Word);
GT_DECOMP(0x08AED688u, gt::game::st_08AE85E8::func_08AED688, gt::ReturnKind::Word);
GT_DECOMP(0x08AED9D0u, gt::game::st_08AE85E8::func_08AED9D0, gt::ReturnKind::Word);
