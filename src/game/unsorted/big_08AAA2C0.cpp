// Big function 0x08AAA2C0 (2,220 B): the named registry's constructor. It resets the two maps and the vector the object holds (func_08AA97D4),
// inserts the 17 name entries of the table at 0x08CDF7C4 into the map at this + 8 (each a node {descriptor, 0} stored in the map slot
// func_08C338D4 answers for the name) and writes each node's position of the second name table into its second word.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AAA2C0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08AAA2C0: the named registry's constructor.

// Releases the shared string whose representation pointer sits at `text_slot` (the libstdc++ copy-on-write layout: the rep is
// 0xC bytes before the data, its count at -4): the shared empty rep 0x08D74FD0 is left alone, otherwise func_08B60804(&count,
// -1) steps the count and func_08B8542C(rep, `scratch`) frees the rep when the old count was not positive.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 text_slot, u32 scratch) {
    const u32 text = word(rt, text_slot);
    const u32 rep = text - 0xCu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// One entry of the registry: the string at `name_slot` (a slot of the static name table) is copied into the temporary at
// `text_slot` (its scratch byte at `scratch`), func_08C338D4(map, text) answers the map slot the name belongs to, an 8-byte
// node takes `descriptor` and 0 and is stored into that slot, and the temporary is released (its own release scratch byte is
// 0x12 below the constructor's: 0x23 and 0x11 in the first block, 0x13 and 0x1 in the last).
void add_entry(Runtime &rt, AllegrexContext &ctx, u32 map, u32 name_slot, u32 descriptor, u32 text_slot, u32 scratch) {
    (void)call(rt, ctx, 0x08B85EB8u, {text_slot, word(rt, name_slot), scratch});
    const u32 cell = call(rt, ctx, 0x08C338D4u, {map, text_slot});
    const u32 node = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, node, descriptor);
    put(rt, node + 4u, 0u);
    put(rt, cell, node);
    release_string(rt, ctx, text_slot, scratch - 0x12u);
}

// 0x08AAA2C0 (this = a0): func_08AA97D4(this) resets this + 8's map, then the 17 name entries of the table 0x08CDF7C4 ..
// 0x08CDF804 are inserted in ascending address order (each with its own descriptor word 0x08CD53A8 + 0x20 * i, its own
// string temporary at frame + 0x68 - 4 * i and its own scratch byte at frame + 0x23 - i for the constructor, frame + 0x11 - i
// for the release), and finally the index loop over the second table 0x08CFF7D8 (count re-read from 0x08CDF7C0 every round)
// writes the position into each node's second word.
// v0 = 0 on every exit: the count it loads when that is already 0, the `sltu` that ends the loop otherwise.
void func_08AAA2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xA0u);
    const u32 map = self + 8u;
    (void)call(rt, ctx, 0x08AA97D4u, {self});
    add_entry(rt, ctx, map, 0x08CDF804u, 0x08CD53A8u, frame.at(0x68u), frame.at(0x23u));
    add_entry(rt, ctx, map, 0x08CDF800u, 0x08CD53C8u, frame.at(0x64u), frame.at(0x22u));
    add_entry(rt, ctx, map, 0x08CDF7FCu, 0x08CD53E8u, frame.at(0x60u), frame.at(0x21u));
    add_entry(rt, ctx, map, 0x08CDF7F8u, 0x08CD5408u, frame.at(0x5Cu), frame.at(0x20u));
    add_entry(rt, ctx, map, 0x08CDF7F4u, 0x08CD5428u, frame.at(0x58u), frame.at(0x1Fu));
    add_entry(rt, ctx, map, 0x08CDF7F0u, 0x08CD5448u, frame.at(0x54u), frame.at(0x1Eu));
    add_entry(rt, ctx, map, 0x08CDF7ECu, 0x08CD5468u, frame.at(0x50u), frame.at(0x1Du));
    add_entry(rt, ctx, map, 0x08CDF7E8u, 0x08CD5488u, frame.at(0x4Cu), frame.at(0x1Cu));
    add_entry(rt, ctx, map, 0x08CDF7E4u, 0x08CD54A8u, frame.at(0x48u), frame.at(0x1Bu));
    add_entry(rt, ctx, map, 0x08CDF7E0u, 0x08CD54C8u, frame.at(0x44u), frame.at(0x1Au));
    add_entry(rt, ctx, map, 0x08CDF7DCu, 0x08CD54E8u, frame.at(0x40u), frame.at(0x19u));
    add_entry(rt, ctx, map, 0x08CDF7D8u, 0x08CD5508u, frame.at(0x3Cu), frame.at(0x18u));
    add_entry(rt, ctx, map, 0x08CDF7D4u, 0x08CD5528u, frame.at(0x38u), frame.at(0x17u));
    add_entry(rt, ctx, map, 0x08CDF7D0u, 0x08CD5548u, frame.at(0x34u), frame.at(0x16u));
    add_entry(rt, ctx, map, 0x08CDF7CCu, 0x08CD5568u, frame.at(0x30u), frame.at(0x15u));
    add_entry(rt, ctx, map, 0x08CDF7C8u, 0x08CD5588u, frame.at(0x2Cu), frame.at(0x14u));
    add_entry(rt, ctx, map, 0x08CDF7C4u, 0x08CD55A8u, frame.at(0x28u), frame.at(0x13u));
    u32 index = 0u;
    u32 table = 0x08CFF7D8u;
    if (word(rt, 0x08CDF7C0u) != 0u) {
        do {
            (void)call(rt, ctx, 0x08B85EB8u, {frame.at(0x24u), word(rt, table), frame.at(0x12u)});
            const u32 cell = call(rt, ctx, 0x08C338D4u, {map, frame.at(0x24u)});
            put(rt, word(rt, cell) + 4u, index);
            release_string(rt, ctx, frame.at(0x24u), frame.at(0u));
            ++index;
            table += 4u;
        } while (index < word(rt, 0x08CDF7C0u));
    }
    ctx.gpr[2] = 0u;
}

} // namespace
} // namespace big_08AAA2C0
} // namespace gt::game

#define BIG08AAA2C0(address, name, kind) GT_DECOMP(address, gt::game::big_08AAA2C0::name, gt::ReturnKind::kind)
BIG08AAA2C0(0x08AAA2C0u, func_08AAA2C0, Word);
