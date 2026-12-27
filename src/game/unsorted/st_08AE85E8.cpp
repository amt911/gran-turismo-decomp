// Structured rewrites of functions from 08AE85E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, message): looks up the node for message[0] through 0x08AE655C and calls the handler table entry D_08CDFDBC + kind*4 for the
// kind message[0] when kind < 0x16; v1 = (kind < 0x16), v0 = 0 without a node, the entry address for a kind >= 0x16, else the call's.
GT_FUNCTION(0x08AE85E8u, func_08AE85E8, Word, (Game &game, u32 self, Ptr<Object_08AE4568_1> message)) {
    Frame frame(game, 0x10u);
    const u32 kind = message->f0;
    const u32 node = func_08AE655C(game, self, 0x08C91A1Cu);
    const Ptr<u32> entry = 0x08CDFDBCu + kind * 4u;
    if (node == 0u) {
        return 0u;
    }
    if (kind >= 0x16u) return entry;
    return call_pointer(game, *entry, {node, message}).v0;
}

// (self, amount): walks the parent chain from self+4's node, adds amount to each node's float +0x1C and calls 0x08AE6DCC on it when
// the new sum exceeds its float +0x20, else 0x08AE6920 with the interpolated point. Answers 1 without a chain.
GT_FUNCTION(0x08AE86F8u, func_08AE86F8, Void, (Game &game, Ptr<Object_08AE86F8> self, float amount)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08AE6DCC> first = self->f4;
    Ptr<Object_08AE6DCC> node = signed_of(first->f8) < 0 ? nullptr : first;
    if (node == 0u) {
        return;
    }
    do {
        const float sum = node->f1C + amount;
        const Ptr<Object_08AE6DCC> parent = node->f4;
        const Ptr<Object_08AE6DCC> next = signed_of(parent->f8) < 0 ? nullptr : parent;
        const float limit = node->f20;
        if (limit < sum) {
            node->f1C = sum;
            func_08AE6DCC(game, node);
        } else {
            node->f1C = sum;
            const float start = static_cast<float>(node->f18);
            const float end = static_cast<float>(node->f16);
            const float factor = node->f24;
            const float point = start + psp_mul(psp_mul(end - start, sum), factor);
            const Ptr<s16> field = node->f10;
            const u32 half = static_cast<u32>(node->f14);
            const u32 rounded = static_cast<u32>(gt::trunc_word(point));
            func_08AE6920(game, field, half, rounded);
        }
        node = next;
    } while (node != 0u);
}

// (object): collects the flags of the object's entries (+0x38, 2 bytes apart, signed byte count at +0x36) through 0x08AE9EB8 into a frame
// word, adds 0x40 to it when bit 1 is set, and with a non-negative first entry and +0x28 set runs 0x08AE9EFC and 0x08AE1D6C to
// update +0x3C. Answers the frame word.
GT_FUNCTION(0x08AE8EACu, func_08AE8EAC, Word, (Game &game, Ptr<Object_08AE8EAC> object)) {
    Frame frame(game, 0x20u);
    const u32 flags_at = frame.at(0u);
    put(game, flags_at, 0u);
    u32 count = 0u;
    if (static_cast<s32>(object->f36) > 0) {
        Ptr<s16> entry = address_of(object->f38);
        s32 value = *entry;
        for (;;) {
            count += 1u;
            ++entry;
            if (value >= 0) {
                const u32 answer = func_08AE9EB8(game, static_cast<u32>(value));
                put(game, flags_at, word(game, flags_at) | answer);
            }
            if (static_cast<s32>(count) >= static_cast<s32>(object->f36)) break;
            value = *entry;
        }
    }
    const u32 flags = word(game, flags_at);
    if ((flags & 2u) != 0u) put(game, flags_at, flags | 0x40u);
    if (static_cast<s32>(object->f36) > 0) {
        const s32 first = object->f38;
        if (first >= 0 && object->f28 != 0u) {
            const u32 answer_2 = func_08AE9EFC(game, static_cast<u32>(first));
            const Ptr<Object_08AE8EAC_link> link = object->f10;
            const Ptr<Object_08AE8EAC_owner> owner = link->f10;
            const u32 context = owner->f8;
            const u32 value54 = object->f54;
            const u32 value58 = object->f58;
            const Ptr<Object_08AE1D6C_3> value2c = object->f2C;
            const u32 value30 = object->f30;
            const u32 value3c = object->f3C;
            const u32 extra = answer_2;
            const u32 answer_3 = func_08AE1D6C(game, context, value54, value58, value2c, value30, value3c, extra, flags_at);
            object->f3C = answer_3;
        }
    }
    return word(game, flags_at);
}

// (array, text, fallback): index of the first null-terminated pointer array element whose guest::strcmp(element, text) is 0,
// or fallback when none matches or the array is empty.
GT_FUNCTION(0x08AEA0F0u, func_08AEA0F0, Word, (Game &game, Ptr<u32> array, Ptr<u8> text, u32 fallback)) {
    Frame frame(game, 0x20u);
    u32 index = 0u;
    if (*array != 0u) {
        for (;;) {
            const Ptr<u8> element = array[index];
            const u32 result = gt_libc_strcmp(game, element, text);
            const u32 current = index;
            index += 1u;
            if (result == 0u) {
                return current;
            }
            if (array[index] == 0u) break;
        }
    }
    return fallback;
}

