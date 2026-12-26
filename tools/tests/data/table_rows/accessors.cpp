// One-line member accessors the compiler emits many times over, one body per shape and a table
// per shape with each instance's constant (its field offset, its target):
//   field_getter   `jr $ra; lw $v0, off($a0)`            return this->field;
//   return_zero    `jr $ra; move $v0, $zero`              return 0;
//   member_forward `j target; lw $a0, off($a0)`           return target(this->member, ...);
//   deref_getter   `lw $v1, 0($a0); jr $ra; lw $v0, off($v1)`  return (*this)->field;
//   field_plus     `lw $v0, off($a0); jr $ra; addiu $v0, $v0, k`  return this->field + k;
//   deref_float    `lw $v0, off($a0); jr $ra; lwc1 $f0, k($v0)`   return this->ptr->float_field;
// Listed: the ones the race path calls (the harness compared them equal); the others stay
// recompiled until a run reaches them.

#include "decomp_registry.hpp"

#include <unordered_map>

namespace gt::core {
namespace {

struct Accessor {
    std::int32_t offset;
    std::uint32_t target;
};

std::unordered_map<std::uint32_t, Accessor> &accessor_table() {
    static std::unordered_map<std::uint32_t, Accessor> table;
    return table;
}

const Accessor &accessor(psprecomp::AllegrexContext &ctx) { return accessor_table().at(ctx.pc); }

} // namespace

struct AccessorRegistrar {
    AccessorRegistrar(std::uint32_t entry, std::int32_t offset, std::uint32_t target) {
        accessor_table()[entry] = {offset, target};
    }
};

// field_getter(this) -> this->field.
void field_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load32(ctx.gpr[4] + static_cast<std::uint32_t>(accessor(ctx).offset));
}

// return_zero() -> 0.
void return_zero(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = 0u; }

// member_forward(this, ...): continue in the target with this->member in place of this.
void member_forward(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Accessor &a = accessor(ctx);
    const std::uint32_t member = rt.memory().load32(ctx.gpr[4] + static_cast<std::uint32_t>(a.offset));
    tail_call(ctx, a.target, {member});
}

// deref_getter(this) -> (*this)->field.
void deref_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t inner = rt.memory().load32(ctx.gpr[4]);
    ctx.gpr[2] = rt.memory().load32(inner + static_cast<std::uint32_t>(accessor(ctx).offset));
}

// field_plus(this) -> this->field + k (the target slot holds k).
void field_plus(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Accessor &a = accessor(ctx);
    ctx.gpr[2] = rt.memory().load32(ctx.gpr[4] + static_cast<std::uint32_t>(a.offset)) + a.target;
}
// deref_float(this) -> this->ptr->float_field (v0 keeps the pointer; the target slot holds the float's offset).
void deref_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Accessor &a = accessor(ctx);
    ctx.gpr[2] = rt.memory().load32(ctx.gpr[4] + static_cast<std::uint32_t>(a.offset));
    ctx.set_fpr_bits(0u, rt.memory().load32(ctx.gpr[2] + a.target));
}
} // namespace gt::core

#define GT_DECOMP_ACCESSOR_(kind, fn, returns, entry, offset, target)                                    \
    static const ::gt::core::AccessorRegistrar GT_DECOMP_CAT(gt_accessor_, __LINE__){(entry), (offset), (target)}; \
    GT_DECOMP(entry, gt::core::fn, returns)
#define GT_DECOMP_FIELD(entry, offset) GT_DECOMP_ACCESSOR_(field, field_getter, gt::ReturnKind::Word, entry, offset, 0u)
#define GT_DECOMP_ZERO(entry) GT_DECOMP(entry, gt::core::return_zero, gt::ReturnKind::Word)
#define GT_DECOMP_FORWARD(entry, offset, target) \
    GT_DECOMP_ACCESSOR_(forward, member_forward, gt::ReturnKind::Word, entry, offset, target)
