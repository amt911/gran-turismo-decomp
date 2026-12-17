// Big function 0x08ABF0D0 (a0 = the object being destroyed; a destructor). Stores the vtable word 0x08CD6390, runs
// 0x08ABF6C0(this + 0x144) and 0x08B28DC4(this + 0x11C), then goes over 16 slot triples laid out downwards from
// this + 0x118 in steps of 0x10 ({+0x110 word, +0x114 element array, +0x118 block}): the +0x110 word is cleared
// first; a triple whose +0x118 block or +0x114 array is null is left alone; otherwise the array of 0x20-byte
// elements (their count is the word before the array) is destroyed from the last element down through each
// element's first virtual, its storage (array - 4) is freed with 0x08B61FC0, the +0x118 block is freed too and both
// words are cleared. The vtable word 0x08CD63D8 is stored last and is v0 (the original's `lui`/`addiu` result).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08ABF0D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kVtableDestroying = 0x08CD6390u;
constexpr u32 kVtableBase = 0x08CD63D8u;
constexpr u32 kFree = 0x08B61FC0u;
constexpr u32 kFirstMember = 0x08ABF6C0u;
constexpr u32 kSecondMember = 0x08B28DC4u;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_08ABF0D0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    put(rt, self, kVtableDestroying);
    call_full(rt, ctx, kFirstMember, {self + 0x144u});
    call_full(rt, ctx, kSecondMember, {self + 0x11Cu});
    for (u32 index = 0u; index != 16u; ++index) {
        const u32 word_slot = self + 0x110u - index * 0x10u;
        const u32 array_slot = self + 0x114u - index * 0x10u;
        const u32 block_slot = self + 0x118u - index * 0x10u;
        put(rt, word_slot, 0u);
        if (word(rt, block_slot) == 0u) continue;
        const u32 elements = word(rt, array_slot);
        if (elements == 0u) continue;
        const u32 end = elements + (word(rt, elements - 4u) << 5);
        u32 last = end;
        if (elements != end) {
            u32 element = end - 0x20u;
            do {
                last = element;
                const u32 table = word(rt, element);
                const u32 target = word(rt, table);
                ctx.gpr[3] = table;
                ctx.gpr[2] = target;
                call_full(rt, ctx, target, {element});
                element -= 0x20u;
            } while (word(rt, array_slot) != last);
        }
        call_full(rt, ctx, kFree, {last - 4u});
        const u32 block = word(rt, block_slot);
        if (block != 0u) call_full(rt, ctx, kFree, {block});
        put(rt, array_slot, 0u);
        put(rt, block_slot, 0u);
    }
    put(rt, self, kVtableBase);
    ctx.gpr[2] = kVtableBase;
}

} // namespace
} // namespace big_08ABF0D0
} // namespace gt::game

GT_DECOMP(0x08ABF0D0u, gt::game::big_08ABF0D0::func_08ABF0D0, gt::ReturnKind::Word);
