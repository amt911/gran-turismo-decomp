// shape_batch_48: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_48 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Deleting-style destructor reached through a secondary base (this = a0 - 0x64): releases the reference-counted
// members, hands the owned buffers back and destroys the sub-objects in reverse order of construction.
void func_08B91AF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30);

    // Drops a shared control block: strong count at +4, weak count at +8, virtual hooks at +8 and +0xC.
    const auto release = [&](u32 block) {
        if (block == 0) return;
        const u32 strong = word(rt, block + 4u);
        put(rt, block + 4u, strong - 1u);
        if (strong != 1u) return;
        call(rt, ctx, word(rt, word(rt, block) + 8u), {block});
        const u32 weak = word(rt, block + 8u);
        put(rt, block + 8u, weak - 1u);
        if (weak != 1u) return;
        call(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
    };
    // Returns the {data, deleter} pair at `pair` through the deleter's first virtual and clears it.
    const auto drop = [&](u32 pair) {
        const u32 deleter = word(rt, pair + 4u);
        if (deleter == 0) return;
        call(rt, ctx, word(rt, word(rt, deleter)), {deleter, word(rt, pair)});
        put(rt, pair + 4u, 0);
        put(rt, pair, 0);
    };
    const auto free_if_set = [&](u32 buffer) {
        if (buffer != 0) call(rt, ctx, 0x08B35254u, {buffer});
    };

    const u32 first_a = word(rt, self + 0x4270u);
    const u32 last_a = word(rt, self + 0x4274u);
    put(rt, self, 0x08CBF5E8u);
    put(rt, self + 0x64u, 0x08CBF654u);
    call(rt, ctx, 0x08B90DB0u, {self + 0x4270u, first_a, last_a});
    const u32 first_b = word(rt, self + 0x427Cu);
    const u32 last_b = word(rt, self + 0x4280u);
    call(rt, ctx, 0x08B90DB0u, {self + 0x427Cu, first_b, last_b});

    const u32 block_469c = word(rt, self + 0x469Cu);
    put(rt, self + 0x4658u, 0x08CC6850u);
    release(block_469c);
    put(rt, self + 0x4658u, 0x08CC6838u);
    call(rt, ctx, 0x08B28DC4u, {self + 0x4670u});
    release(word(rt, self + 0x4668u));
    release(word(rt, self + 0x4660u));

    call(rt, ctx, 0x08B8ECACu, {word(rt, self + 0x45DCu), word(rt, self + 0x45E0u), frame.at(7)});
    free_if_set(word(rt, self + 0x45DCu));
    put(rt, self + 0x45D4u, 0x08CBF368u);
    call(rt, ctx, 0x088F2078u, {self + 0x45C4u});

    put(rt, self + 0x45B4u, 0x08CC3F08u);
    drop(self + 0x45BCu);
    put(rt, self + 0x45A4u, 0x08CC3BF8u);
    put(rt, self + 0x45B4u, 0x08CBF518u);
    drop(self + 0x45ACu);

    put(rt, self + 0x45A4u, 0x08CBF518u);
    put(rt, self + 0x4594u, 0x08CC4250u);
    put(rt, self + 0x4598u, 0x08CC4264u);
    const u32 block_45a0 = word(rt, self + 0x45A0u);
    put(rt, self + 0x458Cu, 0x08CC4200u);
    release(block_45a0);
    put(rt, self + 0x458Cu, 0x08CBF518u);
    put(rt, self + 0x4598u, 0x08CBF560u);
    put(rt, self + 0x4594u, 0x08CBF548u);
    drop(self + 0x4584u);

    const u32 block_4578 = word(rt, self + 0x4578u);
    put(rt, self + 0x455Cu, 0x08CC18E0u);
    release(block_4578);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 0x4564u), word(rt, self + 0x4568u), frame.at(6)});
    free_if_set(word(rt, self + 0x4564u));
    put(rt, self + 0x455Cu, 0x08CBF518u);

    put(rt, self + 0x4558u, 0x08CBF500u);
    const u32 first_c = word(rt, self + 0x4544u);
    put(rt, self + 0x4554u, 0x08CBF4D0u);
    const u32 last_c = word(rt, self + 0x4548u);
    put(rt, self + 0x4538u, 0x08CC1950u);
    put(rt, self + 0x4540u, 0x08CC198Cu);
    call(rt, ctx, 0x08B8E594u, {first_c, last_c, frame.at(5)});
    free_if_set(word(rt, self + 0x4544u));

    const u32 first_d = word(rt, self + 0x4528u);
    put(rt, self + 0x4540u, 0x08CBF578u);
    const u32 last_d = word(rt, self + 0x452Cu);
    put(rt, self + 0x4538u, 0x08CBF518u);
    put(rt, self + 0x4534u, 0x08CBF4A0u);
    put(rt, self + 0x4524u, 0x08CD70F8u);
    call(rt, ctx, 0x08B8E4D0u, {first_d, last_d, frame.at(4)});
    free_if_set(word(rt, self + 0x4528u));
    put(rt, self + 0x4524u, 0x08CD7118u);

    call(rt, ctx, 0x0890F10Cu, {self + 0x4518u});
    release(word(rt, self + 0x4514u));
    release(word(rt, self + 0x450Cu));

    call(rt, ctx, 0x08B8FE44u, {word(rt, self + 0x44FCu), word(rt, self + 0x4500u), frame.at(3)});
    free_if_set(word(rt, self + 0x44FCu));
    release(word(rt, self + 0x44F8u));
    release(word(rt, self + 0x44F0u));
    release(word(rt, self + 0x44E8u));
    release(word(rt, self + 0x44E0u));
    release(word(rt, self + 0x44D8u));
    release(word(rt, self + 0x44D0u));
    release(word(rt, self + 0x44C8u));
    release(word(rt, self + 0x44C0u));
    release(word(rt, self + 0x44B8u));
    release(word(rt, self + 0x44B0u));

    call(rt, ctx, 0x08B8FE44u, {word(rt, self + 0x44A0u), word(rt, self + 0x44A4u), frame.at(2)});
    free_if_set(word(rt, self + 0x44A0u));
    release(word(rt, self + 0x449Cu));
    release(word(rt, self + 0x4494u));

    call(rt, ctx, 0x08B8E584u, {word(rt, self + 0x427Cu), word(rt, self + 0x4280u), frame.at(1)});
    free_if_set(word(rt, self + 0x427Cu));
    call(rt, ctx, 0x08B8E584u, {word(rt, self + 0x4270u), word(rt, self + 0x4274u), frame.at(0)});
    free_if_set(word(rt, self + 0x4270u));

    call(rt, ctx, 0x08866398u, {self + 0x401Cu});
    const u32 entries = self + 0x3FECu;
    if (entries != 0) {
        for (u32 entry = self + 0x400Cu; entry != entries;) {
            entry -= 8u;
            const u32 deleter = word(rt, entry + 4u);
            if (deleter == 0) continue;
            call(rt, ctx, word(rt, word(rt, deleter)), {deleter, word(rt, entry)});
            put(rt, entry + 4u, 0);
            put(rt, entry, 0);
        }
    }
    drop(self + 0x3FE4u);
    drop(self + 0x3FDCu);

    call(rt, ctx, 0x08893CC0u, {self + 0x3F90u});
    call(rt, ctx, 0x08894028u, {self + 0x3F88u});
    drop(self + 0x3F80u);
    call(rt, ctx, 0x08865EE4u, {self + 0x3F58u});
    drop(self + 0x600u);
    call(rt, ctx, 0x08918998u, {self + 0x5CCu});

    call(rt, ctx, 0x08B22540u, {self + 0x340u});
    const u32 array = self + 0xD8u;
    if (array != 0) {
        for (u32 element = self + 0x340u; element != array;) {
            element -= 0x268u;
            call(rt, ctx, word(rt, word(rt, element)), {element});
        }
    }
    call(rt, ctx, 0x08B22AF0u, {self + 0xA0u});
    put(rt, self + 0x64u, 0x08CBF428u);
    call(rt, ctx, 0x08ACFFC4u, {self});
    call(rt, ctx, 0x08B64654u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08B91AE8(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08B91AF0u, {ctx.gpr[4] - 0x64u});
}

} // namespace shape_batch_48
} // namespace gt::game

#define SHAPE48(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_48::name, gt::ReturnKind::kind)

SHAPE48(0x08B91AF0u, func_08B91AF0, Void);
SHAPE48(0x08B91AE8u, func_08B91AE8, Void);
