// New batch (main session 2056): drafts from tools.disasm, structured C. Not gate-verified yet.
// Every function keeps the input shapes listed in gt-ops/shapes/shapes_main2056.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2056 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }

// A shared_ptr-style release: the strong count at +4 goes down by one and, when it was the last, the object's virtual at
// +8 runs; then the weak count at +8 goes down and its virtual at +0xC runs when that was the last.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 strong = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, strong);
    if (strong != 0u) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    const u32 weak = word(rt, object + 8u) - 1u;
    put(rt, object + 8u, weak);
    if (weak != 0u) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// 0x089614D8: under the embedded lock at +0x18, take the pending pointer at +0xC into +4, publish the pointer at +0x10
// over the one at +8 (a reference for the new, a release for the old), clear the flag byte at +0x14 and run the virtual
// at +8 of the object's table; when that answers 0 the pending pointers are dropped, and the lock is released (tail call).

} // namespace
} // namespace new_batch_main_2056
} // namespace gt::game

#define NEW2056(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2056::name, gt::ReturnKind::kind)
