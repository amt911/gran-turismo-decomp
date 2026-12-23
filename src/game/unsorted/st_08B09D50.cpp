// Structured rewrites of functions from 08B09D50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B09D50 {

using namespace gt::game::structured;

// (self, value): under the mutex 0x08D473C0, if the record at word(self)+0xD4 has byte +0x29 set and 0x08B096DC(record, value)
// passes, 0x08B09264(record) runs and bytes +0x28 / +0x29 are cleared; returns 1 then, 0 otherwise.
void func_08B09D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    constexpr u32 kMutex = 0x08D473C0u;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {kMutex});
        const u32 record = word(rt, self) + 0xD4u;
        if (u8_at(rt, record + 0x29u) != 0u && call(rt, ctx, 0x08B096DCu, {record, value}) != 0u) {
            call(rt, ctx, 0x08B09264u, {record});
            put8(rt, record + 0x28u, 0u);
            put8(rt, record + 0x29u, 0u);
            result = 1u;
        }
        call(rt, ctx, guest::heap_unlock, {kMutex});
    }
    give(ctx, result);
}

// (self, value): with value != 0, under the mutex 0x08D473C0, if the record at word(self)+0xD4 has byte +0x29 set and
// 0x08B09530(record) returns value, clears byte +0x28 and answers 1; otherwise answers 0.
void func_08B09DE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    constexpr u32 kMutex = 0x08D473C0u;
    u32 result = 0u;
    if (value != 0u) {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {kMutex});
        const u32 record = word(rt, self) + 0xD4u;
        if (u8_at(rt, record + 0x29u) != 0u && call(rt, ctx, 0x08B09530u, {record}) == value) {
            put8(rt, record + 0x28u, 0u);
            result = 1u;
        }
        call(rt, ctx, guest::heap_unlock, {kMutex});
    }
    give(ctx, result);
}

// (self): under the mutex at self+0x48, packs the bytes of the 16-slot ring at self+8 from the index at +4 up to the index
// at +0 into a word (first byte lowest) and returns it.
void func_08B0A13C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mutex = self + 0x48u;
    u32 packed = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {mutex});
        const u32 end = word(rt, self);
        for (u32 index = word(rt, self + 4u); index != end; index = (index + 1u) & 0xFu)
            packed = packed << 8 | u8_at(rt, self + index * 4u + 8u);
        call(rt, ctx, guest::heap_unlock, {mutex});
    }
    give(ctx, packed);
}

// (self, a1, key): resolves the key (word at 0x08CE0A24 when key is 0) through 0x08B0A458(self, key); 1 for key 1, and
// for key 5 a record from self's fields is handed to the resolved object's virtual +0x10, whose non-zero answer gives 1.
void func_08B0A52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    const u32 key_argument = argument(ctx, 2);
    const u32 key = key_argument != 0u ? key_argument : word(rt, 0x08CE0A24u);
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 object = call(rt, ctx, 0x08B0A458u, {argument(ctx, 0), key});
        if (object != 0u) {
            if (key == 1u) {
                answer = 1u;
            } else if (key == 5u) {
                const u32 flag = (word(rt, self + 0x7Cu) ^ 1u) < 1u ? 1u : 0u;
                const u32 half = word(rt, self + 0x70u);
                const u32 field = word(rt, self + 0x78u);
                const u32 byte = u8_at(rt, self + 0x56u);
                put(rt, frame.at(0x00u), 0u);
                put(rt, frame.at(0x10u), 0u);
                put16(rt, frame.at(0x02u), half);
                put(rt, frame.at(0x0Cu), field);
                put8(rt, frame.at(0x10u), flag);
                put8(rt, frame.at(0x11u), byte);
                put(rt, frame.at(0x04u), 0u);
                put(rt, frame.at(0x08u), 0u);
                put(rt, frame.at(0x14u), 0u);
                put16(rt, frame.at(0x00u), 0u);
                const u32 result = call_virtual(rt, ctx, object, 0x10u, {object, frame.at(0u), field, byte});
                answer = result != 0u ? 1u : 0u;
            }
        }
    }
    give(ctx, answer);
}

// (self, mode, a2, a3): object = 0x08B0A5F0(self, mode ^ 2); when non-null, answers its virtual +0xF0(object, mode == 2 ? a2 : -1, a3)
// (also left in v1), else 0.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 third = argument(ctx, 3);
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B0A5F0u, {argument(ctx, 0), mode});
        if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    }
    give(ctx, answer);
    give_pair(ctx, answer, answer);
}

// (self, mode): under the mutex 0x08D473E8, calls the virtuals of the object at word(word(self)+0x110): +0x14 for mode 2,
// and for mode 5 +0x18 then +0x14 when the first answered 5; unlocks.
void func_08B0A79C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode_argument = argument(ctx, 1);
    constexpr u32 kMutex = 0x08D473E8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {kMutex});
        const u32 mode = mode_argument == 0u ? word(rt, 0x08CE0A24u) : mode_argument;
        const u32 object = word(rt, word(rt, self) + 0x110u);
        if (object != 0u) {
            if (mode == 2u) {
                call_virtual(rt, ctx, object, 0x14u, {object});
            } else if (mode == 5u) {
                if (call_virtual(rt, ctx, object, 0x18u, {object}) == mode)
                    call_virtual(rt, ctx, object, 0x14u, {object});
            }
        }
    }
    tail_call(ctx, guest::heap_unlock, {kMutex});
}

