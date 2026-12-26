// Functions from 08AF0000 on, in address order.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// (index, kind, buffer, flags): takes a free 64-byte slot from the pool at 0x08D41AD0 under its semaphore, allocates a
// buffer with 0x08AD84B4 when none is given, initialises the slot and links it at the front of the list at 0x08D42018;
// returns the slot's id (+8) or -1 on failure (logging when the flag at 0x08CDFB3C has bit 0).
GT_FUNCTION(0x08AF0508u, func_08AF0508, Word, (Game &game, u32 index, u32 kind, u32 buffer, u32 flags)) {
    constexpr u32 kPool = 0x08D41AD0u;
    constexpr u32 kHead = 0x08D42018u;
    constexpr u32 kLogFlag = 0x08CDFB3Cu;
    Frame frame(game, 0x20u);
    auto log = [&](u32 line, u32 text, u32 detail) {
        if ((word(game, kLogFlag) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, line, text, detail);
        }
    };
    auto fail = [&]() -> u32 {
        func_08AD85C8(game, 0u);
        call_address(game, 0x08C7AA08u, {word(game, kPool + 0x538u), 1u});
        return 0xFFFFFFFFu;
    };
    if (kind - 1u >= 2u) {
        log(0x1094u, 0x08C92688u, kind);
        return 0xFFFFFFFFu;
    }
    call_address(game, 0x08C7AA20u, {word(game, kPool + 0x538u), 1u, 0u});
    u32 entry;
    if (static_cast<s32>(index) < 0) {
        const u32 fallback = word(game, kPool + 0x55Cu);
        entry = s32_at(game, fallback + 8u) < 0 ? 0u : fallback;
        if (entry == 0u) {
            log(0x10A2u, 0x08C92678u, 0u);
            return fail();
        }
    } else {
        if (!(static_cast<s32>(index) < s32_at(game, kPool + 0x544u))) {
            log(0x10B8u, 0x08C92658u, index);
            return fail();
        }
        entry = word(game, kPool + 0x540u) + (index << 6);
        if ((word(game, entry + 0xCu) & 1u) != 0u) {
            log(0x10AFu, 0x08C92638u, index);
            return fail();
        }
    }
    if (buffer == 0u) {
        buffer = func_08AD84B4(game, flags, 1u);
        if (buffer == 0u) {
            log(0x10C2u, 0x08C92618u, flags);
            return fail();
        }
    }
    const u32 first = word(game, entry);
    flags &= ~3u;
    put(game, entry + 0x24u, 0u);
    put(game, entry + 0x30u, 0u);
    put(game, entry + 0x34u, 0u);
    put(game, entry + 0x38u, 0u);
    put(game, entry + 0xCu, 1u);
    put8(game, entry + 0x10u, kind);
    put16(game, entry + 0x16u, 0x1000u);
    put(game, entry + 0x1Cu, buffer);
    put(game, entry + 0x20u, flags);
    put16(game, entry + 0x14u, 0x1000u);
    put(game, entry + 0x28u, 0u);
    put(game, entry + 0x2Cu, 0u);
    put8(game, entry + 0x11u, 0u);
    put(game, entry + 0x3Cu, 0u);
    if (first != entry) {
        put(game, first + 4u, word(game, entry + 4u));
        const u32 previous = word(game, entry + 4u);
        put(game, entry + 4u, entry);
        put(game, previous, first);
        put(game, entry, entry);
    }
    const u32 head = word(game, kHead);
    put(game, entry + 4u, kHead);
    put(game, head + 4u, entry);
    const u32 anchor = word(game, entry + 4u);
    put(game, entry, head);
    put(game, anchor, entry);
    call_address(game, 0x08C7AA08u, {word(game, kHead - 0x10u), 1u});
    return word(game, entry + 8u);
}

// func_08AF07C8(id, wait): stops the channel func_08AEFD90(id, 0) finds: its +0x38 = 1 inside func_08AEB808 /
// func_08AEB82C; waits (func_08C7A988(10000)) while +0x3C is positive; with wait, while +0x24 is positive the Sony stub
// func_08C7AA10(the handle at 0x08D4200C, 1 << +8, 0x20, 0, 0) waits on it. Then under the semaphore 0x08D42008
// (func_08C7AA20 / func_08C7AA08) its buffer +0x18 is freed (func_08AD85C8), the fields +0xC..+0x2C are cleared and the
// node moves from its list to the free list at 0x08D42028.
GT_FUNCTION(0x08AF07C8u, func_08AF07C8, Word, (Game &game, u32 a0, u32 wait)) {
    constexpr u32 kFree = 0x08D42028u;
    Frame frame(game, 0x20u);
    const u32 channel = func_08AEFD90(game, a0, 0u);
    if (channel == 0u) return channel;
    func_08AEB808(game);
    put(game, channel + 0x38u, 1u);
    func_08AEB82C(game);
    while (signed_of(word(game, channel + 0x3Cu)) > 0) call_address(game, 0x08C7A988u, {10000u});
    if (wait != 0u && signed_of(word(game, channel + 0x24u)) > 0) {
        do {
            call_address(game, 0x08C7AA10u, {word(game, 0x08D4200Cu), 1u << (word(game, channel + 8u) & 31u), 0x20u, 0u, 0u});
        } while (signed_of(word(game, channel + 0x24u)) > 0);
    }
    call_address(game, 0x08C7AA20u, {word(game, 0x08D42008u), 1u, 0u});
    func_08AD85C8(game, word(game, channel + 0x18u));
    const u32 next = word(game, channel);
    put8(game, channel + 0x10u, 0u);
    put16(game, channel + 0x14u, 0u);
    put16(game, channel + 0x16u, 0u);
    for (u32 offset = 0x18u; offset <= 0x2Cu; offset += 4u) put(game, channel + offset, 0u);
    put(game, channel + 0xCu, 0u);
    if (next != channel) {
        put(game, next + 4u, word(game, channel + 4u));
        const u32 prev = word(game, channel + 4u);
        put(game, channel + 4u, channel);
        put(game, prev, next);
        put(game, channel, channel);
    }
    const u32 head = word(game, kFree);
    put(game, channel + 4u, kFree);
    put(game, head + 4u, channel);
    const u32 back = word(game, channel + 4u);
    put(game, channel, head);
    put(game, back, channel);
    return call_address(game, 0x08C7AA08u, {word(game, 0x08D42008u), 1u}).v0;
}

