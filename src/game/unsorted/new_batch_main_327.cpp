// New batch, main session 327. One function, 0x08864B60 (3696 bytes), written by hand as structured C from
// `tools.disasm`. Draft batch: not verified by the differential gate yet.
//
// a0 is an object whose state lives at +0x44CC: a 16-byte element (two smart pointers, {+0, +4} and {+8,
// +0xC}) and, at +0x44DC, the sub-object 0x08B907C4 constructs (four smart pointers at +0, +8, +0x10,
// +0x18 and a std::vector of 16-byte elements at +0x20). a1 is a count, a2 and a3 the two words the first
// element is built from (0x08963418). 0x088659D0 calls this with the object at +0x44CC and the count.
//
// The refcount code is the engine's shared_ptr: a libstdc++ control block, use count at +4, weak count at
// +8, vtable slots 2 (dispose) and 3 (destroy); src/core/refcount.cpp documents the same shape for the
// objects that carry their own counts. Every wait reads the 64-bit value 0x089626C8 answers for the state
// object: when both halves pass their thresholds the element and the vector are built, otherwise the same
// four members at +0x44DC are cleared and the pair at +0x44CC is copied down.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_327 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call whose callee answers a 64-bit value in v0/v1 (0x089626C8 does).
struct Pair {
    u32 low;
    u32 high;
};
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}

// `lw v1, 0(control); lw v0, slot(v1); jalr v0` with a0 = control: the control block's virtual at `slot`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 control, u32 slot) {
    const u32 table = word(rt, control);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, {control}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The use count at +4 goes up (the ll/sc loop of the original; v0 ends as its success flag).
void retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// The use count at +4 goes down: the last strong reference disposes of the contents (slot 2) and drops the
// weak reference at +8, whose last one destroys the block (slot 3). A null block is left alone, and so is
// v0 (the original's `beqz` path leaves it as it was).
u32 release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return ctx.gpr[2];
    const u32 strong = word(rt, control + 4u);
    put(rt, control + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    if (strong == 1u) {
        (void)call_virtual(rt, ctx, control, 0x08u);
        const u32 weak = word(rt, control + 8u);
        put(rt, control + 8u, weak - 1u);
        ctx.gpr[2] = 1u;
        if (weak == 1u) (void)call_virtual(rt, ctx, control, 0x0Cu);
    }
    return ctx.gpr[2];
}

// `destination` is a smart pointer {pointer, control}: the new pointer word is stored first, then the new
// control block is retained, the previous one released and the word stored. The same control block keeps
// its counts untouched (the compiler's early-out).
void assign(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 pointer, u32 control) {
    const u32 previous = word(rt, destination + 4u);
    put(rt, destination, pointer);
    if (control == previous) return;
    retain(rt, ctx, control);
    release(rt, ctx, previous);
    put(rt, destination + 4u, control);
}

// One 16-byte vector element: two smart pointers, {+0, +4} and {+8, +0xC}. `construct` at the vector's
// _M_finish copies both and retains each control block (0x08865150..0x088651A8).
void construct_element(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    put(rt, destination, word(rt, source));
    const u32 second = word(rt, source + 4u);
    put(rt, destination + 4u, second);
    retain(rt, ctx, second);
    put(rt, destination + 8u, word(rt, source + 8u));
    const u32 fourth = word(rt, source + 0xCu);
    put(rt, destination + 0xCu, fourth);
    retain(rt, ctx, fourth);
}

// 0x089626C8(state): the 64-bit value the waits compare (v0 = low, v1 = high).
Pair wait_value(Runtime &rt, AllegrexContext &ctx, u32 state) {
    return call_pair(rt, ctx, 0x089626C8u, {state});
}

} // namespace
} // namespace new_batch_main_327
} // namespace gt::game

#define NEW_MAIN327(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_327::name, gt::ReturnKind::kind)
