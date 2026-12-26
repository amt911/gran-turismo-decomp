// Functions from 08AEC000 on, in address order.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Global swaps: func_08AEC01C (0x08D41AD0 + 0x98 is the word), func_08AD9748 (0x08CDFB38), func_08AD9738
// (0x08CDFB34): the word becomes the argument, the old one is returned.
GT_FUNCTION(0x08AEC01Cu, func_08AEC01C, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 slot = 0x08D41AD0u + 152u;
    result = word(game, slot);
    put(game, slot, a0);
    return result;
}

// 0x08AEC61C: 0x08C7AA20(the word at 0x08D41AD0 + 0x49C, 1, 0), then every 0x6C-byte record of the table at +0x4B0 (count at +0x4B4)
// whose word at +4 is non-zero has the words +4 + 4k copied to +0x38 + 4k for the set bits k = 1..12 of that flag word, the flag
// word or-ed into +0x38 and +4 cleared; 0x08C7AA08(the same word, 1) ends it and v0 = the word at +0x4BC.
GT_FUNCTION(0x08AEC61Cu, func_08AEC61C, Word, (Game &game)) {
    constexpr u32 kTable = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    call_address(game, 0x08C7AA20u, {word(game, kTable + 0x49Cu), 1u, 0u});
    if (static_cast<s32>(word(game, kTable + 0x4B4u)) > 0) {
        s32 index = 0;
        u32 offset = 0u;
        do {
            const u32 record = word(game, kTable + 0x4B0u) + offset;
            const u32 flags = word(game, record + 4u);
            if (flags != 0u) {
                const u32 pending = record + 4u;
                const u32 target = record + 0x38u;
                for (u32 bit = 1u; bit < 13u; ++bit) {
                    if (((flags >> bit) & 1u) != 0u) put(game, target + 4u * bit, word(game, pending + 4u * bit));
                }
                put(game, target, word(game, target) | flags);
                put(game, pending, 0u);
            }
            ++index;
            offset += 0x6Cu;
        } while (index < static_cast<s32>(word(game, kTable + 0x4B4u)));
    }
    const u32 result = word(game, kTable + 0x4BCu);
    call_address(game, 0x08C7AA08u, {word(game, kTable + 0x49Cu), 1u});
    return result;
}

// Tears down the global record table: disposes each active record, frees the record array and its index slot.
GT_FUNCTION(0x08AECD60u, func_08AECD60, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    constexpr u32 kTable = 0x08D41AD0u;
    if (word(game, kTable + 0x464u) == 0u) return;
    if (static_cast<s32>(word(game, kTable + 0x47Cu)) > 0) {
        u32 offset = 0u;
        s32 done = 0;
        do {
            const u32 record = word(game, kTable + 0x478u) + offset;
            ++done;
            offset += 0x60B0u;
            if (static_cast<s32>(word(game, record + 0x14u)) >= 0) {
                put(game, record + 0x10u, 0u);
                call_address(game, 0x08C7AA08u, {word(game, record + 0x18u), 1u});
                call_address(game, 0x08C7A9D8u, {word(game, record + 0x14u), 0u});
                call_address(game, 0x08C7AAA0u, {word(game, record + 0x14u)});
                put(game, record + 0x14u, 0xFFFFFFFFu);
            }
            func_08AEC800(game, record);
            func_08AEEEF4(game, word(game, record + 4u));
            const u32 value = word(game, record + 0x2Cu);
            if (static_cast<s32>(value) >= 0) {
                func_08AEEE50(game, word(game, record + 4u), word(game, record + 0x20u), value);
                put8(game, record + 0x3Fu, 0u);
                put(game, record + 0x2Cu, 0xFFFFFFFFu);
            }
            const u32 first = word(game, record + 0x1Cu);
            if (static_cast<s32>(first) >= 0) {
                call_address(game, 0x08C7A9E0u, {first});
                put(game, record + 0x1Cu, 0xFFFFFFFFu);
            }
            const u32 second = word(game, record + 0x18u);
            if (static_cast<s32>(second) >= 0) {
                call_address(game, 0x08C7A9E0u, {second});
                put(game, record + 0x18u, 0xFFFFFFFFu);
            }
        } while (done < static_cast<s32>(word(game, kTable + 0x47Cu)));
    }
    const u32 records = word(game, kTable + 0x478u);
    if (records != 0u) {
        func_08AD85C8(game, records);
        put(game, kTable + 0x478u, 0u);
    }
    const u32 index = word(game, kTable + 0x474u);
    if (static_cast<s32>(index) >= 0) {
        call_address(game, 0x08C7A9E0u, {index});
        put(game, kTable + 0x474u, 0xFFFFFFFFu);
    }
}

