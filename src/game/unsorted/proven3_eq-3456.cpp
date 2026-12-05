// New batch main-3456 (draft, for the formal proof tools.equiv). Structured C from tools.disasm for 18 functions:
// destructor-shaped probes and releases, vtable stores and virtual calls, and the two forwarders. The two functions with
// FPU arithmetic (0x089DA838) and the one whose frame is reused by a tail jump (0x08B17104) are not drafted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3456_p3 {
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

void func_08A3471C(Runtime &rt, AllegrexContext &ctx) { probe_then_release(rt, ctx, 0x08A340C4u, 0x08A76F20u, 0x08A5BAD8u); }
void func_0899DF68(Runtime &rt, AllegrexContext &ctx) { probe_then_release(rt, ctx, 0x0899D00Cu, 0x08A76F20u, 0x08A5BAD8u); }
void func_08A84770(Runtime &rt, AllegrexContext &ctx) { probe_then_release(rt, ctx, 0x08A844D0u, 0x08A76F20u, 0x08A5BAD8u); }
void func_089747C0(Runtime &rt, AllegrexContext &ctx) { probe_then_release(rt, ctx, 0x089742B0u, 0x08A76F20u, 0x08A5BAD8u); }
void func_089E0FEC(Runtime &rt, AllegrexContext &ctx) { probe_then_release(rt, ctx, 0x089DF9F0u, 0x08A76F20u, 0x08A5BAD8u); }
void func_08A04FEC(Runtime &rt, AllegrexContext &ctx) { probe_then_release(rt, ctx, 0x08A04BDCu, 0x08A76F20u, 0x08A5BAD8u); }

// 0x0889836C: this->vtable = 0x08CC20A8; the object at +0x38 gets its vcall(+4), then +0x38 = 0; the object at +0x30 gets
// its vcall(+4), then +0x38 and +0x30 are 0; tail call 0x088F897C(this).
void func_0889836C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x38u);
        put(rt, self, 0x08CC20A8u);
        if (first != 0u) vcall(rt, ctx, first, 4u);
        const u32 second = word(rt, self + 0x30u);
        put(rt, self + 0x38u, 0u);
        if (second != 0u) vcall(rt, ctx, second, 4u);
        put(rt, self + 0x30u, 0u);
    }
    ctx.gpr[4] = self;
    tail_call(ctx, 0x088F897Cu, {self});
}

// 0x08AAD580: 0x08AACE40(this, 0); base = this + 0x68; 0x08B28DC4(this + 0x84); 0x08C345A8(base, word(base + 8)); unless this is 0
// or base, 26 times: 0x08A69D68(slot) with slot walking down from base - 4 by 4.

// 0x08911180: a = vcall(this, +0x40); b = vcall(a, +0x3C); index = vcall(b, +0xC); v0 = index < 0x10 (signed) ? word(0x08CDD8A4 +
// 4 * index) : 0x08CA18E4.
void func_08911180(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 a = vcall(rt, ctx, ctx.gpr[4], 0x40u);
    const u32 b = vcall(rt, ctx, a, 0x3Cu);
    const u32 index = vcall(rt, ctx, b, 0x0Cu);
    u32 result = 0x08CA18E4u;
    if (static_cast<s32>(index) < 0x10) result = word(rt, 0x08CDD8A4u + index * 4u);
    ctx.gpr[2] = result;
}

// 0x088DF180: index = 0; loop: count = 0x088D9F80(this); if !(index < count) return 0x481907FF; if 0x088DB2C8(this) == 0 then
// index++ and repeat; else e = 0x088DF13C(this, index); return word(e + 0x7C).

// 0x088A2198 (a0 = object, a1 = count, a2 = owner): 0x08B083E4(a0, a1, a2); this->vtable = 0x08CC27D0; +0x3C = owner; +0x38 =
// count; for each i < count: word(word(this + 0x3C) + 0x7C * i + 4) = this. v0 = the last element, or the vtable if count <= 0.
void func_088A2198(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 owner = ctx.gpr[6];
    u32 last = 0x08CC27D0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B083E4u, {self, count, owner});
        put(rt, self, 0x08CC27D0u);
        put(rt, self + 0x3Cu, owner);
        put(rt, self + 0x38u, count);
        if (static_cast<s32>(count) > 0) {
            for (u32 i = 0u; i != count; ++i) {
                const u32 element = word(rt, self + 0x3Cu) + i * 0x7Cu;
                put(rt, element + 4u, self);
                last = element;
            }
        }
    }
    ctx.gpr[2] = last;
}

