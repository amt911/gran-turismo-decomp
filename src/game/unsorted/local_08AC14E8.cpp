// Functions that share the helpers of this file.
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Looks for an item of a record (count at +0x3C, items of 0x2C bytes from +0x38) that matches the object, and hands it to
// 0x08AC22EC with the object (1; 0 if none or null). With flag bit 0 at +0x3E the pointer at +0x38 is handed over untested.
GT_FUNCTION(0x08AC14E8u, func_08AC14E8, Word, (Game &game, u32 record, u32 object)) {
    Frame frame(game, 0x20u);
    const auto finish = [&](u32 item) -> u32 {
        if (item == 0u) return 0u;
        func_08AC22EC(game, item, object);
        return 1u;
    };
    if ((u16_at(game, record + 0x3Eu) & 1u) != 0u) return finish(word(game, record + 0x38u));
    if (u16_at(game, record + 0x3Cu) == 0u) return 0u;
    u32 offset = 0u;
    u32 tried = 0u;
    do {
        ++tried;
        const u32 first = call_virtual(game, object, 0x8u, {object}).v0;
        const u32 first_key = func_08AC242C(game, word(game, record + 0x38u) + offset);
        if (static_cast<u32>(func_08B7B8C4(game, first, first_key)) == 0u) {
            const u32 second = call_virtual(game, object, 0xCu, {object}).v0;
            const u32 second_key = func_08AC2434(game, word(game, record + 0x38u) + offset);
            if (static_cast<u32>(func_08B7B8C4(game, second, second_key)) == 0u) return finish(word(game, record + 0x38u) + offset);
        }
        offset += 0x2Cu;
    } while (tried < u16_at(game, record + 0x3Cu));
    return 0u;
}

// Writes `count` words from `source` into the ring buffer of `self` (data at +0x20A0, position at +0x2090, size at +0x2098),
// adds the bytes to the total at +0x209C and signals through the handle at +0x1C.
GT_FUNCTION(0x08AECECCu, func_08AECECC, Void, (Game &game, u32 self, u32 source, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 total = count << 2;
    u32 written = 0u;
    if (signed_of(total) > 0) {
        u32 room = word(game, self + 0x2098u);
        do {
            const u32 position = word(game, self + 0x2090u);
            const u32 remaining = total - written;
            room -= position;
            if (!(signed_of(room) < signed_of(remaining))) room = remaining;
            gt_libc_memcpy(game, self + position + 0x20A0u, source + written, room);
            const u32 capacity = word(game, self + 0x2098u);
            written += room;
            const u32 end = word(game, self + 0x2090u) + room;
            put(game, self + 0x2090u, static_cast<u32>(remainder(signed_of(end), signed_of(capacity))));
            room = capacity;
        } while (signed_of(written) < signed_of(total));
    }
    call_address(game, 0x08C7AA20u, {word(game, self + 0x1Cu), 1u, 0u});
    put(game, self + 0x209Cu, word(game, self + 0x209Cu) + total);
    call_address(game, 0x08C7AA08u, {word(game, self + 0x1Cu), 1u});
}

} // namespace gt::game
