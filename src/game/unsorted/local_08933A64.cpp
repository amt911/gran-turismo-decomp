// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 copy_id_string(Game &game, u32 id_low, u32 id_high, u32 target) {
    Frame frame(game, 0x20u);
    if (id_low == 0xFFFFFFFFu && id_high == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const u32 holder = func_089363FC(game);
    const u32 found = static_cast<u32>(func_08936584(game, holder, 0u, id_low, id_high, frame.at(0u)));
    if (found == 0u) return 0u;
    const u32 again = func_089363FC(game);
    const u32 value = func_089365F8(game, again, 0u, id_low, id_high);
    return func_08B7BB6C(game, target, value);
}

} // namespace

// Looks up the record of the owner's 64-bit id (+0x20/+0x24) and stores what 0x089324EC makes of its bytes 6/3 and 10/7
// at owner+0x127 and +0x128. Answers 0 when the lookup of the id fails, 1 otherwise.
GT_FUNCTION(0x08933A64u, func_08933A64, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x20u);
    const u32 id_low = word(game, owner + 0x20u);
    const u32 id_high = word(game, owner + 0x24u);
    const u32 holder = func_089363FC(game);
    if (func_089368DC(game, holder, 0u, id_low, id_high) == 0u) return 0u;
    const u32 again = func_089363FC(game);
    func_08936584(game, again, 0u, id_low, id_high, frame.at(0u));
    const u32 first = func_089324EC(game, owner, 1u, u8_at(game, frame.at(6u)), u8_at(game, frame.at(3u)));
    const u32 selector = u8_at(game, frame.at(0xAu));
    const u32 value = u8_at(game, frame.at(7u));
    put8(game, owner + 0x127u, first);
    const u32 second = func_089324EC(game, owner, 1u, selector, value);
    put8(game, owner + 0x128u, second);
    return 1u;
}

// Unless the owner's 64-bit id (+0xF0/+0xF4) is all ones, looks it up and copies byte 5 of its record to owner+0x15D.
// Answers 0 when the lookup of the id fails, 1 otherwise.
GT_FUNCTION(0x089341A0u, func_089341A0, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x20u);
    const u32 id_low = word(game, owner + 0xF0u);
    const u32 id_high = word(game, owner + 0xF4u);
    if (id_low == 0xFFFFFFFFu && id_high == 0xFFFFFFFFu) return 1u;
    const u32 holder = func_089363FC(game);
    if (func_089368DC(game, holder, 0u, id_low, id_high) == 0u) return 0u;
    const u32 again = func_089363FC(game);
    func_08936584(game, again, 0u, id_low, id_high, frame.at(0u));
    put8(game, owner + 0x15Du, u8_at(game, frame.at(5u)));
    return 1u;
}

// Unless the 64-bit id is all ones, looks up its record and, when there is one, copies to target what 0x089365F8 gives for
// the id. v0: -1 for no id, 0 for no record, else the result of 0x08B7BB6C.
GT_FUNCTION(0x08934E38u, func_08934E38, Word, (Game &game, u32 id_low, u32 id_high, u32 target)) {
    return copy_id_string(game, id_low, id_high, target);
}

// The same code as 0x08934E38 at another address.
GT_FUNCTION(0x08934ED8u, func_08934ED8, Word, (Game &game, u32 id_low, u32 id_high, u32 target)) {
    return copy_id_string(game, id_low, id_high, target);
}

// Builds the record at object from a half, a flag byte, a size and two blocks of that size taken from heap (zeroed, or the first copied
// from source); a name, when given, is copied to +0x34. half, byte, signed half and heap come on the caller's stack.
GT_FUNCTION(0x08B3E45Cu, func_08B3E45C, Void, (Game &game, u32 object, u32 kind, u32 name, u32 src, u32 size, u32 x, u32 f, u32 g)) {
    Frame frame(game, 0x40u);
    const u32 signed_half = static_cast<u32>(s16_at(game, frame.at(0x48u)));
    const u32 heap = word(game, frame.at(0x4Cu));
    const u32 byte = u8_at(game, frame.at(0x44u));
    put(game, frame.at(0u), f & 0xFFu);
    put(game, frame.at(4u), g & 0xFFu);
    put(game, frame.at(8u), signed_half);
    const u32 half = u16_at(game, frame.at(0x40u));
    func_08B3E280(game, object);
    put16(game, object, kind);
    put8(game, object + 8u, byte);
    put(game, object + 0xCu, size);
    const u32 block = func_08B2CB18(game, heap, size, 0x10u);
    put(game, object + 4u, block);
    if (src != 0u) {
        gt_libc_memcpy(game, block, src, word(game, object + 0xCu));
    } else {
        gt_libc_memset(game, block, 0u, word(game, object + 0xCu));
    }
    put(game, object + 0x10u, x);
    const u32 spilled_a = word(game, frame.at(0u));
    const u32 block_size = word(game, object + 0xCu);
    put8(game, object + 0x14u, spilled_a);
    const u32 spilled_b = word(game, frame.at(4u));
    put16(game, object + 0x16u, half);
    put8(game, object + 0x15u, spilled_b);
    put16(game, object + 0x28u, word(game, frame.at(8u)));
    const u32 second = func_08B2CB18(game, heap, block_size, 0x10u);
    put(game, object + 0x58u, second);
    gt_libc_memset(game, second, 0u, word(game, object + 0xCu));
    if (name != 0u) func_08B7C830(game, object + 0x34u, name, 0x20u);
    put(game, object + 0x5Cu, heap);
}

} // namespace gt::game