GT_FUNCTION(0x08AECEBCu, func_08AECEBC, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, self + 0x209Cu);
    return word(game, self + 0x2098u) - kept_v1;
}

GT_FUNCTION(0x08AECF9Cu, func_08AECF9C, Word, (Game &game, u32 self)) {
    return word(game, self + 8348u);
}

GT_FUNCTION(0x08AECFD4u, func_08AECFD4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x2094u);
    return a0 + kept_v1 + 0x20A0u;
}

// Takes the first free 0x60B0-byte entry (byte +0x38 clear) of the 0x08D41AD0 table, initialises it from the arguments and the
// mode's flag pair (the ninth argument, on the stack, is a source handle; negative: the entry's own buffer) and answers its +4 word.
// An unknown mode or a full table reports through 0x08AD83B8 and answers -1.
GT_FUNCTION(0x08AED688u, func_08AED688, Word, (Game &game, u32 owner, u32 kind, u32 mode, u32 slot, u32 arg20, u32 arg24, u32 arg28, u32 arg3e)) {
    Frame frame(game, 0x40u);
    const u32 source = word(game, frame.at(0x40u));
    // The report's fifth argument is the mode for an unknown one; a full table leaves the function's own there.
    const auto fail = [&](u32 line, u32 message, u32 detail) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, line, message, detail, arg24, arg28, arg3e);
        }
        return 0xFFFFFFFFu;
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
        return fail(0x968u, 0x08C92304u, mode);
    }
    put(game, frame.at(0u), flags);
    put(game, frame.at(4u), extra);
    const u32 count = word(game, 0x08D41AD0u + 0x47Cu);
    if (signed_of(count) <= 0) return fail(0x975u, 0x08C92320u, arg20);
    u32 entry = word(game, 0x08D41AD0u + 0x478u);
    u32 found = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 occupied = u8_at(game, entry + 0x38u);
        found = entry;
        entry += 0x60B0u;
        if (occupied == 0u) break;
        if (index + 1u == count) return fail(0x975u, 0x08C92320u, arg20);
    }
    put(game, found + 8u, owner);
    func_08AE0BAC(game, owner, 0u, 0u, 0u, 0u, found + 0xCu, arg28, arg3e);
    put(game, found + 0x20u, arg20);
    put(game, found + 0x24u, arg24);
    put(game, found + 0x28u, arg28);
    put8(game, found + 0x38u, 0u);
    put16(game, found + 0x30u, word(game, frame.at(0u)));
    put16(game, found + 0x32u, mode);
    put8(game, found + 0x35u, slot);
    put8(game, found + 0x36u, kind);
    put8(game, found + 0x3Eu, arg3e);
    put16(game, found + 0x42u, 0x1000u);
    put(game, found + 0x2Cu, 0xFFFFFFFFu);
    put8(game, found + 0x34u, 0xFFu);
    put8(game, found + 0x37u, 0u);
    put8(game, found + 0x39u, 0u);
    put8(game, found + 0x3Au, 0u);
    put8(game, found + 0x3Bu, 0u);
    put8(game, found + 0x3Cu, 0u);
    put8(game, found + 0x3Du, 0u);
    put16(game, found + 0x40u, 0x1000u);
    if (signed_of(source) < 0) {
        put(game, found + 0x2084u, (found + 0x83u) & ~0x3Fu);
        put(game, found + 0x2088u, 0x2000u);
        put(game, found + 0x208Cu, 0xFFFFFFFFu);
    } else {
        func_08ADA4D8(game, source);
        put(game, found + 0x208Cu, source);
        func_08ADA644(game, source, 0x40u, 0x40u);
        const u32 first = func_08ADA6E8(game, source);
        put(game, found + 0x2084u, first);
        const u32 second = func_08ADA718(game, source);
        put(game, found + 0x2088u, second);
    }
    put(game, found + 0x209Cu, 0u);
    put(game, found + 0x2098u, word(game, frame.at(4u)));
    put(game, found + 0x60A8u, 0u);
    put(game, found + 0x60ACu, 0u);
    put16(game, found + 0x60A4u, 0x1000u);
    put8(game, found + 0x38u, 1u);
    put(game, found + 0x2090u, 0u);
    put(game, found + 0x2094u, 0u);
    put16(game, found + 0x60A6u, 0u);
    call_address(game, 0x08C7AA08u, {word(game, found + 0x18u), 1u});
    return word(game, found + 4u);
}

