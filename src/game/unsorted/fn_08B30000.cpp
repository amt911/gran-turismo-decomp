// Functions from 08B30000 on, in address order.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B301C4 (a0 = an object with a state byte at +4, a lock at +0x8FC and a handle at +0x12A8): func_08B30110(a0)
// first; with the byte at +4 set, the func_08B2E0B0 / func_08B35214 / func_08B344E0 lock sequence, func_08C7AE88,
// func_08B2F17C(0x1800, 1) stored at 0x08D69164, func_08B3457C, and func_08B2E0A4 — which takes the *older*
// answer, the delay slot's `move s1, v0` runs before func_08B35214 (the trap this body keeps). Then the lock at
// +0x8FC, func_08B2F548(a0), the handle -1, and the byte at +4 and the word at +0x14 cleared. Ends in a tail call
// of func_08B3457C(lock).
GT_FUNCTION(0x08B301C4u, func_08B301C4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        func_08B30110(game, self);
        if (u8_at(game, self + 4u) != 0u) {
            const u32 previous = func_08B2E0B0(game);
            const u32 thread = func_08B35214(game);
            gt_libc_page_heap_heap_lock(game, thread);
            call_address(game, 0x08C7AE88u, {thread});
            put(game, 0x08D69164u, func_08B2F17C(game, 0x1800u, 1u));
            gt_libc_page_heap_heap_unlock(game, thread);
            func_08B2E0A4(game, previous);
        }
        gt_libc_page_heap_heap_lock(game, self + 0x8FCu);
        func_08B2F548(game, self);
        put(game, self + 0x12A8u, 0xFFFFFFFFu);
        put8(game, self + 4u, 0u);
        put(game, self + 0x14u, 0u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x8FCu));
}

// 0x08B19FEC: j 0x08B19FB0; lw a0, 0x0(a0)
// 0x08B2E2B8: j 0x08C7A988; nop  (0x08C7A988 is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's a0 unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
GT_FUNCTION(0x08B3027Cu, func_08B3027C, Word, (Game &game, u32 a0)) {
    return func_08B301C4(game, a0);
}

// Under the lock at object+0x8FC, opens on the object the resource described by the configuration block (its kind at +0 is 0, 1 or 2)
// and starts it. Returns 1 when 0x08B2F550 accepted the count at config+8, else 0.
GT_FUNCTION(0x08B30284u, func_08B30284, Word, (Game &game, u32 object, u32 config)) {
    Frame frame(game, 0x50u);
    const u32 lock = object + 0x8FCu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 loaded = [&]() -> u32 {
        if (s32_at(game, object + 0xCu) >= 0) {
            func_08B301C4(game, object);
            if (s32_at(game, object + 0xCu) >= 0) return 0u;
        }
        if (u8_at(game, object + 4u) == 0u) {
            const u32 size = word(game, config + 0x24u) + word(game, config + 0x10u);
            if (func_08B30000(game, object, size) == 0u) return 0u;
        }
        func_08B2F44C(game, object);
        const u32 kind = word(game, config);
        u32 mode = 0u;
        u32 handler = 0u;
        if (kind == 1u) {
            mode = 1u;
            handler = 0x08B315F4u;
            put8(game, object + 5u, 1u);
        } else if (kind == 2u) {
            put8(game, object + 5u, 1u);
            handler = 0x08B30DA0u;
            mode = 3u;
        } else if (kind == 0u) {
            handler = 0x08B30F78u;
            mode = 2u;
            put8(game, object + 5u, 0u);
        } else {
            return 0u;
        }
        put(game, frame.at(0u), handler);
        const u32 handle = call_address(game, 0x08C7AEA8u,
                                        {mode, word(game, config + 4u), u16_at(game, config + 0xCu), word(game, config + 0x10u),
                                         word(game, config + 0x14u), word(game, config + 0x18u), word(game, config + 0x1Cu),
                                         word(game, config + 0x20u)}).v0;
        if (signed_of(handle) < 0) return 0u;
        s32 first = s32_at(game, config + 0x2Cu);
        s32 second = s32_at(game, config + 0x34u);
        if (first < 0xC00) first = signed_of(static_cast<u32>(first) + 0xC00u);
        if (second == 0) second = 0xC00;
        const u64 base = func_08B2E05C(game);
        const u32 bytes = word(game, config + 0x44u) * 1000u;
        put(game, object + 0xCu, handle);
        const u32 base_low = static_cast<u32>(base);
        const u32 end_low = base_low + bytes;
        const u32 bytes_sign = static_cast<u32>(signed_of(bytes) >> 31);
        const u32 carry = end_low < base_low ? 1u : 0u;
        const u32 end_high = static_cast<u32>(base >> 32) + bytes_sign + carry;
        put(game, object + 0x12B0u, end_low);
        put(game, object + 0x12B4u, end_high);
        const u32 previous = func_08B2E0B0(game);
        const u32 heap = func_08B35214(game);
        gt_libc_page_heap_heap_lock(game, heap);
        const u32 block_slot = object + 0x964Cu;
        const u32 old_block = word(game, block_slot);
        put(game, frame.at(0x10u), 0u);
        call_address(game, 0x08C7A950u, {old_block, frame.at(0x10u)});
        func_08B2F1B4(game, block_slot);
        const u32 started = call_address(game, 0x08C7AE98u,
                                         {word(game, object + 0xCu), word(game, config + 0x28u), static_cast<u32>(first),
                                          word(game, config + 0x30u), static_cast<u32>(second), word(game, config + 0x38u),
                                          word(game, config + 0x3Cu)}).v0;
        if (signed_of(started) < 0) {
            const u32 block = func_08B2F17C(game, 0x4C00u, 0u);
            put(game, block_slot, block);
        } else {
            func_08B35220(game, word(game, frame.at(0x10u)), 0x4C00u);
        }
        gt_libc_page_heap_heap_unlock(game, heap);
        func_08B2E0A4(game, previous);
        if (signed_of(started) >= 0) {
            if (word(game, config) == 1u) {
                const u32 key_low = word(game, object + 0xA0u);
                const u32 key_high = word(game, object + 0xA4u);
                put(game, object + 0x12A8u, 0u);
                put(game, object + 0x928u, key_low);
                put(game, object + 0x92Cu, key_high);
                put(game, object + 0x930u, 0u);
            } else {
                put(game, object + 0x12A8u, 0xFFFFFFFFu);
            }
            if (func_08B2F550(game, object, word(game, config + 8u)) != 0u) {
                put8(game, object + 7u, u8_at(game, config + 0x40u));
                put(game, object + 0x10u, word(game, config + 4u));
                if (word(game, config) == 1u) func_08B2F690(game, object);
                return 1u;
            }
        }
        func_08B30110(game, object);
        return 0u;
    }();
    gt_libc_page_heap_heap_unlock(game, lock);
    return loaded;
}

