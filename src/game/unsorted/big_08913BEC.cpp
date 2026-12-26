// 0x08913BEC: release sweep of the reference-counted members of an object, then a tail call (see the comment below). Written against the asm (tools.disasm).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08913BEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The ll/sc decrement of the count at object + count_offset; returns the old count (the asm's a0 after the loop).
u32 release_count(Runtime &rt, u32 object, u32 count_offset) {
    const u32 counter = object + count_offset;
    const u32 old = word(rt, counter);
    put(rt, counter, old - 1u);
    return old;
}

// lw v1,0(obj); lw v0,slot(v1); jalr v0 with a0 = obj.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 target = word(rt, word(rt, object) + slot);
    call(rt, ctx, target, {object});
}

// One member pointer: null does nothing. When the +4 count was 1, slot 8 runs, then the +8 count's last release runs slot 0xC.
void release_member(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) {
        return;
    }
    if (release_count(rt, object, 4u) != 1u) {
        return;
    }
    call_slot(rt, ctx, object, 8u);
    if (release_count(rt, object, 8u) == 1u) {
        call_slot(rt, ctx, object, 0xCu);
    }
}

} // namespace
} // namespace big_08913BEC
} // namespace gt::game

