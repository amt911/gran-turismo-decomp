// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Compares the 64-bit value in the block at self+0x130 (low +0x38, high +0x3C) with 1000 times the signed byte
// at self+offset+0x78, via get_time_milliseconds; returns a nonzero difference only when the value is below the sum.
GT_FUNCTION(0x088DB208u, get_entry_time_left, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 offset)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088DC180> block = word(game, self + 0x130u);
    const u32 storedLow = block->start_deadline_low;
    const u32 storedHigh = block->start_deadline_high;
    const Ptr<Object_088DB208_entry> entry = offset + self;
    u32 difference = 0u;
    if ((storedLow | storedHigh) != 0u) {
        const u32 factor = static_cast<u32>(entry->time_factor);
        if (factor != 0xFFFFFFFFu) {
            low_word_before(game, 0xFFFFFFFFu);
            high_word_before(game, factor);
            const u64 now = get_time_milliseconds(game, self);
            const u32 nowLow = static_cast<u32>(now);
            const u32 nowHigh = static_cast<u32>(now >> 32);
            const u64 product = static_cast<u64>(factor) * 1000u;
            const u64 upper = (((product >> 32) << 32) | (product >> 32))
                + static_cast<u64>(static_cast<s64>(1000) * (static_cast<s32>(factor) >> 31));
            const u32 targetLow = storedLow + static_cast<u32>(product);
            const u32 carry = targetLow < storedLow ? 1u : 0u;
            const u32 targetHigh = storedHigh + static_cast<u32>(upper) + carry;
            if (nowHigh < targetHigh || (nowHigh == targetHigh && nowLow < targetLow)) {
                difference = targetLow - nowLow;
            }
        }
    }
    return difference;
}

// Gets a 64-bit base from func_08B2E05C, adds the index trunc(red*1000)*1000 to it, stores the pair at
// object+0x280/+0x284, and stores trunc(green*255) and trunc(blue*255) at +0x288/+0x28C; returns blue.
GT_FUNCTION(0x08A188E0u, store_red_index_and_color_bytes, Word, (Game &game, Ptr<Object_08A188E0> object, float red, float green, float blue)) {
    GT_FRAME(0x20u);
    const u64 base = func_08B2E05C(game);
    const u32 baseLow = static_cast<u32>(base);
    const u32 baseHigh = static_cast<u32>(base >> 32);
    const s32 index = static_cast<s32>(truncated_word(psp_mul(red, 1000.0f)));
    const s32 greenByte = static_cast<s32>(truncated_word(psp_mul(green, 255.0f)));
    const s32 blueByte = static_cast<s32>(truncated_word(psp_mul(blue, 255.0f)));
    const u32 scaled = static_cast<u32>(index);
    u32 offset = (scaled << 7) - (scaled << 2);
    offset += scaled;
    offset <<= 3;
    const u32 low = baseLow + offset;
    const u32 carry = low < baseLow ? 1u : 0u;
    const u32 high = baseHigh + (static_cast<s32>(offset) < 0 ? 0xFFFFFFFFu : 0u) + carry;
    object->f28C = static_cast<u32>(blueByte) & 0xFFu;
    object->red_index_low = low;
    object->red_index_high = high;
    object->green_byte = static_cast<u32>(greenByte) & 0xFFu;
    return static_cast<u32>(blueByte) & 0xFFu;
}

// Builds a line through temporaries at sp+8, sp+0xC and sp+4: hTextReader_holder_from fills sp+8 (with source value),
// read_reader_line_into_string builds sp+0xC from it, StringObject_make turns it into sp+4 and copies it to out if needed;
// releases the temporaries and checks the head against 0x08D74FD0.
GT_FUNCTION(0x08AB3420u, adhoc_init_2AF034_readLine, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    hTextReader_holder_from(game, address_of(local_8), source);
    const Ptr<Object_08A70D40> object = local_8;
    if (object == 0u) gt_core_null_object_check(game);
    read_reader_line_into_string(game, pointer_cast<Object_08AB3330>(&local_C), object);
    gt_core_holder_destroy(game, &local_8);
    StringObject_make(game, &local_4, &local_C);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
    const u32 temporary = local_C;
    const u32 head = temporary - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 result = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(result) <= 0) String_free_block(game, head);
    }
}

// strcasecmp: folds bytes through the ctype table at 0x08C96BD9 while equal and nonzero, then returns
// fold(first) - fold(second) in v0 and the last second byte + 0x20 in v1.
GT_FUNCTION(0x08B7B8C4u, libc_strcasecmp, Word, (Game &game, u32 first, u32 second)) {
    constexpr Ptr<u8> table = table_character_classes;
    u32 c1 = *Ptr<u8>{first};
    u32 c2;
    const auto fold_signed = [&](u32 byte) {
        const u32 extended = static_cast<u32>(static_cast<s32>(static_cast<s8>(byte)));
        return (table[extended] & 1u) != 0u ? extended + 0x20u : extended;
    };
    if (static_cast<s8>(c1) == 0) {
        c2 = *Ptr<u8>{second};
    } else {
        for (;;) {
            c2 = *Ptr<u8>{second};
            const u32 folded1 = fold_signed(c1);
            const u32 folded2 = fold_signed(c2);
            ++first;
            ++second;
            if (folded1 != folded2) break;
            c1 = *Ptr<u8>{first};
            if (static_cast<s8>(c1) == 0) {
                c2 = *Ptr<u8>{second};
                break;
            }
        }
    }
    const auto fold = [&](u32 byte) {
        return (table[byte] & 1u) != 0u ? byte + 0x20u : byte;
    };
    return fold(c1) - fold(c2);
}

} // namespace gt::game
