// Structured rewrites of functions from 08B0FD48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0FD48 {

using namespace gt::game::structured;

namespace {

// Copies the 0x3C-byte record at from to dst: three blocks of four words (each read whole, then written), then the last three.
static void copy_record_zr462(Runtime &rt, u32 dst, u32 from) {
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        u32 block[4];
        for (u32 index = 0u; index < 4u; ++index) block[index] = word(rt, from + offset + index * 4u);
        for (u32 index = 0u; index < 4u; ++index) put(rt, dst + offset + index * 4u, block[index]);
    }
    const u32 last = word(rt, from + 0x38u);
    const u32 first = word(rt, from + 0x30u);
    const u32 middle = word(rt, from + 0x34u);
    put(rt, dst + 0x38u, last);
    put(rt, dst + 0x30u, first);
    put(rt, dst + 0x34u, middle);
}

} // namespace

} // namespace st_08B0FD48
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0FD48;

// Calls 0x08B0F448(record, value1, value2, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a3,
// then copies the 0x3C-byte record (built at frame+0x10) to dst and returns dst.
GT_FUNCTION(0x08B0FD48u, request_configured_file_trailing_pair, Word, (Game &game, u32 dst, u32 value1, Ptr<Object_08AC04B4_4> value2, Ptr<Object_08B0FD48_3> pair, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = pair->high;
    const u32 low = pair->low;
    local_0.second_end = high;
    local_0.second_start = low;
    local_0.first_start = 0u;
    local_0.first_end = 0u;
    request_file_with_empty_pair(game, frame.at(0x10u), value1, value2, &local_0, flag);
    copy_record_zr462(game, dst, frame.at(0x10u));
    return dst;
}

// Calls 0x08B0F4E0(record, value1, value2, &block, flag) with block {pair.lo, pair.hi, 0, 0} from the pair at a3,
// then copies the 0x3C-byte record (built at frame+0x10) to dst and returns dst.
GT_FUNCTION(0x08B0FF00u, request_file_with_leading_pair, Word, (Game &game, u32 dst, u32 value1, u32 value2, Ptr<Object_08B0FF00_3> pair, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = pair->high;
    const u32 low = pair->low;
    local_0.first_end = high;
    local_0.first_start = low;
    local_0.second_start = 0u;
    local_0.second_end = 0u;
    request_file_without_config(game, frame.at(0x10u), value1, value2, &local_0, flag);
    copy_record_zr462(game, dst, frame.at(0x10u));
    return dst;
}

// Calls 0x08B0F448(record, value1, value2, &block, flag) with block {pair.lo, pair.hi, 0, 0} from the pair at a3,
// then copies the 0x3C-byte record (built at frame+0x10) to dst and returns dst.
GT_FUNCTION(0x08B0FFA4u, request_configured_file_leading_pair, Word, (Game &game, u32 dst, u32 value1, Ptr<Object_08AC04B4_4> value2, Ptr<Object_08B0FFA4_3> pair, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B0F264_4, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = pair->high;
    const u32 low = pair->low;
    local_0.first_end = high;
    local_0.first_start = low;
    local_0.second_start = 0u;
    local_0.second_end = 0u;
    request_file_with_empty_pair(game, frame.at(0x10u), value1, value2, &local_0, flag);
    copy_record_zr462(game, dst, frame.at(0x10u));
    return dst;
}

} // namespace gt::game
