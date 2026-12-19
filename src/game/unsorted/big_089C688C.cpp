// 0x089C688C (a0 = self): first runs virtual method +0x12C of the object at self+0x38, then walks the registry's entries.
// self+0x3C is a registry object: 0x08A7D1F8(registry, tree) copies its std::map (header at registry+0x24, leftmost at
// +0x2C) into a map in the frame (tree at sp+8, header node sp+0xC with parent 0, left = right = itself, count at
// sp+0x1C). For every node (key at +0x10, an Adhoc value object at +0x14) a new object is built (0x089B4108 -> Ref at
// sp+4), the value's virtual method +0x1C fills it (a1 = that Ref, a2 = an empty Ref at sp), and the new object's
// virtual method +0x158 receives self+0x38 (0x089C4FD4). The 0x08A5BB7C error stub is a `jr ra`, so a null object
// goes on and faults reading through null, as in the original.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089C688C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call that keeps v0 / v1 / f0 as the callee left them (the 0x08A5BB7C stub leaves them alone).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Calls virtual method `slot` of `object` (null stays an error stub call followed by the null read).
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = target;  // the original's `lw v0, slot(v1)` leaves the target in v0 (a bare `jr ra` keeps it)
    ctx.gpr[3] = table;
    return call(rt, ctx, target, arguments);
}

void func_089C688C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 tree = frame.at(0x8u);
    const u32 header = frame.at(0xCu);
    const u32 ref = frame.at(0x4u);
    const u32 empty = frame.at(0x0u);
    u32 first = word(rt, self + 0x38u);
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA63D4u});
    call_virtual(rt, ctx, first, 0x12Cu, {first});
    u32 registry = word(rt, self + 0x3Cu);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, header, 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), header);
    put(rt, frame.at(0x18u), header);
    if (registry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6384u});
    call(rt, ctx, 0x08A7D1F8u, {registry, tree});
    u32 node = word(rt, frame.at(0x14u));
    if (node != header) {
        do {
            call(rt, ctx, 0x089B4108u, {ref});
            const u32 value = word(rt, node + 0x14u);
            if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA63CCu});
            const u32 method = word(rt, word(rt, value) + 0x1Cu);
            call(rt, ctx, 0x08A76AA0u, {empty});
            call(rt, ctx, method, {value, ref, empty});
            call(rt, ctx, 0x08A5B9ECu, {empty});
            const u32 made = word(rt, ref);
            if (made == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6378u});
            const u32 made_table = word(rt, made);
            const u32 argument = call(rt, ctx, 0x089C4FD4u, {self});
            call(rt, ctx, word(rt, made_table + 0x158u), {made, argument});
            node = call(rt, ctx, 0x08B5F100u, {node});
            call(rt, ctx, 0x08A5B9ECu, {ref});
        } while (node != header);
    }
    call(rt, ctx, 0x08C00860u, {tree, word(rt, frame.at(0x10u))});
}

} // namespace
} // namespace big_089C688C
} // namespace gt::game

GT_DECOMP(0x089C688Cu, gt::game::big_089C688C::func_089C688C, gt::ReturnKind::Word);
