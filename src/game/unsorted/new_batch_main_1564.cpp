// Main-session batch 1564: small functions (7-16 instructions) from tools.disasm, hand-written structured C.
// Shapes: value getters, vtable forwarders, destructor-shaped wrappers with a tail call, and three float returns.
// Every body keeps the original's register effects: v0 on every exit path, s0 saved and restored where the asm does,
// delay slots before the branch or call they belong to, and every argument register a callee reads.
// DRAFT ONLY: the differential gate has not run.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1564 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

// A guest call whose second result register ($v1, as the callee left it) is needed by the caller.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}

// Restores $s0 exactly where the original writes it back before returning.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 s0;
    explicit SavedS0(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = s0; }
};

// 0x08B84938: f0 = (t2 != 0) ? -NaN 0xFF80FFFF : -inf 0xFF800000 (both bit patterns as the asm builds them).

// 0x08B1A890 (a0 ignored by both callees): 0x08B1A844() until it answers non-zero, 0x08B2E064() after each zero;
// the packet stub 0x08C7A9E8 inside it receives the static object 0x08D689D0 that 0x08B1A844 leaves in a0.

// 0x08AB4B48 (a0, a1): when they differ, 0x08A781D4(a0, a1); v0 = a0.

// 0x08ABBAE0 (a0 = holder): the virtual +0x18 of the object *holder, called with that object; 0 for a null holder or object.

} // namespace
} // namespace new_batch_main_1564
} // namespace gt::game

#define NEW1564(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1564::name, gt::ReturnKind::kind)
