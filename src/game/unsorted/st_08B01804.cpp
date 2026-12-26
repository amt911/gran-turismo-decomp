// Structured rewrites of functions from 08B01804 on, in address order (each was a register-style body before; same address, same behaviour).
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

// (pool, ...description arguments incl. three on the stack): builds the description at frame+0x10 with 0x08B0029C, adds an
// item for it to the pool's list with 0x08B02938 (taking the list's first entry with 0x08AFD748 when non-empty), and returns
// the item's index among the 240-byte items, or -1 when none was added.
void func_08B03BD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 list = word(rt, pool);
    const u32 stack = frame_pointer_401(ctx);
    const u32 extra0 = u8_at(rt, stack);
    const u32 extra1 = word(rt, stack + 4u);
    const u32 extra2 = u8_at(rt, stack + 8u);
    GuestFrame frame(ctx, 0x110u);
    put(rt, frame.at(0u), extra0);
    put(rt, frame.at(4u), extra1);
    put(rt, frame.at(8u), extra2);
    call(rt, ctx, 0x08B0029Cu,
         {frame.at(0x10u), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
          argument(ctx, 6) & 0xFFu, argument(ctx, 7) & 0xFFu});
    const u32 item = call(rt, ctx, 0x08B02938u, {list, frame.at(0x10u)});
    give(ctx, 0xFFFFFFFFu);
    if (item == 0u) return;
    u32 owner = word(rt, pool);
    if (const u32 first = word(rt, owner + 0x38u); first != word(rt, owner + 0x3Cu)) {
        call(rt, ctx, 0x08AFD748u, {item, word(rt, first)});
        owner = word(rt, pool);
    }
    give(ctx, static_cast<u32>(signed_of(item - word(rt, owner)) >> 4) * 0xEEEEEEEFu);
}

} // namespace st_08B01804
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B01804;

// Looks up the node of the 8-byte-record list at owner+0x44 (walked by the signed halfword link at +6) whose signed halfword at
// +2 equals `key`, starting from the signed halfword slot at +0xEC of the 240-byte table entry `index` (negative: none).
// Answers the node, or 0; also fills the caller's walk state at the frame's sp.
GT_FUNCTION(0x08B01804u, func_08B01804, Word, (Game &game, u32 owner, u32 index, u32 key)) {
    Frame frame(game, 0x30u);
    const s32 slot = s16_at(game, word(game, owner) + index * 240u + 0xECu);
    if (slot < 0) {
        return 0u;
    }
    const u32 links = owner + 0x44u;
    const u32 base = word(game, links);
    const u32 first = base + static_cast<u32>(slot) * 8u;
    const u32 scratch = word(game, frame.at(0u));
    put(game, frame.at(0x20u), scratch);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(8u), first);
    put(game, frame.at(4u), links);
    put(game, frame.at(0x10u), scratch);
    put(game, frame.at(0x14u), links);
    put(game, frame.at(0x18u), first);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x24u), links);
    put(game, frame.at(0x28u), first);
    put(game, frame.at(0x2Cu), 0u);
    for (u32 node = first; node != 0u;) {
        if (s16_at(game, node + 2u) == static_cast<s32>(key)) {
            return node;
        }
        const s32 link = s16_at(game, node + 6u);
        if (link < 0) break;
        node = base + static_cast<u32>(link) * 8u;
    }
    return 0u;
}

// (holder, a1, a2): runs 0x08B03B98(holder, a1) to get a record, 0x08B04A40(*holder, record, a2) on it; if bit 0x4000 of
// record+0xE2 is set, walks the 240-byte-node chain starting at the item *(holder)+0x7C indexed by record+0xEA, calling
// 0x08B03E1C(*holder, a1, node, a2) for nodes other than the record and stepping by 0x08C46D74's signed halfword index.
GT_FUNCTION(0x08B04B40u, func_08B04B40, Word, (Game &game, u32 holder, u32 first_arg, u32 second_arg)) {
    Frame frame(game, 0x50u);
    const u32 sp = frame.at(0u);
    const u32 record = func_08B03B98(game, holder, first_arg);
    func_08B04A40(game, word(game, holder), record, second_arg);
    if ((u16_at(game, record + 0xE2u) & 0x4000u) == 0u) {
        return 0u;
    }
    const u32 list = word(game, holder);
    const s32 index = s16_at(game, record + 0xEAu);
    const u32 table = word(game, list + 0x7Cu);
    const u32 node_index = static_cast<u32>(s16_at(game, table + static_cast<u32>(index) * 6u));
    const u32 base = word(game, list);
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
        const u32 current = word(game, sp + 0x28u);
        if (current == 0u) return current;
        if (current != record) func_08B03E1C(game, word(game, holder), first_arg, current, second_arg);
        const u32 element = word(game, sp + 0x28u);
        put(game, sp + 0x2Cu, element);
        const s32 step = static_cast<s16>(func_08C46D74(game, element, sp + 0x20u, record));
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, sp + 0x24u)) + static_cast<u32>(step) * 240u;
        put(game, sp + 0x28u, next);
    }
}

} // namespace gt::game

GT_DECOMP(0x08B03BD0u, gt::game::st_08B01804::func_08B03BD0, gt::ReturnKind::Word);
