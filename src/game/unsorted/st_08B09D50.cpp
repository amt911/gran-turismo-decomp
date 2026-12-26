// Structured rewrites of functions from 08B09D50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, value): under the mutex 0x08D473C0, if the record at word(self)+0xD4 has byte +0x29 set and 0x08B096DC(record, value)
// passes, 0x08B09264(record) runs and bytes +0x28 / +0x29 are cleared; returns 1 then, 0 otherwise.
GT_FUNCTION(0x08B09D50u, func_08B09D50, Word, (Game &game, u32 self, u32 value)) {
    constexpr u32 kMutex = 0x08D473C0u;
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, kMutex);
        const u32 record = word(game, self) + 0xD4u;
        if (u8_at(game, record + 0x29u) != 0u && func_08B096DC(game, record, value) != 0u) {
            func_08B09264(game, record);
            put8(game, record + 0x28u, 0u);
            put8(game, record + 0x29u, 0u);
            result = 1u;
        }
        gt_libc_page_heap_heap_unlock(game, kMutex);
    }
    return result;
}

// (self, value): with value != 0, under the mutex 0x08D473C0, if the record at word(self)+0xD4 has byte +0x29 set and
// 0x08B09530(record) returns value, clears byte +0x28 and answers 1; otherwise answers 0.
GT_FUNCTION(0x08B09DE4u, func_08B09DE4, Void, (Game &game, u32 self, u32 value)) {
    constexpr u32 kMutex = 0x08D473C0u;
    if (value != 0u) {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, kMutex);
        const u32 record = word(game, self) + 0xD4u;
        if (u8_at(game, record + 0x29u) != 0u && func_08B09530(game, record) == value) {
            put8(game, record + 0x28u, 0u);
        }
        gt_libc_page_heap_heap_unlock(game, kMutex);
    }
}

// (self): under the mutex at self+0x48, packs the bytes of the 16-slot ring at self+8 from the index at +4 up to the index
// at +0 into a word (first byte lowest) and returns it.
GT_FUNCTION(0x08B0A13Cu, func_08B0A13C, Word, (Game &game, u32 self)) {
    const u32 mutex = self + 0x48u;
    u32 packed = 0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, mutex);
        const u32 end = word(game, self);
        for (u32 index = word(game, self + 4u); index != end; index = (index + 1u) & 0xFu)
            packed = packed << 8 | u8_at(game, self + index * 4u + 8u);
        gt_libc_page_heap_heap_unlock(game, mutex);
    }
    return packed;
}

// (self, a1, key): resolves the key (word at 0x08CE0A24 when key is 0) through 0x08B0A458(self, key); 1 for key 1, and
// for key 5 a record from self's fields is handed to the resolved object's virtual +0x10, whose non-zero answer gives 1.
GT_FUNCTION(0x08B0A52Cu, func_08B0A52C, Word, (Game &game, u32 a0, u32 self, u32 key_argument)) {
    const u32 key = key_argument != 0u ? key_argument : word(game, 0x08CE0A24u);
    u32 answer = 0u;
    {
        Frame frame(game, 0x30u);
        const u32 object = func_08B0A458(game, a0, key);
        if (object != 0u) {
            if (key == 1u) {
                answer = 1u;
            } else if (key == 5u) {
                const u32 flag = (word(game, self + 0x7Cu) ^ 1u) < 1u ? 1u : 0u;
                const u32 half = word(game, self + 0x70u);
                const u32 field = word(game, self + 0x78u);
                const u32 byte = u8_at(game, self + 0x56u);
                put(game, frame.at(0x00u), 0u);
                put(game, frame.at(0x10u), 0u);
                put16(game, frame.at(0x02u), half);
                put(game, frame.at(0x0Cu), field);
                put8(game, frame.at(0x10u), flag);
                put8(game, frame.at(0x11u), byte);
                put(game, frame.at(0x04u), 0u);
                put(game, frame.at(0x08u), 0u);
                put(game, frame.at(0x14u), 0u);
                put16(game, frame.at(0x00u), 0u);
                const u32 result = call_virtual(game, object, 0x10u, {object, frame.at(0u), field, byte}).v0;
                answer = result != 0u ? 1u : 0u;
            }
        }
    }
    return answer;
}