GT_FUNCTION(0x08AF09E0u, func_08AF09E0, Word, (Game &game, u32 self, s32 width, s32 height, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = func_08AEFD90(game, self, 0x08C92358u);
    if (obj == 0u) {
        return obj;
    }
    if ((result = func_08AEFCF0(game, obj)) == 0u) {
        return result;
    }
    // min(arg, 0x80), or 0 when the argument is negative; each is shifted left by 5 and stored as a half.
    s32 hi = (width < 0x80 ? width : 0x80);
    if (width < 0) {
        hi = 0;
    }
    s32 lo = (height < 0x80 ? height : 0x80);
    if (height < 0) {
        lo = 0;
    }
    put16(game, obj + 0x14u, static_cast<u32>(hi) << 5);
    put16(game, obj + 0x16u, static_cast<u32>(lo) << 5);
    return func_08AEFD48(game, obj);
}

// Writes up to `wanted` units from `buffer` (may be null) into the ring of channel `channel`, waiting for free room when `check` is set.
// Errors (logged when bit 0 of [0x08CDFB3C] is set): the record's byte 0x11 is set, or `wanted` exceeds the ring's size.
GT_FUNCTION(0x08AF0B78u, func_08AF0B78, Void, (Game &game, u32 channel, u32 buffer, u32 wanted, u32 check)) {
    Frame frame(game, 0x20u);
    constexpr u32 globals = 0x08D41AD0u;
    const u32 record = func_08AEFD90(game, static_cast<s32>(channel), 0x08C926C4u);
    if (record == 0u) return;
    if (func_08AEFCF0(game, record) == 0u) return;
    if (s8_at(game, record + 0x11u) != 0) {
        func_08AEFD48(game, record);
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0x1178u, 0x08C926ECu, channel);
        }
        return;
    }
    if (check != 0u) {
        const u32 size = word(game, record + 0x20u);
        if (signed_of(size) < signed_of(wanted)) {
            func_08AEFD48(game, record);
            if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
                const u32 log = word(game, 0x08CDFB40u);
                func_08AD83B8(game, log, 0x08C91F50u, 0x1183u, 0x08C926CCu, word(game, record + 0x20u), wanted);
            }
            return;
        }
        if (signed_of(size - word(game, record + 0x24u)) < signed_of(wanted)) {
            do {
                const u32 flag = 1u << (word(game, record + 8u) & 31u);
                call_address(game, 0x08C7AA10u, {word(game, globals + 0x53Cu), flag, 0x20u, 0u, 0u});
            } while (signed_of(word(game, record + 0x20u) - word(game, record + 0x24u)) < signed_of(wanted));
        }
    }
    u32 count = wanted;
    if (signed_of(wanted) >= signed_of(func_08AF0978(game, channel))) count = func_08AF0978(game, channel);
    u32 done = 0u;
    if (signed_of(count) > 0) {
        do {
            const u32 head = word(game, record + 0x28u);
            const u32 room = word(game, record + 0x20u) - head;
            const u32 left = count - done;
            const u32 chunk = signed_of(room) < signed_of(left) ? room : left;
            const u32 source = buffer + done;
            done += chunk;
            if (buffer != 0u) gt_libc_memcpy(game, word(game, record + 0x1Cu) + head, source, chunk);
            call_address(game, 0x08C7AA20u, {word(game, globals + 0x538u), 1u, 0u});
            const u32 sum = word(game, record + 0x28u) + chunk;
            const u32 size = word(game, record + 0x20u);
            put(game, record + 0x24u, word(game, record + 0x24u) + chunk);
            put(game, record + 0x28u, static_cast<u32>(remainder(signed_of(sum), signed_of(size))));
            call_address(game, 0x08C7AA08u, {word(game, globals + 0x538u), 1u});
        } while (signed_of(done) < signed_of(count));
    }
    func_08AEFD48(game, record);
}

// Finds the named object and, if it accepts it, flags and starts it.
GT_FUNCTION(0x08AF0DC8u, func_08AF0DC8, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = func_08AEFD90(game, a0, 0x08C92710u);
    if (object == 0u) return object;
    if ((result = func_08AEFCF0(game, object)) == 0u) return result;
    put8(game, object + 0x11u, 1u);
    return func_08AEFD48(game, object);
}

// Reads a 64-bit value of an entry under the semaphore.
GT_FUNCTION(0x08AF0E20u, func_08AF0E20, DoubleWord, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08AEFD90(game, self, 0x08C9271Cu);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (found != 0u) {
        call_address(game, 0x08C7AA20u, {word(game, 0x08D41AD0u + 0x538u), 1u, 0u});
        high = word(game, found + 0x34u);
        low = word(game, found + 0x30u);
        call_address(game, 0x08C7AA08u, {word(game, 0x08D41AD0u + 0x538u), 1u});
    }
    return pair(low, high);
}

// Table interpolation: the low 12 bits of a0 are a phase; phase >> 3 indexes a table of signed halfwords at 0x08CE019C
// and phase & 7 blends the two neighbours, low + ((high - low) * fraction >> 3). The table is read as is below 0x800
// (from 0x400 on, from the next entries), negated from 0x800 and read from the far end from 0xC00 on, as the original's
// four ranges do.
GT_FUNCTION(0x08AF0E9Cu, func_08AF0E9C, Word, (Game &game, u32 a0)) {
    constexpr u32 table = 0x08CE019Cu;
    const u32 phase = a0 & 0xFFFu;
    const u32 index = phase >> 3;
    const u32 fraction = phase & 7u;
    u32 low = 0u;
    u32 high = 0u;
    if (phase < 0x400u) {
        low = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * index)))));
        high = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * index + 2u)))));
    } else if (phase < 0x800u) {
        low = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * (0x100u - index))))));
        high = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * (0xFFu - index))))));
    } else if (phase < 0xC00u) {
        low = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * (index - 0x100u))))));
        high = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * (index - 0xFFu))))));
    } else {
        low = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * (0x200u - index))))));
        high = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (table + 2u * (0x1FFu - index))))));
    }
    return low + static_cast<u32>(static_cast<s32>(((high - low) * fraction)) >> 3);
}

GT_FUNCTION(0x08AF0F80u, func_08AF0F80, Word, (Game &game, float f0, float f1, float f2)) {
    return func_08B56364(game, f0, f1, f2);
}

GT_FUNCTION(0x08AF0F88u, func_08AF0F88, Word, (Game &game, float f0)) {
    return func_08B56128(game, f0);
}

GT_FUNCTION(0x08AF0F90u, func_08AF0F90, Word, (Game &game, float f0)) {
    return func_08B5606C(game, f0);
}

GT_FUNCTION(0x08AF0F98u, func_08AF0F98, Word, (Game &game, float f0)) {
    return func_08B55FB0(game, f0);
}

GT_FUNCTION(0x08AF0FA0u, func_08AF0FA0, Word, (Game &game, u32 a0)) {
    return func_08B566BC(game, a0);
}

GT_FUNCTION(0x08AF0FA8u, func_08AF0FA8, Word, (Game &game)) {
    return func_08B569A0(game);
}

GT_FUNCTION(0x08AF0FB0u, func_08AF0FB0, Word, (Game &game)) {
    return func_08B56940(game);
}

// Position of a value inside a symmetric range, mapped to 0..1.
GT_FUNCTION(0x08AF0FB8u, func_08AF0FB8, Float, (Game &game, u32 handle)) {
    Frame frame(game, 0x30u);
    func_08B5A558(game, 4u, frame.at(0xCu), handle, 0u, 0u);
    const float half_range = float_at(game, frame.at(0x18u));
    const float position = float_at(game, frame.at(0x14u));
    float result = 0.0f;
    if (!(position < -half_range)) {
        float ratio = hot::psp_mul(position / half_range, 0.5f) + 0.5f;
        if (!(0.0f < ratio)) ratio = 0.0f;
        result = ratio < 1.0f ? ratio : 1.0f;
    }
    return result;
}