// A read/write request at the 64-bit offset: with the caller's direct byte (entry sp +0) it goes to 0x08B30538; otherwise 0x08B2F704 is
// asked first, then a message built on the stack is sent on the handle at self+0xC and the offset noted in the first free of 16 slots at
// self+0x95B8. The caller's word at entry sp +4 points to a byte set when the send answers 0x80410818 and `flag` is clear.
GT_FUNCTION(0x08B30660u, func_08B30660, Word, (Game &game, u32 self, u32, u32 low, u32 high, u32 data, u32 size, u32 extra, u32 flag_word)) {
    VariableFrame frame(game, 0x60u);
    const Frame slots(game, 0u);  // the fixed frame again, as the type that the saved registers take
    const SavedAndReloaded saved(
        game, slots,
        {{30u, 0x4Cu}, {22u, 0x48u}, {21u, 0x44u}, {20u, 0x40u}, {19u, 0x3Cu}, {18u, 0x38u}, {31u, 0x50u}, {17u, 0x34u}, {16u, 0x30u}});
    u32 flag = flag_word & 0xFFu;
    const u32 handle = word(game, self + 0xCu);
    const u32 done = word(game, frame.at(0x64u));
    put(game, frame.at(0x18u), extra);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    const u32 direct = u8_at(game, frame.at(0x60u));
    if (signed_of(handle) < 0) return 0u;
    u32 second = 0u;
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    if ((low & 1u) != 0u) {
        second = 0xFFFFFFFFu;
        put(game, frame.at(8u), 0xFFFFFFFFu);
        put(game, frame.at(0xCu), 0xFFFFFFFFu);
        put(game, frame.at(0x10u), low & ~1u);
        put(game, frame.at(0x14u), high);
    } else if (u8_at(game, self + 5u) == 0u) {
        const u32 next_low = word(game, self + 0xA8u);
        const u32 next_high = word(game, self + 0xACu);
        put(game, frame.at(8u), low);
        put(game, frame.at(0xCu), high);
        put(game, frame.at(0x10u), next_low);
        put(game, frame.at(0x14u), next_high);
    }
    const u32 position = word(game, frame.at(0x10u));
    const bool fits = signed_of(size) < 0x401;
    VisibleRegisters visible(game);
    visible.set(0u, position);
    visible.set(2u, self);
    visible.set(3u, flag);
    visible.set(4u, size);
    visible.set(5u, data);
    visible.set(6u, done);
    visible.set(8u, frame.at(0u));
    if (direct != 0u) {
        if (!fits) return 0u;
        return func_08B30538(game, self, second, position, word(game, frame.at(0x14u)), data, size, word(game, frame.at(0x18u)));
    }
    const u32 position_high = word(game, frame.at(0x14u));
    if (flag != 0u) flag = fits ? 1u : 0u;
    visible.set(1u, position_high);
    visible.set(3u, flag);
    // 0x08B2F704 reads its arguments from the registers
    if (call_address(game, 0x08B2F704u, {self, second, position, position_high}).v0 != 0u) {
        if (flag == 0u) return 0u;
        return func_08B30538(game, self, later_argument(game, 1u), position, position_high, data, size, word(game, frame.at(0x18u)));
    }
    const u32 mode = word(game, frame.at(0x18u));
    const u32 message = frame.alloca_bytes(size, 0x2Au, 4u);  // from here on the callees run below the message
    const u32 key_low = word(game, frame.at(8u));
    put(game, message, mode);
    const u32 key_high = word(game, frame.at(0xCu));
    put(game, message + 4u, key_low);
    put(game, message + 8u, key_high);
    const u32 length = size + 0xCu;
    visible.set(1u, length);
    put(game, frame.at(0u), word(game, frame.at(0x10u)));
    put16(game, frame.at(4u), u16_at(game, frame.at(0x14u)));
    gt_libc_memcpy(game, message + 0xCu, data, size);
    const GuestResult sent = call_address(game, 0x08C7AEC0u, {word(game, self + 0xCu), frame.at(0u), length, message});
    if (signed_of(sent.v0) < 0) {
        if (sent.v0 != 0x80410818u) return 0u;
        if (flag != 0u) {
            return func_08B30538(game, self, sent.a1, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)), data, size,
                                 word(game, frame.at(0x18u)));
        }
        if (done != 0u) put8(game, done, 1u);
        return 0u;
    }
    if (flag != 0u) gt_libc_page_heap_heap_lock(game, self + 0x8FCu);
    for (u32 index = 0u; index != 0x10u; ++index) {
        const u32 slot = self + 0x95B8u + index * 8u;
        if ((word(game, slot) | word(game, slot + 4u)) != 0u) continue;
        const u32 noted_low = word(game, frame.at(0x10u));
        const u32 noted_high = word(game, frame.at(0x14u));
        put(game, slot, noted_low);
        put(game, slot + 4u, noted_high);
        break;
    }
    if (flag != 0u) gt_libc_page_heap_heap_unlock(game, self + 0x8FCu);
    return 1u;
}