GT_FUNCTION(0x08AEDAC4u, func_08AEDAC4, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 found = func_08AEDA20(game, a0, 0x08C92350u);
        if (found != 0u) {
            put8(game, found + 0x3Au, 1u);
        }
    }
}

// 0x08AEDAF4: for i in [0, table.count): if 0x08AEDA20(i, 0) != 0 then 0x08AEDAC4(i). v0 = 0 at the end.
// count = word(0x08D41AD0 + 0x47C); none when count <= 0 (v0 = the table address then).
GT_FUNCTION(0x08AEDAF4u, func_08AEDAF4, Word, (Game &game, u32, u32, u32, u32, u32, u32, u32, u32)) {
    constexpr u32 table = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    const s32 count = static_cast<s32>(word(game, table + 0x47Cu));
    if (count <= 0) {
        return table;
    }
    u32 index = 0u;
    s32 limit = count;
    do {
        const u32 current = index;
        const u32 found = func_08AEDA20(game, current, 0u);
        index = current + 1u;
        if (found != 0u) {
            func_08AEDAC4(game, current);
        }
        limit = static_cast<s32>(word(game, table + 0x47Cu));
    } while (static_cast<s32>(index) < limit);
    return 0u;
}

// 0x08AEDC78 (a0 = ?, v0 = a flag word): 0x08AEDA20(a0, 0) gives an object (none: 0). Its byte +0x38 must be set and its byte +0x3A clear (else 0);
// then the signed bytes +0x39, +0x3B, +0x3C and +0x3D build the answer: bit 0 always, bit 1 when +0x39 is set, bit 2 when +0x3B is set, bit 4 when
// +0x3C is set and +0x39 clear, bit 5 when +0x3D is set.
GT_FUNCTION(0x08AEDC78u, func_08AEDC78, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08AEDA20(game, a0, 0u);
    u32 flags = 0u;
    if (found != 0u && u8_at(game, found + 0x38u) != 0u) {
        if (u8_at(game, found + 0x3Au) != 0u) {
            return 0u;
        }
        const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (found + 0x39u)))));
        flags = first != 0u ? 0x3u : 0x1u;
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (found + 0x3Bu))))) != 0u) flags |= 0x4u;
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (found + 0x3Cu))))) != 0u && first == 0u) flags |= 0x10u;
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (found + 0x3Du))))) != 0u) flags |= 0x20u;
    }
    return flags;
}

GT_FUNCTION(0x08AEE130u, func_08AEE130, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 slot = 0x08D41AD0u + 1168u;
    result = word(game, slot);
    put(game, slot, a0);
    return result;
}

GT_FUNCTION(0x08AEE5F0u, func_08AEE5F0, Void, (Game &game, u32 a0)) {
    put(game, 0x08D42004u, a0);
}

GT_FUNCTION(0x08AEE5FCu, func_08AEE5FC, Word, (Game &game)) {
    return word(game, 0x08D42004u);
}