// 0x08882D4C: this->vtable = 0x08CC1460; 0x08882854(word(this + 0xC), word(this + 8)); member = word(this + 0x10); if member != 0:
// word(word(member))(member, word(this + 0xC)), then word(this + 0xC) = 0 and word(this + 0x10) = 0. Then this->vtable = 0x08CBF428.

// 0x08985F70: the release_inner_block shape with link 0x30, vtable 0x08CCE1A8, finish 0x089ECC78.
void func_08985F70(Runtime &rt, AllegrexContext &ctx) { release_inner_block(rt, ctx, 0x30u, 0x08CCE1A8u, 0x089ECC78u); }

// 0x08A40178: the release_inner_block shape with link 0x108, vtable 0x08CD12A0, finish 0x08A780B0.
void func_08A40178(Runtime &rt, AllegrexContext &ctx) { release_inner_block(rt, ctx, 0x108u, 0x08CD12A0u, 0x08A780B0u); }

// 0x088EEFC0: 0x08B344E0(this + 8); p = word(this + 4): if p != 0, 0x08B61FC0(p); owned = word(this); this + 4 = 0; if owned != 0,
// vcall(owned, +4); 0x08B3457C(this + 8); tail call 0x08B28DC4(this + 8).
void func_088EEFC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = self + 8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {member});
        const u32 part = word(rt, self + 4u);
        if (part != 0u) call(rt, ctx, 0x08B61FC0u, {part});
        const u32 owned = word(rt, self);
        put(rt, self + 4u, 0u);
        if (owned != 0u) vcall(rt, ctx, owned, 4u);
        call(rt, ctx, 0x08B3457Cu, {member});
    }
    ctx.gpr[4] = member;
    tail_call(ctx, 0x08B28DC4u, {member});
}

void func_08B28ACC(Runtime &rt, AllegrexContext &ctx) { forward_after_base(rt, ctx); }
void func_08B28B44(Runtime &rt, AllegrexContext &ctx) { forward_after_base(rt, ctx); }

// 0x089D9F04 (a0 = object, a1 = index, a2 = extra): if byte(this + 0x8C) != 0: index = vcall_slot(0x1C8)(this) - index - 1;
// method = word(vtable + 0x1D4) (read before the test); r = method(this, index); tail call 0x089D7580(r, extra).
void func_089D9F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 index = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    u32 result;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 table = word(rt, self);
        const u32 method = word(rt, table + 0x1D4u);
        if (rt.memory().load8(self + 0x8Cu) != 0u) {
            const u32 count = call(rt, ctx, word(rt, table + 0x1C8u), {self});
            index = count - index - 1u;
        }
        result = call(rt, ctx, method, {self, index});
    }
    tail_call(ctx, 0x089D7580u, {result, extra});
}
}  // namespace
}  // namespace new_batch_main_3456_p3
}  // namespace gt::game

#define NEWMAIN3456(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3456_p3::name, gt::ReturnKind::kind)
NEWMAIN3456(0x08A3471Cu, func_08A3471C, Word);
NEWMAIN3456(0x0899DF68u, func_0899DF68, Word);
NEWMAIN3456(0x08A84770u, func_08A84770, Word);
NEWMAIN3456(0x089747C0u, func_089747C0, Word);
NEWMAIN3456(0x089E0FECu, func_089E0FEC, Word);
NEWMAIN3456(0x08A04FECu, func_08A04FEC, Word);
NEWMAIN3456(0x0889836Cu, func_0889836C, Word);
NEWMAIN3456(0x08911180u, func_08911180, Word);
NEWMAIN3456(0x088A2198u, func_088A2198, Word);
NEWMAIN3456(0x08985F70u, func_08985F70, Word);
NEWMAIN3456(0x08A40178u, func_08A40178, Word);
NEWMAIN3456(0x088EEFC0u, func_088EEFC0, Word);
NEWMAIN3456(0x08B28ACCu, func_08B28ACC, Word);
NEWMAIN3456(0x08B28B44u, func_08B28B44, Word);
NEWMAIN3456(0x089D9F04u, func_089D9F04, Word);
