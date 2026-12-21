// Big function 0x08889628: copy-assigns a container of intrusive reference-counted pointers (this = a0, source = a1).
// 0x08889244 prepares this from the source; the source's +0x10 count picks the sub-container at this+0x40, whose
// 0x44-byte block is 12*count+0x10 past this. Its pointer range is appended or assigned a range (0x08BA9DB8 /
// 0x08BA9710), the appended temporary is released, and then every element is copied: 0x088884C4 answers each
// {value, fresh} pair, fresh is counted twice on the assignment path (as the original does), the old pointer in the
// element's +4 is released with the new one stored in its slot right after the old +4 count dropped (the original's
// store sits in the delay slot of the branch around the destructor call), and the temporary is released again.
// v0 is what the last executed call or refcount store left, as in the original; $a1 is what the last call left (the
// release virtuals are handed that stale register, not the value).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08889628 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 and a1 hold the callee's, as after the original's `jal` / `jalr`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The ll/sc decrement of a count: the value before it (a real `sc` leaves 1 in v0 on success).
u32 refcount_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;
    return old;
}
void refcount_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[2] = 1u;
}
// A `lw v0, slot(vtable); jalr v0` call on a reference-counted object (a0 = the object, a1 = the stale register).
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    call(rt, ctx, target, {object, ctx.gpr[5]});
}
// One intrusive reference dropped: -1 at +4; on the last one the destructor at vtable slot 8 runs, then -1 at +8;
// on that last one the deallocator at vtable slot 0xC runs.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, ctx, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u);
    if (refcount_decrement(rt, ctx, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu);
}

} // namespace

void func_08889628(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08889244u, {self, source, ctx.gpr[6]});
    const u32 count = word(rt, source + 0x10u);
    ctx.gpr[5] = count;
    if (count == 0u) return;
    const u32 sub = self + 0x40u;
    call(rt, ctx, 0x08B1BEECu, {sub, count});
    const u32 elements = word(rt, sub + 4u);
    ctx.gpr[5] = elements;
    const u32 block = self + 12u * elements + 0x10u;
    call(rt, ctx, 0x08B1C324u, {sub, elements});
    const u32 total = call(rt, ctx, 0x088884D4u, {self});
    const u32 list = block + 0xCu;
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    const u32 begin = word(rt, block + 0xCu);
    const u32 available = static_cast<u32>(static_cast<s32>(word(rt, list + 4u) - begin) >> 3);
    if (total < available) {
        call(rt, ctx, 0x08BA9710u, {list, begin + (total << 3), word(rt, block + 0x10u)});
    } else {
        call(rt, ctx, 0x08BA9DB8u, {list, word(rt, block + 0x10u), total - available, frame.at(0u)});
    }
    release_object(rt, ctx, word(rt, frame.at(4u)));
    if (static_cast<s32>(total) <= 0) return;
    for (u32 index = 0u; index != total; ++index) {
        ctx.gpr[5] = index;
        const u32 entry = call(rt, ctx, 0x088884C4u, {self, index});
        const u32 fresh = word(rt, entry + 4u);
        ctx.gpr[5] = word(rt, entry + 0u);  // the value, in $a1 until the next call
        const u32 value = ctx.gpr[5];
        if (fresh != 0u) refcount_increment(rt, ctx, fresh + 4u);
        const u32 element = word(rt, list) + (index << 3);
        const u32 previous = word(rt, element + 4u);
        put(rt, element, value);
        ctx.gpr[2] = element;
        if (fresh != previous) {
            if (fresh != 0u) refcount_increment(rt, ctx, fresh + 4u);
            if (previous != 0u) {
                if (refcount_decrement(rt, ctx, previous + 4u) == 1u) {
                    virtual_call(rt, ctx, previous, 8u);
                    if (refcount_decrement(rt, ctx, previous + 8u) == 1u) virtual_call(rt, ctx, previous, 0xCu);
                }
            }
            put(rt, element + 4u, fresh);
        }
        release_object(rt, ctx, fresh);
    }
}

} // namespace big_08889628
} // namespace gt::game

GT_DECOMP(0x08889628u, gt::game::big_08889628::func_08889628, gt::ReturnKind::Word);