// 0x08AEE608: waits until 0x08C7B118's bit 0x20 is set, answering 1 then (naming the assert sites at 0x08C924C4 /
// 0x08C924D4 with the flag at 0x08CDFB3C), and answers 0 when 0x08AD9E64 says so in between; 0x08C7A988 waits 0xC350.
GT_FUNCTION(0x08AEE608u, func_08AEE608, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if ((call_address(game, 0x08C7B118u, {}).v0 & 0x20u) != 0u) {
        return 1u;
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xBCBu, 0x08C924D4u);
    for (;;) {
        if ((call_address(game, 0x08C7B118u, {}).v0 & 0x20u) != 0u) {
            if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
                func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xBD4u, 0x08C924C4u);
            return 1u;
        }
        if (func_08AD9E64(game) != 0u) {
            return 0u;
        }
        call_address(game, 0x08C7A988u, {0xC350u});
    }
}

// 0x08AEE8C0: a non-negative a1 goes to 0x08C7A840 and its result is returned; a negative result (or a negative a1, which returns at once)
// is the assert path: when the low bit of the word at 0x08CDFB3C is set, 0x08AD83B8(word at 0x08CDFB40, 0x08C91F50, 0xC0C, 0x08C924F8, a1) runs.
// v0 is 0x08CE0000 when that path does not call.
GT_FUNCTION(0x08AEE8C0u, func_08AEE8C0, Void, (Game &game, u32, u32 value)) {
    Frame frame(game, 0x10u);
    if (static_cast<s32>(value) < 0) return;
    const u32 result = call_address(game, 0x08C7A840u, {value}).v0;
    if (static_cast<s32>(result) >= 0) return;
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xC0Cu, 0x08C924F8u, value);
    }
}

// A worker thread's loop: waits for a request, takes it from the queue, runs it and signals the requester.
GT_FUNCTION(0x08AEEB08u, func_08AEEB08, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    const u32 self = 0x08D41AD0u;
    for (;;) {
        call_address(game, 0x08C7AA20u, {word(game, self + 0x4F0u), 1u, 0u});
        if (word(game, self + 0x4E8u) == 0u) break;
        call_address(game, 0x08C7AA20u, {word(game, self + 0x4F8u), 1u, 0u});
        const u32 index = word(game, self + 0x50Cu);
        const u32 base = word(game, self + 0x500u);
        const u32 size = word(game, self + 0x504u);
        const u32 entry = (index << 5) + base;
        const s32 next = static_cast<s32>(index + 1u);
        for (u32 i = 0u; i < 8u; ++i) put(game, self + 0x514u + i * 4u, word(game, entry + i * 4u));
        s32 wrapped = next;
        if (size != 0u) wrapped = (size == 0xFFFFFFFFu) ? 0 : next % static_cast<s32>(size);
        const u32 pending = word(game, self + 0x510u);
        const u32 lock = word(game, self + 0x4F8u);
        put(game, self + 0x50Cu, static_cast<u32>(wrapped));
        put(game, self + 0x510u, pending - 1u);
        call_address(game, 0x08C7AA08u, {lock, 1u});
        call_address(game, 0x08C7AA08u, {word(game, self + 0x4F4u), 1u});
        const s32 command = static_cast<s32>(word(game, self + 0x518u));
        if (command == 1) {
            func_08AEE8C0(game, word(game, self + 0x51Cu), word(game, self + 0x520u));
        } else if (command == 0) {
            func_08AEE744(game, word(game, self + 0x51Cu), word(game, self + 0x520u), word(game, self + 0x524u), self + 0x530u);
        } else if (command == 2) {
            func_08AEE934(game, word(game, self + 0x51Cu), self + 0x520u, word(game, self + 0x524u), word(game, self + 0x528u), word(game, self + 0x52Cu), self + 0x530u);
        }
        call_address(game, 0x08C7AA20u, {word(game, self + 0x4F8u), 1u, 0u});
        const u32 again = word(game, self + 0x4F8u);
        const u32 slot = word(game, self + 0x514u);
        put(game, self + 0x514u, 0xFFFFFFFFu);
        const u32 bit = 1u << (slot & 31u);
        put(game, self + 0x518u, 0xFFFFFFFFu);
        call_address(game, 0x08C7AA08u, {again, 1u});
        call_address(game, 0x08C7A9A0u, {word(game, self + 0x4FCu), bit});
    }
    if ((word(game, 0x08CDFB3Cu) & 4u) != 0u) {
        const u32 thread = call_address(game, 0x08C7AA28u, {0u}).v0;
        func_08AD8464(game, 0x08C92538u, thread, word(game, self + 0x4E4u));
    }
    return 0u;
}