GT_FUNCTION(0x08AF1060u, func_08AF1060, Word, (Game &game, u32 a0)) {
    return func_08B550E0(game, a0);
}

// 0x08AF1068 (a0 = a pair of words, a1 = an argument, a2 = a mode byte): a non-zero mode converts the pair with
// 0x08C3EACC(frame + 4, frame, a1, a1), mode 0 with 0x08C3EB78(word, second word, a1).
GT_FUNCTION(0x08AF1068u, func_08AF1068, Word, (Game &game, u32 self, u32 argument_value, u32 a2)) {
    const bool mode = (a2 & 0xFFu) != 0u;
    Frame frame(game, 0x20u);
    if (mode) {
        put(game, frame.at(0), word(game, self));
        put(game, frame.at(4), word(game, self + 4u));
        return func_08C3EACC(game, frame.at(4), frame.at(0), argument_value);
    } else {
        return func_08C3EB78(game, word(game, self), word(game, self + 4u), argument_value);
    }
}

// 0x08AF10C4: writes the record (a1 as a word, f12 as a float) at the cursor word(a0 + 4) and advances the cursor by 8. When the cursor
// equals word(a0 + 8) it calls 0x08C3EBD8 instead; a null cursor is advanced without a write.
GT_FUNCTION(0x08AF10C4u, func_08AF10C4, Word, (Game &game, u32 self, u32 value, float f0)) {
    Frame frame(game, 0x20u);
    u32 cursor = word(game, self + 4u);
    const u32 end = word(game, self + 8u);
    put_float(game, frame.at(4u), f0);
    put(game, frame.at(0u), value);
    if (cursor == end) {
        return func_08C3EBD8(game, self, cursor, frame.at(0u));
    }
    const u32 amount = word(game, frame.at(4u));
    if (cursor != 0u) {
        put(game, cursor, value);
        put(game, cursor + 4u, amount);
        cursor = word(game, self + 4u);
    }
    cursor += 8u;
    put(game, self + 4u, cursor);
    return amount;
}

GT_FUNCTION(0x08AF11A0u, func_08AF11A0, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 800u, value);
}

// Clears five words of the object at +4.
GT_FUNCTION(0x08AF11ACu, func_08AF11AC, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    put(game, object + 0x2A8u, 0u);
    put(game, object + 0x298u, 0u);
    put(game, object + 0x29Cu, 0u);
    put(game, object + 0x2A0u, 0u);
    put(game, object + 0x2A4u, 0u);
    return object;
}

// Looks a key up in a table of 20-byte entries and returns the entry's value, or 0.
GT_FUNCTION(0x08AF11C8u, func_08AF11C8, Word, (Game &game, u32 self, u32 key)) {
    const u32 first = word(game, self + 0x4u);
    const s32 count = static_cast<s32>(word(game, first + 0x298u));
    u32 result = 0u;
    if (count > 0) {
        if (key == word(game, first + 0x20u)) {
            result = word(game, first + 0x18u);
        } else {
            for (s32 index = 1; index < count; ++index) {
                const u32 entry = word(game, self + 0x4u) + static_cast<u32>(index) * 20u;
                if (word(game, entry + 0x20u) == key) {
                    result = word(game, entry + 0x18u);
                    break;
                }
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08AF1248u, func_08AF1248, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return word(game, kept_v1 + 688u);
}

// func_08AF1254(this, value): this->ptr4's +0x2B0 = value and its byte +0x310 cleared.
GT_FUNCTION(0x08AF1254u, func_08AF1254, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, word(game, a0 + 0x4u) + 0x2B0u, a1);
    put8(game, word(game, a0 + 0x4u) + 0x310u, 0u);
}

// Field 0x2B4u of the object at +0x4.
GT_FUNCTION(0x08AF1268u, func_08AF1268, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x2B4u);
}

GT_FUNCTION(0x08AF1274u, func_08AF1274, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x4u);
    put(game, object + 0x2B4u, a1);
}

// 0x08AF1280 (a0 = object): v0 = the word at +0x2B8 of the object the word at +4 points to.
GT_FUNCTION(0x08AF1280u, func_08AF1280, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return word(game, kept_v1 + 0x2B8u);
}

GT_FUNCTION(0x08AF128Cu, func_08AF128C, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 696u, value);
}

GT_FUNCTION(0x08AF1298u, func_08AF1298, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 4u);
    return word(game, kept_v1 + 700u);
}

// Setters through a member pointer: func_08AF12A4 / func_08AF1274 (object at +0x4, +0x2BC / +0x2B4);
// func_08AF2930 / func_08AF2858 / func_08AF284C (object at +0x0, +0x34 / +0x4 / +0x0).
GT_FUNCTION(0x08AF12A4u, func_08AF12A4, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x4u);
    put(game, object + 0x2BCu, a1);
}

// func_08AF12B0(this, v) -> the bytes +0x311, +0x312, +0x313 of the object +0x4 = the byte v.
GT_FUNCTION(0x08AF12B0u, func_08AF12B0, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 value = a1 & 255u;
    for (const u32 offset : {785u, 786u, 787u}) put8(game, word(game, a0 + 4u) + offset, value);
}

// func_08AF12EC(this, x, y, z): the floats +0x314..+0x31C of the object at +4 (read again for each store).
GT_FUNCTION(0x08AF12ECu, func_08AF12EC, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    u32 object = word(game, a0 + 4u);
    put_float(game, object + 788u, f0);
    object = word(game, a0 + 4u);
    put_float(game, object + 792u, f1);
    object = word(game, a0 + 4u);
    put_float(game, object + 796u, f2);
}

// func_08AF1308(this, float out[3]): the three floats at +0x314 of the object at +0x4.
GT_FUNCTION(0x08AF1308u, func_08AF1308, Void, (Game &game, u32 a0, u32 a1)) {
    float kept_f0 = 0.0f;
    for (u32 i = 0; i < 3u; ++i) {
        const u32 object = word(game, a0 + 0x4u);
        kept_f0 = float_at(game, object + 0x314u + i * 4u);
        put(game, a1 + i * 4u, std::bit_cast<u32>(kept_f0));
    }
}

GT_FUNCTION(0x08AF1330u, func_08AF1330, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 785u);
}

GT_FUNCTION(0x08AF133Cu, func_08AF133C, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 786u);
}

GT_FUNCTION(0x08AF1348u, func_08AF1348, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 787u);
}

// Field 0x2A8u of the object at +0x4.
GT_FUNCTION(0x08AF1354u, func_08AF1354, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x2A8u);
}

GT_FUNCTION(0x08AF1360u, func_08AF1360, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 4u);
    put(game, inner + 684u, value);
    return word(game, self + 4u);
}

// Field 0x2ACu of the object at +0x4.
GT_FUNCTION(0x08AF136Cu, func_08AF136C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x2ACu);
}

GT_FUNCTION(0x08AF1430u, func_08AF1430, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08AF1378(game, word(game, self + 4u));
        return word(game, self + 4u) + 0x2F0u;
    }
}

GT_FUNCTION(0x08AF1460u, func_08AF1460, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08AF1378(game, word(game, self + 4u));
        return word(game, self + 4u) + 0x300u;
    }
}

