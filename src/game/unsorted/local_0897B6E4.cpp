// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool last_bit_set(Runtime &rt, u32 bitset, s32 count) {
    const s32 index = count - 1;
    const u32 correction = static_cast<u32>(index >> 31) >> 27;  // 31 when negative, else 0
    const s32 adjusted = index < 0 ? count + 0x1E : index;
    u32 address = bitset + static_cast<u32>(adjusted >> 5) * 4u;
    s32 bit = static_cast<s32>(((static_cast<u32>(index) + correction) & 0x1Fu) - correction);
    if (bit < 0) {
        bit += 0x20;
        address -= 4u;
    }
    return (word(rt, address) & (1u << static_cast<u32>(bit))) != 0u;
}

} // namespace

GT_FUNCTION(0x0897B6E4u, func_0897B6E4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 ref = frame.at(0);
    func_08A76AB4(game, ref, 0x08CF6ED8u);
    while (func_0897B5C0(game, self, ref) != 0u) {
        const u32 node = word(game, ref);
        if (node == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, node);
        call_pointer(game, word(game, table + 0x108u), {node});
        if (!last_bit_set(game, word(game, self + 0x7Cu), static_cast<s32>(word(game, self + 0x80u)))) break;
    }
    const u32 owner = func_08977260(game, self);
    func_089ABF68(game, owner);
    func_089A9570(game, owner);
    put8(game, self + 0x1B5u, 0u);
    return gt_core_holder_destroy(game, ref);
}

} // namespace gt::game
