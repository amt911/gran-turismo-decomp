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

void func_08913BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0891352Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});

        // Four blocks of the array at self + 0x800 .. 0x8FF, walked downwards in 0x40 steps from 0x900.
        const u32 sentinel = self + 0x800u;
        if (sentinel != 0u) {
            u32 block = self + 0x900u;
            while (block != sentinel) {
                block -= 0x40u;
                release_member(rt, ctx, word(rt, block + 0x34u));
                release_member(rt, ctx, word(rt, block + 0x2Cu));
                release_member(rt, ctx, word(rt, block + 0x1Cu));
                release_member(rt, ctx, word(rt, block + 0xCu));
            }
        }

        release_member(rt, ctx, word(rt, self + 0x110u));
        release_member(rt, ctx, word(rt, self + 0x108u));
        release_member(rt, ctx, word(rt, self + 0x100u));
        release_member(rt, ctx, word(rt, self + 0xF8u));
        release_member(rt, ctx, word(rt, self + 0xF0u));

        // Array at self + 0xE4 .. 0xEC: walked downwards in 8-byte steps, the member at slot + 4.
        const u32 array_end = self + 0xE4u;
        if (array_end != 0u) {
            u32 slot = self + 0xECu;
            while (slot != array_end) {
                slot -= 8u;
                release_member(rt, ctx, word(rt, slot + 4u));
            }
        }

        // Array at self + 0xDC .. 0xE4, walked from its end the same way.
        const u32 second_end = self + 0xDCu;
        if (second_end != 0u) {
            u32 slot = array_end;
            while (slot != second_end) {
                slot -= 8u;
                release_member(rt, ctx, word(rt, slot + 4u));
            }
        }

        release_member(rt, ctx, word(rt, self + 0xD8u));

        call(rt, ctx, 0x08AB9194u, {self + 0xB0u});
        call(rt, ctx, 0x08AB9194u, {self + 0x8Cu});
        call(rt, ctx, 0x08AB9194u, {self + 0x68u});
        call(rt, ctx, 0x08AB9194u, {self + 0x44u});

        release_member(rt, ctx, word(rt, self + 0x40u));
        release_member(rt, ctx, word(rt, self + 0x38u));
    }
    tail_call(ctx, 0x08B28DC4u, {self});
}

} // namespace
} // namespace big_08913BEC
} // namespace gt::game

GT_DECOMP(0x08913BECu, gt::game::big_08913BEC::func_08913BEC, gt::ReturnKind::Word);
