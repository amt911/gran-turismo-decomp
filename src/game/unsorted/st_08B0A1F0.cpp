// Structured rewrites of functions from 08B0A1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0A1F0 {

using namespace gt::game::structured;

namespace {

// Copies a 0x24-byte record (four 16-byte blocks plus the trailing 8 bytes, as the unrolled loops do).
static void copy_record_r2180(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x30u; offset += 16u) {
        for (u32 word_index = 0u; word_index < 4u; ++word_index)
            put(rt, to + offset + word_index * 4u, word(rt, from + offset + word_index * 4u));
    }
    put(rt, to + 0x30u, word(rt, from + 0x30u));
    put(rt, to + 0x34u, word(rt, from + 0x34u));
    put(rt, to + 0x38u, word(rt, from + 0x38u));
}

} // namespace

} // namespace st_08B0A1F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0A1F0;

// For each index below the count at object+0x10 (re-read after every call), tests the bit `index` in the
// bitmap at *bits and calls 0x08B37C24(object, bits, index) when it is set. Leaves (index < count) in v0 at the end.
GT_FUNCTION(0x08B37D8Cu, mark_reachable_from_set_bits, Void, (Game &game, Ptr<Object_08B37B34> object, Ptr<Object_08B37C24_1> bits)) {
    GT_FRAME(0x10u);
    s32 count = static_cast<s32>(object->count);
    if (count <= 0) return;
    s32 index = 0;
    while (true) {
        const s32 adjust = index < 0 ? 7 : 0;
        const s32 byte_offset = (index + adjust) >> 3;
        const u32 byte = bits->f0[byte_offset];
        const s32 shift = ((index + adjust) & 7) - adjust;
        const bool set = ((static_cast<s32>(byte) >> (shift & 31)) & 1) != 0;
        ++index;
        if (set) {
            mark_reachable_nodes(game, object, bits, static_cast<u32>(index - 1));
            count = static_cast<s32>(object->count);
        }
        if (!(index < count)) {
            return;
        }
    }
}

} // namespace gt::game
