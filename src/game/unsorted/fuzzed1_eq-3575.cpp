// Main-session batch 3575: structured C from tools.disasm, for formal proof (tools.equiv); no route reaches them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3575_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A direct `jal`: afterwards v0 / v1 / f0 are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Copies 0x2C bytes: two 16-byte blocks, then the three words left, stored in the order given.
void copy_blocks(Runtime &rt, u32 source, u32 target) {
    for (u32 offset = 0u; offset < 0x20u; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, target + offset, first);
        put(rt, target + offset + 4u, second);
        put(rt, target + offset + 8u, third);
        put(rt, target + offset + 0xCu, fourth);
    }
}

// Builds a shared value from sp+0x18..0x24 floats into the four slots of a new object, then assigns it to a0.

// Opens two resources named by templates on the stack, then builds the two objects that use them.

// Finds, under the object's lock, the first live entry whose names match the ones given; returns its id or -1.

} // namespace
} // namespace new_batch_main_3575_f1
} // namespace gt::game

#define NEW3575(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3575_f1::name, gt::ReturnKind::kind)
