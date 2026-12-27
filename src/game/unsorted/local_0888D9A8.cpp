// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Applies one request to its entry of the table: patches a copy of the entry's state, updates the entry's object and stores the copy back.
// Words of the request, of the object and of the stack block are read where the original reads them, again after calls.
GT_FUNCTION(0x0888D9A8u, func_0888D9A8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0;      // s1
    const u32 argument_value = a1;  // fp
    const u32 request = a2;   // s0
    Frame frame(game, 0x100u);
    // The saved registers' slots: a count of more than 22 in the block runs into them, here and in func_0888AD94, which copies them to the table.
    const SavedAndReloaded saved(game, frame, {{16u, 0xD0u}, {17u, 0xD4u}, {18u, 0xD8u}, {19u, 0xDCu}, {20u, 0xE0u},
                                               {21u, 0xE4u}, {22u, 0xE8u}, {23u, 0xECu}, {30u, 0xF0u}, {31u, 0xF4u}});
    // 0x0888DD40: every path ends here; a set byte at +5 of the request gives the last call's result, a clear one gives 0.
    const auto finish = [&]() -> u32 {
        const u32 flag = static_cast<u32>(static_cast<s8>(static_cast<u8>(u8_at(game, request + 5u))));
        if (flag != 0u) return func_088936DC(game, word(game, self + 0x18u));
        return flag;
    };
    const u32 table = word(game, self + 0x34u);
    if (table == 0u || u8_at(game, table + 0x1C34u) == 0u) return finish();
    const u32 base = frame.at(0u);
    const u32 buffer = base + 0x10u;
    const u32 index = static_cast<u32>(static_cast<s16>(static_cast<u16>(u16_at(game, request))));  // s2: `lh`
    // 0x0888D9F4: the entry's state comes into the stack block.
    func_0888A878(game, buffer, table + static_cast<u32>(static_cast<s32>(index) * 168) + 0xD78u);
    // 0x0888DA20: patch the block: a flag byte, the request's halfword, a count of one and the request count byte.
    const u32 byte4 = static_cast<u32>(static_cast<s8>(static_cast<u8>(u8_at(game, request + 4u))));  // `lb`
    const s32 byte5 = static_cast<s8>(static_cast<u8>(u8_at(game, request + 5u)));        // `lb`
    const u32 fresh = byte5 != 0 ? 1u : 0u;                    // s4: `sltu s4, zero, v0`
    const u32 old_count = u8_at(game, buffer + 0x13u);          // a0: `lbu`
    u32 counter_byte = (byte4 + 1u) & 0xFFu;                    // v1
    if (fresh != 0u) counter_byte = 0u;                         // `movn v1, zero, s4`
    put8(game, buffer + 0x11u, 1u);
    put8(game, buffer + 0x13u, counter_byte);
    put16(game, buffer + 0x14u, u16_at(game, request + 2u));
    put8(game, buffer + 0x12u, fresh);
    // 0x0888DA54: a new request carries its own 64-bit pair (the halfword's sign as the high word), an old one keeps
    // the block's.
    u32 pair_low;
    u32 pair_high;
    if (fresh != 0u) {
        pair_low = word(game, request + 8u);
        pair_high = static_cast<u32>(static_cast<s32>(pair_low) >> 31);
    } else {
        pair_low = word(game, buffer + 0x20u);
        pair_high = word(game, buffer + 0x24u);
    }
    put(game, buffer + 0x20u, pair_low);
    put(game, buffer + 0x24u, pair_high);
    // 0x0888DA90: `count` words from the request's +0x10 and `count` sign-extended halfwords from its +0x50.
    const u32 count = old_count + 1u;
    for (u32 i = 0u; i < count; ++i) {
        put(game, buffer + 0x28u + i * 4u, word(game, request + 0x10u + i * 4u));
        put(game, buffer + 0x68u + i * 4u, static_cast<u32>(static_cast<s16>(static_cast<u16>(u16_at(game, request + 0x50u + i * 2u)))));
    }
    // 0x0888DAB4: the entry's id object, then the request's word at +0x70.
    const u32 moved = func_088DA788(game, word(game, self + 4u), index);  // s3
    u32 request_word = word(game, request + 0x70u);
    if (fresh != 0u) {
        // 0x0888DAE8: the stored pair decides whether the request is written back (the table's byte at +0x1C35
        // flips the sense of the comparison).
        const u32 current = word(game, self + 0x34u);  // the table is read again after the call
        const u32 entry = current + static_cast<u32>(static_cast<s32>(index) * 168) + 0x1018u;
        // An entry whose byte at +0x11 is clear is always overwritten (`beqz v0, 0x0888DB30`); a set one is overwritten
        // unless its stored pair equals the request's, or the table's sense byte (+0x1C35) matches the pair order.
        // The block's pair is read from the stack again, after the call above.
        const u32 block_low = word(game, buffer + 0x20u);
        const u32 block_high = word(game, buffer + 0x24u);
        bool replace = true;
        if (u8_at(game, entry + 0x11u) != 0u) {
            const u32 stored_low = word(game, entry + 0x20u);
            const u32 stored_high = word(game, entry + 0x24u);
            const u32 sense = u8_at(game, current + 0x1C35u);
            if (stored_low == block_low && stored_high == block_high) {
                replace = false;
            } else {
                bool lower;  // a1
                if (block_high < stored_high) lower = true;
                else if (block_high != stored_high) lower = false;
                else lower = block_low < stored_low;
                replace = sense != (lower ? 1u : 0u);
            }
        }
        if (replace) {
            func_0888A878(game, entry, buffer);
            func_0888AF70(game, word(game, self + 0x34u), buffer);
        }
        // 0x0888DB48: the argument block (index and word read again from the request), then the moved entry's update (its +0x38
        // takes the first answer). Byte and word of the request are read again after it, and the holder after the write-back.
        const u32 count_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(u16_at(game, request + 2u)))) + 1u;
        const u32 index_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(u16_at(game, request))));
        request_word = word(game, request + 0x70u);
        const u32 holder = word(game, self + 4u);
        put(game, base, index_after);
        put(game, base + 4u, request_word);
        put(game, base + 8u, count_after);
        put(game, moved + 0x38u, func_088D2774(game, word(game, holder + 0x618u), base));
        const u32 word_after = word(game, request + 0x70u);
        const u32 byte_after = static_cast<u32>(static_cast<s8>(static_cast<u8>(u8_at(game, request + 4u))));
        func_088D0934(game, moved, byte_after, word_after);
        func_088D097C(game, moved, word(game, request + 8u));
        const u32 last_word = word(game, request + 0x70u);
        put(game, moved + 0x194u, last_word);
        put(game, moved + 0x70u, last_word);
        // 0x0888DBB4: the counter by index, wrapped to a halfword; `(wrapped - 1) % 100` picks the slot at +0x1C of
        // the 432-byte record (the remainder keeps the sign of the dividend).
        const u32 record = word(game, self + 0x34u) + static_cast<u32>(static_cast<s32>(index) * 432) + 0x1560u;
        const u32 wrapped = static_cast<u32>(static_cast<s16>(static_cast<u16>((u16_at(game, record + 2u) + u16_at(game, request + 2u)))));
        put16(game, record + 4u, wrapped);
        const s32 slot = static_cast<s32>(wrapped) - 1;
        put(game, record + 0x1Cu + static_cast<u32>(slot % 100) * 4u, word(game, buffer + 0x20u));
    } else {
        // 0x0888DC1C: an old request only fills the argument block and refreshes the moved entry once.
        const u32 count_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(u16_at(game, request + 2u))));
        const u32 holder = word(game, self + 4u);
        put(game, base + 4u, request_word);
        put(game, base + 8u, count_after);
        put(game, base, index);
        const u32 byte_at_call = static_cast<u32>(static_cast<s8>(static_cast<u8>(u8_at(game, request + 4u))));
        put(game, moved + 0x38u, func_088D26B4(game, word(game, holder + 0x618u), base, byte_at_call));
        const u32 byte_after = static_cast<u32>(static_cast<s8>(static_cast<u8>(u8_at(game, request + 4u))));
        func_088D0934(game, moved, byte_after, word(game, request + 0x70u));
    }
    // 0x0888DC58: the block goes back, then the two id lookups must agree before the last step.
    func_0888A878(game, word(game, self + 0x34u) + static_cast<u32>(static_cast<s32>(index) * 168) + 0xD78u, buffer);
    func_0888AD94(game, word(game, self + 0x34u), index, buffer);
    if (RaceParameter_race_type(game, argument_value) != 0u) return finish();
    if (func_088DA1C8(game, word(game, self + 4u), index) != 1u) return finish();
    const u64 both = func_0888CAFC(game, self, index, fresh, 1u);
    const u32 first = static_cast<u32>(both);
    const u32 second = static_cast<u32>(both >> 32);  // v1 of that call, stored in the block
    put(game, base, first);
    put(game, base + 4u, second);
    put(game, buffer + 0xB0u, first);
    put(game, buffer + 0xB4u, second);
    u32 selected;
    if (fresh != 0u) {
        selected = word(game, word(game, word(game, self + 4u) + 0x618u) + 0x20Cu);
    } else {
        // 0x0888DCE8: the compiler reaches the slot as `base + 12 * slot - 12`, then loads at +0xC.
        const u32 slot_index = word(game, moved + 0x2Cu);
        selected = word(game, word(game, word(game, self + 4u) + 0x618u) + slot_index * 12u);
    }
    if (func_08918438(game, word(game, self + 8u), selected, 0u) == 0u) return finish();
    if (word(game, base + 4u) != 0u) return finish();  // read again from the block after the call
    func_0888B24C(game, self, 0u, 0u, base);
    return finish();
}

} // namespace gt::game