// (a0, target, value): runs 0x08AEA178(a0, frame[0x20], 0x20, 0x08C91D1C) and, when target is not null, stores value there, or the
// result of 0x08B77BFC(frame[0x20]) when the frame byte is set. Answers the result of 0x08AEA178.
GT_FUNCTION(0x08AEA204u, func_08AEA204, Word, (Game &game, Ptr<s8> arg, Ptr<Object_08AEA204_1> target, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 result = func_08AEA178(game, arg, frame.at(0u), 0x20u, 0x08C91D1Cu);
    if (target != 0u) {
        u32 stored = value;
        if (s8_at(game, frame.at(0u)) != 0) stored = func_08B77BFC(game, frame.at(0u));
        target->f0 = stored;
    }
    return result;
}

// Tears down the game-state block 0x08D41AD0 when its first word is set: 0x08AE94DC, the +0x8C entries at +0x3C (stride 0x28)
// through 0x08AEBCB8, 0x08AECD60 / 0x08AEC1A4 per +0x468 / +0x498, 0x08AEFF5C, 0x08AEE490, 0x08B82FFC, closes +0x10 and the +0xC
// handle, and zeroes the 0x568 bytes with guest::memset.
GT_FUNCTION(0x08AEB3BCu, func_08AEB3BC, Void, (Game &game)) {
    constexpr u32 kBase = 0x08D41AD0u;
    Frame frame(game, 0x20u);
    if (word(game, kBase) == 0u) {
        return;
    }
    func_08AE94DC(game);
    put(game, kBase + 0x90u, 0u);
    if (signed_of(word(game, kBase + 0x8Cu)) > 0) {
        u32 index = 0u;
        Ptr<Object_08AEBCB8> entry = kBase + 0x3Cu;
        do {
            func_08AEBCB8(game, entry);
            index += 1u;
            ++entry;
        } while (signed_of(index) < signed_of(word(game, kBase + 0x8Cu)));
    }
    if (word(game, kBase + 0x468u) != 0u) func_08AECD60(game);
    if (word(game, kBase + 0x498u) != 0u) func_08AEC1A4(game);
    func_08AEFF5C(game);
    func_08AEE490(game);
    func_08B82FFC(game);
    call_address(game, 0x08C7AA38u, {kBase + 0x10u});
    const s32 handle = signed_of(word(game, kBase + 0xCu));
    if (handle >= 0) {
        call_address(game, 0x08C7A9E0u, {static_cast<u32>(handle)});
        put(game, kBase + 0xCu, 0xFFFFFFFFu);
    }
    gt_libc_memset(game, kBase, 0u, 0x568u);
}

// Calls 0x08C7A8B0(0x08D41AE0, 1, 0).
GT_FUNCTION(0x08AEB7BCu, func_08AEB7BC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7A8B0u, {0x08D41AE0u, 1u, 0u}).v0;
}

// (record, handle, name, value, count, t1, t2): fills the task record, allocates its buffer (count*8 + 0x40 through 0x08AD84B4), creates
// the thread 0x08C7AA18 and starts it with 0x08C7A9D0(thread, 0x28, record); answers 1 when started, else reports and cleans up.
GT_FUNCTION(0x08AEBB0Cu, func_08AEBB0C, Word,
            (Game &game, Ptr<Object_08AEBB0C> record, u32 handle_in, u32 name, u32 value_a3, u32 count, u32 value_t1, u32 value_t2)) {
    Frame frame(game, 0x10u);
    record->f4 = handle_in;
    record->fC = 0xFFFFFFFFu;
    record->f14 = value_a3;
    record->f18 = value_t1;
    record->f1C = value_t2;
    record->f8 = name;
    record->f10 = count;
    const auto report = [&](u32 line, u32 message) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, line, message);
        }
    };
    const u32 buffer = func_08AD84B4(game, (count << 3) + 0x40u, 1u);
    record->f20 = buffer;
    if (buffer != 0u) {
        record->f24 = (buffer + 0x3Fu) & ~0x3Fu;
        const u32 thread = call_address(game, 0x08C7AA18u, {0x08C91FC8u, 0x08AEBD10u, name, word(game, 0x08D41B64u), 0u, 0u}).v0;
        record->fC = thread;
        if (signed_of(thread) < 0) {
            report(0x43Au, 0x08C91FF4u);
        } else {
            if (call_address(game, 0x08C7A9D0u, {thread, 0x28u, record}).v0 == 0u) {
                record->f0 = 1u;
                return 1u;
            }
            report(0x440u, 0x08C91FD8u);
        }
    } else {
        report(0x42Au, 0x08C91FACu);
    }
    if (record->f20 != 0u) {
        func_08AD85C8(game, record->f20);
        record->f24 = 0u;
        record->f20 = 0u;
    }
    const u32 thread = record->fC;
    if (signed_of(thread) >= 0) {
        call_address(game, 0x08C7AAA0u, {thread});
        record->fC = 0xFFFFFFFFu;
    }
    return 0u;
}

// (owner, param_1..t3): shifts the arguments up one register (a1 = 1, t3 on the stack) and calls 0x08AED688(owner, 1, a1, a2, a3, t0, t1, t2).
GT_FUNCTION(0x08AED9D0u, func_08AED9D0, Word,
            (Game &game, u32 owner, u32 param_1, u32 param_2, u32 param_3, u32 value_t0, u32 value_t1, u32 value_t2, u32 value_t3)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), value_t3);
    return func_08AED688(game, owner, 1u, param_1, param_2, param_3, value_t0, value_t1, value_t2);
}

} // namespace gt::game
