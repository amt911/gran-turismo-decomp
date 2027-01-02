// Structured rewrites of functions from 08AF3870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF3870_zr461 {

using namespace gt::game::structured;

namespace {

// Copies the 0x3C-byte record a callee built to result: three blocks of four words, then the last three.
static void copy_record_zr461(Game &game, u32 result, u32 record) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 first = word(game, record + offset);
        const u32 second = word(game, record + offset + 4u);
        const u32 third = word(game, record + offset + 8u);
        const u32 fourth = word(game, record + offset + 12u);
        put(game, result + offset, first);
        put(game, result + offset + 4u, second);
        put(game, result + offset + 8u, third);
        put(game, result + offset + 12u, fourth);
    }
    const u32 last = word(game, record + 0x38u);
    const u32 head = word(game, record + 0x30u);
    const u32 middle = word(game, record + 0x34u);
    put(game, result + 0x38u, last);
    put(game, result + 0x30u, head);
    put(game, result + 0x34u, middle);
}

} // namespace

} // namespace st_08AF3870_zr461
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF3870_zr461;

// Calls 0x08B0F570(record, value1, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a2, then copies the
// 0x3C-byte record (built at frame+0x10) to result and returns result.
GT_FUNCTION(0x08B0FC00u, request_file_with_second_range, Word, (Game &game, u32 result, u32 value1, Ptr<Object_08B0FC00_2> pair, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, local_0, 0u);
    const Saved saved(game, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    local_0.first_start = 0u;
    local_0.first_end = 0u;
    local_0.second_start = pair->second_start;
    local_0.second_end = pair->second_end;
    request_file_with_ranges(game, frame.at(0x10u), value1, &local_0, flag);
    copy_record_zr461(game, result, frame.at(0x10u));
    return result;
}

// Calls 0x08B0F4E0(record, value1, value2, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a3, then
// copies the 0x3C-byte record (built at frame+0x10) to result and returns result.
GT_FUNCTION(0x08B0FCA4u, request_file_with_trailing_pair, Word, (Game &game, u32 result, u32 value1, u32 value2, Ptr<Object_08B0FCA4_3> pair, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, local_0, 0u);
    const Saved saved(game, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    local_0.first_start = 0u;
    local_0.first_end = 0u;
    local_0.second_start = pair->second_start;
    local_0.second_end = pair->f4;
    request_file_without_config(game, frame.at(0x10u), value1, value2, &local_0, flag);
    copy_record_zr461(game, result, frame.at(0x10u));
    return result;
}

} // namespace gt::game
