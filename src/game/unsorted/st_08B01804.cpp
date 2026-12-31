// Structured rewrites of functions from 08B01804 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B01804 {

using namespace gt::game::structured;

namespace {

// The caller's stack pointer (the word at entry sp holds the caller's first stack argument).
static u32 frame_pointer_401(const AllegrexContext &ctx) {
    return ctx.gpr[29];
}

} // namespace

} // namespace st_08B01804
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B01804;

// Looks up the node of the 8-byte-record list at owner+0x44 (walked by the signed halfword link at +6) whose signed halfword at
// +2 equals `key`, starting from the signed halfword slot at +0xEC of the 240-byte table entry `index` (negative: none).
// Answers the node, or 0; also fills the caller's walk state at the frame's sp.
GT_FUNCTION(0x08B01804u, find_tagged_list_node_by_key, Word, (Game &game, Ptr<Object_08AFD994_1> owner, u32 index, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    const s32 slot = s16_at(game, owner->record_array.begin + index * 240u + 0xECu);
    if (slot < 0) {
        return 0u;
    }
    const Ptr<Object_089AFA10_2> links = owner + 0x44u;
    const Ptr<Object_08B00E90_base> base = pointer_cast<Object_08B00E90_base>(links->begin);
    const Ptr<Object_08B01070> first = base + static_cast<u32>(slot) * 8u;
    const u32 scratch = local_0;
    local_20 = scratch;
    local_C = 0u;
    local_8 = first;
    local_4 = links;
    local_10 = scratch;
    local_14 = links;
    local_18 = first;
    local_1C = 0u;
    local_24 = links;
    local_28 = first;
    local_2C = 0u;
    for (Ptr<Object_08B01070> node = first; node != 0u;) {
        if (node->index == static_cast<s32>(key)) {
            return node;
        }
        const s32 link = node->next;
        if (link < 0) break;
        node = base + static_cast<u32>(link) * 8u;
    }
    return 0u;
}

// (holder, a1, a2): runs 0x08B03B98(holder, a1) to get a record, 0x08B04A40(*holder, record, a2) on it; if bit 0x4000 of
// record+0xE2 is set, walks the 240-byte-node chain starting at the item *(holder)+0x7C indexed by record+0xEA, calling
// 0x08B03E1C(*holder, a1, node, a2) for nodes other than the record and stepping by 0x08C46D74's signed halfword index.
GT_FUNCTION(0x08B04B40u, visit_linked_element_nodes, Word, (Game &game, Ptr<Object_08B04B40> holder, u32 first_arg, u32 second_arg)) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08B047D0_1> record = get_element_2(game, pointer_cast<Object_08B03B98>(holder), first_arg);
    visit_element_nodes(game, holder->f0, record, second_arg);
    if ((record->flags & 0x4000u) == 0u) {
        return 0u;
    }
    const Ptr<Object_08B03CE4> list = holder->f0;
    const s32 index = record->fEA;
    const Ptr<Object_08B04B40_table> table = list->table;
    const u32 node_index = static_cast<u32>(table[index].f0);
    const u32 base = list->element_base;
    put8(game, sp, record);
    const u32 byte_word = word(game, sp);
    const u32 node = base + node_index * 240u;
    put(game, sp + 0x20u, byte_word);
    put(game, sp + 0x24u, list);
    put(game, sp + 0x28u, node);
    put(game, sp + 0xCu, 0u);
    put(game, sp + 8u, node);
    put(game, sp + 4u, list);
    put(game, sp + 0x10u, byte_word);
    put(game, sp + 0x14u, list);
    put(game, sp + 0x18u, node);
    put(game, sp + 0x1Cu, 0u);
    put(game, sp + 0x2Cu, 0u);
    for (;;) {
        const Ptr<Object_08B03CE4_2> current = word(game, sp + 0x28u);
        if (current == 0u) return current;
        if (current != record) visit_nodes_matching_key(game, holder->f0, first_arg, current, second_arg);
        const Ptr<Object_08AFD524> element = word(game, sp + 0x28u);
        put(game, sp + 0x2Cu, element);
        const s32 step = static_cast<s16>(forward_variadic_call(game, element, sp + 0x20u, record));
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, sp + 0x24u)) + static_cast<u32>(step) * 240u;
        put(game, sp + 0x28u, next);
    }
}

} // namespace gt::game

