// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Takes the first free slot of the pool of `self` for `key` and sets up its 1072-byte object from `args`.
// Returns the object, or 0 when no slot is free.
GT_FUNCTION(0x088A26E0u, func_088A26E0, Word, (Game &game, u32 self, u32 key, u32 args)) {
    Frame frame(game, 0x20u);
    const u32 first = word(game, args);
    if (first != 0u) func_088A258C(game, word(game, self + 0x3Cu), key, first);
    const s32 count = s32_at(game, self + 0x14u);
    if (count <= 0) return 0u;
    const u32 flags = word(game, self + 0xCu);
    s32 index = 0;
    while (u8_at(game, flags + static_cast<u32>(index)) != 0u) {
        ++index;
        if (index == count) return 0u;
    }
    const u32 slot = static_cast<u32>(index);
    const u32 pool = word(game, self + 8u);
    put8(game, flags + slot, 1u);
    const u32 object = pool + slot * 1072u;
    const u32 indices = word(game, self + 0x10u);
    put16(game, indices + key * 2u, slot);
    if (object == 0u) return 0u;
    const u32 extra = word(game, args + 4u);
    const u32 wide_slot = static_cast<u32>(static_cast<s16>(slot));
    if (extra != 0u) {
        low_word_before(game, indices);
        high_word_before(game, indices + key * 2u);
        func_088A403C(game, object, extra);
    }
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x30u);
    low_word_before(game, table);
    high_word_before(game, method);
    if (extra != 0u) {
        call_address(game, method, {object, 0u});
    } else {
        call_address(game, method, {object, 0u, slot * 1072u, wide_slot});
    }
    const u32 elements = word(game, self + 0x4Cu);
    low_word_before(game, slot * 112u);
    high_word_before(game, elements);
    func_088A6068(game, object + 8u, elements + slot * 1680u);
    if (u8_at(game, args + 9u) == 0u) {
        const u32 entries = word(game, self + 0x60u);
        func_088A3710(game, object, entries + slot * 20u);
    }
    if (u8_at(game, self + 0x18u) != 0u) func_088A2364(game, word(game, self + 0x3Cu), key);
    put(game, self + 0x1Cu, word(game, self + 0x1Cu) + 1u);
    return object;
}

// Lazily builds the 0x1CB0-byte data block of the holder's owner (kept at owner+0x4C8) unless the owner's byte +0x4CC is set.
GT_FUNCTION(0x088A61A4u, CarParameter_begin_info, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 owner = word(game, holder);
    if (u8_at(game, owner + 0x4CCu) != 0u) return;
    const u32 created = static_cast<u32>(func_08B62344(game, 0x1CB0u));
    gt_libc_memset(game, created, 0u, 0x1CB0u);
    put(game, owner + 0x4C8u, created);
    const u32 base = word(game, holder);
    const s32 selected = s8_at(game, base + 8u);
    const u32 block = word(game, base + 0x4C8u);  // read again: the clear may have reached the holder
    low_word_before(game, static_cast<u32>(selected) * 128u);
    high_word_before(game, base);
    func_0892E51C(game, base + static_cast<u32>(selected) * 384u + 0x38u, block);
    const u32 middle = block + 0x690u;
    func_08944100(game, middle, block, word(game, holder) + 0xCu, 0xFFFFFFFFu);
    const u32 last = block + 0x1B30u;
    func_08951304(game, block, block + 0x1C30u, last, word(game, holder) + 0xCu);
    put_float(game, block + 0x1CACu, func_08948D04(game, middle, last));
}

// Allocates and constructs a 0x318-byte object, stores it at object+0x4C4 of the holder's object and ends with
// 0x0892F0A8(that object, object+0x38+384*(s8)(object+8)).
GT_FUNCTION(0x088A657Cu, func_088A657C, Void, (Game &game, u32 holder)) {
    const u32 object = word(game, holder);
    u32 current = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 created = static_cast<u32>(func_08B62344(game, 0x318u));
        func_0892EFB4(game, created);
        put(game, object + 0x4C4u, created);
        current = word(game, holder);
    }
    const s32 level = s8_at(game, current + 8u);
    const u32 record = current + static_cast<u32>(level) * 384u + 0x38u;
    low_word_before(game, static_cast<u32>(level) * 128u);
    high_word_before(game, current);
    func_0892F0A8(game, word(game, current + 0x4C4u), record);
}

} // namespace gt::game