// func_08AF1490(this): clears the three words of every channel (count +0x298, 20-byte entries from
// +0x10, each through its +0x8 pointer) of the object at +0x4, then resets its cursor (+0xC/+0x10 =
// +0x4/+0x8, +0x14 = 0).
GT_FUNCTION(0x08AF1490u, func_08AF1490, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    const u32 holder = a0 + 0x4u;
    u32 object = word(game, holder);
    for (s32 i = 0; i < static_cast<s32>(word(game, object + 0x298u)); ++i) {
        const u32 channel = word(game, object + 0x10u + 20u * static_cast<u32>(i) + 0x8u);
        put(game, channel + 0x4u, 0u);
        put(game, channel + 0xCu, 0u);
        put(game, channel + 0x8u, 0u);
        object = word(game, holder);
    }
    object = word(game, holder);
    answer = word(game, object + 0x4u);
    kept_v1 = word(game, object + 0x8u);
    put(game, object + 0x14u, 0u);
    put(game, object + 0xCu, answer);
    put(game, object + 0x10u, kept_v1);
}

// Empty loop counting to the owner word at +0x298 (signed).
GT_FUNCTION(0x08AF1500u, func_08AF1500, DoubleWord, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 4u);
    const u32 count = word(game, owner + 0x298u);
    return pair(static_cast<s32>(count) > 0 ? count + 1u : 0u, count);
}

// func_08AF1524(self, view): draws the layers of a scene object with its state restored afterwards. fp = func_08AF26E4(view), saved1 = func_08AF293C(view), saved2 = func_08AF2954(view). Three tests of the view and the flags of d = self[4]: s3 = (func_08AF2834(view) != 0 && d[0x311] != 0), s2 = (func_08AF2840(view) != 0 && d[0x312] != 0), s5 = (func_08AF2840(view) != 0 && d[0x313] != 0). When one of the three bytes d[0x311 .. 0x313] is set: s3 gives func_08B58AD0(1, 1, 1, 1) and func_08B581F4(d[0x314], d[0x318], d[0x31C], 0.0f), s2 gives func_08B58A74(1) and func_08B581BC(1.0f); func_08AF2864(view) and func_08B58218((s3 ? 2 : 0) | (s2 ? 4 : 0) | (s5 ? 0x10 : 0)). func_08B56A00(1), func_08B569A0(), func_08B56A00(0), func_08B569A0(); the camera c = func_08AF1248(self) (func_08B56790(6, sp + 0x80, 0, 0) when it is not null); d[0x310] = 0 after func_08AF2828(view, self). Then for every layer i < d[0x298] (records of 20 bytes at d + 0x18) whose mask word r[8] shares a bit with d[0x2AC]: func_08AF2948(view, r[8]), func_08AF2960(view, r[0xC]); with a camera and r[0x11] set: func_08B56A00(1), the matrix of the virtual slot 8 of c into func_08B4E734(sp + 0xC0, sp + 0x40) and func_08B568DC(sp + 0xC0), func_08B56A00(0), slot 0xC of c into sp and func_08B4E734(sp + 0xC0, sp), func_08B568DC(sp + 0xC0); func_08AF2864(view); the overlay d[0x2B4] (when non-null and r[0x10] is set) gets slot 8(overlay, view); the layer object r[0] gets its slot 8 (r[0], view); func_08B5380C(). At the end func_08B56A00(1), func_08B56940(), func_08B56A00(0), func_08B568DC(sp + 0x80) with a camera, func_08B56940() and the view is restored: func_08AF2828(view, fp), func_08AF2948(view, saved1), func_08AF2960(view, saved2).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (call_set(rt, ctx, 0x08AF2834u, {view}) != 0u) s3 = byte_u(rt, word(rt, self + 4u) + 0x311u) != 0u ? 1u : 0u;`; `if (call_set(rt, ctx, 0x08AF2840u, {view}) != 0u) s2 = byte_u(rt, word(rt, self + 4u) + 0x312u) != 0u ? 1u : 0u;`; `if (call_set(rt, ctx, 0x08AF2840u, {view}) != 0u) s5 = byte_u(rt, word(rt, self + 4u) + 0x313u) != 0u ? 1u : 0u;`; `if (byte_u(rt, d0 + 0x311u) != 0u || byte_u(rt, d0 + 0x312u) != 0u || byte_u(rt, d0 + 0x313u) != 0u) {`; `if (s3 != 0u) {`; `if (s2 != 0u) {`; `const u32 mask = (s3 != 0u ? 2u : 0u) | (s2 != 0u ? 4u : 0u) | (s5 != 0u ? 0x10u : 0u);`; `if (camera != 0u) (void)call_set(rt, ctx, 0x08B56790u, {6u, frame.at(0x80u), 0u, 0u});`; `if (signed_of(layers) > 0) {`; `if (shared != 0u) {`; `if (camera != 0u && byte_u(rt, r + 0x11u) != 0u) {`; `if (overlay != 0u && byte_u(rt, r + 0x10u) != 0u) (void)call_set(rt, ctx, slot_of(rt, overlay, 8u), {overlay, view});`; `if (camera != 0u) (void)call_set(rt, ctx, 0x08B568DCu, {frame.at(0x80u)});`.
GT_FUNCTION(0x08AF1524u, func_08AF1524, Word, (Game &game, u32 self, u32 view)) {
    Frame frame(game, 0x140u);
    const u32 fp = func_08AF26E4(game, view);
    const u32 saved1 = func_08AF293C(game, view);
    put(game, frame.at(0x100u), saved1);
    const u32 saved2 = func_08AF2954(game, view);
    put(game, frame.at(0x104u), saved2);
    u32 s3 = 0u, s2 = 0u, s5 = 0u;
    if (func_08AF2834(game, view) != 0u) s3 = u8_at(game, word(game, self + 4u) + 0x311u) != 0u ? 1u : 0u;
    if (func_08AF2840(game, view) != 0u) s2 = u8_at(game, word(game, self + 4u) + 0x312u) != 0u ? 1u : 0u;
    if (func_08AF2840(game, view) != 0u) s5 = u8_at(game, word(game, self + 4u) + 0x313u) != 0u ? 1u : 0u;
    const u32 d0 = word(game, self + 4u);
    if (u8_at(game, d0 + 0x311u) != 0u || u8_at(game, d0 + 0x312u) != 0u || u8_at(game, d0 + 0x313u) != 0u) {
        if (s3 != 0u) {
            func_08B58AD0(game, 1u, 1u, 1u, 1u);
            const u32 d = word(game, self + 4u);
            func_08B581F4(game, float_at(game, d + 0x314u), float_at(game, d + 0x318u), float_at(game, d + 0x31Cu), 0.0f);
        }
        if (s2 != 0u) {
            func_08B58A74(game, 1u);
            func_08B581BC(game, 1.0f);
        }
        func_08AF2864(game, view);
        const u32 mask = (s3 != 0u ? 2u : 0u) | (s2 != 0u ? 4u : 0u) | (s5 != 0u ? 0x10u : 0u);
        func_08B58218(game, mask);
    }
    func_08B56A00(game, 1u);
    func_08B569A0(game);
    func_08B56A00(game, 0u);
    func_08B569A0(game);
    const u32 camera = func_08AF1248(game, self);
    if (camera != 0u) (void)func_08B56790(game, 6u, frame.at(0x80u), 0u, 0u);
    const u32 d1 = word(game, self + 4u);
    put8(game, d1 + 0x310u, 0u);
    func_08AF2828(game, view, self);
    const u32 d2 = word(game, self + 4u);
    const u32 layers = word(game, d2 + 0x298u);
    if (signed_of(layers) > 0) {
        u32 a0 = d2;
        for (u32 i = 0u; i != layers;) {
            const u32 r = a0 + i * 20u + 0x18u;
            const u32 shared = word(game, a0 + 0x2ACu) & word(game, r + 8u);
            const u32 mask_word = word(game, r + 8u);
            ++i;
            if (shared != 0u) {
                func_08AF2948(game, view, mask_word);
                func_08AF2960(game, view, word(game, r + 0xCu));
                if (camera != 0u && u8_at(game, r + 0x11u) != 0u) {
                    const u32 small = frame.at(0x40u), big = frame.at(0xC0u);
                    func_08B56A00(game, 1u);
                    call_pointer(game, word(game, word(game, camera) + 8u), {small, camera});
                    func_08B4E734(game, big, small);
                    func_08B568DC(game, big);
                    func_08B56A00(game, 0u);
                    call_pointer(game, word(game, word(game, camera) + 0xCu), {frame.at(0u), camera});
                    func_08B4E734(game, big, frame.at(0u));
                    func_08B568DC(game, big);
                }
                func_08AF2864(game, view);
                const u32 overlay = word(game, word(game, self + 4u) + 0x2B4u);
                if (overlay != 0u && u8_at(game, r + 0x10u) != 0u) (void)call_address(game, word(game, word(game, overlay) + 8u), {overlay, view});
                const u32 object = word(game, r);
                call_pointer(game, word(game, word(game, object) + 8u), {object, view});
                func_08B5380C(game);
            }
            a0 = word(game, self + 4u);
        }
    }
    func_08B56A00(game, 1u);
    func_08B56940(game);
    func_08B56A00(game, 0u);
    if (camera != 0u) (void)func_08B568DC(game, frame.at(0x80u));
    func_08B56940(game);
    func_08AF2828(game, view, fp);
    func_08AF2948(game, view, word(game, frame.at(0x100u)));
    return func_08AF2960(game, view, word(game, frame.at(0x104u)));
}