// 0x08AEEE1C (a0-a3): the arguments are shifted (a2 -> a3, a1 -> a2, a1 = 0, t0 = a3, t1 = t2 = 0) and func_08AEED10
// runs with a 0x10 frame; v0 = its result.
GT_FUNCTION(0x08AEEE1Cu, func_08AEEE1C, Void, (Game &game, u32 a0, u32 second, u32 third, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08AEED10(game, a0, 0u, second, third, a3, 0u, 0u);
}

// func_08AEF0FC(this, x) -> func_08AE9CD8 in mode 1 (+0x0, +0x14, +0x4..+0x10, x) for a kind-1 source
// (+0x48) of 2 or 3 parts (+0x18), in mode 2 (+0x0, +0x14, -1, 0, 0, 0, x) for 4 parts of kind 1 or 2;
// -1 otherwise.
GT_FUNCTION(0x08AEF0FCu, func_08AEF0FC, Word, (Game &game, u32 self, u32 x)) {
    const u32 kind = word(game, word(game, self + 0x48u));
    const auto parts = static_cast<s32>(word(game, self + 0x18u));
    Frame frame(game, 0x10u);
    if (kind == 1u && parts >= 2 && parts < 4)
        return func_08AE9CD8(game, 1u, word(game, self), word(game, self + 0x14u), word(game, self + 0x4u), word(game, self + 0x8u), word(game, self + 0xCu), word(game, self + 0x10u), x);
    else if ((kind == 1u || kind == 2u) && parts == 4)
        return func_08AE9CD8(game, 2u, word(game, self), word(game, self + 0x14u), 0xFFFFFFFFu, 0u, 0u, 0u, x);
    else
        return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08AEF8E4u, func_08AEF8E4, Word, (Game &game, u32 index, u32 a1, u32 a2)) {
    constexpr u32 kTable = 0x08D41AD0u;
    u32 found = 0u;
    if (static_cast<s32>(index) >= 0 && !(static_cast<s32>(word(game, kTable + 0xA0u) - 1u) < static_cast<s32>(index))) {
        const u32 record = word(game, kTable + 0x9Cu) + index * 56u;
        found = 1u;
        put(game, a1, word(game, record + 0x18u));
        put(game, a2, word(game, record + 0x1Cu));
    }
    return found;
}

// 0x08AEF93C: 0x08AE9534: a `lw v0, 0x4540($v1)` getter of the word at 0x08D40A40.
GT_FUNCTION(0x08AEF93Cu, func_08AEF93C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08AE9534(game);
}

// 0x08AEF958 (a0 = ?, f0 =): 0x08AEF8E4(a0, sp, sp + 4) fills two words; f0 is 0.0 unless it returned non-zero and the first word is 1, in which
// case 0x08B842AC(sp + 4)'s word, shifted right 16 (arithmetic) and converted to float, is multiplied by the float at 0x08CB6158.
GT_FUNCTION(0x08AEF958u, func_08AEF958, Float, (Game &game, u32 a0)) {
    float kept_f1 = 0.0f;
    Frame frame(game, 0x20u);
    const u32 found = func_08AEF8E4(game, a0, frame.at(0u), frame.at(0x4u));
    if (found != 0u && word(game, frame.at(0u)) == 1u) {
        const u32 scaled = func_08B842AC(game, word(game, frame.at(0x4u)));
        kept_f1 = static_cast<float>(static_cast<s32>(scaled) >> 16);
        return hot::psp_mul(kept_f1, float_at(game, 0x08CB6158u));
    }
    return 0.0f;
}

// 0x08AEF9B0: 0x08AEF958 with the caller's argument registers untouched.
GT_FUNCTION(0x08AEF9B0u, func_08AEF9B0, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08AEF958(game, a0);
}

// 0x08AEFA40: 0x08AEF9CC with the caller's argument registers untouched.
GT_FUNCTION(0x08AEFA40u, func_08AEFA40, Float, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08AEF9CC(game, a0, a1);
}

// 0x08AEFA5C (a0 = ?, f0 =): 0x08AEF8E4(a0, sp, sp + 4) fills two words; f0 is 0.0 unless it returned non-zero, in which case the signed half at
// 0x08D41AD0 + 0x3A4 + 2 * ((first << 5) + second) (first = sp + 0, second = sp + 4) is converted to float and multiplied by the float at
// 0x08CB6160.
GT_FUNCTION(0x08AEFA5Cu, func_08AEFA5C, Float, (Game &game, u32 a0)) {
    float kept_f1 = 0.0f;
    Frame frame(game, 0x20u);
    const u32 found = func_08AEF8E4(game, a0, frame.at(0u), frame.at(0x4u));
    if (found != 0u) {
        const u32 first = word(game, frame.at(0u)), second = word(game, frame.at(0x4u));
        const u32 entry = 0x08D41AD0u + ((first << 5) + second) * 2u;
        kept_f1 = static_cast<float>(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (entry + 0x3A4u)))))));
        return hot::psp_mul(kept_f1, float_at(game, 0x08CB6160u));
    }
    return 0.0f;
}

