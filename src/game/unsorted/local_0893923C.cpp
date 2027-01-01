// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool find_code_row(Game &game, u32 base, u32 count, u32 length, u32 code, u32 &value, u32 &probed) {
    u32 low = 0xFFFFFFFFu;
    u32 high = count;
    while (true) {
        const u32 mid = static_cast<u32>(static_cast<s32>((low + high)) >> 1u);
        const u32 row = base + (mid << 3u);
        const u32 row_length = static_cast<u32>(u8_at(game, row));
        const u32 row_code = word(game, row + 4u);
        const u32 row_value = static_cast<u32>(u8_at(game, row + 1u));
        probed = row_value;
        if (row_length == length && row_code == code) {
            value = row_value;
            return true;
        }
        const bool below = row_length < length || (row_length == length && row_code < code);
        if (below) low = mid;
        else high = mid;
        if (high == low + 1u) return false;
    }
}

u32 search_code_table(Game &game, u32 bits, u32 out, u32 self, u32 table_at, u32 base_at) {
    const u32 count = word(game, word(game, self + table_at) + 4u);
    const u32 base = word(game, self + base_at);
    u32 probed = 0u;
    for (u32 length = 9u; length < 0x21u; ++length) {
        const u32 code = bits & ((1u << (length & 31u)) - 1u);
        u32 value = 0u;
        if (find_code_row(game, base, count, length, code, value, probed)) {
            put8(game, out, value);
            return length;
        }
    }
    return 0u;
}

} // namespace

// 0x0893923C: the same code search as 0x089382B0, over the table at self+0xC with rows at self+0x14.
GT_FUNCTION(0x0893923Cu, find_symbol_by_code_2, Word, (Game &game, Ptr<Object_0893923C> self, u32 bits, Ptr<u8> out)) {
    GT_FRAME(0x20u);
    return search_code_table(game, bits, out, self, 0xCu, 0x14u);
}

} // namespace gt::game
