// 0x08BB2B00, decompiled by hand from the asm (batch b42). Structured C over the guest-call helpers.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BB2B00 {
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
s32 signed_of(u32 value) { return static_cast<s32>(value); }
// 0x08BB2B00 (a0 = holder with the slot array end at +4, a1 = the slot array to store, a2 = the source array): the
// assign-and-release pair for `count = (word(a0+4) - a2) / 4` entries. For each entry: the new node's use count (+0x10)
// goes up, the slot takes it, and when the old node's count reaches 0 it is destroyed - its word at +0xC unlinked from
// the list at +0xC (count +0x1C going down), the word at +0xC cleared, 0x08BB1FF0(node), then the two holder objects of
// the block 0x08BB1F48() (+0x34 rebuilt through 0x08BB1D0C(object, +0x28, sp+4, 0x08BB1B40) with the wanted type 4 and
// then 0x14) are unlinked and the node released. Then 0x08BB24B0(a1, word(a0+4), sp) and word(a0+4) -= (a2 - a1) & ~3;
// v0 = a1.
void func_08BB2B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const s32 count = signed_of(word(rt, self + 4u) - source) >> 2;
    put(rt, frame.at(0x10u), source);
    put(rt, frame.at(0x14u), self + 4u);
    u32 slot = current;
    u32 a0 = self;  // the value a0 carries into the 0x08BB1F48 calls (they take no arguments, but the callee sees it)
    if (count > 0) {
        u32 from = source;
        s32 index = 0;
        do {
            const u32 node = word(rt, from);
            if (node != 0u) put(rt, node + 0x10u, word(rt, node + 0x10u) + 1u);
            const u32 previous = word(rt, slot);
            put(rt, slot, node);
            if (previous != 0u) {
                const u32 uses = word(rt, previous + 0x10u) - 1u;
                put(rt, previous + 0x10u, uses);
                if (uses == 0u) {
                    const u32 list = word(rt, previous + 0xCu);
                    u32 holder = call(rt, ctx, 0x08BB1F48u, {a0});
                    put(rt, frame.at(4u), 4u);
                    u32 object = word(rt, holder + 0x34u);
                    if (object == 0u || word(rt, object + 0x10u) != 4u) {
                        const u32 owner = word(rt, holder + 0x24u);
                        object = word(rt, call(rt, ctx, 0x08BB1D0Cu, {owner, word(rt, holder + 0x28u), frame.at(4u), 0x08BB1B40u}));
                        put(rt, holder + 0x34u, object);  // the new object is what the list update below works on
                    }
                    a0 = object;
                    if (list != 0u) {
                        const u32 next = word(rt, object + 0xCu);
                        put(rt, object + 0x1Cu, word(rt, object + 0x1Cu) - 1u);
                        put(rt, list, next);
                        put(rt, object + 0xCu, list);
                    }
                    put(rt, previous + 0xCu, 0u);
                    call(rt, ctx, 0x08BB1FF0u, {previous});
                    a0 = previous;
                    holder = call(rt, ctx, 0x08BB1F48u, {previous});
                    put(rt, frame.at(4u), 0x14u);
                    object = word(rt, holder + 0x34u);
                    if (object == 0u || word(rt, object + 0x10u) != 0x14u) {
                        const u32 owner = word(rt, holder + 0x24u);
                        object = word(rt, call(rt, ctx, 0x08BB1D0Cu, {owner, word(rt, holder + 0x28u), frame.at(4u), 0x08BB1B40u}));
                        put(rt, holder + 0x34u, object);  // the new object is what the list update below works on
                    }
                    a0 = object;
                    if (previous != 0u) {
                        const u32 next = word(rt, object + 0xCu);
                        put(rt, object + 0x1Cu, word(rt, object + 0x1Cu) - 1u);
                        put(rt, previous, next);
                        put(rt, object + 0xCu, previous);
                    }
                }
            }
            ++index;
            from += 4u;
            slot += 4u;
        } while (count != index);
    }
    call(rt, ctx, 0x08BB24B0u, {slot, word(rt, word(rt, frame.at(0x14u))), frame.at(0u)});  // a0 = s2, advanced once per entry
    put(rt, self + 4u, word(rt, self + 4u) - ((word(rt, frame.at(0x10u)) - current) & ~3u));
    ctx.gpr[2] = current;
}

} // namespace
} // namespace big_08BB2B00

GT_DECOMP(0x08BB2B00u, gt::game::big_08BB2B00::func_08BB2B00, gt::ReturnKind::Word);
} // namespace gt::game
