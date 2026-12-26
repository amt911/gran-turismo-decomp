// Structured rewrites of functions from 08AC7A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads the word at self + offset under the lock at self + 0x60 and gives it back.
static u32 read_locked_word_107(Game &game, u32 self, u32 offset) {
    const u32 lock = self + 0x60u;
    Frame frame(game, 0x10u);
    func_08B34888(game, lock);
    const u32 value = word(game, self + offset);
    func_08B34B24(game, lock);
    return value;
}

// Event handler (a0 = id, a1 = value), acting on value 0xFFFF only: id 1 registers four handlers and ends in
// 0x08AD454C; id 0 ends in 0x08B28DC4.
GT_FUNCTION(0x08AC899Cu, func_08AC899C, Void, (Game &game, u32 id, u32 value)) {
    if (id == 1u) {
        if (value != 0xFFFFu) return;
        {
            Frame frame(game, 0x10u);
            func_08B28DCC(game, 0x08CFFF6Cu);
            func_08B2EE10(game, 0x08CFFF58u, 2u, 0x300u);
            func_08B2EE10(game, 0x08CFFF44u, 2u, 0x301u);
            func_08B2EE10(game, 0x08CFFF30u, 2u, 0x302u);
        }
        func_08AD454C(game, 0x08CFFE40u);
    } else if (id != 0u) {
    } else {
        if (value == 0xFFFFu) func_08B28DC4(game, 0x08CFFF6Cu);
    }
}

// For each of `count` (a3) entries of the pointer list a2: when 0x08ADC4E0 finds the entry in the source a1, adds it to
// the destination a0 as item base (t1) + i, with flags built from the three words found and the top byte t0.
GT_FUNCTION(0x08AC963Cu, func_08AC963C, Void, (Game &game, u32 destination, u32 source, u32 list, u32 count, u32 a4, u32 base)) {
    const u32 top = a4 << 24;
    Frame frame(game, 0x40u);
    if (signed_of(count) <= 0) return;
    for (u32 i = 0u; i != count; ++i) {
        const u32 entry = word(game, list + i * 4u);
        if (func_08ADC4E0(game, source, entry, frame.at(0x0u), frame.at(0x4u), frame.at(0x8u)) == 0u) continue;
        const u32 kind = word(game, frame.at(0x0u));
        const u32 shifted = word(game, frame.at(0x4u)) << 8;
        const u32 extra = word(game, frame.at(0x8u));
        const u32 mode = kind == 0u ? 0x00020000u : kind == 2u ? 0x00010000u : 0u;
        func_08AD372C(game, destination, entry, base + i, top | mode | shifted | extra);
    }
}

// Finds the record of the 64-bit key at a1 (sign extended), or creates and loads it, and links it to the owner a0.
// Gives record + 0x28, or 0 when loading fails.
GT_FUNCTION(0x08AC9B54u, func_08AC9B54, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x830u);
    const u32 low = word(game, key);
    const u32 existing = func_08AC99A4(game, low, static_cast<u32>(signed_of(low) >> 31));
    if (existing != 0u) {
        return existing + 0x28u;
    }
    const u32 new_low = word(game, key);
    const u32 record = func_08AC99F4(game, new_low, static_cast<u32>(signed_of(new_low) >> 31));
    const u32 block = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08AD5590(game, block);
    if (func_08AD5524(game, block, key) == 0u) {
        if (block != 0u) call_virtual(game, block, 4u, {block});
        func_08AC9240(game, record);
        return 0u;
    }
    func_08AD542C(game, block);
    const u32 payload = word(game, block + 0x10u);
    const u32 local = frame.at(0x4u);
    const u32 entry = func_08ADC988(game, payload, local);
    func_08AD36AC(game, record, entry);
    put(game, frame.at(0x0u), block);
    const u32 list = record + 0x30u;
    const u32 end = word(game, list + 4u);
    if (end == word(game, list + 8u)) {
        func_08C3D12C(game, list, end, frame.at(0x0u));
    } else if (end == 0u) {
        put(game, list + 4u, 4u);
    } else {
        put(game, end, block);
        put(game, list + 4u, word(game, list + 4u) + 4u);
    }
    func_08AC963C(game, record, payload, local, entry, 0u, 0u);
    if (record == 0u) {
        return 0u;
    }
    put(game, record + 0x28u, self);
    put(game, record + 0x2Cu, record);
    return record + 0x28u;
}