// 0x08B31328 (a0 = the object, a1 = a 6-byte record): the record's word at +0 and its bytes at +4 and +5 are packed into the frame; for each
// of the object's entries (count at +0x8F8) 0x08B2F948 gives the entry, its text is copied to frame + 0x28 by 0x08B79A88 when its word at +4
// is set, and 0x08B30660 is called with the packed record. Returns 0 when the loop ran, else the packed word.
GT_FUNCTION(0x08B31328u, func_08B31328, Void, (Game &game, u32 object, u32 record)) {
    Frame frame(game, 0x150u);
    u32 packed = 0u;
    for (u32 i = 0u; i < 4u; ++i) packed |= static_cast<u32>(u8_at(game, record + i)) << (i * 8u);
    const u32 byte5 = u8_at(game, record + 5u);
    const u32 byte4 = u8_at(game, record + 4u);
    u32 count = word(game, object + 0x8F8u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), packed);
    put8(game, frame.at(0x14u), byte4);
    put8(game, frame.at(0x15u), byte5);
    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    bool more = true;
    while (more) {
        const u32 entry = func_08B2F948(game, object, index);
        const u32 has_text = word(game, entry + 4u);
        ++index;
        if (has_text != 0u) {
            put(game, frame.at(0x18u), word(game, entry));
            put(game, frame.at(0x1Cu), word(game, entry + 4u));
            const u32 high = word(game, entry + 0xA4u);
            const u32 low = word(game, entry + 0xA0u);
            put(game, frame.at(0x24u), high);
            put(game, frame.at(0x20u), low);
            gt_libc_memcpy(game, frame.at(0x28u), entry + 0xA8u, word(game, entry + 4u));
            const u32 length = word(game, frame.at(0x1Cu));
            const u32 first = word(game, frame.at(0x10u));
            const u32 second = word(game, frame.at(0x14u));
            put(game, frame.at(0u), 1u);
            put(game, frame.at(4u), 0u);
            func_08B30660(game, object, entry + 0xA8u, first, second, frame.at(0x18u), length + 0x10u, 3u, 1u);
            count = word(game, object + 0x8F8u);
        }
        more = static_cast<s32>(index) < static_cast<s32>(count);
    }
}

// func_08A5AB58 with other constants:
GT_FUNCTION(0x08B315F4u, func_08B315F4, Word, (Game &game, u32, u32 a1, u32 a2, u32 a3, u32 a4)) {
    return func_08B3141C(game, word(game, 0x08D69160u), a1, a2, a3, a4);
}

// For 0x20 slots at +0x12B0 (stride 0x418): lock a mutex, either poll the slot's descriptor or run
// a timed wait until done or ten failures, clearing the slot and unlocking each time.
GT_FUNCTION(0x08B31600u, func_08B31600, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 mutex = self + 0x8FCu;
    u32 slot = self + 0x12B0u;
    for (u32 i = 0u; i < 0x20u; i += 1u, slot += 0x418u) {
        const u32 field = slot + 8u;
        if (word(game, slot + 0x410u) == 0u) continue;
        const u32 a2 = word(game, slot + 0x8u);
        if (func_08B2F704(game) != 0u) continue;
        const u32 a3b = word(game, slot + 0xCu);
        const u32 t0 = slot + 0x10u;
        const u32 t1 = word(game, slot + 0x410u);
        const u32 t2 = word(game, slot + 0x414u);
        const u32 out = frame.at(0x10u);
        put(game, frame.at(4u), out);
        put8(game, out, 0u);
        put(game, frame.at(0u), 0u);
        if (func_08B30660(game, self, a2, a3b, t0, t1, t2, 0u, 0u) != 0u) {
            gt_libc_page_heap_heap_lock(game, mutex);
            put(game, field, 0u);
            put(game, field + 4u, 0u);
            gt_libc_memset(game, slot + 0x10u, 0u, 0x400u);
            put(game, field + 0x408u, 0u);
            put(game, field + 0x40Cu, 0u);
            put(game, field + 0x410u, 0u);
            gt_libc_page_heap_heap_unlock(game, mutex);
        } else {
            gt_libc_page_heap_heap_lock(game, mutex);
            if (u8_at(game, frame.at(0x10u)) == 0u) {
                const u32 failures = word(game, slot + 0x418u) + 1u;
                put(game, slot + 0x418u, failures);
            }
            if (static_cast<s32>(word(game, slot + 0x418u)) >= 0xA) {
                put(game, field, 0u);
                put(game, field + 4u, 0u);
                gt_libc_memset(game, slot + 0x10u, 0u, 0x400u);
                put(game, field + 0x408u, 0u);
                put(game, field + 0x40Cu, 0u);
                put(game, field + 0x410u, 0u);
            }
            gt_libc_page_heap_heap_unlock(game, mutex);
        }
    }
      // the loop bound
}

GT_FUNCTION(0x08B31950u, func_08B31950, Word, (Game &game, u32, u32 a1)) {
    put8(game, a1, 1u);
    return 1u;
}

