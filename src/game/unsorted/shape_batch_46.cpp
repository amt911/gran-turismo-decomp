// shape_batch_46: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/hot_v2.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_46 {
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

// Destructor of a large object, entered through the adjustor thunk of its base at +0x64: stores each member's base vtable,
// drops the shared holders, gives the owned buffers back to their allocators and runs the member and base destructors.
void func_08B90E50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x30u);
    // A shared holder the object keeps a use of.
    const auto release = [&](u32 holder) {
        if (holder != 0u) hot_v2::release_holder(rt, ctx, holder, false);
    };
    // A {data, owner} pair: the owner's first virtual gives the data back.
    const auto free_owned = [&](u32 slot) {
        const u32 owner = word(rt, slot + 4u);
        if (owner == 0u) return;
        call_indirect(rt, ctx, word(rt, word(rt, owner)), {owner, word(rt, slot)});
        put(rt, slot + 4u, 0u);
        put(rt, slot, 0u);
    };
    // A vector's storage, after its allocator has seen the range.
    const auto delete_block = [&](u32 block) {
        if (block != 0u) call(rt, ctx, 0x08B35254u, {block});
    };

    const u32 first_begin = word(rt, self + 0x4270u);
    const u32 first_end = word(rt, self + 0x4274u);
    put(rt, self, 0x08CBF5E8u);
    put(rt, self + 0x64u, 0x08CBF654u);
    call(rt, ctx, 0x08B90DB0u, {self + 0x4270u, first_begin, first_end});
    call(rt, ctx, 0x08B90DB0u, {self + 0x427Cu, word(rt, self + 0x427Cu), word(rt, self + 0x4280u)});

    const u32 last_holder = word(rt, self + 0x469Cu);
    put(rt, self + 0x4658u, 0x08CC6850u);
    release(last_holder);
    put(rt, self + 0x4658u, 0x08CC6838u);
    const u32 member_4658 = self + 0x4658u;
    call(rt, ctx, 0x08B28DC4u, {member_4658 + 0x18u});
    release(word(rt, member_4658 + 0x10u));
    release(word(rt, member_4658 + 0x8u));

    call(rt, ctx, 0x08B8ECACu, {word(rt, self + 0x45DCu), word(rt, self + 0x45E0u), frame.at(7u)});
    delete_block(word(rt, self + 0x45DCu));
    put(rt, self + 0x45D4u, 0x08CBF368u);
    call(rt, ctx, 0x088F2078u, {self + 0x45C4u});
    put(rt, self + 0x45B4u, 0x08CC3F08u);
    free_owned(self + 0x45BCu);
    put(rt, self + 0x45A4u, 0x08CC3BF8u);
    put(rt, self + 0x45B4u, 0x08CBF518u);
    free_owned(self + 0x45ACu);

    put(rt, self + 0x45A4u, 0x08CBF518u);
    const u32 member_458c = self + 0x458Cu;
    put(rt, member_458c + 0x8u, 0x08CC4250u);
    put(rt, member_458c + 0xCu, 0x08CC4264u);
    const u32 holder_45a0 = word(rt, self + 0x45A0u);
    put(rt, self + 0x458Cu, 0x08CC4200u);
    release(holder_45a0);
    put(rt, self + 0x458Cu, 0x08CBF518u);
    put(rt, member_458c + 0xCu, 0x08CBF560u);
    put(rt, member_458c + 0x8u, 0x08CBF548u);
    free_owned(self + 0x4584u);

    const u32 holder_4578 = word(rt, self + 0x4578u);
    put(rt, self + 0x455Cu, 0x08CC18E0u);
    release(holder_4578);
    const u32 member_455c = self + 0x455Cu;
    call(rt, ctx, 0x08B8E5D8u, {word(rt, member_455c + 0x8u), word(rt, member_455c + 0xCu), frame.at(6u)});
    delete_block(word(rt, member_455c + 0x8u));

    put(rt, self + 0x455Cu, 0x08CBF518u);
    put(rt, self + 0x4558u, 0x08CBF500u);
    const u32 begin_4544 = word(rt, self + 0x4544u);
    put(rt, self + 0x4554u, 0x08CBF4D0u);
    const u32 end_4544 = word(rt, self + 0x4548u);
    put(rt, self + 0x4538u, 0x08CC1950u);
    put(rt, self + 0x4540u, 0x08CC198Cu);
    call(rt, ctx, 0x08B8E594u, {begin_4544, end_4544, frame.at(5u)});
    delete_block(word(rt, self + 0x4544u));

    const u32 begin_4528 = word(rt, self + 0x4528u);
    put(rt, self + 0x4540u, 0x08CBF578u);
    const u32 end_4528 = word(rt, self + 0x452Cu);
    put(rt, self + 0x4538u, 0x08CBF518u);
    put(rt, self + 0x4534u, 0x08CBF4A0u);
    put(rt, self + 0x4524u, 0x08CD70F8u);
    call(rt, ctx, 0x08B8E4D0u, {begin_4528, end_4528, frame.at(4u)});
    delete_block(word(rt, self + 0x4528u));

    put(rt, self + 0x4524u, 0x08CD7118u);
    call(rt, ctx, 0x0890F10Cu, {self + 0x4518u});
    const u32 member_4508 = self + 0x4508u;
    release(word(rt, self + 0x4514u));
    release(word(rt, member_4508 + 0x4u));

    call(rt, ctx, 0x08B8FE44u, {word(rt, self + 0x44FCu), word(rt, self + 0x4500u), frame.at(3u)});
    delete_block(word(rt, self + 0x44FCu));
    const u32 member_44ec = self + 0x44ECu;
    const u32 member_44dc = self + 0x44DCu;
    release(word(rt, self + 0x44F8u));
    release(word(rt, member_44ec + 0x4u));
    release(word(rt, member_44dc + 0xCu));
    release(word(rt, member_44dc + 0x4u));
    const u32 member_44cc = self + 0x44CCu;
    release(word(rt, self + 0x44D8u));
    release(word(rt, member_44cc + 0x4u));
    const u32 member_44bc = self + 0x44BCu;
    release(word(rt, self + 0x44C8u));
    release(word(rt, member_44bc + 0x4u));
    const u32 member_44a0 = self + 0x44A0u;
    const u32 member_44ac = self + 0x44ACu;
    release(word(rt, self + 0x44B8u));
    release(word(rt, member_44ac + 0x4u));

    call(rt, ctx, 0x08B8FE44u, {word(rt, member_44a0), word(rt, member_44a0 + 0x4u), frame.at(2u)});
    delete_block(word(rt, member_44a0));
    const u32 member_4490 = self + 0x4490u;
    release(word(rt, self + 0x449Cu));
    release(word(rt, member_4490 + 0x4u));

    call(rt, ctx, 0x08B8E584u, {word(rt, self + 0x427Cu), word(rt, self + 0x4280u), frame.at(1u)});
    delete_block(word(rt, self + 0x427Cu));
    call(rt, ctx, 0x08B8E584u, {word(rt, self + 0x4270u), word(rt, self + 0x4274u), frame.at(0u)});
    delete_block(word(rt, self + 0x4270u));

    call(rt, ctx, 0x08866398u, {self + 0x401Cu});
    const u32 pairs = self + 0x3FECu;
    if (pairs != 0u) {
        for (u32 slot = self + 0x400Cu; slot != pairs;) {
            slot -= 8u;
            free_owned(slot);
        }
    }
    free_owned(self + 0x3FE4u);
    free_owned(self + 0x3FDCu);
    call(rt, ctx, 0x08893CC0u, {self + 0x3F90u});
    call(rt, ctx, 0x08894028u, {self + 0x3F88u});
    free_owned(self + 0x3F80u);
    call(rt, ctx, 0x08865EE4u, {self + 0x3F58u});
    free_owned(self + 0x600u);
    call(rt, ctx, 0x08918998u, {self + 0x5CCu});

    u32 element = self + 0x340u;
    const u32 elements = self + 0xD8u;
    call(rt, ctx, 0x08B22540u, {element});
    if (elements != 0u) {
        while (element != elements) {
            element -= 0x268u;
            call_indirect(rt, ctx, word(rt, word(rt, element)), {element});
        }
    }
    call(rt, ctx, 0x08B22AF0u, {self + 0xA0u});
    put(rt, self + 0x64u, 0x08CBF428u);
    call(rt, ctx, 0x08ACFFC4u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08B90E48(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08B90E50u, {ctx.gpr[4] - 0x64u});
}

} // namespace shape_batch_46
} // namespace gt::game

#define SHAPE46(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_46::name, gt::ReturnKind::kind)

SHAPE46(0x08B90E50u, func_08B90E50, Void);
SHAPE46(0x08B90E48u, func_08B90E48, Void);