// func_08AEFABC: a call that passes the caller's arguments through; v0 is its result.
GT_FUNCTION(0x08AEFABCu, func_08AEFABC, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08AEFA5C(game, a0);
}

// Index of the active entry with the given id.
GT_FUNCTION(0x08AEFAD8u, func_08AEFAD8, Word, (Game &game, u32 id)) {
    const u32 manager = 0x08D41AD0u;
    const s32 count = static_cast<s32>(word(game, manager + 0x47Cu));
    s32 found = -1;
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = static_cast<u32>(i) * 0x60B0u + word(game, manager + 0x478u);
        if (u8_at(game, entry + 0x38u) != 0u && word(game, entry + 0x8u) == id) {
            found = i;
            break;
        }
    }
    return static_cast<u32>(found);
}

// func_08AEFB40(-, selector = a1): the sound effect presets (the unit of func_08B8443C and its siblings). A selector of 10 or more returns (v0 = 0); 0 switches the unit off (func_08B8443C(1, 0), func_08B844D0(0, 0)); 1..9 set the effect type selector - 1 (func_08B84564), switch it on (func_08B8443C(1, 1)) and pass the preset words D_08D41AD0 + 0x4A0 / 0x4A4 to func_08B844D0 and + 0x4A8 / 0x4AC to func_08B845E8. The selector jumps through the table at 0x08C92590 (ten entries).
// Branches the routes do not take (checked against the asm by hand): selectors of 10 or more and selector 0 (the switch-off arm); every compared case is a preset 1..9.
GT_FUNCTION(0x08AEFB40u, func_08AEFB40, Void, (Game &game, u32, u32 selector)) {
    Frame frame(game, 0x10u);
    if (selector >= 10u) return;
    if (selector == 0u) {
        func_08B8443C(game, 1u, 0u);
        func_08B844D0(game, 0u, 0u);
        return;
    }
    constexpr u32 presets = 0x08D41AD0u;
    func_08B84564(game, selector - 1u);
    func_08B8443C(game, 1u, 1u);
    func_08B844D0(game, word(game, presets + 0x4A0u), word(game, presets + 0x4A4u));
    func_08B845E8(game, word(game, presets + 0x4A8u), word(game, presets + 0x4ACu));
}

// func_08AEFC14(_, x, y): the two sizes (clamped to 0..128, in 32nds) kept at 0x08D41F70 / +0x4 and passed
// to func_08B844D0.
GT_FUNCTION(0x08AEFC14u, func_08AEFC14, Void, (Game &game, u32, u32 a1, u32 a2)) {
    const auto clamp = [](u32 v) { const auto s = static_cast<s32>(v); return s < 0 ? 0u : (s < 128 ? v : 128u); };
    const u32 x = clamp(a1) << 5;
    const u32 y = clamp(a2) << 5;
    put(game, 0x08D41AD0u + 1184u, x);
    put(game, 0x08D41AD0u + 1188u, y);
    Frame frame(game, 0x10u);
    func_08B844D0(game, x, y);
}