// 0x08930844: 0x089306DC(1, 0); v0 = its result.
// 0x08A1C0FC: 0x08B2D584(), then v0 = 0.
// 0x08AE30C0 (a0 = object, a1 = second argument): 0x08ADA9A0(signed half at a0+0x1C, a1), then
// v0 = the unsigned byte at the record it answers.
// 0x08B31960: 0x08C7B1F8(); the `xori v0, v0, 1; sltiu v0, v0, 1` pair answers v0 == 1.
GT_FUNCTION(0x08B31960u, func_08B31960, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 answer = call_address(game, 0x08C7B1F8u, {}).v0;
    return answer == 1u ? 1u : 0u;
}

GT_FUNCTION(0x08B31984u, func_08B31984, Word, (Game &game)) {
    return word(game, 0x08D69168u);
}

GT_FUNCTION(0x08B31990u, func_08B31990, Word, (Game &game)) {
    constexpr u32 kNetMode = 0x08D69168u; return word(game, kNetMode) == 2u ? 1u : 0u; }

// func_08B319A4 / func_08B31990() -> whether the global mode at 0x08D69168 is 1 / 2.
GT_FUNCTION(0x08B319A4u, func_08B319A4, Word, (Game &game)) {
    constexpr u32 kNetMode = 0x08D69168u; return word(game, kNetMode) == 1u ? 1u : 0u; }

// func_08B319B8(this, flag): with flag, the 9 bytes +0xC.. cleared and func_08B7C830(this + 0xC, flag, 9) (tail call).
GT_FUNCTION(0x08B319B8u, func_08B319B8, Void, (Game &game, u32 self, u32 a1)) {
    if (a1 == 0u) return;
    for (u32 k = 0u; k < 9u; ++k) put8(game, self + 12u + k, 0u);
    func_08B7C830(game, self + 12u, a1, 9u);
}

// 0x08B319FC: an import status (0x08C7AEF0(sp)) maps to 0 (anything but 0x80410B08 on failure, a zero word), 3 (0x80410B08)
// or from the word it filled: 1, 2, 4 for other nonzero values.
GT_FUNCTION(0x08B319FCu, func_08B319FC, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    const s32 status = static_cast<s32>(call_address(game, 0x08C7AEF0u, {frame.at(0u)}).v0);
    u32 result = 0u;
    if (status < 0) {
        if (static_cast<u32>(status) == 0x80410B08u) result = 3u;
    } else {
        const u32 kind = word(game, frame.at(0u));
        if (kind == 1u) {
            result = 1u;
        } else if (kind == 2u) {
            result = 2u;
        } else if (kind != 0u) {
            result = 4u;
        }
    }
    return result;
}

// 0x08B32138 (a1 = the output): 0x08C7AF10(sp) answers a status; a negative one leaves v0 = 0. Otherwise the word at
// sp goes to the output, the words at sp + 4 and sp + 8 to +4 and +8, the word at sp + 0x8C to +0xC and the two bytes
// at sp + 0x90 to +0x10 and +0x11 (the `lwl`/`lwr` and `swl`/`swr` pairs are aligned copies), and v0 = 1.
GT_FUNCTION(0x08B32138u, func_08B32138, Word, (Game &game, u32, u32 out)) {
    Frame frame(game, 0xB0u);
    const u32 status = call_address(game, 0x08C7AF10u, {frame.at(0u)}).v0;
    if (static_cast<s32>(status) < 0) {
        return 0u;
    }
    const u32 first = frame.at(0u);
    const u32 second = first + 0x4u;
    const u32 out_second = out + 0x4u;
    const u32 out_tail = out + 0xCu;
    put(game, out, word(game, first));
    put(game, out_second, word(game, second));
    put(game, out_second + 0x4u, word(game, second + 0x4u));
    put(game, out_tail, word(game, frame.at(0x8Cu)));
    put8(game, out_tail + 0x4u, u8_at(game, frame.at(0x90u)));
    put8(game, out_tail + 0x5u, u8_at(game, frame.at(0x91u)));
    return 1u;
}

GT_FUNCTION(0x08B322C4u, func_08B322C4, Void, (Game &)) {
}

// Sets the status fields from the error code and the mode; answers 2.
GT_FUNCTION(0x08B32394u, func_08B32394, Word, (Game &game, u32 self, u32 mode, u32 error)) {
    if (error != 0u) {
        if (error == 0x80410B03u) put(game, self + 0x4u, 0u);
        put(game, self + 0x8u, error);
        put(game, self + 0x4u, 0u);
    }
    if (mode == 3u) put(game, self + 0x4u, 2u);
    return 2u;
}

// func_08ACCDB4 with other constants:
GT_FUNCTION(0x08B323CCu, func_08B323CC, Word, (Game &game, u32 first, u32 second, u32 a2)) {
    return func_08B32394(game, a2, first, second);
}

// 0x08B32598 (a0 = object): constructor — vtable 0x08CDA730, the base at 0x08B3252C, 0x08B31918(object + 0x18), vtable
// 0x08CDA7A8, then a tail call of 0x08B64654(object).
GT_FUNCTION(0x08B32598u, func_08B32598, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDA730u);
        func_08B3252C(game, self);
        func_08B31918(game, self + 0x18u);
        put(game, self, 0x08CDA7A8u);
    }
    func_08B64654(game, self);
}

