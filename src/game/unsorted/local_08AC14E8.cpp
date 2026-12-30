// Functions that share the helpers of this file.
#include "gt/types/08AE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"


namespace gt::game {

using namespace structured;

// Looks for an item of a record (count at +0x3C, items of 0x2C bytes from +0x38) that matches the object, and hands it to
// 0x08AC22EC with the object (1; 0 if none or null). With flag bit 0 at +0x3E the pointer at +0x38 is handed over untested.
GT_FUNCTION(0x08AC14E8u, Class_08CD6530_apply_matching_item, Word, (Game &game, Ptr<Object_0887D38C> record, Ptr<Object_08AC14E8_1> object)) {
    GT_FRAME(0x20u);
    const auto finish = [&](Ptr<Object_08AC2204> item) -> u32 {
        if (item == 0u) return 0u;
        func_08AC22EC(game, item, object);
        return 1u;
    };
    if ((record->is_enabled & 1u) != 0u) return finish(record->entry_table);
    if (record->entry_count == 0u) return 0u;
    u32 offset = 0u;
    u32 tried = 0u;
    do {
        ++tried;
        const Ptr<u8> first = call_virtual(game, object, 0x8u, {object}).v0;
        const Ptr<u8> first_key = func_08AC242C(game, record->entry_table + offset);
        if (static_cast<u32>(libc_strcasecmp(game, first, first_key)) == 0u) {
            const Ptr<u8> second = call_virtual(game, object, 0xCu, {object}).v0;
            const Ptr<u8> second_key = func_08AC2434(game, record->entry_table + offset);
            if (static_cast<u32>(libc_strcasecmp(game, second, second_key)) == 0u) return finish(record->entry_table + offset);
        }
        offset += 0x2Cu;
    } while (tried < u32(record->entry_count));
    return 0u;
}

// Writes `count` words from `source` into the ring buffer of `self` (data at +0x20A0, position at +0x2090, size at +0x2098),
// adds the bytes to the total at +0x209C and signals through the handle at +0x1C.
GT_FUNCTION(0x08AECECCu, write_ring_buffer, Void, (Game &game, Ptr<Object_08AEC6F8> self, u32 source, u32 count)) {
    GT_FRAME(0x20u);
    const u32 total = count << 2;
    u32 written = 0u;
    if (signed_of(total) > 0) {
        u32 room = self->ring_size;
        do {
            const u32 position = self->write_position;
            const u32 remaining = total - written;
            room -= position;
            if (!(signed_of(room) < signed_of(remaining))) room = remaining;
            gt_libc_memcpy(game, self + position + 0x20A0u, source + written, room);
            const u32 capacity = self->ring_size;
            written += room;
            const u32 end = self->write_position + room;
            self->write_position = static_cast<u32>(remainder(signed_of(end), signed_of(capacity)));
            room = capacity;
        } while (signed_of(written) < signed_of(total));
    }
    platform::wait_semaphore(game, self->write_semaphore, 1, 0u);
    self->filled_count += total;
    platform::signal_semaphore(game, self->write_semaphore, 1);
}

} // namespace gt::game
