// Big function 0x08AB73CC (a0 = a node of the description tree, a1 = the log object): prints the node and its children
// through the printf-like 0x08A767EC (the log object counts the indentation at +0, 0x08A768CC / 0x08A768E0 step it).
//
// Node layout: +0xC the parent node (its +0x14 selects a name in the pointer table at 0x08CDFA60, its +0x10 object's
// +4 is a C string), +0x10 a flag byte, +0x14 / +0x18 the begin / end of its vector of child pointers.
//   * flag set: prints format 0x08CB42B0 with two strings built from the parent (0x08AB7054: the table name,
//     0x08AB7004: the text), releases them; when there are children it prints 0x08CB42BC, steps the indent, calls each
//     child's virtual 0x18 with the log object (a null child reports through 0x08A5BB7C), steps the indent back; the last
//     print is format 0x08CB42C0. v0 is that print's.
//   * flag clear: collects the chain of nodes up to the root into a local vector (0x08AB70A4); for each node of the
//     chain prints format 0x08CB42C4 with its two strings and steps the indent; then calls each child's virtual 0x18
//     as above, and for each chain node steps the indent back and prints 0x08CB42C0; finally the vector's range is
//     destroyed (0x08C3BACC) and its storage freed (0x08A5BC54). v0 is the last call's, or the capacity in elements
//     when the vector holds no storage.
// A string's data pointer points 0xC bytes into its representation; the shared empty one is at 0x08D74FD0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AB73CC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kPrint = 0x08A767ECu;
constexpr u32 kIndentUp = 0x08A768CCu;
constexpr u32 kIndentDown = 0x08A768E0u;
constexpr u32 kNameOf = 0x08AB7054u;
constexpr u32 kTextOf = 0x08AB7004u;
constexpr u32 kChainOf = 0x08AB70A4u;
constexpr u32 kNameString = 0x08AAE2D4u;
constexpr u32 kTextString = 0x08AAE224u;
constexpr u32 kCountDown = 0x08B60804u;
constexpr u32 kFree = 0x08B8542Cu;
constexpr u32 kNullReport = 0x08A5BB7Cu;
constexpr u32 kDestroyRange = 0x08C3BACCu;
constexpr u32 kFreeStorage = 0x08A5BC54u;
constexpr u32 kEmptyRep = 0x08D74FD0u;
constexpr u32 kFormatNode = 0x08CB42B0u;
constexpr u32 kFormatOpen = 0x08CB42BCu;
constexpr u32 kFormatClose = 0x08CB42C0u;
constexpr u32 kFormatChain = 0x08CB42C4u;
constexpr u32 kChildName = 0x08CB4274u;
constexpr u32 kChainName = 0x08CB4250u;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Drops the reference a string's data pointer holds on its representation, freeing it when it was the last one.
void release(Runtime &rt, AllegrexContext &ctx, u32 string, u32 scratch) {
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<int32_t>(call_set(rt, ctx, kCountDown, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, kFree, {rep, scratch});
}

// The element `index` of a vector of pointers at node + 0x14 (null elements report and are used all the same).
u32 element_at(Runtime &rt, AllegrexContext &ctx, u32 begin, u32 index, u32 name) {
    const u32 element = word(rt, begin + index * 4u);
    if (element == 0u) call_set(rt, ctx, kNullReport, {name});
    return element;
}

// for each child: child->virtual 0x18(log)
void visit_children(Runtime &rt, AllegrexContext &ctx, u32 node, u32 log) {
    for (u32 index = 0u; index < ((word(rt, node + 0x18u) - word(rt, node + 0x14u)) >> 2); ++index) {
        const u32 child = element_at(rt, ctx, word(rt, node + 0x14u), index, kChildName);
        const u32 target = word(rt, word(rt, child) + 0x18u);
        call_indirect(rt, ctx, target, {child, log});
    }
}

void func_08AB73CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = ctx.gpr[4];
    const u32 log = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);

    if (rt.memory().load8(node + 0x10u) != 0u) {
        const u32 name = frame.at(0x14u);
        const u32 text = frame.at(0x10u);
        call_set(rt, ctx, kNameOf, {name, node});
        const u32 name_data = word(rt, name);
        call_set(rt, ctx, kTextOf, {text, node});
        call_set(rt, ctx, kPrint, {log, kFormatNode, name_data, word(rt, text)});
        release(rt, ctx, text, frame.at(4u));
        release(rt, ctx, name, frame.at(3u));
        if (word(rt, node + 0x14u) != word(rt, node + 0x18u)) {
            call_set(rt, ctx, kPrint, {log, kFormatOpen});
            call_set(rt, ctx, kIndentUp, {log});
            visit_children(rt, ctx, node, log);
            call_set(rt, ctx, kIndentDown, {log});
        }
        call_set(rt, ctx, kPrint, {log, kFormatClose});
        return;
    }

    const u32 chain = frame.at(0x18u);  // begin, end, capacity
    put(rt, chain, 0u);
    put(rt, chain + 4u, 0u);
    put(rt, chain + 8u, 0u);
    call_set(rt, ctx, kChainOf, {node, chain});
    for (u32 index = 0u; index < ((word(rt, chain + 4u) - word(rt, chain)) >> 2); ++index) {
        const u32 link = element_at(rt, ctx, word(rt, chain), index, kChainName);
        const u32 name = frame.at(0xCu);
        call_set(rt, ctx, kNameString, {name, link});
        const u32 link_again = element_at(rt, ctx, word(rt, chain), index, kChainName);
        const u32 text = frame.at(8u);
        call_set(rt, ctx, kTextString, {text, link_again});
        call_set(rt, ctx, kPrint, {log, kFormatChain, word(rt, name), word(rt, text)});
        release(rt, ctx, text, frame.at(2u));
        release(rt, ctx, name, frame.at(1u));
        call_set(rt, ctx, kIndentUp, {log});
    }
    visit_children(rt, ctx, node, log);
    for (u32 index = 0u; index < ((word(rt, chain + 4u) - word(rt, chain)) >> 2); ++index) {
        call_set(rt, ctx, kIndentDown, {log});
        call_set(rt, ctx, kPrint, {log, kFormatClose});
    }
    call_set(rt, ctx, kDestroyRange, {word(rt, chain), word(rt, chain + 4u), frame.at(0u)});
    const u32 storage = word(rt, chain);
    const u32 capacity = (word(rt, chain + 8u) - storage) >> 2;
    ctx.gpr[2] = capacity;
    if (storage != 0u) call_set(rt, ctx, kFreeStorage, {storage, capacity << 2, 4u});
}

} // namespace
} // namespace big_08AB73CC
} // namespace gt::game

#define BIG08AB73CC(address, name, kind) GT_DECOMP(address, gt::game::big_08AB73CC::name, gt::ReturnKind::kind)
BIG08AB73CC(0x08AB73CCu, func_08AB73CC, Word);