// func_08AEFC74(_, channel, level): channel 0 or 1 stores level (clamped to 0..127) in the pair at
// 0x08D41F78 / 0x08D41F7C and hands both to func_08B845E8; other channels are ignored.
GT_FUNCTION(0x08AEFC74u, func_08AEFC74, Void, (Game &game, u32, u32 channel, u32 a2)) {
    constexpr u32 kPair = 0x08D41AD0u + 1192u;
    const auto level = static_cast<s32>(a2);
    if (channel > 1u) {
        return;
    }
    put(game, kPair + 4u * channel, static_cast<u32>(level < 0 ? 0 : std::min(level, 127)));
    Frame frame(game, 0x10u);
    func_08B845E8(game, word(game, kPair), word(game, kPair + 4u));
}

GT_FUNCTION(0x08AEFCF0u, func_08AEFCF0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 first = 0u;
    func_08AEB808(game);
    if (word(game, self + 0x38u) == 0u) {
        put(game, self + 0x3Cu, word(game, self + 0x3Cu) + 1u);
        first = 1u;
    }
    func_08AEB82C(game);
    return first;
}

// 0x08AEB808(self), then the counter at +0x3C is decremented when it was above zero, then 0x08AEB82C.
GT_FUNCTION(0x08AEFD48u, func_08AEFD48, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    u32 remaining = 0u;
    if (static_cast<s32>(word(game, self + 0x3Cu)) - 1 > 0) remaining = word(game, self + 0x3Cu) - 1u;
    put(game, self + 0x3Cu, remaining);
    return func_08AEB82C(game);
}

GT_FUNCTION(0x08AEFD90u, func_08AEFD90, Word, (Game &game, s32 index, u32 report)) {
    Frame frame(game, 0x10u);
    if (index >= 0) {
        const s32 last = static_cast<s32>(word(game, 0x08D41AD0u + 0x544u) - 1u);
        if (!(last < index)) {
            const u32 record = word(game, 0x08D41AD0u + 0x540u) + (static_cast<u32>(index) << 6);
            if ((word(game, record + 0xCu) & 1u) != 0u) {
                return record;
            }
        }
    }
    if (report != 0u && (word(game, 0x08CDFB3Cu) & 1u) != 0u)
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xF1Fu, 0x08C925B8u, report, static_cast<u32>(index));
    return 0u;
}

// 0x08AEFF5C: 0x08AF0910(0), then releases the two ids at 0x08D41AD0 + 0x538 / +0x53C when either is non-negative
// (storing -1 back), and the pointer at +0x540 when set (clearing +0x540 and +0x544). v0 ends as the last word read
// from +0x540 when that pointer is null, as the original leaves it.
GT_FUNCTION(0x08AEFF5Cu, func_08AEFF5C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AF0910(game, 0u);
    constexpr u32 kGlobal = 0x08D41AD0u;
    const u32 first = word(game, kGlobal + 0x538u);
    if (static_cast<s32>(first) >= 0) {
        call_address(game, 0x08C7A9E0u, {first});
        put(game, kGlobal + 0x538u, 0xFFFFFFFFu);
    }
    const u32 second = word(game, kGlobal + 0x53Cu);
    if (static_cast<s32>(second) >= 0) {
        call_address(game, 0x08C7A9C8u, {second});
        put(game, kGlobal + 0x53Cu, 0xFFFFFFFFu);
    }
    const u32 third = word(game, kGlobal + 0x540u);
    if (third != 0u) {
        func_08AD85C8(game, third);
        put(game, kGlobal + 0x544u, 0u);
        put(game, kGlobal + 0x540u, 0u);
    }
}