#define GT_DECOMP_DEREF(entry, offset) GT_DECOMP_ACCESSOR_(deref, deref_getter, gt::ReturnKind::Word, entry, offset, 0u)
#define GT_DECOMP_FIELD_PLUS(entry, offset, k) GT_DECOMP_ACCESSOR_(plus, field_plus, gt::ReturnKind::Word, entry, offset, k)
#define GT_DECOMP_DEREF_FLOAT(entry, offset, k) \
    GT_DECOMP_ACCESSOR_(dflt, deref_float, gt::ReturnKind::Float, entry, offset, k)

GT_DECOMP_FIELD(0x08817A54u, 20);
GT_DECOMP_FIELD(0x088294C8u, 24);

GT_DECOMP_ZERO(0x08866960u);
GT_DECOMP_ZERO(0x088B1330u);

GT_DECOMP_FORWARD(0x0885E314u, 0, 0x088669B4u);
GT_DECOMP_FORWARD(0x0885E41Cu, 0, 0x0885DDD8u);

// 0x0885BBBC: gt::game::race_operator::window_max (src/game/race/race_operator.cpp).
// 0x0885BE8C: gt::game::race_operator::race_parameter.
GT_DECOMP_DEREF(0x0885C2B4u, 4);
GT_DECOMP_DEREF(0x0885EDBCu, 1520);
// Batch 106: reached by the 11-route gate, each shape matched instruction for instruction.
GT_DECOMP_FIELD_PLUS(0x0888EB9Cu, 0, static_cast<std::uint32_t>(8));
GT_DECOMP_FIELD_PLUS(0x088915C8u, 0, static_cast<std::uint32_t>(8));
GT_DECOMP_DEREF_FLOAT(0x088A42A8u, 484, static_cast<std::uint32_t>(1048));

// Batch 138 (2026-10-25): the rest of these families, which no route reaches — verified by synthetic cases
// (tools.decomp_gate synth); rows generated from each member's own words by tools.family_members. A commented row
// had no comparable synthetic case (every one faulted in the original), so nothing verifies it yet.
// GT_DECOMP_FORWARD(0x0885C0D4u, 0x00000004u, 0x08864A74u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x0885F428u, 0x00000000u, 0x0885F3FCu);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08891560u, 0x00000000u, 0x088910E4u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08ACC0ECu, 0x00000000u, 0x08ACBC10u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08ACC6B4u, 0x00000000u, 0x08ACC640u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08B19FECu, 0x00000000u, 0x08B19FB0u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08B1A0B4u, 0x00000000u, 0x08B1A088u);  // no comparable synthetic case yet

// Batch 151: more members of the 0x08817A54 family (tools.family_rows), verified by synthetic cases.

// Batch 151: more members of the 0x0885E314 family (tools.family_rows), verified by synthetic cases.
// GT_DECOMP_FORWARD(0x0885C0D4u, 4, 0x08864A74u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x0885F428u, 0, 0x0885F3FCu);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x0886B2E0u, 4, 0x08B1FDB0u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08891560u, 0, 0x088910E4u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08ACC0ECu, 0, 0x08ACBC10u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08ACC6B4u, 0, 0x08ACC640u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08B19FECu, 0, 0x08B19FB0u);  // no comparable synthetic case yet
// GT_DECOMP_FORWARD(0x08B1A0B4u, 0, 0x08B1A088u);  // no comparable synthetic case yet

// Batch 151: more members of the 0x0885C2B4 family (tools.family_rows), verified by synthetic cases.

// Batch 151: more members of the 0x0888EB9C family (tools.family_rows), verified by synthetic cases.

// Batch 151: more members of the 0x088A42A8 family (tools.family_rows), verified by synthetic cases.
GT_DECOMP_DEREF_FLOAT(0x0885F07Cu, 0, static_cast<std::uint32_t>(16320));
