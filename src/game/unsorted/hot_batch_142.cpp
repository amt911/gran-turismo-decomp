// Hot batch 142: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_142 {
namespace {

using namespace gt::game::hot;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
inline GuestResult call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                            std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// make_native_method(owner, name..., pair *a2, pair *a3) with the member's base constructor and vtable: a holder h from
// func_08A69B3C(&h) (the name arguments stay in a1-a3), a 0x24-byte object (func_08A5BC20(0x24, 4)) built by
// base(object, &h) and given the vtable, the method pair a2[0] / a2[1] at +0x14 / +0x18 and a3[0] / a3[1] at +0x1C / +0x20
// (the original tests a2[0] against 0x08B867AC and a2[1] against 0, but every path stores the same two words), h
// destroyed (func_08A69D68), the object wrapped (func_08A5D414(&w, &object)) and added to the owner
// (func_08A7C5C8(owner, &w)), w destroyed.
void make_native_method(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base, std::uint32_t vtable) {
    const std::uint32_t owner = ctx.gpr[4];
    const std::uint32_t method = word(rt, ctx.gpr[6]), adjust = word(rt, ctx.gpr[6] + 4u);
    const std::uint32_t data = word(rt, ctx.gpr[7]), data_adjust = word(rt, ctx.gpr[7] + 4u);
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t holder = frame.at(8u), wrapped = frame.at(4u), slot = frame.at(0u);
    call_set(rt, ctx, 0x08A69B3Cu, {holder});
    const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x24u, 4u}).v0;
    call_set(rt, ctx, base, {object, holder});
    put(rt, object, vtable);
    put(rt, object + 0x18u, adjust);
    put(rt, object + 0x14u, method);
    put(rt, object + 0x20u, data_adjust);
    put(rt, object + 0x1Cu, data);
    call_set(rt, ctx, 0x08A69D68u, {holder, method, 0x08B80000u});  // a1 / a2 as the original leaves them (the method,
                                                                      // the `lui` of 0x08B867AC)
    put(rt, slot, object);
    call_set(rt, ctx, 0x08A5D414u, {wrapped, slot});
    call_set(rt, ctx, 0x08A7C5C8u, {owner, wrapped});
    call_set(rt, ctx, 0x08A5B9ECu, {wrapped});
}

// reset_list(a0-a3 as they came) with the member's getter: s = get(...); func_08BE9B60(s, s->+8); then the list at s is
// empty: +0x10 and +0xC = s + 4, +0x14 and +8 = 0. Returns s + 4.
void reset_list(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t get) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t list = call_set(rt, ctx, get, {}).v0;
    call_set(rt, ctx, 0x08BE9B60u, {list, word(rt, list + 8u)});
    put(rt, list + 0x10u, list + 4u);
    put(rt, list + 0x14u, 0u);
    put(rt, list + 0xCu, list + 4u);
    put(rt, list + 8u, 0u);
    ctx.gpr[2] = list + 4u;
}

// reset_member(this) with the member's constants: *this = first; destroy(this + offset); *this = second (left in v0).
void reset_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t destroy,
                  std::uint32_t offset, std::uint32_t second) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self, first);
    {
        GuestFrame frame(ctx, 0x10u);
        call_set(rt, ctx, destroy, {self + offset});
    }
    put(rt, self, second);
    ctx.gpr[2] = second;
}

// tag(this, value) with the member's kind and vtable: byte +4 = kind, +8 = value, the rest of the +4 word cleared,
// *this = vtable (v0); v1 keeps the +4 word (the kind).
void tag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t kind, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4];
    rt.memory().store8(self + 4u, static_cast<std::uint8_t>(kind));
    const std::uint32_t low = word(rt, self + 4u) & 0xFFu;
    put(rt, self + 8u, ctx.gpr[5]);
    put(rt, self + 4u, low);
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = low;
}

} // namespace

void func_08C0C8F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CCFD40u); }
void func_08C27344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD3F18u); }
void func_08C27B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD3DB0u); }
void func_08C2D27C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD44A8u); }
void func_08C2F6A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD47B8u); }
void func_08C38B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD5A40u); }
void func_08C39000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD5968u); }
void func_08C39670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD5848u); }
void func_08C3AC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD5D58u); }
void func_08C3B134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_native_method(rt, ctx, 0x08A80214u, 0x08CD5C80u); }
} // namespace hot_batch_142
} // namespace gt::game

#define HOT142(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_142::name, gt::ReturnKind::kind)
// HOT142(0x08C0C8F4u, func_08C0C8F4, Word);  // no comparable synthetic case yet
// HOT142(0x08C27344u, func_08C27344, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT142(0x08C27B50u, func_08C27B50, Word);  // no comparable synthetic case yet
// HOT142(0x08C2D27Cu, func_08C2D27C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT142(0x08C2F6A4u, func_08C2F6A4, Word);  // no comparable synthetic case yet
// HOT142(0x08C38B2Cu, func_08C38B2C, Word);  // no comparable synthetic case yet
// HOT142(0x08C39000u, func_08C39000, Word);  // no comparable synthetic case yet
// HOT142(0x08C39670u, func_08C39670, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT142(0x08C3AC60u, func_08C3AC60, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT142(0x08C3B134u, func_08C3B134, Word);  // no comparable synthetic case yet
