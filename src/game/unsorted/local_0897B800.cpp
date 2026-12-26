// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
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

GT_FUNCTION(0x0897B800u, func_0897B800, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 list_a = self + 0x184u;
    const u32 list_b = self + 0x18Cu;
    const u32 bits = self + 0x74u;
    const u32 ref = frame.at(0);
    const u32 local = frame.at(4);  // the local list's sentinel: next, prev
    put(game, local + 4u, local);
    put(game, local, local);

    u32 first = word(game, list_a);
    if (first != list_a) {
        for (;;) {
            func_08973DB0(game, ref, first + 8u);
            {
                u32 node = word(game, list_a);
                func_08B5C094(game, node);
                gt_core_holder_destroy(game, node + 8u);
                func_08A5BC54(game, node);
            }
            {
                const u32 node = func_08A5BC20(game, 0x0Cu, 4u);
                if (node + 8u != 0u) func_08973DB0(game, node + 8u, ref);
                func_08B5C078(game, node, list_b);
            }
            u32 object = word(game, ref);
            if (object == 0u) gt_core_null_object_check(game);
            if (func_08973C2C(game, object) != 0u) {
                for (;;) {
                    object = word(game, ref);
                    if (object == 0u) gt_core_null_object_check(game);
                    const u32 table = word(game, object);
                    const u32 method = word(game, table + 0x10Cu);
                    if (call_pointer(game, method, {object}).v0 == 0u) break;
                    func_0897B6E4(game, self);
                    if (word(game, list_b) == list_b) break;
                    if (!last_bit_set(game, word(game, bits + 8u), static_cast<s32>(word(game, bits + 0xCu)))) break;
                    if (func_08B1A844(game) != 0u) break;
                }
            }
            if (word(game, list_b) != list_b) {
                {
                    u32 node = word(game, list_b + 4u);
                    func_08B5C094(game, node);
                    gt_core_holder_destroy(game, node + 8u);
                    func_08A5BC54(game, node);
                }
                {
                    const u32 node = func_08A5BC20(game, 0x0Cu, 4u);
                    if (node + 8u != 0u) func_08973DB0(game, node + 8u, ref);
                    func_08B5C078(game, node, local);
                }
            }
            if (last_bit_set(game, word(game, bits + 8u), static_cast<s32>(word(game, bits + 0xCu))) &&
                func_08B1A844(game) == 0u) {
                gt_core_holder_destroy(game, ref);
                first = word(game, list_a);
                if (first != list_a) continue;
                break;
            }
            gt_core_holder_destroy(game, ref);
            break;
        }
    }

    for (u32 node = word(game, local + 0u); node != local; node = word(game, node)) {
        const u32 holder = node + 8u;
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        if (u8_at(game, object + 0x14u) == 0u) {
                                                         const u32 node = func_08A5BC20(game, 0x0Cu, 4u);
                                                         if (node + 8u != 0u) func_08973DB0(game, node + 8u, holder);
                                                         func_08B5C078(game, node, list_a);
                                                     }
    }
    // v0 = the local list's first node (0x0897BA70), or the sentinel the walk ends on (delay slot at 0x0897BAE0): the
    // local list in both cases. 0x08BEDDC4 leaves v0 alone on an empty list, so it is the return value then.
    func_08BEDDC4(game, local);
}

} // namespace gt::game
