// Structured rewrites of functions from 08AD44B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD44B4 {

using namespace gt::game::structured;

namespace {

// Takes `node` out of the ring it is in (words +0 and +4 are its links) and leaves it linked to itself.
static void unlink_node_r25(Runtime &rt, u32 node) {
    const u32 first = word(rt, node);
    if (first == node) return;
    put(rt, first + 4u, word(rt, node + 4u));
    const u32 second = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, second, first);
    put(rt, node, node);
}

// Links `node` into the ring of the sentinel `head`.
static void link_node_r25(Runtime &rt, u32 node, u32 head) {
    const u32 first = word(rt, head);
    put(rt, node + 4u, head);
    put(rt, first + 4u, node);
    const u32 second = word(rt, node + 4u);
    put(rt, node, first);
    put(rt, second, node);
}

} // namespace

} // namespace st_08AD44B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD44B4;

// Refreshes the cached state of the object (a0) from the table record selected by the byte at +0x85 (object + 0x9C + 16 * byte);
// nothing is written when the cached floats at +0xDC / +0xE0 and the bytes at +0xE4 / +0xE5 already match it.
GT_FUNCTION(0x08AD44B4u, func_08AD44B4, Word, (Game &game, u32 self)) {
    const u32 record = self + u8_at(game, self + 0x85u) * 16u + 0x9Cu;
    const float wanted = static_cast<float>(s32_at(game, record + 4u));
    const bool floats_match = float_at(game, self + 0xDCu) == wanted && float_at(game, self + 0xE0u) == float_at(game, record + 0xCu);
    const u32 flag = u8_at(game, self + 0x84u);
    if (floats_match && u8_at(game, self + 0xE4u) == word(game, record) && u8_at(game, self + 0xE5u) == flag) {
        return flag;
    }
    put_float(game, self + 0xDCu, wanted);
    put_float(game, self + 0xE0u, float_at(game, record + 0xCu));
    const u32 state = word(game, record);
    put(game, self + 0x80u, 0x08AD479Cu);
    put8(game, self + 0xE4u, state);
    put8(game, self + 0xE5u, flag);
    return 0x08AD479Cu;
}

// Appends the entry (first, second, third, fourth) to the ring of entry `index` in the table at 0x08D405D0; with the table
// off only 0x08AD98F0 runs, and a full ring reports through 0x08AD83B8 when the flag at 0x08CDFB3C is set.
GT_FUNCTION(0x08AD9A04u, func_08AD9A04, Void, (Game &game, u32 index, u32 first, u32 second, u32 third, u32 fourth)) {
    Frame frame(game, 0x10u);
    constexpr u32 kTable = 0x08D405D0u;
    const u32 ring = word(game, kTable + 0x18u) + index * 16u;
    const u32 enabled = word(game, kTable + 0xCu);
    if (enabled == 0u) {
        func_08AD98F0(game, first, second, third, fourth);
        return;
    }
    if (!(s32_at(game, ring + 4u) < s32_at(game, kTable + 0x1Cu))) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9085Cu, 0x58Cu, 0x08C90A34u);
        return;
    }
    const u32 slot = word(game, ring) + word(game, ring + 8u) * 16u;
    put(game, slot + 0xCu, fourth);
    put(game, slot + 4u, second);
    put(game, slot, first);
    put(game, slot + 8u, third);
    func_08AEB808(game);
    const s32 next = signed_of(word(game, ring + 8u) + 1u);
    const s32 limit = s32_at(game, kTable + 0x1Cu);
    const u32 wrapped = static_cast<u32>(remainder(next, limit));
    const u32 used = word(game, ring + 4u) + 1u;
    put(game, ring + 4u, used);
    put(game, ring + 8u, wrapped);
    func_08AEB82C(game);
}

// When the global object 0x08D40930 is live, 0x08AD85C8 is called on its fields +0x24 and +0x3C and the 0x48 bytes of the
// object are cleared with guest::memset.
GT_FUNCTION(0x08AE2EB4u, func_08AE2EB4, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 object = 0x08D40930u;
    if (word(game, object) != 0u) {
        func_08AD85C8(game, word(game, object + 0x24u));
        func_08AD85C8(game, word(game, object + 0x3Cu));
        gt_libc_memset(game, object, 0u, 0x48u);
    }
}

} // namespace gt::game