// (self): under the mutex at self+0x48, reads the words of the 16-slot ring at self+8 from the index at +4 up to the one
// at +0, keeps the last one read, unlocks and returns it.
void func_08B0A9F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mutex = self + 0x48u;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {mutex});
        const u32 end = word(rt, self);
        for (u32 index = word(rt, self + 4u); index != end; index = (index + 1u) & 0xFu)
            result = word(rt, self + index * 4u + 8u);
        call(rt, ctx, guest::heap_unlock, {mutex});
    }
    give(ctx, result);
}

// (which, 0xFFFF): which 1 initialises the structures 0x08D473E8 / 0x08D473C0 / 0x08D4734C and tail-calls 0x08C4C598;
// which 0 sets up 0x08D47414, runs 0x08B28DC4 on 0x08D47394 / 0x08D473C0 and tail-calls it on 0x08D473E8; else v0 = 1 or 0xFFFF.
void func_08B0AC14(Runtime &rt, AllegrexContext &ctx) {
    const u32 which = argument(ctx, 0);
    const u32 tag = argument(ctx, 1);
    give(ctx, 1u);
    if (which == 1u) {
        give(ctx, 0xFFFFu);
        if (tag != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08B28DCCu, {0x08D473E8u});
            call(rt, ctx, 0x08B28DCCu, {0x08D473C0u});
            call(rt, ctx, 0x08B09738u, {0x08D4734Cu});
        }
        tail_call(ctx, 0x08C4C598u, {0x08D47414u});
    } else if (which == 0u) {
        give(ctx, 0xFFFFu);
        if (tag != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            put(rt, 0x08D47414u, 0x08CD7B10u);
            call(rt, ctx, 0x08B1F878u, {0x08D47414u});
            call(rt, ctx, 0x08B28DC4u, {0x08D47394u});
            call(rt, ctx, 0x08B28DC4u, {0x08D473C0u});
        }
        tail_call(ctx, 0x08B28DC4u, {0x08D473E8u});
    }
}

// (object, key): searches the table at word(object+4) (big-endian count at +0xC, 16-byte entries from +0x20 with a big-endian
// id at +4 and value at +8) and returns the value of the first entry whose id is key, else 0.
void func_08B0B294(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    const u32 table = word(rt, argument(ctx, 0) + 4u);
    if (table == 0u) {
        give(ctx, 0u);
        return;
    }
    const s32 count = static_cast<s32>(__builtin_bswap32(word(rt, table + 0xCu)));
    u32 entry = table + 0x20u;
    for (s32 index = 0; index < count; ++index, entry += 0x10u) {
        if (__builtin_bswap32(word(rt, entry + 4u)) == key) {
            give(ctx, __builtin_bswap32(word(rt, entry + 8u)));
            return;
        }
    }
    give(ctx, 0u);
}

// (self, key, out): binary-searches the table at self (big-endian count at +0xC, 16-byte entries from +0x20) with the
// comparator 0x08B0B870; for a found entry stores its big-endian value at +8 into *out when out is non-null and returns
// its big-endian id at +4, else 0.
void func_08B0B2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 count = __builtin_bswap32(word(rt, self + 0xCu));
        const u32 record = call(rt, ctx, guest::bsearch, {key, self + 0x20u, count, 0x10u, 0x08B0B870u});
        if (record != 0u) {
            if (out != 0u) put(rt, out, __builtin_bswap32(word(rt, record + 8u)));
            result = __builtin_bswap32(word(rt, record + 4u));
        }
    }
    give(ctx, result);
}

// (a0, a1, ok, size): record = 0x08B0B34C(a0, a1, size); if found and 0x08B0B104(record) is non-zero, allocates the
// negated unaligned word at record+4 bytes, builds the result in a frame object through 0x08B26B74 / 0x08B24DB4, sets
// *ok = 1 and *size, returns the block; if found and rejected sets *ok = 0 and returns the record; returns 0 when no record.
void func_08B0B36C(Runtime &rt, AllegrexContext &ctx) {
    const u32 okay = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x1850u);
        const u32 record = call(rt, ctx, 0x08B0B34Cu, {argument(ctx, 0), argument(ctx, 1), size});
        result = record;
        if (record != 0u) {
            if (call(rt, ctx, 0x08B0B104u, {record}) == 0u) {
                put8(rt, okay, 0u);
            } else {
                const u32 length = 0u - unaligned_word(rt, record + 4u);
                const u32 block = call(rt, ctx, guest::memalign, {0x10u, length});
                call(rt, ctx, 0x08B26B74u, {frame.at(0u), block, record, 1u});
                call(rt, ctx, 0x08B24DB4u, {frame.at(0u)});
                put8(rt, okay, 1u);
                if (size != 0u) put(rt, size, length);
                result = block;
            }
        }
    }
    give(ctx, result);
}

} // namespace st_08B09D50
} // namespace gt::game

GT_DECOMP(0x08B09D50u, gt::game::st_08B09D50::func_08B09D50, gt::ReturnKind::Word);
GT_DECOMP(0x08B09DE4u, gt::game::st_08B09D50::func_08B09DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A13Cu, gt::game::st_08B09D50::func_08B0A13C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A52Cu, gt::game::st_08B09D50::func_08B0A52C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08B09D50::func_08B0A6E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A79Cu, gt::game::st_08B09D50::func_08B0A79C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A9F4u, gt::game::st_08B09D50::func_08B0A9F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0AC14u, gt::game::st_08B09D50::func_08B0AC14, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B294u, gt::game::st_08B09D50::func_08B0B294, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B2E0u, gt::game::st_08B09D50::func_08B0B2E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B36Cu, gt::game::st_08B09D50::func_08B0B36C, gt::ReturnKind::Word);