// Looks up the key a1 in the object a0 and reads its items into the list a2 (+0 buffer, +4 capacity, +8 output).
// Gives a negative error: 0x80001000 for bad arguments, 0x80001003 when the list is too small.
GT_FUNCTION(0x08ACAEB0u, func_08ACAEB0, Word, (Game &game, u32 self, u32 key, u32 list)) {
    Frame frame(game, 0xB0u);
    if (key == 0u || func_08ACA4BC(game, key) == 0u || list == 0u || word(game, list + 4u) == 0u) {
        return 0x80001000u;
    }
    const u32 handle_slot = frame.at(0x0u);
    const u32 count_slot = frame.at(0x4u);
    const u32 found = frame.at(0x8u);
    u32 answer = func_08ACA674(game, self, key, found, 0x81u);
    if (signed_of(answer) >= 0) {
        answer = func_08ACADA8(game, self, found, handle_slot);
        if (signed_of(answer) >= 0) {
            const u32 handle = word(game, handle_slot);
            put(game, count_slot, 0u);
            answer = func_08ACAE20(game, self, handle, count_slot);
            if (signed_of(answer) >= 0) {
                const u32 count = word(game, count_slot);
                if (word(game, list + 4u) < count) {
                    answer = 0x80001003u;
                } else {
                    answer = func_08ACA880(game, self, word(game, handle_slot), word(game, list), count, list + 8u);
                }
            }
        }
        const u32 handle = word(game, handle_slot);
        if (signed_of(handle) >= 0) call_address(game, 0x08C7A840u, {handle});
    }
    return answer;
}

// Gives the word at +0x90 of the object a0, read under its lock at +0x60.
GT_FUNCTION(0x08ACB30Cu, func_08ACB30C, Word, (Game &game, u32 self)) {
    return read_locked_word_107(game, self, 0x90u);
}

// Under the lock at +0xA8 of the object a0: waits while its byte +0xA4 is set, then runs its virtual method at +0x20.
GT_FUNCTION(0x08ACBC10u, func_08ACBC10, Word, (Game &game, u32 self)) {
    const u32 lock = self + 0xA8u;
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, lock);
        while (u8_at(game, self + 0xA4u) != 0u) func_08B34B2C(game, lock);
        call_virtual(game, self, 0x20u, {self});
    }
    return static_cast<u32>(func_08B34B24(game, lock));
}

// When the mode at 0x08D69170 allows it and the 0x44-byte request of a0 builds, adds the 8 bytes at a1 and the value a2
// to it and submits it; gives 0 otherwise.
GT_FUNCTION(0x08ACBD20u, func_08ACBD20, Word, (Game &game, u32 self, u32 data, u32 extra)) {
    Frame frame(game, 0x70u);
    const u32 copy = frame.at(0x0u);
    const u32 request = frame.at(0xCu);
    if (func_08B31990(game) == 0u && func_08B327AC(game, 0x08D69170u, 2u) == 0u) {
        return 0u;
    }
    if (func_08ACB910(game, self, request) == 0u) {
        return 0u;
    }
    put(game, frame.at(0x3Cu), 5u);
    put(game, frame.at(0x8u), 0u);
    put(game, copy, 0u);
    put(game, frame.at(0x4u), 0u);
    if (data != 0u) func_08B7C830(game, copy, data, 8u);
    put(game, frame.at(0x8u), extra);
    put(game, frame.at(0x40u), copy);
    return func_08ACBC78(game, self, request);
}

// Gives the word at +0x90 of the object a0, read under its lock at +0x60.
GT_FUNCTION(0x08ACC458u, func_08ACC458, Word, (Game &game, u32 self)) {
    return read_locked_word_107(game, self, 0x90u);
}

