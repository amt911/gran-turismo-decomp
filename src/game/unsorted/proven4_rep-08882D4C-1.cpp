// New batch main-3456 (draft, for the formal proof tools.equiv). Structured C from tools.disasm for 18 functions:
// destructor-shaped probes and releases, vtable stores and virtual calls, and the two forwarders. The two functions with
// FPU arithmetic (0x089DA838) and the one whose frame is reused by a tail jump (0x08B17104) are not drafted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3456_p4 {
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

// object->vtable[slot](object): the virtual call of a jalr through the table at +slot, this = object.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    return call(rt, ctx, word(rt, word(rt, object) + slot), {object});
}

// 0x08A3471C, 0x0899DF68, 0x08A84770, 0x089747C0, 0x089E0FEC, 0x08A04FEC: slot = a1, obj = word(slot). obj == 0 gives 0;
// else r = first(this); check(obj, r) == 0 gives 0; else release(this, word(slot)) and 1.
void probe_then_release(Runtime &rt, AllegrexContext &ctx, u32 first, u32 check, u32 release) {
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    ctx.gpr[2] = 0u;
    GuestFrame frame(ctx, 0x10u);
    const u32 obj = word(rt, slot);
    if (obj != 0u) {
        const u32 r = call(rt, ctx, first, {self});
        if (call(rt, ctx, check, {obj, r}) != 0u) {
            call(rt, ctx, release, {self, word(rt, slot)});
            ctx.gpr[2] = 1u;
        }
    }
}

// 0x08A40178 (link 0x108, finish 0x08A780B0) and 0x08985F70 (link 0x30, finish 0x089ECC78): this->vtable = vtable; inner =
// word(this + link); block = inner - 0xC. Unless block is the sentinel 0x08D74FD0: status = 0x08B60804(inner - 4, -1); when
// status <= 0, 0x08B8542C(block, sp). Then finish(this).
void release_inner_block(Runtime &rt, AllegrexContext &ctx, u32 link, u32 vtable, u32 finish) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 inner = word(rt, self + link);
    const u32 block = inner - 0xCu;
    put(rt, self, vtable);
    if (block != 0x08D74FD0u) {
        const s32 status = static_cast<s32>(call(rt, ctx, 0x08B60804u, {inner - 4u, 0xFFFFFFFFu}));
        ctx.gpr[4] = block;
        ctx.gpr[5] = ctx.gpr[29];
        if (status <= 0) call(rt, ctx, 0x08B8542Cu, {block, ctx.gpr[5]});
    }
    call(rt, ctx, finish, {self});
}

// 0x08B28ACC and 0x08B28B44: 0x08B27250(a0..a3); this->vtable = 0x08CD9678; word(this + 0xA4) = 0; tail call 0x08B28AA4 with
// a0..a3 and t0 unchanged.
void forward_after_base(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B27250u, {self, a1, a2, a3});
        put(rt, self, 0x08CD9678u);
        put(rt, self + 0xA4u, 0u);
    }
    ctx.gpr[8] = t0;
    tail_call(ctx, 0x08B28AA4u, {self, a1, a2, a3});
}


// 0x0889836C: this->vtable = 0x08CC20A8; the object at +0x38 gets its vcall(+4), then +0x38 = 0; the object at +0x30 gets
// its vcall(+4), then +0x38 and +0x30 are 0; tail call 0x088F897C(this).

// 0x08AAD580: 0x08AACE40(this, 0); base = this + 0x68; 0x08B28DC4(this + 0x84); 0x08C345A8(base, word(base + 8)); unless this is 0
// or base, 26 times: 0x08A69D68(slot) with slot walking down from base - 4 by 4.

// 0x08911180: a = vcall(this, +0x40); b = vcall(a, +0x3C); index = vcall(b, +0xC); v0 = index < 0x10 (signed) ? word(0x08CDD8A4 +
// 4 * index) : 0x08CA18E4.

// 0x088DF180: index = 0; loop: count = 0x088D9F80(this); if !(index < count) return 0x481907FF; if 0x088DB2C8(this) == 0 then
// index++ and repeat; else e = 0x088DF13C(this, index); return word(e + 0x7C).

// 0x088A2198 (a0 = object, a1 = count, a2 = owner): 0x08B083E4(a0, a1, a2); this->vtable = 0x08CC27D0; +0x3C = owner; +0x38 =
// count; for each i < count: word(word(this + 0x3C) + 0x7C * i + 4) = this. v0 = the last element, or the vtable if count <= 0.

// 0x08882D4C: this->vtable = 0x08CC1460; 0x08882854(word(this + 0xC), word(this + 8)); member = word(this + 0x10); if member != 0:
// word(word(member))(member, word(this + 0xC)), then word(this + 0xC) = 0 and word(this + 0x10) = 0. Then this->vtable = 0x08CBF428.
void func_08882D4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC1460u);
    call(rt, ctx, 0x08882854u, {word(rt, self + 0xCu), word(rt, self + 8u)});
    const u32 member = word(rt, self + 0x10u);
    if (member != 0u) {
        call(rt, ctx, word(rt, word(rt, member)), {member, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    put(rt, self, 0x08CBF428u);
    // The asm reloads v0 with the new vtable (lui/addiu) before the epilogue on both paths.
    ctx.gpr[2] = 0x08CBF428u;
}

// 0x08985F70: the release_inner_block shape with link 0x30, vtable 0x08CCE1A8, finish 0x089ECC78.

// 0x08A40178: the release_inner_block shape with link 0x108, vtable 0x08CD12A0, finish 0x08A780B0.

// 0x088EEFC0: 0x08B344E0(this + 8); p = word(this + 4): if p != 0, 0x08B61FC0(p); owned = word(this); this + 4 = 0; if owned != 0,
// vcall(owned, +4); 0x08B3457C(this + 8); tail call 0x08B28DC4(this + 8).


// 0x089D9F04 (a0 = object, a1 = index, a2 = extra): if byte(this + 0x8C) != 0: index = vcall_slot(0x1C8)(this) - index - 1;
// method = word(vtable + 0x1D4) (read before the test); r = method(this, index); tail call 0x089D7580(r, extra).
}  // namespace
}  // namespace new_batch_main_3456_p4
}  // namespace gt::game

#define NEWMAIN3456(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3456_p4::name, gt::ReturnKind::kind)
NEWMAIN3456(0x08882D4Cu, func_08882D4C, Word);
