// Functions that share the helpers of this file.
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x0897B800u, func_0897B800, Void, (Game &game, Ptr<Object_089771F4> self)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_089613A8> list_a = self + 0x184u;
    const Ptr<Object_089613A8> list_b = self + 0x18Cu;
    const Ptr<Object_0897B800_bits> bits = self + 0x74u;
    const u32 ref = frame.at(0);
    const u32 local = frame.at(4);  // the local list's sentinel: next, prev
    put(game, local + 4u, local);
    put(game, local, local);

    Ptr<Object_0897B800_first> first = pointer_cast<Object_0897B800_first>(list_a->f0);
    if (first != list_a) {
        for (;;) {
            func_08973DB0(game, ref, address_of(first->f8));
            {
                Ptr<Object_0897B800_first> node = pointer_cast<Object_0897B800_first>(list_a->f0);
                func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
                gt_core_holder_destroy(game, address_of(node->f8));
                func_08A5BC54(game, node);
            }
            {
                const u32 node = func_08A5BC20(game, 0x0Cu, 4u);
                if (node + 8u != 0u) func_08973DB0(game, node + 8u, ref);
                func_08B5C078(game, pointer_cast<Object_089613A8>(Ptr<Object_0897B800_node>(node)), list_b);
            }
            Ptr<Object_08973C2C> object = word(game, ref);
            if (object == 0u) gt_core_null_object_check(game);
            if (func_08973C2C(game, object) != 0u) {
                for (;;) {
                    object = word(game, ref);
                    if (object == 0u) gt_core_null_object_check(game);
                    const Ptr<Object_0897B800_table> table = object->f0;
                    const u32 method = table->f10C;
                    if (call_pointer(game, method, {object}).v0 == 0u) break;
                    func_0897B6E4(game, self);
                    if (list_b->f0 == list_b) break;
                    if (!last_bit_set(game, bits->f8.f0, static_cast<s32>(bits->fC.f0))) break;
                    if (func_08B1A844(game) != 0u) break;
                }
            }
            if (list_b->f0 != list_b) {
                {
                    Ptr<Object_0897B800_node_v2> node = pointer_cast<Object_0897B800_node_v2>(list_b->f4);
                    func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
                    gt_core_holder_destroy(game, address_of(node->f8));
                    func_08A5BC54(game, node);
                }
                {
                    const u32 node = func_08A5BC20(game, 0x0Cu, 4u);
                    if (node + 8u != 0u) func_08973DB0(game, node + 8u, ref);
                    func_08B5C078(game, pointer_cast<Object_089613A8>(Ptr<Object_0897B800_node_v3>(node)), local);
                }
            }
            if (last_bit_set(game, bits->f8.f0, static_cast<s32>(bits->fC.f0)) &&
                func_08B1A844(game) == 0u) {
                gt_core_holder_destroy(game, ref);
                first = pointer_cast<Object_0897B800_first>(list_a->f0);
                if (first != list_a) continue;
                break;
            }
            gt_core_holder_destroy(game, ref);
            break;
        }
    }

    for (Ptr<Object_0897B800_node_v4> node = word(game, local + 0u); node != local; node = node->f0) {
        const Ptr<Object_08808608> holder = address_of(node->f8);
        const Ptr<Object_0897B800_object> object = holder->f0[0u];
        if (object == 0u) gt_core_null_object_check(game);
        if (object->f14 == 0u) {
                                                         const u32 node = func_08A5BC20(game, 0x0Cu, 4u);
                                                         if (node + 8u != 0u) func_08973DB0(game, node + 8u, holder);
                                                         func_08B5C078(game, pointer_cast<Object_089613A8>(Ptr<Object_0897B800_node_v5>(node)), list_a);
                                                     }
    }
    // v0 = the local list's first node (0x0897BA70), or the sentinel the walk ends on (delay slot at 0x0897BAE0): the
    // local list in both cases. 0x08BEDDC4 leaves v0 alone on an empty list, so it is the return value then.
    func_08BEDDC4(game, local);
}

} // namespace gt::game
