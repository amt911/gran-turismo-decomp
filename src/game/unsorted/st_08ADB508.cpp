// Structured rewrites of functions from 08ADB508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDF.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADB508 {

using namespace gt::game::structured;

} // namespace st_08ADB508
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADB508;

// Decodes the arithmetic-coded string at a1 into the length table at a0: bytes below 0x81 end a run; otherwise the low
// seven bits index the signed-byte pair at 0x08CDFB84 (destination, bit count) and the value after the byte is base-128
// digits up to a byte with the high bit set, or for kind 4 the run of non-negative bytes starting there (the cursor).
// Destination >= 0 sets bit 1<<count of the word before entry `destination` and stores the value at entry + count.
GT_FUNCTION(0x08ADDBE8u, decode_string_into_table, Void, (Game &game, Ptr<u32> table, u32 cursor)) {
    constexpr u32 kRecords = data_string_record_table;
    u32 key = *Ptr<u8>{cursor};
    if (key < 0x81u) {  return; }  // the sltiu test's 1
    for (;;) {
        const u32 index = key & 0x7Fu;
        ++cursor;
        u32 value = 0u;
        if (index == 4u) {
            value = cursor;
            while (s8(*Ptr<u8>{cursor}) >= 0) ++cursor;
        } else {
            u32 digit = *Ptr<u8>{cursor};
            while (s8(*Ptr<u8>{cursor}) >= 0) {
                ++cursor;
                const u32 next = *Ptr<u8>{cursor};
                value = (value << 7) | digit;
                digit = next;
            }
        }
        const Ptr<Object_08ADDBE8_record> record = kRecords + index * 2u;
        const s32 destination = record->destination;
        const s32 count = record->count;
        if (destination >= 0) {
            const Ptr<u32> slot = address_of(table[destination]);
            put(game, slot - 4u, word(game, slot - 4u) | (1u << (count & 31)));
            table[destination + count] = value;
        }
        key = *Ptr<u8>{cursor};
        if (key < 0x81u) {  return; }
    }
}

// (self, flag, f12 = float): with 0 < f12 runs 0x08AE0EB0(self, 0, 1). Otherwise 0x08AD97CC() decides whether to mark; if
// not, 0x08AEB954() and 0x08AD9798() must differ, else a negative halfword +0x22 ends through 0x08ADE0E4(self, flag) and
// a non-negative one marks. Marking sets bit 0x10 (when flag is set) and bit 2 of the two bytes at +0x8A under
// 0x08AEB808 / 0x08AEB82C.
GT_FUNCTION(0x08ADF670u, stop_with_optional_fade, Word, (Game &game, Ptr<Object_08ADDF88> self, u32 flag, float value)) {
    GT_FRAME(0x10u);
    if (0.0f < value) {
        return set_level_over_time(game, self, 0u, 1u, value);
    }
    const s32 field = self->named_entry_id;
    if (field >= 0) set_threshold_callback(game, static_cast<u32>(field), 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u);
    bool marks = func_08AD97CC(game) != 0u;
    if (!marks) {
        const u32 first = get_current_thread_id(game);
        const u32 second = func_08AD9798(game);
        if (first != second) marks = true;
        else if (self->named_entry_id >= 0) marks = true;
        else {
            return destroy_node_2(game, self, flag);
              // v0 = the halfword the test left
        }
    }
    const Ptr<Object_08ADF670_bits> bits = self + 0x8Au;
    if (flag != 0u && (bits->node_flags & 0x10u) == 0u) {
        call_enter_hook(game);
        self->node_flags[0u].f0 = u8(self->node_flags[0u].f0) | 0x10u;
        bits->node_flags |= 0x10u;
        call_leave_hook(game);
    }
    if ((bits->node_flags & 2u) == 0u) {
        call_enter_hook(game);
        self->node_flags[0u].f0 = u8(self->node_flags[0u].f0) | 2u;
        bits->node_flags |= 2u;
        return call_leave_hook(game);
    } else {
        return 2u;  // the tested bit, left in v0
    }
}

} // namespace gt::game

