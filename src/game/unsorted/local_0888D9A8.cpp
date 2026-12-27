// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Applies one request to its entry of the table: patches a copy of the entry's state, updates the entry's object and stores the copy back.
// Words of the request, of the object and of the stack block are read where the original reads them, again after calls.
GT_FUNCTION(0x0888D9A8u, func_0888D9A8, Word, (Game &game, Ptr<Object_0888B1F8> a0, u32 a1, Ptr<Object_0888D9A8_2> a2)) {
    const Ptr<Object_0888B1F8> self = a0;      // s1
    const u32 argument_value = a1;  // fp
    const Ptr<Object_0888D9A8_2> request = a2;   // s0
    Frame frame(game, 0x100u);
    // The saved registers' slots: a count of more than 22 in the block runs into them, here and in func_0888AD94, which copies them to the table.
    const SavedAndReloaded saved(game, frame, {{16u, 0xD0u}, {17u, 0xD4u}, {18u, 0xD8u}, {19u, 0xDCu}, {20u, 0xE0u},
                                               {21u, 0xE4u}, {22u, 0xE8u}, {23u, 0xECu}, {30u, 0xF0u}, {31u, 0xF4u}});
    // 0x0888DD40: every path ends here; a set byte at +5 of the request gives the last call's result, a clear one gives 0.
    const auto finish = [&]() -> u32 {
        const u32 flag = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->f5)));
        if (flag != 0u) return func_088936DC(game, self->f18);
        return flag;
    };
    const Ptr<Object_08861538_1> table = self->f34;
    if (table == 0u || table->f1C34 == 0u) return finish();
    const u32 base = frame.at(0u);
    const Ptr<Object_0888D9A8_buffer> buffer = base + 0x10u;
    const u32 index = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->f0)));  // s2: `lh`
    // 0x0888D9F4: the entry's state comes into the stack block.
    func_0888A878(game, address_of(buffer->f0), address_of(table->fD78[index]));
    // 0x0888DA20: patch the block: a flag byte, the request's halfword, a count of one and the request count byte.
    const u32 byte4 = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->f4)));  // `lb`
    const s32 byte5 = static_cast<s8>(static_cast<u8>(request->f5));        // `lb`
    const u32 fresh = byte5 != 0 ? 1u : 0u;                    // s4: `sltu s4, zero, v0`
    const u32 old_count = buffer->f0.f13;          // a0: `lbu`
    u32 counter_byte = (byte4 + 1u) & 0xFFu;                    // v1
    if (fresh != 0u) counter_byte = 0u;                         // `movn v1, zero, s4`
    buffer->f0.f11 = 1u;
    buffer->f0.f13 = counter_byte;
    buffer->f0.f14 = request->f2;
    buffer->f0.f12 = fresh;
    // 0x0888DA54: a new request carries its own 64-bit pair (the halfword's sign as the high word), an old one keeps
    // the block's.
    u32 pair_low;
    u32 pair_high;
    if (fresh != 0u) {
        pair_low = request->f8;
        pair_high = static_cast<u32>(static_cast<s32>(pair_low) >> 31);
    } else {
        pair_low = buffer->f0.f20;
        pair_high = buffer->f0.f24;
    }
    buffer->f0.f20 = pair_low;
    buffer->f0.f24 = pair_high;
    // 0x0888DA90: `count` words from the request's +0x10 and `count` sign-extended halfwords from its +0x50.
    const u32 count = old_count + 1u;
    for (u32 i = 0u; i < count; ++i) {
        buffer->f0.f28[i] = request->f10[i];
        buffer->f0.f68[i] = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->f50[i])));
    }
    // 0x0888DAB4: the entry's id object, then the request's word at +0x70.
    const Ptr<Object_0888C228_1> moved = func_088DA788(game, self->f4, index);  // s3
    u32 request_word = request->f70;
    if (fresh != 0u) {
        // 0x0888DAE8: the stored pair decides whether the request is written back (the table's byte at +0x1C35
        // flips the sense of the comparison).
        const Ptr<Object_08861538_1> current = self->f34;  // the table is read again after the call
        const Ptr<Object_0888A878> entry = address_of(current->fD78[index + 4u]);
        // An entry whose byte at +0x11 is clear is always overwritten (`beqz v0, 0x0888DB30`); a set one is overwritten
        // unless its stored pair equals the request's, or the table's sense byte (+0x1C35) matches the pair order.
        // The block's pair is read from the stack again, after the call above.
        const u32 block_low = buffer->f0.f20;
        const u32 block_high = buffer->f0.f24;
        bool replace = true;
        if (entry->f11 != 0u) {
            const u32 stored_low = entry->f20;
            const u32 stored_high = entry->f24;
            const u32 sense = current->f1C35;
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
            func_0888A878(game, entry, address_of(buffer->f0));
            func_0888AF70(game, self->f34, address_of(buffer->f0));
        }
        // 0x0888DB48: the argument block (index and word read again from the request), then the moved entry's update (its +0x38
        // takes the first answer). Byte and word of the request are read again after it, and the holder after the write-back.
        const u32 count_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->f2))) + 1u;
        const u32 index_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->f0)));
        request_word = request->f70;
        const Ptr<Object_08865F04_2> holder = self->f4;
        put(game, base, index_after);
        put(game, base + 4u, request_word);
        put(game, base + 8u, count_after);
        moved->f38 = func_088D2774(game, pointer_cast<Object_088D1858_2>(holder->f5E8.f28.f8), base);
        const u32 word_after = request->f70;
        const u32 byte_after = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->f4)));
        func_088D0934(game, moved, byte_after, word_after);
        func_088D097C(game, moved, request->f8);
        const u32 last_word = request->f70;
        moved->f194 = last_word;
        moved->f70 = last_word;
        // 0x0888DBB4: the counter by index, wrapped to a halfword; `(wrapped - 1) % 100` picks the slot at +0x1C of
        // the 432-byte record (the remainder keeps the sign of the dividend).
        const Ptr<Object_0888B88C_uses> record = address_of(self->f34->f1560[index]);
        const u32 wrapped = static_cast<u32>(static_cast<s16>(static_cast<u16>((record->f2 + request->f2))));
        record->f4 = wrapped;
        const s32 slot = static_cast<s32>(wrapped) - 1;
        record->f1C[slot % 100] = buffer->f0.f20;
    } else {
        // 0x0888DC1C: an old request only fills the argument block and refreshes the moved entry once.
        const u32 count_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->f2)));
        const Ptr<Object_08865F04_2> holder = self->f4;
        put(game, base + 4u, request_word);
        put(game, base + 8u, count_after);
        put(game, base, index);
        const u32 byte_at_call = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->f4)));
        moved->f38 = func_088D26B4(game, pointer_cast<Object_088D1858_2>(holder->f5E8.f28.f8), base, byte_at_call);
        const u32 byte_after = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->f4)));
        func_088D0934(game, moved, byte_after, request->f70);
    }
    // 0x0888DC58: the block goes back, then the two id lookups must agree before the last step.
    func_0888A878(game, address_of(self->f34->fD78[index]), address_of(buffer->f0));
    func_0888AD94(game, self->f34, index, address_of(buffer->f0));
    if (RaceParameter_race_type(game, argument_value) != 0u) return finish();
    if (func_088DA1C8(game, self->f4, index) != 1u) return finish();
    const u64 both = func_0888CAFC(game, self, index, fresh, 1u);
    const u32 first = static_cast<u32>(both);
    const u32 second = static_cast<u32>(both >> 32);  // v1 of that call, stored in the block
    put(game, base, first);
    put(game, base + 4u, second);
    buffer->fB0 = first;
    buffer->fB4 = second;
    u32 selected;
    if (fresh != 0u) {
        selected = word(game, self->f4->f5E8.f28.f8 + 0x20Cu);
    } else {
        // 0x0888DCE8: the compiler reaches the slot as `base + 12 * slot - 12`, then loads at +0xC.
        const u32 slot_index = moved->f2C;
        selected = word(game, self->f4->f5E8.f28.f8 + slot_index * 12u);
    }
    if (func_08918438(game, self->f8, selected, 0u) == 0u) return finish();
    if (word(game, base + 4u) != 0u) return finish();  // read again from the block after the call
    func_0888B24C(game, self, 0u, 0u, base);
    return finish();
}

} // namespace gt::game