// 0x212 (0x08B327AC, a0 = object, a1 = a kind): a repeat of the kind recorded at 0x08D69168 answers 1 at once; otherwise
// 0x08B324CC runs and kind 0 takes 0x08B2DBF0 with the word at 0x08CE0C80, kind 1 / 2 ask 0x08B322CC / 0x08B3265C about
// the object (0 answers 0), anything else (and a positive answer) runs 0x08B2DC70, raises 0x08CE0C80 to the signed
// maximum with 0xDE as 0x08B2DBF0's argument and records the kind. v0 = 1 or 0.
GT_FUNCTION(0x08B327ACu, func_08B327AC, Word, (Game &game, u32 self, u32 kind)) {
    Frame frame(game, 0x10u);
    if (word(game, 0x08D69168u) == kind) {
        return 1u;
    }
    func_08B324CC(game, self);
    u32 result = 1u;
    bool proceed = false;
    if (kind == 0u) {
        func_08B2DBF0(game, word(game, 0x08CE0C80u));
    } else if (kind == 1u) {
        if (func_08B322CC(game) != 0u) {
            proceed = true;
        } else {
            result = 0u;
        }
    } else if (kind == 2u) {
        if (func_08B3265C(game, self) == 0u) {
            result = 0u;
        } else {
            proceed = true;
        }
    } else {
        proceed = true;
    }
    if (proceed) {
        const s32 value = static_cast<s32>(func_08B2DC70(game));
        const s32 current = static_cast<s32>(word(game, 0x08CE0C80u));
        put(game, 0x08CE0C80u, static_cast<u32>(value < current ? current : value));
        func_08B2DBF0(game, 0xDEu);
        put(game, 0x08D69168u, kind);
        result = 1u;
    }
    return result;
}

// 0x08B32880: vtable 0x08CDA730, zero words +4 and +8, block = allocate(0x2C00); bytes +0xC..+0x14 = 0; +0x18 = block; v0 = block.
GT_FUNCTION(0x08B32880u, func_08B32880, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDA730u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    const u32 block = func_08B318E4(game, 0x2C00u);
    for (u32 offset = 0xCu; offset <= 0x14u; ++offset) put8(game, self + offset, 0);
    put(game, self + 0x18u, block);
    return block;
}

// ---- 0x08B32950: self = a0; *self = 0x08CDA730; 0x08B3252C(self); 0x08B31918(self + 0x18); *self = 0x08CDA7A8;
// v0 = 0x08CDA7A8. ----
GT_FUNCTION(0x08B32950u, func_08B32950, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDA730u);
        func_08B3252C(game, self);
        func_08B31918(game, self + 0x18u);
    }
    put(game, self, 0x08CDA7A8u);
    return 0x08CDA7A8u;
}

// ---- 0x08B32994: vtable 0x08CDA730; 0x08B3252C(this); 0x08B31918(this + 0x18); vtable 0x08CDA7A8; v0 = it. ----
GT_FUNCTION(0x08B32994u, func_08B32994, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDA730u);
    func_08B3252C(game, self);
    func_08B31918(game, self + 0x18u);
    put(game, self, 0x08CDA7A8u);
    return 0x08CDA7A8u;
}

GT_FUNCTION(0x08B32A34u, func_08B32A34, Void, (Game &)) {
}

// Address of the static table for index 0, else null.
GT_FUNCTION(0x08B32A3Cu, func_08B32A3C, Word, (Game &, u32 a0)) {
    return a0 != 0u ? 0u : 0x08D69198u;
}

// The global pointer for index 0, else null.
GT_FUNCTION(0x08B32A54u, func_08B32A54, Word, (Game &game, u32 a0)) {
    return a0 != 0u ? 0u : word(game, 0x08CE0C8Cu);
}

GT_FUNCTION(0x08B32A6Cu, func_08B32A6C, Void, (Game &)) {
}

// Type 0x48 has its own handler; the rest take the general one.
GT_FUNCTION(0x08B32A74u, func_08B32A74, Word, (Game &game, u32 type, u32 a1, u32 a2)) {
    if (type == 0x48u) {
        return static_cast<u32>(func_08B7C830(game, a1, 0x08CB54B8u, a2));
    } else {
        return func_08B219A0(game, type, a1, a2);
    }
}

GT_FUNCTION(0x08B32B08u, func_08B32B08, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA820u);
    return func_08B22D14(game, self);
}

GT_FUNCTION(0x08B32B18u, func_08B32B18, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA820u);
    return func_08B22D14(game, self);
}

GT_FUNCTION(0x08B32B28u, func_08B32B28, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA820u);
    {
        Frame frame(game, 0x10u);
        func_08B22D14(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B32D94u, func_08B32D94, Word, (Game &)) {
    return 0x08B32A74u;
}

GT_FUNCTION(0x08B32EF8u, func_08B32EF8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B219B0(game, self);
        put(game, self, 0x08CDA840u);
    }
    func_08B34DA8(game, self + 0x04u);
}

GT_FUNCTION(0x08B32F2Cu, func_08B32F2C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDA840u);
        func_08B34DA0(game);
    }
    return func_08B219C0(game, self + 0x0u);
}

GT_FUNCTION(0x08B32F64u, func_08B32F64, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA840u);
    {
        Frame frame(game, 0x10u);
        func_08B34DA0(game);
    }
    return func_08B219C0(game, self);
}

GT_FUNCTION(0x08B32F9Cu, func_08B32F9C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA840u);
    {
        Frame frame(game, 0x10u);
        func_08B34DA0(game);
        func_08B219C0(game, self);
    }
    func_08B64654(game, self);
}