// Under the lock at +0x60 of the object a0, sets up its request block at +0x98 (mode a1, values a2 and a3, and for mode 1
// the 0x200 bytes at t0) and starts it through the virtual method at +0x1C.
GT_FUNCTION(0x08ACC704u, func_08ACC704, Void, (Game &game, u32 self, u32 mode, u32 third, u32 fourth, u32 source)) {
    const u32 lock = self + 0x60u;
    const u32 block = self + 0x98u;
    {
        Frame frame(game, 0x30u);
        func_08B34888(game, lock);
        func_08ACC640(game, self);
        put(game, self + 0x94u, 0xFFFFFFFFu);
        put(game, self + 0x90u, 0u);
        // A 13-way jump table in the original: 0, 1, 1, 2, ... 0xB.
        const u32 setting = word(game, 0x08D69524u);
        u32 selected = 0u;
        if (setting < 0xDu) selected = setting < 2u ? setting : setting - 1u;
        put(game, block + 0x4u, selected);
        func_08B2ED74(game, 9u, block + 0x8u);
        put(game, block, 0x2C4u);
        put(game, block + 0xCu, func_08B2E314(game, 5u, 1u));
        put(game, block + 0x10u, func_08B2E314(game, 1u, 2u));
        put(game, block + 0x14u, func_08B2E314(game, 1u, 1u));
        put(game, block + 0x18u, func_08B2E314(game, 6u, 0u));
        put(game, block + 0x23Cu, third);
        put(game, block + 0x38u, fourth);
        put(game, block + 0x34u, mode);
        if (mode == 1u) {
            func_08B7C830(game, block + 0x3Cu, source, 0x200u);
            put8(game, block + 0x23Bu, 0u);
        }
        put8(game, block + 0x284u, 0u);
        put(game, block + 0x240u, 0u);
        put8(game, block + 0x244u, 0u);
        call_virtual(game, self, 0x1Cu, {self});
        put8(game, self + 0x8Cu, 1u);
    }
    func_08B34B24(game, lock);
}

// Gives the word at +0x94 of the object a0, read under its lock at +0x60.
GT_FUNCTION(0x08ACC8F0u, func_08ACC8F0, Word, (Game &game, u32 self)) {
    return read_locked_word_107(game, self, 0x94u);
}

// Picks an entry in row a1 (236 bytes each) of the object a0: the first whose +0xC is not below a2 (only when a3 is 0),
// else the last one; ages the use counters at +0x10 on the way and calls 0x08B24A60 with the first used index.
GT_FUNCTION(0x08ACCFF8u, func_08ACCFF8, Word, (Game &game, u32 self, u32 row_index, u32 limit, u32 flag)) {
    const u32 row = self + 236u * row_index;
    Frame frame(game, 0x20u);
    if (u8_at(game, row + 0x41Du) == 0u) {
        return 0u;
    }
    const u32 lock = row + 0x334u;
    const u32 list = word(game, lock + 0xACu);
    func_08B34888(game, lock);
    const u32 count = word(game, list + 0xCu);
    u32 found = 0u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) {
            const u32 entry = func_08B24AB8(game, list, i);
            if (flag == 0u && word(game, entry + 0xCu) >= limit) {
                found = entry;
                put(game, entry + 0x10u, 1u);
                break;
            }
            const u32 uses = word(game, entry + 0x10u);
            if (uses != 0u) {
                const u32 aged = uses + 1u;
                put(game, entry + 0x10u, aged);
                if (signed_of(aged) >= 4) put(game, entry + 0x10u, 0u);
            }
        }
        if (found == 0u) {
            found = func_08B24AB8(game, list, count - 1u);
            put(game, found + 0x10u, 1u);
        }
        u32 first_used = 0u;
        do {
            const u32 entry = func_08B24AB8(game, list, first_used);
            if (word(game, entry + 0x10u) != 0u) break;
            ++first_used;
        } while (first_used < count);
        if (first_used != 0u) {
            func_08B24A60(game, list, first_used);
            func_08B34C1C(game, lock);
        }
    }
    func_08B34B24(game, lock);
    return found;
}

} // namespace gt::game
