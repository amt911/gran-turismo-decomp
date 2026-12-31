// Structured rewrites of functions from 08B0FAEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a block {0, 0, w0, w1} from the record at a3 and calls 0x08B0F840(a0, a1, a2, &block, t0 & 0xFF).
GT_FUNCTION(0x08B0FBC8u, create_record_with_second_pair, Word, (Game &game, u32 value0, u32 value1, u32 value2, Ptr<Object_08B0FBC8_3> record, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B0F840_3, local_0, 0u);
    local_0.first_low = 0u;
    local_0.first_high = 0u;
    local_0.second_low = record->second_low;
    local_0.second_high = record->second_high;
    return create_and_setup_record(game, value0, value1, value2, &local_0, mode);
}

// Copies the record at a3 to the top of a block {w0, w1, 0, 0} and calls 0x08B0F840(a0, a1, a2, &block, t0 & 0xFF).
GT_FUNCTION(0x08B0FE24u, create_record_with_first_pair, Word, (Game &game, u32 value0, u32 value1, u32 value2, Ptr<Object_08B0FE24_3> record, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B0F840_3, local_0, 0u);
    local_0.first_low = record->f0;
    local_0.first_high = record->first_high;
    local_0.second_low = 0u;
    local_0.second_high = 0u;
    return create_and_setup_record(game, value0, value1, value2, &local_0, mode);
}

// Builds a zeroed 16-byte block on the stack and calls 0x08B0F840(a0, a1, a2, &block, mode_word & 0xFF).
GT_FUNCTION(0x08B10048u, create_record_with_zero_block, Word, (Game &game, u32 value0, u32 value1, u32 value2, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(offset), 0u);
    return create_and_setup_record(game, value0, value1, value2, frame.at(0u), mode);
}

// Builds a 16-byte block {a2, a3} on the stack and calls 0x08B10048(a0, a1, &block, t0 & 0xFF).
GT_FUNCTION(0x08B1007Cu, create_record_with_word_pair, Word, (Game &game, u32 value0, u32 value1, u32 first, u32 second, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    return create_record_with_zero_block(game, value0, value1, frame.at(0u), mode);
}

// Runs 0x08B2E924(self), then tail-calls the virtual method at slot 0x3C of self with self.
GT_FUNCTION(0x08B102D0u, call_helper_then_virtual_3c, Word, (Game &game, Ptr<Object_08B102D0> self)) {
    {
        GT_FRAME(0x10u);
        func_08B2E924(game);
    }
    const Ptr<Object_08B102D0_table> table = self->method_table;
    low_word_before(game, table);
    return call_address(game, table->method_pointer, {self}).v0;
}

} // namespace gt::game