GT_FUNCTION(0x08AF1DC8u, func_08AF1DC8, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_08AF1C40(game, word(game, self + 4u), a1, a2);
}

// func_08AF1DE0 with other constants:
GT_FUNCTION(0x08AF1DD0u, func_08AF1DD0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 state = word(game, a0 + 0x4u);
    func_08AF1C40(game, state, a1, word(game, state + 0x2A4u) & a2);
}

// func_08AF1DE0(this, a, mask): func_08AF1C40(this->ptr4, a, ptr4's mask at +0x2A0 & mask).
GT_FUNCTION(0x08AF1DE0u, func_08AF1DE0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 state = word(game, a0 + 0x4u);
    func_08AF1C40(game, state, a1, word(game, state + 0x2A0u) & a2);
}

// func_08AF1DF0(this): after func_08AF1490, the +0x4 block's list is emptied (+0x4..+0x14 cleared) and its
// nodes freed (func_08B35254, next +0x84) along with the first node's chain (next +0x80); then the
// block's +0x2B0..+0x2BC are cleared.
GT_FUNCTION(0x08AF1DF0u, func_08AF1DF0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_08AF1490(game, self);
    const u32 block = word(game, self + 0x4u);
    u32 node = word(game, block + 0x4u);
    for (const u32 at : {20u, 8u, 4u, 16u, 12u}) put(game, block + at, 0u);
    if (node != 0u) {
        for (u32 link = word(game, node + 0x80u); link != 0u;) {
            const u32 next = word(game, link + 0x80u);
            (void)gt_libc_free(game, link);
            link = next;
        }
        while (node != 0u) {
            const u32 next = word(game, node + 0x84u);
            (void)gt_libc_free(game, node);
            node = next;
        }
    }
    for (const u32 at : {688u, 692u, 696u, 700u}) put(game, word(game, self + 0x4u) + at, 0u);
}

// 0x08AF1E98 (a0 = self): vtable 0x08CD7000; a 0x330-byte block from 0x08B62344 with +4..+0x14 zero, 0x20 records of
// three zero words at +0x18 (step 0x14), -1 at +0x2AC, 1 at +0x313, 0x08CB4AA8 at +0x320, the zero words down to
// +0x2BC and the bytes / words at +0x310..+0x31C; stored at self+4, self+8 = 0x08D77278. The guarded 0x08D77270 global
// (vtable 0x08CD7018 at 0x08D77278) initialized once. v0: the `lui` half 0x08D70000, or 0x08B64494's answer when it
// initialized (the `lui 0x4D` value is overwritten by that call).
GT_FUNCTION(0x08AF1E98u, func_08AF1E98, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD7000u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x330u));
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    put(game, block + 0x10u, 0u);
    put(game, block + 0x14u, 0u);
    u32 record = block + 0x18u;
    for (u32 i = 0x20u; i != 0u; i -= 1u) {
        put(game, record, 0u);
        put(game, record + 4u, 0u);
        put(game, record + 8u, 0u);
        record += 0x14u;
    }
    put(game, block + 0x2ACu, 0xFFFFFFFFu);
    put8(game, block + 0x313u, 1u);
    put(game, block + 0x320u, 0x08CB4AA8u);
    put(game, block + 0x298u, 0u);
    put(game, block + 0x29Cu, 0u);
    put(game, block + 0x2A0u, 0u);
    put(game, block + 0x2A4u, 0u);
    put(game, block + 0x2A8u, 0u);
    put(game, block + 0x2B0u, 0u);
    put(game, block + 0x2B4u, 0u);
    put(game, block + 0x2B8u, 0u);
    put(game, block + 0x2BCu, 0u);
    put8(game, block + 0x310u, 0u);
    put8(game, block + 0x311u, 1u);
    put8(game, block + 0x312u, 1u);
    put(game, block + 0x31Cu, 0u);
    put(game, block + 0x318u, 0u);
    put(game, block + 0x314u, 0u);
    put(game, self + 4u, block);
    u32 answer = ((0x08D77278u + 0x8000u) & 0xFFFF0000u);
    if (s8_at(game, 0x08D77270u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D77270u)) != 0u) {
            put(game, 0x08D77278u, 0x08CD7018u);
            answer = static_cast<u32>(func_08B64494(game, 0x08D77270u));
        }
    }
    put(game, self + 8u, 0x08D77278u);
    return answer;
}

GT_FUNCTION(0x08AF20E8u, func_08AF20E8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFE70u);
    return 0x08CBFE70u;
}

GT_FUNCTION(0x08AF20F8u, func_08AF20F8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFE70u);
    return 0x08CBFE70u;
}

GT_FUNCTION(0x08AF2108u, func_08AF2108, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFE70u);
    func_08B64654(game, self);
}

