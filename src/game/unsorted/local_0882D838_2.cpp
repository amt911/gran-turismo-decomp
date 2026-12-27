// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Constructor of `self`: base constructor, vtable 0x08CBBBC0, a 16-byte member at +0x18, the one-time static record at +0x1C
// and the member's handle at +0x14.
GT_FUNCTION(0x0882D838u, func_0882D838, Void, (Game &game, u32 self)) {
    constexpr u32 kGuard = 0x08D75160u;
    constexpr u32 kRecord = 0x08D75168u;
    constexpr u32 kEmptyName = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    VisibleRegisters visible(game);
    visible.set(2u, self);
    visible.set(1u, 0x08CF0000u);
    func_08A2A154(game, self);
    put(game, self, 0x08CBBBC0u);
    const u32 member = func_08B62344(game, 0x10u);
    visible.set(0u, member);
    func_08865D1C(game, member);
    func_08A21F8C(game, member + 8u, kEmptyName);
    func_08835AA8(game, member + 0xCu, kEmptyName);
    put(game, self + 0x18u, member);
    visible.set(1u, kGuard);
    visible.set(3u, kRecord);
    visible.set(0u, self + 0x18u);
    if (u8_at(game, kGuard) == 0u && static_cast<u32>(func_08B6441C(game, kGuard)) != 0u) {
        put(game, kRecord, 0x08CBE908u);
        func_08B64494(game, kGuard);
    }
    const u32 owner = word(game, self + 0x18u);
    put(game, self + 0x1Cu, kRecord);
    put(game, self + 0x14u, func_08860050(game, owner));
}

// Lazily builds the 0x1CB0-byte data block of the holder's owner (kept at owner+0x4C8) unless the owner's byte +0x4CC is set.
GT_FUNCTION(0x088A61A4u, CarParameter_begin_info, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 owner = word(game, holder);
    if (u8_at(game, owner + 0x4CCu) != 0u) return;
    VisibleRegisters visible(game);
    visible.set(1u, owner);
    visible.set(3u, holder);
    const u32 created = func_08B62344(game, 0x1CB0u);
    visible.set(0u, created);
    gt_libc_memset(game, created, 0u, 0x1CB0u);
    put(game, owner + 0x4C8u, created);
    const u32 base = word(game, holder);
    const s32 selected = s8_at(game, base + 8u);
    const u32 block = word(game, base + 0x4C8u);  // read again: the clear may have reached the holder
    visible.set(0u, block);
    func_0892E51C(game, base + static_cast<u32>(selected) * 384u + 0x38u, block);
    const u32 middle = block + 0x690u;
    visible.set(2u, middle);
    func_08944100(game, middle, block, word(game, holder) + 0xCu, 0xFFFFFFFFu);
    const u32 last = block + 0x1B30u;
    visible.set(1u, last);
    func_08951304(game, block, block + 0x1C30u, last, word(game, holder) + 0xCu);
    put_float(game, block + 0x1CACu, func_08948D04(game, middle, last));
}

// Behind a virtual guard (slot 0x10C) and a non-null object at self+0x24: builds a scratch word vector holding self+0x1C followed by the
// elements of the container at self+0x28, hands it to slot 0xCC of that object, then frees it. Always returns 1.
GT_FUNCTION(0x0899CB44u, func_0899CB44, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    VisibleRegisters visible(game);
    visible.set(5u, self);
    if (call_virtual(game, self, 0x10Cu, {self}).v0 == 0u || word(game, self + 0x24u) == 0u) return 1u;
    const u32 source = self + 0x28u;
    const u32 container = word(game, source);
    visible.set(7u, source);
    visible.set(0u, container);
    if (container == 0u) gt_core_null_object_check(game);
    const s32 elements = signed_of(word(game, container + 0x18u) - word(game, container + 0x14u)) >> 2;
    const u32 count = static_cast<u32>(elements) + 1u;
    const u32 bytes = count << 2;
    visible.set(1u, frame.at(4u));
    visible.set(2u, bytes);
    visible.set(3u, count);
    visible.set(4u, static_cast<u32>(elements));
    visible.set(6u, frame.at(0xCu));
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    const u32 block = func_08A5BC20(game, bytes, 4u);
    visible.set(0u, block);
    put(game, frame.at(0x1Cu), block + bytes);
    put(game, frame.at(0x14u), block);
    put(game, frame.at(0x18u), block);
    func_08A76AA0(game, frame.at(4u));
    func_08B85AF4(game, block, count, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));

    const u32 begin = word(game, frame.at(0x14u));
    visible.set(0u, begin);
    visible.set(2u, begin + bytes);
    put(game, frame.at(0x18u), begin + bytes);
    put(game, frame.at(8u), word(game, self + 0x1Cu));
    func_08A76AAC(game, frame.at(0xCu), frame.at(8u));
    if (begin != frame.at(0xCu)) gt_core_holder_reset(game, begin, word(game, frame.at(0xCu)));
    gt_core_holder_destroy(game, frame.at(0xCu));

    for (u32 index = 0u; index < static_cast<u32>(elements); ++index) {
        const u32 to = word(game, frame.at(0x14u)) + (index + 1u) * 4u;
        const u32 from = word(game, word(game, source) + 0x14u) + index * 4u;
        visible.set(1u, index + 1u);
        visible.set(0u, (index + 2u) * 4u);
        if (to != from) gt_core_holder_reset(game, to, word(game, from));
    }

    const u32 holder = frame.at(0x10u);
    visible.set(1u, holder);
    func_08A76AA0(game, holder);
    const u32 object = word(game, self + 0x24u);
    visible.set(0u, object);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 first = word(game, frame.at(0x14u));
    const u32 size = static_cast<u32>(signed_of(word(game, frame.at(0x18u)) - first) >> 2);
    low_word_before(game, table);
    high_word_before(game, first);
    call_address(game, word(game, table + 0xCCu), {object, holder, size, first});
    gt_core_holder_destroy(game, holder);
    func_08B856B0(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)), frame.at(0u));

    const u32 storage = word(game, frame.at(0x14u));
    if (storage != 0u) func_08A5BC54(game, storage);
    return 1u;
}