// func_08B32FDC(this, source) -> this: a request {3, 18, the 24-bit id +0xC} with the pair {2, byte
// +0x10, byte +0x11} built under source's lock (func_08B34D40 / func_08B34D80 on +0x4), then handed to
// func_08B215B8(this, 0, &pair, &request, 0).
GT_FUNCTION(0x08B32FDCu, func_08B32FDC, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0xC0u);
    (void)func_08B34D40(game, source + 0x4u);
    const u32 id = word(game, source + 0xCu);
    const u32 a = u8_at(game, source + 0x10u);
    const u32 b = u8_at(game, source + 0x11u);
    put16(game, frame.at(38u), 2u);
    put16(game, frame.at(40u), static_cast<u16>(a));
    put16(game, frame.at(2u), 3u);
    put16(game, frame.at(42u), static_cast<u16>(b));
    put8(game, frame.at(4u), 18u);
    put8(game, frame.at(6u), static_cast<u8>(id >> 8));
    put8(game, frame.at(7u), static_cast<u8>(id >> 16));
    put8(game, frame.at(5u), static_cast<u8>(id));
    (void)func_08B34D80(game, source + 0x4u);
    (void)func_08B215B8(game, self, 0u, frame.at(36u), frame.at(0u), 0u);
    return self;
}

GT_FUNCTION(0x08B330D4u, func_08B330D4, Void, (Game &game)) {
    func_08B33080(game, 0x08D691B4u);
}

// Calls 0x08B34DA8 on a0, then clears the words at +0x14, +8, +0x10 and the byte at +0xC.
GT_FUNCTION(0x08B331B0u, func_08B331B0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08B34DA8(game, self);
    }
    put(game, self + 0x14u, 0u);
    put(game, self + 8u, 0u);
    put8(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
}

// 0x08B33218: 0x08C7ABE8(1) and 0x08C7ABF8(0) run, then the one-time block at 0x08D691D8: when its word +8 is zero,
// the record {0x08B33534, &block} is built at sp, its byte +0xC is cleared, 0x08B2E314(3, 0), 0x08B2E134(answer) and
// 0x08B1BA54(&block, answer) run (the answer is kept at +8) and 0x08B2E214(answer) finishes.
GT_FUNCTION(0x08B33218u, func_08B33218, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    call_address(game, 0x08C7ABE8u, {1u});
    call_address(game, 0x08C7ABF8u, {0u});
    const u32 state = 0x08D691D8u;
    if (word(game, state + 8u) != 0u) {
        // `lui $v0, hi(state)` runs before the bnez and nothing overwrites v0 on this path: v0 = 0x08D70000.
        return;
    }
    put(game, frame.at(0u), 0x08B33534u);
    put8(game, state + 0xCu, 0u);
    put(game, frame.at(4u), state);
    const u32 first = func_08B2E314(game, 3u, 0u);
    const u32 second = func_08B2E134(game, first);
    const u32 third = func_08B1BA54(game, frame.at(0u), second);
    put(game, state + 8u, third);
    func_08B2E214(game, third);
}

// 0x08B33294: when the word at 0x08D691D8 + 8 exists, flag +0xC, release it twice (the second call reads the slot
// again) and clear it. v0 = 0x00090000 on the empty path, the last call's result otherwise.
GT_FUNCTION(0x08B33294u, func_08B33294, Void, (Game &game)) {
      // the `lui v0` (relocated HI of 0x08D691D8, carry-adjusted for LO 0x91D8): the early exit answers with it
    const u32 object = word(game, 0x08D691D8u + 8u);
    Frame frame(game, 0x10u);
    if (object == 0u) return;
    put8(game, 0x08D691D8u + 0xCu, 1u);
    func_08B2E224(game, object);
    func_08B2E28C(game, word(game, 0x08D691D8u + 8u));
    put(game, 0x08D691D8u + 8u, 0u);
}

// Controller polling loop: reads the pad, tracks the headphone-like bit and the analog stick until the stop flag is set.
GT_FUNCTION(0x08B333C8u, func_08B333C8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 stopped = u8_at(game, self + 0xCu);
    if (stopped != 0u) {
        return stopped;
    }
    const u32 globals = 0x08D691F0u;
    u32 last_bit = 1u;
    const u32 pad = frame.at(0x4u);
    u32 stop = 0u;
    do {
        const u32 read = call_address(game, 0x08C7ABF0u, {pad, 1u}).v0;
        if (static_cast<s32>(read) >= 0) {
            const u32 bit = u16_at(game, frame.at(0xAu)) & 1u;
            if (bit != last_bit) {
                last_bit = bit;
                if (bit == 0u) {
                    put(game, frame.at(0x0u), 1u);
                    if (call_address(game, 0x08C7B1D0u, {9u, frame.at(0x0u)}).v0 == 0u)
                        put8(game, globals + 0x10u, word(game, frame.at(0x0u)) < 1u ? 1u : 0u);
                }
            }
            func_08B34D40(game, self);
            const u32 buttons = word(game, frame.at(0x8u));
            bool deflected = false;
            if ((buttons & 0x20000u) != 0u) {
                put(game, self + 0x10u, buttons & 0x30000u);
                put8(game, self + 0x14u, 0x80u);
                put8(game, self + 0x15u, 0x80u);
            } else {
                const u32 x = u8_at(game, frame.at(0xCu));
                const u32 y = u8_at(game, frame.at(0xDu));
                put(game, self + 0x10u, buttons);
                put8(game, self + 0x14u, static_cast<u8>(x));
                put8(game, self + 0x15u, static_cast<u8>(y));
                deflected = x < 0x40u || x >= 0xC0u || y < 0x40u || y >= 0xC0u;
            }
            func_08B34D80(game, self);
            if (deflected) func_08B2DBE8(game);
        }
        func_08B330D4(game);
        stop = u8_at(game, self + 0xCu);
    } while (stop == 0u);
    return stop;
}

GT_FUNCTION(0x08B33534u, func_08B33534, Word, (Game &game, u32 a0)) {
    return func_08B333C8(game, a0);
}