// Jumps to the float formatter with swapped arguments and a zero value.
GT_FUNCTION(0x08AF2118u, func_08AF2118, Word, (Game &game, u32 first, u32 a1)) {
    const float next_f0 = 0.0f;
    return func_08AF2978(game, a1, first, next_f0);
}

// func_089293E4 with other constants:
GT_FUNCTION(0x08AF212Cu, func_08AF212C, Void, (Game &game, u32, u32 out)) {
    put(game, out + 0x8u, 0u);
    put(game, out + 0x0u, 0u);
    put(game, out + 0x4u, 0u);
}

// func_08AF213C(a, b): the virtual +0x10 of a fills a local, func_08AF2758(b, &local) gives x, then
// func_08AF2978(b, a, x).
GT_FUNCTION(0x08AF213Cu, func_08AF213C, Word, (Game &game, u32 a, u32 b)) {
    Frame frame(game, 0x20u);
    call_pointer(game, word(game, word(game, a) + 0x10u), {a, frame.at(0u)});
    const float x = func_08AF2758(game, b, frame.at(0u));
    return func_08AF2978(game, b, a, x);
}

GT_FUNCTION(0x08AF2194u, func_08AF2194, Void, (Game &)) {
}

// func_08AF22A4(this, x): func_08AF24B0(this, x) at the offset +0x18/+0x1C — directly when it is (0, 1),
// else with the offset applied around it: to the camera func_08AF2840(x) gives (func_08AFA404, restored
// after), or to the GU offset (func_08B58960, the previous one from func_08B551A8 restored after).
GT_FUNCTION(0x08AF22A4u, func_08AF22A4, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x30u);
    if (float_at(game, self + 24u) == 0.0f && float_at(game, self + 28u) == 1.0f) {
        func_08AF24B0(game, self, x);
        return;
    }
    const u32 camera = func_08AF2840(game, x);
    if (camera == 0u) {
        (void)func_08B551A8(game, frame.at(0u), frame.at(4u));
        (void)func_08B58960(game, float_at(game, self + 24u), float_at(game, self + 28u));
        (void)func_08AF24B0(game, self, x);
        func_08B58960(game, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)));
        return;
    }
    const float saved_x = float_at(game, camera + 32u), saved_y = float_at(game, camera + 36u);
    (void)func_08AFA404(game, camera, float_at(game, self + 24u), float_at(game, self + 28u));
    (void)func_08B58960(game, float_at(game, self + 24u), float_at(game, self + 28u));
    (void)func_08AF24B0(game, self, x);
    func_08AFA404(game, camera, saved_x, saved_y);
}

// Stores two bytes at +0x14 and +0x15.
GT_FUNCTION(0x08AF23B4u, func_08AF23B4, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put8(game, self + 0x15u, static_cast<u8>(a2));
    put8(game, self + 0x14u, static_cast<u8>(a1));
}

// func_08AF23C0(this, arg) -> func_08C3F490(&{+0x4, 0}, &{0, +0x8}, arg): two local pairs built from
// this.
GT_FUNCTION(0x08AF23C0u, func_08AF23C0, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), word(game, self + 0x8u));
    put(game, frame.at(0x8u), word(game, self + 0x4u));
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x0u), 0u);
    return func_08C3F490(game, frame.at(0x8u), frame.at(0x0u), arg);
}

// func_08AF24B0(this, x): func_08AFBEF4(this) when func_08AF2A98(x) is non-zero, func_08AF23FC(this, x), then func_08AF8490 (tail call).
GT_FUNCTION(0x08AF24B0u, func_08AF24B0, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        if (func_08AF2A98(game, x) != 0u) (void)func_08AFBEF4(game);
        (void)func_08AF23FC(game, self, x);
    }
    func_08AF8490(game);
}

// func_08AF2640(this) -> func_08C3F598(this + 4, the words at +0x4 and +0x8).
GT_FUNCTION(0x08AF2640u, func_08AF2640, Void, (Game &game, u32 self)) {
    func_08C3F598(game, self + 0x4u, word(game, self + 0x4u), word(game, self + 0x8u));
}

GT_FUNCTION(0x08AF26A8u, func_08AF26A8, Void, (Game &)) {
}

GT_FUNCTION(0x08AF26C0u, func_08AF26C0, Void, (Game &game, u32 a0, float f0)) {
    const u32 object = word(game, a0);
    put(game, object + 0x50u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08AF26CCu, func_08AF26CC, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self);
    return u8_at(game, inner + 84u);
}

GT_FUNCTION(0x08AF26D8u, func_08AF26D8, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 84u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x08AF26E4u, func_08AF26E4, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 16u);
}

// func_08AF26F0() -> func_08AF1430(the active object), or 0 when there is none.
GT_FUNCTION(0x08AF26F0u, func_08AF26F0, Word, (Game &game, u32 a0)) {
    u32 active;
    {
        Frame frame(game, 0x10u);
        active = func_08AF26E4(game, a0);
    }
    if (active != 0u) {
        return func_08AF1430(game, active);
    }
    return 0u;
}

GT_FUNCTION(0x08AF27B4u, func_08AF27B4, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 16u);
}

// func_08AF27C0() -> func_08AF1298(func_08AF27B4()), or 0 when there is no object.
GT_FUNCTION(0x08AF27C0u, func_08AF27C0, Word, (Game &game, u32 a0)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08AF27B4(game, a0);
    }
    if (object != 0u) {
        return func_08AF1298(game, object);
    }
    return 0u;
}

// 0x08AF27F4 (a0 = object): 0x08AF27B4(a0) gives an object whose word +4 has the answer at +0x2B8 via 0x08AF1280;
// a null answer gives v0 = 0.
GT_FUNCTION(0x08AF27F4u, func_08AF27F4, Word, (Game &game, u32 a0)) {
    u32 found;
    {
        Frame frame(game, 0x10u);
        found = func_08AF27B4(game, a0);
    }
    if (found == 0u) {
        return 0u;
    }
    return func_08AF1280(game, found);
}

GT_FUNCTION(0x08AF2828u, func_08AF2828, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 16u, value);
}

GT_FUNCTION(0x08AF2834u, func_08AF2834, Word, (Game &game, u32 self)) {
    return word(game, word(game, self));
}

GT_FUNCTION(0x08AF2840u, func_08AF2840, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 4u);
}

GT_FUNCTION(0x08AF284Cu, func_08AF284C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x0u);
    put(game, object + 0x0u, a1);
}

GT_FUNCTION(0x08AF2858u, func_08AF2858, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x0u);
    put(game, object + 0x4u, a1);
}

GT_FUNCTION(0x08AF28F4u, func_08AF28F4, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 8u);
}

GT_FUNCTION(0x08AF2900u, func_08AF2900, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 8u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF290Cu, func_08AF290C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 12u);
}

GT_FUNCTION(0x08AF2918u, func_08AF2918, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 12u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF2924u, func_08AF2924, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 52u);
}

GT_FUNCTION(0x08AF2930u, func_08AF2930, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x0u);
    put(game, object + 0x34u, a1);
}

GT_FUNCTION(0x08AF293Cu, func_08AF293C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 56u);
}

GT_FUNCTION(0x08AF2948u, func_08AF2948, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 56u, value);
}