// (self, mode): under the mutex 0x08D473E8, calls the virtuals of the object at word(word(self)+0x110): +0x14 for mode 2,
// and for mode 5 +0x18 then +0x14 when the first answered 5; unlocks.
GT_FUNCTION(0x08B0A79Cu, func_08B0A79C, Word, (Game &game, u32 self, u32 mode_argument)) {
    constexpr u32 kMutex = 0x08D473E8u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, kMutex);
        const u32 mode = mode_argument == 0u ? word(game, 0x08CE0A24u) : mode_argument;
        const u32 object = word(game, word(game, self) + 0x110u);
        if (object != 0u) {
            if (mode == 2u) {
                call_virtual(game, object, 0x14u, {object});
            } else if (mode == 5u) {
                if (call_virtual(game, object, 0x18u, {object}).v0 == mode)
                    call_virtual(game, object, 0x14u, {object});
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kMutex));
}

// (which, 0xFFFF): which 1 initialises the structures 0x08D473E8 / 0x08D473C0 / 0x08D4734C and tail-calls 0x08C4C598;
// which 0 sets up 0x08D47414, runs 0x08B28DC4 on 0x08D47394 / 0x08D473C0 and tail-calls it on 0x08D473E8; else v0 = 1 or 0xFFFF.
GT_FUNCTION(0x08B0AC14u, func_08B0AC14, Word, (Game &game, u32 which, u32 tag)) {
    if (which == 1u) {
        if (tag != 0xFFFFu) return 0xFFFFu;
        {
            Frame frame(game, 0x10u);
            func_08B28DCC(game, 0x08D473E8u);
            func_08B28DCC(game, 0x08D473C0u);
            func_08B09738(game, 0x08D4734Cu);
        }
        return func_08C4C598(game, 0x08D47414u);
    } else if (which == 0u) {
        if (tag != 0xFFFFu) return 0xFFFFu;
        {
            Frame frame(game, 0x10u);
            put(game, 0x08D47414u, 0x08CD7B10u);
            func_08B1F878(game, 0x08D47414u);
            func_08B28DC4(game, 0x08D47394u);
            func_08B28DC4(game, 0x08D473C0u);
        }
        return func_08B28DC4(game, 0x08D473E8u);
    }
    return 1u;
}

// (object, key): searches the table at word(object+4) (big-endian count at +0xC, 16-byte entries from +0x20 with a big-endian
// id at +4 and value at +8) and returns the value of the first entry whose id is key, else 0.
GT_FUNCTION(0x08B0B294u, func_08B0B294, Word, (Game &game, u32 a0, u32 key)) {
    const u32 table = word(game, a0 + 4u);
    if (table == 0u) {
        return 0u;
    }
    const s32 count = static_cast<s32>(__builtin_bswap32(word(game, table + 0xCu)));
    u32 entry = table + 0x20u;
    for (s32 index = 0; index < count; ++index, entry += 0x10u) {
        if (__builtin_bswap32(word(game, entry + 4u)) == key) {
            return __builtin_bswap32(word(game, entry + 8u));
        }
    }
    return 0u;
}

// (self, key, out): binary-searches the table at self (big-endian count at +0xC, 16-byte entries from +0x20) with the
// comparator 0x08B0B870; for a found entry stores its big-endian value at +8 into *out when out is non-null and returns
// its big-endian id at +4, else 0.
GT_FUNCTION(0x08B0B2E0u, func_08B0B2E0, Word, (Game &game, u32 self, u32 key, u32 out)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 count = __builtin_bswap32(word(game, self + 0xCu));
        const u32 record = gt_libc_bsearch(game, key, self + 0x20u, count, 0x10u, 0x08B0B870u);
        if (record != 0u) {
            if (out != 0u) put(game, out, __builtin_bswap32(word(game, record + 8u)));
            result = __builtin_bswap32(word(game, record + 4u));
        }
    }
    return result;
}

// (a0, a1, ok, size): record = 0x08B0B34C(a0, a1, size); if found and 0x08B0B104(record) is non-zero, allocates the
// negated unaligned word at record+4 bytes, builds the result in a frame object through 0x08B26B74 / 0x08B24DB4, sets
// *ok = 1 and *size, returns the block; if found and rejected sets *ok = 0 and returns the record; returns 0 when no record.
GT_FUNCTION(0x08B0B36Cu, func_08B0B36C, Word, (Game &game, u32 a0, u32 a1, u32 okay, u32 size)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x1850u);
        const u32 record = func_08B0B34C(game, a0, a1, size);
        result = record;
        if (record != 0u) {
            if (func_08B0B104(game, record) == 0u) {
                put8(game, okay, 0u);
            } else {
                const u32 length = 0u - unaligned_word(game, record + 4u);
                const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, length));
                func_08B26B74(game, frame.at(0u), block, record, 1u);
                func_08B24DB4(game, frame.at(0u));
                put8(game, okay, 1u);
                if (size != 0u) put(game, size, length);
                result = block;
            }
        }
    }
    return result;
}

} // namespace gt::game