// Mixes the voice list into `frames` stereo s16 frames at `out`; the list (0x08D42018: next +4; a voice whose +8 id is
// negative ends it) is walked between the import calls 0x08C7AA20 and 0x08C7AA08, and the ids seen go as a bit mask to
// 0x08C7A9A0. While `fresh` a voice overwrites the output and clears the rest (gt_libc_memset); later voices add and clamp.
GT_FUNCTION(0x08AEFFE0u, func_08AEFFE0, Word, (Game &game, u32 out, u32 frames_arg, u32 fresh_arg)) {
    const s32 frames = static_cast<s32>(frames_arg);
    u32 fresh = fresh_arg;
    constexpr u32 kList = 0x08D42018u;
    const auto next_voice = [&](u32 voice) {
        const u32 next = word(game, voice + 4u);
        return static_cast<s32>(word(game, next + 8u)) < 0 ? 0u : next;
    };
    if (next_voice(kList) == 0u) return fresh;
    call_address(game, 0x08C7AA20u, {word(game, 0x08D42008u), 1u, 0u});
    u32 mask = 0u;
    const auto clamp = [](s32 value) {
        return static_cast<u32>(std::min(std::max(value, -0x8000), 0x7FFF));
    };
    const auto sample = [&](u32 address) { return s16_at(game, address); };
    for (u32 voice = next_voice(kList); voice != 0u; voice = next_voice(voice)) {
        const s32 channels = s8_at(game, voice + 0x10u);
        const s32 frame_bytes = channels != 2 ? 2 : 4;
        mask |= 1u << (word(game, voice + 8u) & 31u);
        const s32 queued = static_cast<s32>(word(game, voice + 0x24u));
        s32 wanted = frames;
        if (u8_at(game, voice + 0x11u) != 0u) {
            const s32 rounded = static_cast<s32>(static_cast<u32>(queued) + static_cast<u32>(frame_bytes) - 1u);
            wanted = std::min(frames, quotient(rounded, frame_bytes));
        } else if (quotient(queued, frame_bytes) < frames) {
            continue;
        }
        const s32 left = sample(voice + 0x14u);
        const s32 right = sample(voice + 0x16u);
        const bool unity = left == 0x1000 && right == 0x1000;
        s32 done = 0;
        while (done < wanted) {
            const s32 size = static_cast<s32>(word(game, voice + 0x20u));
            const s32 offset = static_cast<s32>(word(game, voice + 0x2Cu));
            const s32 available = static_cast<s32>(static_cast<u32>(size) - static_cast<u32>(offset));
            const s32 count = std::min(quotient(available, frame_bytes), wanted - done);
            u32 from = word(game, voice + 0x1Cu) + static_cast<u32>(offset);
            u32 to = out + static_cast<u32>(done) * 4u;
            for (s32 i = 0; i < count && (channels == 1 || channels == 2); ++i, to += 4u) {
                s32 in_left = sample(from);
                s32 in_right = channels == 2 ? sample(from + 2u) : in_left;
                from += static_cast<u32>(frame_bytes);
                if (!unity) {
                    in_left = (in_left * left) >> 12;
                    in_right = (in_right * right) >> 12;
                }
                if (fresh != 0u) {
                    put16(game, to, static_cast<u32>(in_left));
                    put16(game, to + 2u, static_cast<u32>(in_right));
                } else {
                    put16(game, to, clamp(sample(to) + in_left));
                    put16(game, to + 2u, clamp(sample(to + 2u) + in_right));
                }
            }
            const s32 bytes = count * frame_bytes;
            put(game, voice + 0x24u, word(game, voice + 0x24u) - static_cast<u32>(bytes));
            const u64 played = ((static_cast<u64>(word(game, voice + 0x34u)) << 32) | word(game, voice + 0x30u)) +
                               static_cast<u64>(static_cast<s64>(count));
            put(game, voice + 0x30u, static_cast<u32>(played));
            put(game, voice + 0x34u, static_cast<u32>(played >> 32));
            const s32 moved = static_cast<s32>(static_cast<u32>(offset) + static_cast<u32>(bytes));
            put(game, voice + 0x2Cu, static_cast<u32>(remainder(moved, size)));
            done += count;
        }
        if (fresh != 0u && done < frames) {
            const u32 rest = static_cast<u32>(frames - done) * 4u;
            gt_libc_memset(game, out + static_cast<u32>(done) * 4u, 0u, rest);
        }
        fresh = 0u;
    }
    call_address(game, 0x08C7AA08u, {word(game, 0x08D42008u), 1u});
    call_address(game, 0x08C7A9A0u, {word(game, 0x08D4200Cu), mask});
    return fresh;
}

} // namespace gt::game