GT_FUNCTION(0x08AF2954u, func_08AF2954, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 60u);
}

GT_FUNCTION(0x08AF2960u, func_08AF2960, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 60u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF296Cu, func_08AF296C, Word, (Game &game, u32 self)) {
    return word(game, self) + 64u;
}

// ---- 0x08AF2978: 0x08AF296C(*(a0)), then tail-call 0x08AF10C4(that, a1) with the original $f12. ----
GT_FUNCTION(0x08AF2978u, func_08AF2978, Word, (Game &game, u32 a0, u32 second, float f)) {
    const u32 object = word(game, a0);
    u32 value;
    {
        Frame frame(game, 0x20u);
        value = func_08AF296C(game, object);
    }
    return func_08AF10C4(game, value, second, f);
}

GT_FUNCTION(0x08AF29B8u, func_08AF29B8, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0u);
    put8(game, answer + 76u, static_cast<u8>(a1));
}

GT_FUNCTION(0x08AF29C4u, func_08AF29C4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0u);
    return u8_at(game, kept_v1 + 76u);
}

GT_FUNCTION(0x08AF29D0u, func_08AF29D0, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 20u);
}

GT_FUNCTION(0x08AF29DCu, func_08AF29DC, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 20u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF29E8u, func_08AF29E8, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(24));
}

GT_FUNCTION(0x08AF29F4u, func_08AF29F4, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 24u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF2A00u, func_08AF2A00, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(28));
}

GT_FUNCTION(0x08AF2A0Cu, func_08AF2A0C, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 28u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF2A18u, func_08AF2A18, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(32));
}

GT_FUNCTION(0x08AF2A24u, func_08AF2A24, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 32u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF2A30u, func_08AF2A30, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 36u);
}

GT_FUNCTION(0x08AF2A3Cu, func_08AF2A3C, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 36u, value);
    return word(game, self);
}

// Copies three floats of the object behind a0 into three outputs.
GT_FUNCTION(0x08AF2A48u, func_08AF2A48, Void, (Game &game, u32 self, u32 out_x, u32 out_y, u32 out_z)) {
    put(game, out_x, word(game, word(game, self) + 0x28u));
    put(game, out_y, word(game, word(game, self) + 0x2Cu));
    const u32 object = word(game, self);
    const float z = float_at(game, object + 0x30u);
    put_float(game, out_z, z);
}

// func_08870448 with other constants:
GT_FUNCTION(0x08AF2A70u, func_08AF2A70, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const u32 holder = word(game, a0 + 0x0u);
    put_float(game, holder + 0x28u, f0);
    put_float(game, holder + 0x2Cu, f1);
    put_float(game, holder + 0x30u, f2);
    return holder;
}

GT_FUNCTION(0x08AF2A8Cu, func_08AF2A8C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 85u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x08AF2A98u, func_08AF2A98, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0u);
    return u8_at(game, kept_v1 + 85u);
}

GT_FUNCTION(0x08AF2AA4u, func_08AF2AA4, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(88));
}

GT_FUNCTION(0x08AF2AB0u, func_08AF2AB0, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 88u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF2ABCu, func_08AF2ABC, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(92));
}

GT_FUNCTION(0x08AF2AC8u, func_08AF2AC8, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 92u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF2AD4u, func_08AF2AD4, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(96));
}

GT_FUNCTION(0x08AF2AE0u, func_08AF2AE0, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 96u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AF2B64u, func_08AF2B64, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    return float_at(game, object + 0x50u);
}

// Resets the state block behind the object.
GT_FUNCTION(0x08AF2B9Cu, func_08AF2B9C, Word, (Game &game, u32 self, u32 first, u32 second)) {
    const u32 state = word(game, self);
    put_float(game, state + 0x18u, 0.5f);
    put(game, state, first);
    put(game, state + 0x4u, second);
    put_float(game, state + 0x5Cu, 1.0f);
    put_float(game, state + 0x60u, 2000.0f);
    put8(game, state + 0x4Cu, 1u);
    put(game, state + 0xA4u, 0u);
    put(game, state + 0x8u, 0u);
    put(game, state + 0xCu, 0u);
    put(game, state + 0x10u, 0u);
    put(game, state + 0x14u, 0u);
    put(game, state + 0x1Cu, 0u);
    put(game, state + 0x20u, 0u);
    put(game, state + 0x24u, 0u);
    put(game, state + 0x34u, 0u);
    put8(game, state + 0x55u, 1u);
    put_float(game, state + 0x58u, 1.0f);
    put(game, state + 0x38u, 0u);
    put(game, state + 0x3Cu, 0u);
    return state;
}

// func_08AF2C0C(this, source, b): resets the +0x0 track state — gain 0.5, scale 1, length 2000, flags +0x4C /
// +0x55 set, the rest cleared — taking +0x0 / +0x4 from source's +0x8 / +0xC; then +0x8 = source, +0xC = b.
GT_FUNCTION(0x08AF2C0Cu, func_08AF2C0C, Void, (Game &game, u32 a0, u32 source, u32 a2)) {
    const u32 state = word(game, a0);
    const u32 one = std::bit_cast<u32>(1.0f);
    const u32 first = source != 0u ? word(game, source + 8u) : 0u, second = source != 0u ? word(game, source + 12u) : 0u;
    put(game, state + 24u, std::bit_cast<u32>(0.5f));
    put(game, state + 0u, first);
    put(game, state + 4u, second);
    put(game, state + 92u, one);
    put(game, state + 96u, std::bit_cast<u32>(2000.0f));
    put8(game, state + 76u, 1u);
    for (const u32 at : {8u, 12u, 16u, 20u, 28u, 32u, 36u, 52u}) put(game, state + at, 0u);
    put8(game, state + 85u, 1u);
    put(game, state + 88u, one);
    for (const u32 at : {56u, 60u, 164u}) put(game, state + at, 0u);
    put(game, state + 12u, a2);
    put(game, state + 8u, source);
}

// 0x08AF2CF4: *this = a1; r = 0x08AF296C(a1); tail call 0x08BD3210(r, r[0], r[1]).
GT_FUNCTION(0x08AF2CF4u, func_08AF2CF4, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    put(game, self, value);
    const u32 result = func_08AF296C(game, value);
    const u32 first = word(game, result);
    const u32 second = word(game, result + 4u);
    frame.close();
    return func_08BD3210(game, result, first, second);
}