// Initialises the session object `self` from a parameter block: its three strings, two words and a 16-byte constant, then runs it
// until it is no longer busy. `slot` receives 0 or the word at self+0x84; `flag` demands the value 0x7530 or mode 1. Returns 0, a status or 14.
GT_FUNCTION(0x08A1CECCu, func_08A1CECC, Word, (Game &game, u32 self, u32 first, u32 block, u32 third, u32 slot, u32 flag)) {
    Frame frame(game, 0x40u);
    const u32 inner = self + 8u;
    // The callees see the saved registers as the original sets them.
    VisibleRegisters visible(game);
    const u32 text_a = word(game, block);
    const u32 text_b = word(game, block + 4u);
    const u32 text_c = word(game, block + 8u);
    // The slot and the masked flag are spilled to the frame and read back after the calls.
    put(game, frame.at(0u), slot);
    put(game, frame.at(4u), flag & 0xFFu);
    const u32 extra_b = word(game, block + 0x10u);
    const u32 extra_a = word(game, block + 0xCu);
    visible.set(0u, first);
    visible.set(1u, text_a);
    visible.set(2u, text_b);
    visible.set(3u, third);
    visible.set(4u, text_c);
    visible.set(5u, extra_a);
    visible.set(6u, extra_b);
    visible.set(7u, self);
    visible.set(8u, inner);
    func_08A1CDBC(game, inner);
    put(game, inner + 0x30u, first);
    func_08B7C830(game, self + 0x44u, text_a, 0xDu);
    func_08B7C830(game, self + 0x54u, text_b, 0x14u);
    put(game, inner + 0x60u, third);
    func_08B7C830(game, self + 0x6Cu, text_c, 0xDu);
    // lwl/lwr and swl/swr of the 16-byte constant: the third and fourth words are completed after the first stores.
    constexpr u32 kConstant = 0x08C8E450u;
    const u32 target = self + 0x5E4u;
    const u32 word_0 = word(game, kConstant);
    const u32 word_1 = word(game, kConstant + 4u);
    for (u32 index = 0u; index < 4u; ++index) put8(game, target + index, word_0 >> (index * 8u));
    const u32 word_2 = word(game, kConstant + 8u);
    // swl of the second word (its upper bytes), then the last load, then swr (the lower bytes).
    const u32 split = (target + 7u) & ~3u;
    for (u32 index = 0u; index < 4u; ++index) {
        if (target + 4u + index >= split) put8(game, target + 4u + index, word_1 >> (index * 8u));
    }
    const u32 word_3 = word(game, kConstant + 0xCu);
    for (u32 index = 0u; index < 4u; ++index) put8(game, target + 4u + index, word_1 >> (index * 8u));
    for (u32 index = 0u; index < 4u; ++index) put8(game, target + 8u + index, word_2 >> (index * 8u));
    put(game, inner + 0x74u, extra_a);
    put(game, inner + 0x78u, extra_b);
    put(game, inner + 0x5ECu, 0u);
    for (u32 index = 0u; index < 4u; ++index) put8(game, target + 0xCu + index, word_3 >> (index * 8u));
    func_08ACB5B4(game, self, inner);
    while (func_08ACB1BC(game, self) != 0u) {
    }
    const u32 status = func_08A1CB1C(game, self);
    if (status != 0u) {
        put(game, word(game, frame.at(0u)), 0u);
        return status;
    }
    const u32 demanded = word(game, frame.at(4u));
    const u32 answer = word(game, inner + 0x7Cu);
    if (demanded != 0u && answer != 0x7530u && (word(game, inner + 0x34u) & 3u) != 1u) {
        put(game, word(game, frame.at(0u)), 0u);
        return 0xEu;
    }
    put(game, word(game, frame.at(0u)), answer);
    return 0u;
}

} // namespace gt::game
