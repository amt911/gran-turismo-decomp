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

} // namespace
} // namespace big_08AAA2C0
} // namespace gt::game

#define BIG08AAA2C0(address, name, kind) GT_DECOMP(address, gt::game::big_08AAA2C0::name, gt::ReturnKind::kind)
