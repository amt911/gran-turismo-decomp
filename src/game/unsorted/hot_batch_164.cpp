// Hot batch 164: small shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every
// member of their family (rows from tools.family_rows), verified by synthetic cases; written by hand from
// `tools.disasm`; role words describe access shapes, none is a game name. Each family's own template is a named
// function elsewhere, so a pending member is the template here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_164 {
namespace {

using namespace gt::game::hot;

// two_constants_tail(this, ...) with the member's target and constants: target(this, first, second) (tail call).
void two_constants_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t first,
                        std::uint32_t second) {
    tail_call(ctx, target, {ctx.gpr[4], first, second});
}

// deref_virtual_tail(this, ...) with the member's slot: o = *this; o's virtual at that slot (o, ...) as a tail call
// (v0 = o's vtable, t9 = the target).
void deref_virtual_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[25] = word(rt, ctx.gpr[2] + slot);
    tail_call(ctx, ctx.gpr[25], {object});
}

// global_first_tail(x, ...) with the member's global and target: target(global, x) (tail call).
void global_first_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t global, std::uint32_t target) {
    tail_call(ctx, target, {global, ctx.gpr[4]});
}

// table_entry(this, i) with the member's offsets: the word i of the array at this->[table] + base (a1 = its address
// less base).
void table_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t table, std::uint32_t base) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + table);
    ctx.gpr[5] = (ctx.gpr[5] << 2) + ctx.gpr[2];
    ctx.gpr[2] = word(rt, ctx.gpr[5] + base);
}

// deref_store_two(this, a, b) with the member's offsets: (*this)->[first] = a, (*this)->[second] = b (v0 / v1 = *this).
void deref_store_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    ctx.gpr[2] = word(rt, ctx.gpr[4]);
    put(rt, ctx.gpr[2] + first, ctx.gpr[5]);
    ctx.gpr[3] = word(rt, ctx.gpr[4]);
    put(rt, ctx.gpr[3] + second, ctx.gpr[6]);
}

// store_two_late(this, _, a, b) with the member's offsets: this->[first] = a, this->[second] = b.
void store_two_late(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    put(rt, ctx.gpr[4] + first, ctx.gpr[6]);
    put(rt, ctx.gpr[4] + second, ctx.gpr[7]);
}

// byte_arg_tail(this, x, ...) with the member's target: target(this, x & 0xFF, ...) (tail call).
void byte_arg_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    tail_call(ctx, target, {ctx.gpr[4], ctx.gpr[5] & 0xFFu});
}

// adjust_tail(this, ...) with the member's adjustment and target: target(this + adjustment, ...) (tail call).
void adjust_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t adjustment, std::uint32_t target) {
    tail_call(ctx, target, {ctx.gpr[4] + adjustment});
}

// relative_tail(this, x, y, z, w) with the member's target: target(this, x - *this, y - x, z, w - z) (tail call; v0 =
// *this).
void relative_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    ctx.gpr[2] = word(rt, ctx.gpr[4]);
    ctx.gpr[6] = ctx.gpr[6] - ctx.gpr[5];
    ctx.gpr[8] = ctx.gpr[8] - ctx.gpr[7];
    ctx.gpr[5] = ctx.gpr[5] - ctx.gpr[2];
    tail_call(ctx, target, {});
}

} // namespace

void func_08C76228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { relative_tail(rt, ctx, 0x08C75FF8u); }

void func_0886006C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { deref_virtual_tail(rt, ctx, 0x20u); }
void func_088E46DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { deref_virtual_tail(rt, ctx, 0x80u); }
void func_088E4704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { deref_virtual_tail(rt, ctx, 0x88u); }
void func_08C78738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { adjust_tail(rt, ctx, 0xFFFFFFF8u, 0x08C78744u); }
void func_08C7A724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { adjust_tail(rt, ctx, 0xFFFFFFF8u, 0x08C7A730u); }
void func_08C76214(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { relative_tail(rt, ctx, 0x08C75FF8u); }
void func_08C7623C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { relative_tail(rt, ctx, 0x08C75FF8u); }
void func_08C76250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { relative_tail(rt, ctx, 0x08C75FF8u); }

} // namespace hot_batch_164
} // namespace gt::game

#define HOT164(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_164::name, gt::ReturnKind::kind)
// HOT164(0x08C76228u, func_08C76228, Word);  // no comparable synthetic case yet
// HOT164(0x0886006Cu, func_0886006C, Word);  // no comparable synthetic case yet
// HOT164(0x088E46DCu, func_088E46DC, Word);  // no comparable synthetic case yet
// HOT164(0x088E4704u, func_088E4704, Word);  // no comparable synthetic case yet
// HOT164(0x08C78738u, func_08C78738, Word);  // no comparable synthetic case yet
// HOT164(0x08C7A724u, func_08C7A724, Word);  // no comparable synthetic case yet
// HOT164(0x08C76214u, func_08C76214, Word);  // no comparable synthetic case yet
// HOT164(0x08C7623Cu, func_08C7623C, Word);  // no comparable synthetic case yet
// HOT164(0x08C76250u, func_08C76250, Word);  // no comparable synthetic case yet