// func_08AF2D98(out = a0, first = a1, second = a2): a 0xA8-byte block (0x08B62344) taking (first, second) at +0/+4,
// 0.5f at +0x18, 2000.0f at +0x60, 1.0f at +0x50/+0x58/+0x5C, bytes 1 at +0x4C/+0x54/+0x55 and its words zeroed,
// stored at *out; the static 0x08D77288 (vtable 0x08CD7138) behind the guard 0x08D77280 goes at out + 4.
GT_FUNCTION(0x08AF2D98u, func_08AF2D98, Word, (Game &game, u32 out, u32 first, u32 second)) {
    u32 result = 0u;
    constexpr u32 kGuard = 0x08D77280u;
    constexpr u32 kStatic = 0x08D77288u;
    Frame frame(game, 0x20u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0xA8u));
    put(game, block, first);
    put(game, block + 4u, second);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    put(game, block + 0x10u, 0u);
    put(game, block + 0x14u, 0u);
    put_float(game, block + 0x18u, 0.5f);
    put(game, block + 0x1Cu, 0u);
    put(game, block + 0x20u, 0u);
    put(game, block + 0x24u, 0u);
    put(game, block + 0x28u, 0u);
    put(game, block + 0x2Cu, 0u);
    put(game, block + 0x30u, 0u);
    put(game, block + 0x34u, 0u);
    put(game, block + 0x38u, 0u);
    put(game, block + 0x3Cu, 0u);
    put(game, block + 0x40u, 0u);
    put(game, block + 0x44u, 0u);
    put(game, block + 0x48u, 0u);
    put8(game, block + 0x4Cu, 1u);
    put_float(game, block + 0x50u, 1.0f);
    put8(game, block + 0x54u, 1u);
    put8(game, block + 0x55u, 1u);
    put_float(game, block + 0x58u, 1.0f);
    put_float(game, block + 0x5Cu, 1.0f);
    put_float(game, block + 0x60u, 2000.0f);
    put(game, block + 0xA4u, 0u);
    put(game, out, block);
    const s32 guard_byte = s8_at(game, kGuard);
    result = static_cast<u32>(guard_byte);
    if (guard_byte == 0) {
        const u32 granted = static_cast<u32>(func_08B6441C(game, kGuard)); result = granted;
        if (granted != 0u) {
            put(game, kStatic, 0x08CD7138u);
            result = static_cast<u32>(func_08B64494(game, kGuard));
        }
    }
    put(game, out + 4u, kStatic);
    return result;
}

GT_FUNCTION(0x08AF3084u, func_08AF3084, Word, (Game &game, u32 out, u32 record)) {
    constexpr float kHalfDegreesToRadians = std::bit_cast<float>(0x3C0EFA35u);
    Frame frame(game, 0x60u);
    u32 object = word(game, record + 4u);
    if (object == 0u) object = word(game, record + 8u);
    if (object == 0u) {
        (void)func_08AF4294(game, out, record);
        return out;
    }
    call_pointer(game, word(game, word(game, object) + 8u), {frame.at(0u), object});
    const float angle = float_at(game, record + 0x14u);
    float scale = float_at(game, record + 0x10u);
    if (!(angle == 0.0f)) {
        const float root = func_08B66604(game, hot::psp_mul(angle, kHalfDegreesToRadians));
        scale = hot::psp_mul(scale, hot::psp_mul(root, float_at(game, frame.at(0x14u))));
    }
    const float negated = std::bit_cast<float>(std::bit_cast<u32>(float_at(game, record + 0xCu)) ^ 0x80000000u);
    const float shift = hot::psp_mul(negated / scale, float_at(game, frame.at(0u)));
    const float second = float_at(game, record + 0x18u);
    put_float(game, frame.at(0x24u), float_at(game, frame.at(0x24u)) + (second + second));
    put_float(game, frame.at(0x20u), float_at(game, frame.at(0x20u)) + shift);
    (void)func_08B4E734(game, out, frame.at(0u));
    return out;
}

// func_08AF3170(out, source) -> out: the matrix the source's object (+0x4, else +0x8) builds (virtual +0x8)
// with its translation moved by twice (+0xC + +0x14 m00, +0x10 + +0x18 m11), copied by func_08B4E734;
// func_08AF4294(out, source) without an object.
GT_FUNCTION(0x08AF3170u, func_08AF3170, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x50u);
    u32 object = word(game, source + 0x4u);
    if (object == 0u) object = word(game, source + 0x8u);
    if (object == 0u) {
        (void)func_08AF4294(game, out, source);
        return out;
    }
    call_pointer(game, word(game, word(game, object) + 0x8u), {frame.at(0u), object});
    const float x = float_at(game, source + 0xCu) + hot::psp_mul(float_at(game, source + 0x14u), float_at(game, frame.at(0u)));
    const float y = float_at(game, source + 0x10u) + hot::psp_mul(float_at(game, source + 0x18u), float_at(game, frame.at(20u)));
    put(game, frame.at(32u), std::bit_cast<u32>(float_at(game, frame.at(32u)) + (x + x)));
    put(game, frame.at(36u), std::bit_cast<u32>(float_at(game, frame.at(36u)) + (y + y)));
    (void)func_08B4E734(game, out, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08AF32A8u, func_08AF32A8, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B4E734(game, self, a1 + 0x60u);
    return self;
}

GT_FUNCTION(0x08AF32D4u, func_08AF32D4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B4E734(game, self, a1 + 0x20u);
    return self;
}

// Fills the output matrix from a source (copy through its virtual, or scale a measured one) and returns it.
GT_FUNCTION(0x08AF3E48u, func_08AF3E48, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x90u);
    u32 object = word(game, source + 0x4u);
    if (object == 0u && word(game, source + 0x8u) == 0u) {
        func_08AF4294(game, out, source);
        return out;
    }
    if (float_at(game, source + 0xCu) == 0.0f && float_at(game, source + 0x10u) == 1.0f) {
        if (object == 0u) object = word(game, source + 0x8u);
        call_pointer(game, word(game, word(game, object) + 0x8u), {out, object, object});
        return out;
    }
    if (object == 0u) object = word(game, source + 0x8u);
    call_pointer(game, word(game, word(game, object) + 0x8u), {frame.at(0x0u), object, object});
    const float wanted = float_at(game, source + 0xCu);
    const float height = float_at(game, frame.at(0x14u));
    const float width = float_at(game, frame.at(0x0u));
    const float aspect = height / width;
    const float scale_y = float_at(game, source + 0x10u);
    float scale_x = 1.0f;
    if (!(wanted == 0.0f)) scale_x = aspect / wanted;
    scale_x = hot::psp_mul(scale_x, scale_y);
    put_float(game, frame.at(0x40u), scale_x);
    put_float(game, frame.at(0x54u), scale_y);
    put_float(game, frame.at(0x7Cu), 1.0f);
    put(game, frame.at(0x50u), 0u);
    put(game, frame.at(0x60u), 0u);
    put(game, frame.at(0x70u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x74u), 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x58u), 0u);
    put_float(game, frame.at(0x68u), 1.0f);
    put(game, frame.at(0x78u), 0u);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x6Cu), 0u);
    func_08B4E9D4(game, frame.at(0x0u), frame.at(0x40u));
    func_08B4E734(game, out, frame.at(0x0u));
    return out;
}

// func_08AF3FA0(value) -> value, after func_08B56790(0, value, 0, 0).
GT_FUNCTION(0x08AF3FA0u, func_08AF3FA0, Word, (Game &game, u32 value)) {
    Frame frame(game, 0x10u);
    (void)func_08B56790(game, 0u, value, 0u, 0u);
    return value;
}

// func_08AF3FD8(value) -> value, after func_08B56790(1, value, 0, 0).
GT_FUNCTION(0x08AF3FD8u, func_08AF3FD8, Word, (Game &game, u32 value)) {
    Frame frame(game, 0x10u);
    (void)func_08B56790(game, 1u, value, 0u, 0u);
    return value;
}

} // namespace gt::game
