// Structured rewrites of functions from 08B3F980 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (object, value): when 0x08B3F910(object, value) is non-zero returns 0x08B3F964(object, value, 4); else returns 1 when
// 0x08B36170(object+4, value+4, 4) is zero, else 0.
GT_FUNCTION(0x08B3F980u, is_four_byte_key_equal, Word, (Game &game, Ptr<Object_08B3F7CC> object, Ptr<Object_08838DA8_1> value)) {
    GT_FRAME(0x10u);
    if (has_nonzero_key(game, object) != 0u) {
        return has_matching_key(game, object, pointer_cast<Object_08B3F964_1>(value));
    }
    const u32 compared = gt_libc_memcmp(game, object + 4u, value + 4u, 4u);
    return compared == 0u ? 1u : 0u;
}

// Tail calls the handler at self+0x98C, with the word at self+0x988 as its second argument, when it is set and `mode` is 0x348.
GT_FUNCTION(0x08B40B7Cu, forward_matching_record, Void, (Game &game, Ptr<Object_08B40B7C> self, u32, u32 third, u32 record, u32 mode, u32 sixth, u32 seventh, u32 eighth)) {
    const u32 handler = self->handler;
    if (handler == 0u) return;
    if (mode != 0x348u) return;
    call_address(game, handler, {record, self->f988, third, record, mode, sixth, seventh, eighth});
}

// When `mode` is 0x28, halves the signed 64-bit sum of the record's +0x18 pair and the difference between its +0x10 pair and what the
// virtual +0x1C of the object at self+0xB0 returns, into self+0x920; a zero flag byte at record+0x20 stores -1 at self+0xBC instead.
// The flag byte is then copied to self+0xB9.
GT_FUNCTION(0x08B40C48u, update_time_offset, Void, (Game &game, Ptr<Object_08B40C48> self, u32 second, u32 third, Ptr<Object_08B40C48_3> record, u32 mode, u32 sixth, u32 seventh, u32 eighth)) {
    GT_FRAME(0x20u);
    if (mode != 0x28u) return;
    if (record->f20 == 0u) {
        self->fBC = 0xFFFFFFFFu;
    } else {
        const u32 object = self->fB0;
        const u32 stamp_low = record->stamp_low;
        const u32 stamp_high = record->f14;
        const u32 extra_low = record->extra_low;
        const u32 extra_high = record->extra_high;
        const u64 stamp = static_cast<u64>(stamp_high) << 32 | stamp_low;
        const GuestResult returned = call_virtual(game, object, 0x1Cu, {object, second, third, record, mode, sixth, seventh, eighth});
        const u32 answer_low = returned.v0;
        const u64 answer = static_cast<u64>(returned.v1) << 32 | answer_low;
        const u64 extra = static_cast<u64>(extra_high) << 32 | extra_low;
        const u64 total = extra + (stamp - answer);
        const s64 half = static_cast<s64>(total + (total >> 63)) >> 1;
        self->f920 = static_cast<u32>(half);
        self->time_offset_high = static_cast<u32>(static_cast<u64>(half) >> 32);
    }
    const u32 flag = record->f20;
    self->fB9 = flag;
}

// 64-bit stamp throttle: reads the stamp from the virtual +0x1C of the object at self+0xB0, compares it with the stamp at
// self+0x918/+0x91C as a magnitude, and either returns early (v0 = the object at self+0x930 when its +0x644 word is 0x64,
// else 1/0 from the thresholds) or builds a record in a 0x550-byte frame with 0x08B47AB8/0x08B47AD4/0x08B47B40, stores
// the stamp and calls 0x08B426A8(self, virtual +0x94 of self, record, 1) and 0x08B47ACC(record).
GT_FUNCTION(0x08B42710u, send_throttled_timestamp, Void, (Game &game, Ptr<Object_08B08450> self, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x550u);
    GT_LOCAL(Object_08B47B28, local_0, 0u);
    const Ptr<Object_08B46270> source = self->owner;
    const GuestResult both = call_virtual(game, source, 0x1Cu, {source});
    const u32 stamp_low = both.v0;
    const u32 stamp_high = both.v1;
    const u32 prev_low = self->timestamps[2u];
    const u32 prev_high = self->timestamps[3u];
    u32 low = stamp_low - prev_low;
    const u32 borrow = stamp_low < low ? 1u : 0u;
    u32 high = stamp_high - prev_high - borrow;
    const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
    low ^= sign;
    high ^= sign;
    const u32 low_magnitude = low - sign;
    const u32 high_magnitude = high - sign - (low < low_magnitude ? 1u : 0u);
    bool work = mode != 0u || static_cast<s32>(high_magnitude) > 0;
    if (!work && high_magnitude == 0u && low_magnitude >= 0x4E21u) work = true;
    if (!work) {
        const Ptr<Object_08B3E8B4> previous = self->throttle_state;
        if (previous->throttle_counter == 0x64u) {
            return;
        }
        if (high_magnitude != 0u || low_magnitude < 0xBB9u) return;
    }
    func_08B47AB8(game, pointer_cast<u8>(&local_0));
    local_0.message_type = 2u;
    func_08B47AD4(game, &local_0.answer, 0x10u);
    const Ptr<Object_08B42710_record> record = func_08B47B40(game, &local_0, 0u);
    record->stamp_low = stamp_low;
    record->stamp_high = stamp_high;
    record->f0 = 0u;
    record->f4 = 0u;
    self->timestamps[2u] = stamp_low;
    self->timestamps[3u] = stamp_high;
    const u32 handler = call_virtual(game, self, 0x94u, {self}).v0;
    apply_to_entry_by_key(game, self, handler, pointer_cast<Object_08B42618_2>(&local_0), 1u);
    func_08B47ACC(game);
}

} // namespace gt::game