GT_FUNCTION(0x08B3353Cu, func_08B3353C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B1A7FC(game, self);
    put(game, self, 0x08CDA860u);
    return 0x08CDA860u;
}

GT_FUNCTION(0x08B3356Cu, func_08B3356C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B1A7FC(game, self);
    put(game, self, 0x08CDA860u);
}

GT_FUNCTION(0x08B3359Cu, func_08B3359C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA860u);
    return func_08B1A76C(game, self);
}

GT_FUNCTION(0x08B335ACu, func_08B335AC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA860u);
    return func_08B1A76C(game, self);
}

GT_FUNCTION(0x08B335BCu, func_08B335BC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA860u);
    {
        Frame frame(game, 0x10u);
        func_08B1A76C(game, self);
    }
    func_08B64654(game, self);
}

// func_08B335F0() -> 1: func_08B2E064() while func_08C7B128(32) is non-zero.
GT_FUNCTION(0x08B335F0u, func_08B335F0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    while (call_address(game, 0x08C7B128u, {32u}).v0 != 0u) (void)func_08B2E064(game);
    return 1u;
}

GT_FUNCTION(0x08B33624u, func_08B33624, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 value = a1;
        u32 node = word(game, 0x08D77400u);
        put(game, 0x08D69204u, value);
        for (; node != 0u; node = word(game, node)) {
            const u32 listener = word(game, node + 4u);
            const u32 handler = word(game, listener + 8u);
            if (handler != 0u) call_pointer(game, handler, {value, word(game, listener + 0xCu)});
        }
        return 0u;
    }
}

// --- 0x08B33688: creates a subsystem once (the handle sits at 0x08D69208) and starts it ---------------------------------------
GT_FUNCTION(0x08B33688u, func_08B33688, Void, (Game &game)) {
    u32 created;
    {
        Frame frame(game, 0x10u);
        const s32 existing = static_cast<s32>(word(game, 0x08D69208u));
        if (existing > 0) return;
        const u32 handle = call_address(game, 0x08C7B118u, {}).v0;
        put(game, 0x08D69204u, handle);
        created = func_08B2ECAC(game, 0x08CB54DCu, 0x08B33624u, 0u);
        put(game, 0x08D69208u, created);
    }
    call_address(game, 0x08C7B130u, {created});
}

// ---- 0x08B336F0: when the word at 0x08D69208 is positive, 0x08C7B138(it) and 0x08C7A9C0(it), then clear it. ----
GT_FUNCTION(0x08B336F0u, func_08B336F0, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, 0x08D69208u);
    if (static_cast<s32>(count) <= 0) {
        return;
    }
    call_address(game, 0x08C7B138u, {count});
    call_address(game, 0x08C7A9C0u, {word(game, 0x08D69208u)});
    put(game, 0x08D69208u, 0u);
}

GT_FUNCTION(0x08B33730u, func_08B33730, Word, (Game &game)) {
    return word(game, 0x08D69204u);
}

GT_FUNCTION(0x08B3377Cu, func_08B3377C, Void, (Game &game)) {
    u32 answer = 0u;
    answer = word(game, 0x08D6920Cu) - 1u;
    put(game, 0x08D6920Cu, answer);
}

// 0x08B33790 (a0 = a parameter or zero): a guarded wait loop over 0x08C7B108(1) / 0x08C7B128(2) / 0x08C7B140(1,
// 0x08CB54E0) / 0x08C7B128(0x20) / 0x08C7B100(sp, 8) / 0x08C7A848(a0, sp+8) / 0x08C7B120 / 0x08C7B128(4), with the
// flag at 0x08D69210 and the counter at 0x08D6920C. A counter that was not 1 answers the relocated `lui`'s own value
// (0x08D70000); a missing a0 when the event bit 0x10 is set answers 0x10; the end of the loop answers 0.
GT_FUNCTION(0x08B33790u, func_08B33790, Void, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x80u);
    const u32 counter = word(game, 0x08D6920Cu) + 1u;
    put(game, 0x08D6920Cu, counter);
    if (counter != 1u) {
        return;
    }
    for (;;) {
        if (call_address(game, 0x08C7B108u, {1u}).v0 == 0u && call_address(game, 0x08C7B128u, {2u}).v0 != 0u) continue;
        if (u8_at(game, 0x08D69210u) == 0u) {
            if (call_address(game, 0x08C7B140u, {1u, 0x08CB54E0u}).v0 != 0u) continue;
            put8(game, 0x08D69210u, 1u);
        }
        if (call_address(game, 0x08C7B128u, {0x20u}).v0 != 0u) continue;
        put(game, frame.at(0u), 8u);
        if (call_address(game, 0x08C7B100u, {frame.at(0u)}).v0 != 0u) continue;
        if ((word(game, frame.at(4u)) & 0x10u) != 0u) {
            if (argument_value == 0u) {
                return;
            }
            if (call_address(game, 0x08C7A848u, {argument_value, frame.at(8u)}).v0 == 0u) {
                if (call_address(game, 0x08C7B120u, {}).v0 != 0u) continue;
                return;
            }
        }
        if (call_address(game, 0x08C7B128u, {4u}).v0 != 0u) continue;
        return;
    }
}

// Looks a0 up in the table at 0x08D69220, whose length is the word at 0x08D6925C. v0 = -1 when the length is not positive or
// a0 is not found; 0 when a0 is the word at 0x08D6921C; otherwise the 1-based position of a0. v1 = the word at 0x08D6921C, or
// the address after the last entry read.
GT_FUNCTION(0x08B33898u, func_08B33898, Word, (Game &game, u32 key)) {
    const u32 count = word(game, 0x08D6925Cu);
    if (static_cast<s32>(count) <= 0) {
        return 0xFFFFFFFFu;
    }
    const u32 first = word(game, 0x08D6921Cu);
    if (key == first) {
        return 0u;
    }
    u32 position = 0u;
    u32 pointer = 0x08D69220u;
    for (;;) {
        position += 1u;
        if (position == count) {
            position = 0xFFFFFFFFu;
            break;
        }
        const u32 value = word(game, pointer);
        pointer += 4u;
        if (value == key) break;
    }
    return position;
}

GT_FUNCTION(0x08B33948u, func_08B33948, Void, (Game &game)) {
    call_address(game, 0x08C7B128u, {0x20u});
}

// 0x08B339FC (a0 = handle): 0x08B33950(a0); non-zero answers with the UMD medium check import 0x08C7B110
// (sceUmdUser 0x6AF9B50A, no arguments), zero returns 0.
GT_FUNCTION(0x08B339FCu, func_08B339FC, Word, (Game &game, u32 a0)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08B33950(game, a0);
    }
    if (result == 0u) {
        return 0u;
    }
    return call_address(game, 0x08C7B110u, {}).v0;
}

// func_08B33A24(a0): func_08B33950(a0), then func_08C7A840(a0) (an import) until it returns 0 or 0x80020323, calling func_08B2E064() after each other result.
GT_FUNCTION(0x08B33A24u, func_08B33A24, Word, (Game &game, u32 handle)) {
    const Frame original_frame(game, 0x10u);
    (void)func_08B33950(game, handle);
    u32 result;
    for (;;) {
        result = call_address(game, 0x08C7A840u, {handle}).v0;
        if (result == 0u || result == 0x80020323u) break;
        (void)func_08B2E064(game);
    }
    return result;
}

GT_FUNCTION(0x08B33ACCu, func_08B33ACC, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_08B33A7C(game, a0);
          answer = result;
      }
  }
    if (answer == 0u) return;
    func_08B33948(game);
}

// func_08B33C0C(path = a0, flags = a1, mode = a2): sceIoOpen (0x08C7A870) with bookkeeping. `tracked` = func_08B7C6BC(path, D_08CB54E8, 6) == 0 (the path starts with that 6-byte prefix). Each round: func_08B33AF4(), func_08B33948() when tracked, the open. Untracked: a non-zero func_08B2DE00() turns the answer into 0x80020321 and ends; otherwise the answer is returned as it is. Tracked: a negative answer other than 0x8002012F starts another round, 0x8002012F ends; a non-negative one is appended, under the lock D_08D69214 (func_08B34D40 / func_08B34D80), to the table D_08D6921C (count D_08D6925C) and returned.
// Branches the routes do not take (checked against the asm by hand): an untracked path (func_08B2DE00 and the answer 0x80020321), a negative handle (the retry round, and the end on 0x8002012F): every compared case is a tracked open that succeeds and is appended to the table.
GT_FUNCTION(0x08B33C0Cu, func_08B33C0C, Word, (Game &game, u32 path, u32 flags, u32 mode)) {
    Frame frame(game, 0x30u);
    const bool tracked = func_08B7C6BC(game, path, 0x08CB54E8u, 6u) == 0u;
    u32 handle;
    for (;;) {
        func_08B33AF4(game);
        if (tracked) (void)func_08B33948(game);
        handle = call_address(game, 0x08C7A870u, {path, flags, mode}).v0;
        if (!tracked) {
            if (func_08B2DE00(game) != 0u) {
                handle = 0x80020321u;
                break;
            }
        }
        if (signed_of(handle) >= 0) {
            if (tracked) {
                func_08B34D40(game, 0x08D69214u);
                const u32 count = word(game, 0x08D6925Cu);
                put(game, 0x08D6921Cu + (count << 2), handle);
                put(game, 0x08D6925Cu, count + 1u);
                func_08B34D80(game, 0x08D69214u);
            }
            break;
        }
        if (!tracked || handle == 0x8002012Fu) break;
    }
    return handle;
}

// 0x08B33D3C (a0 = destination, a1 = source, a2 = length): the 64-byte lines around the source range are written back (the
// partial first and last lines) or invalidated (the whole lines between), then the transfer 0x08C7A830 is issued until it
// succeeds or the device is no longer busy. v0 = the transfer's status (0x80020321 when it was aborted).
GT_FUNCTION(0x08B33D3Cu, func_08B33D3C, Word, (Game &game, u32 destination, u32 source, u32 length)) {
    Frame frame(game, 0x20u);
    const u32 end = source + length;
    const u32 first_line = source & ~63u;
    const u32 inner_start = (source + 63u) & ~63u;
    const u32 inner_end = end & ~63u;
    const u32 outer_end = (end + 63u) & ~63u;
    if (first_line < inner_start) (void)call_address(game, 0x08C7AAF0u, {first_line, 0x40u});
    if (inner_start < inner_end) (void)call_address(game, 0x08C7AAE8u, {inner_start, inner_end - inner_start});
    if (inner_end < outer_end) (void)call_address(game, 0x08C7AAF0u, {inner_end, 0x40u});
    u32 status = 0u;
    for (;;) {
        func_08B33AF4(game);
        func_08B33ACC(game, destination);
        status = call_address(game, 0x08C7A830u, {destination, source, length}).v0;
        const bool busy = func_08B33A7C(game, destination) != 0u;
        if (!busy && func_08B2DE00(game) != 0u) {
            status = (0x8002u << 16) | 0x321u;  // 0x80020321: lui + ori
            break;
        }
        if (static_cast<s32>(status) >= 0 || !busy) break;
    }
    return status;
}

} // namespace gt::game
