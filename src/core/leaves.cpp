// One-instruction leaf functions (`jr $ra` + one instruction in its delay slot), one body per shape
// and a table with each instance's constant:
//   return_constant      `addiu $v0, $zero, K`     return K;
//   member_address       `addiu $v0, $a0, K`       return &this->member;
//   set_field            `sw $a1, K($a0)`          this->field = value;
//   byte_getter          `lbu $v0, K($a0)`         return this->byte_field;
//   float_getter         `lwc1 $f0, K($a0)`        return this->float_field;
//   clear_field          `sw $zero, K($a0)`        this->field = 0;
//   clear_byte           `sb $zero, K($a0)`        this->byte_field = 0;
//   set_byte             `sb $a1, K($a0)`          this->byte_field = value;
//   return_pair          `move $v0, $a0; move $v1, $a1` (a 16-byte frame, unused)  return {a0, a1};
//   return_argument      `move $v0, $a0` / `$a1`   return the first / second argument;
// Listed: the ones the routes call (the harness compared them equal); the others stay recompiled
// until a run reaches them.

#include "decomp_registry.hpp"

#include <bit>
#include <unordered_map>

namespace gt::core {
namespace {

std::unordered_map<std::uint32_t, std::int32_t> &leaf_table() {
    static std::unordered_map<std::uint32_t, std::int32_t> table;
    return table;
}

std::uint32_t leaf_constant(psprecomp::AllegrexContext &ctx) {
    return static_cast<std::uint32_t>(leaf_table().at(ctx.pc));
}

} // namespace

struct LeafRegistrar {
    LeafRegistrar(std::uint32_t entry, std::int32_t constant) { leaf_table()[entry] = constant; }
};

void return_constant(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = leaf_constant(ctx); }

void member_address(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = ctx.gpr[4] + leaf_constant(ctx); }

void set_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store32(ctx.gpr[4] + leaf_constant(ctx), ctx.gpr[5]);
}

void byte_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + leaf_constant(ctx));
}

void float_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[0] = std::bit_cast<float>(rt.memory().load32(ctx.gpr[4] + leaf_constant(ctx)));
}

void clear_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store32(ctx.gpr[4] + leaf_constant(ctx), 0u);
}

void clear_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store8(ctx.gpr[4] + leaf_constant(ctx), 0u);
}

// set_byte(this, value): this->byte_field = value's low byte.
void set_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store8(ctx.gpr[4] + leaf_constant(ctx), static_cast<std::uint8_t>(ctx.gpr[5]));
}
// return_pair(a, b) -> the 64-bit pair (a, b) in v0 / v1.
void return_pair(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4];
    ctx.gpr[3] = ctx.gpr[5];
}
void return_first_argument(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = ctx.gpr[4]; }

void return_second_argument(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = ctx.gpr[5]; }

} // namespace gt::core

#define GT_DECOMP_LEAF_(fn, returns, entry, constant)                                                    \
    static const ::gt::core::LeafRegistrar GT_DECOMP_CAT(gt_leaf_, __LINE__){(entry), (constant)};       \
    GT_DECOMP(entry, gt::core::fn, returns)
#define GT_DECOMP_CONST(entry, k) GT_DECOMP_LEAF_(return_constant, gt::ReturnKind::Word, entry, k)
#define GT_DECOMP_MEMBER_ADDRESS(entry, k) GT_DECOMP_LEAF_(member_address, gt::ReturnKind::Word, entry, k)
#define GT_DECOMP_SET_FIELD(entry, k) GT_DECOMP_LEAF_(set_field, gt::ReturnKind::Void, entry, k)
#define GT_DECOMP_BYTE_GETTER(entry, k) GT_DECOMP_LEAF_(byte_getter, gt::ReturnKind::Word, entry, k)
#define GT_DECOMP_FLOAT_GETTER(entry, k) GT_DECOMP_LEAF_(float_getter, gt::ReturnKind::Float, entry, k)
#define GT_DECOMP_CLEAR_FIELD(entry, k) GT_DECOMP_LEAF_(clear_field, gt::ReturnKind::Void, entry, k)
#define GT_DECOMP_CLEAR_BYTE(entry, k) GT_DECOMP_LEAF_(clear_byte, gt::ReturnKind::Void, entry, k)
#define GT_DECOMP_SET_BYTE(entry, k) GT_DECOMP_LEAF_(set_byte, gt::ReturnKind::Void, entry, k)
#define GT_DECOMP_RETURN_FIRST_ARG(entry) GT_DECOMP(entry, gt::core::return_first_argument, gt::ReturnKind::Word)
#define GT_DECOMP_RETURN_SECOND_ARG(entry) GT_DECOMP(entry, gt::core::return_second_argument, gt::ReturnKind::Word)
#define GT_DECOMP_RETURN_PAIR(entry) GT_DECOMP(entry, gt::core::return_pair, gt::ReturnKind::DoubleWord)








// Batch 143 (2026-10-26): the rest of this family, which no route reaches — verified by synthetic cases.

// Batch 106: reached by the 11-route gate, each shape matched instruction for instruction.
// Batch 107: reached by the 11-route gate.
// Batch 137: same five instructions as 0x08C45F58.

// Batch 139 (2026-10-25): the rest of these families, which no route reaches — verified by synthetic cases
// (tools.decomp_gate synth); rows from tools.family_rows (each argument mapped from the template's own row). A commented row had no
// comparable synthetic case (every one faulted in the original), so nothing verifies it yet.

// Batch 151: more members of the 0x08967530 family (tools.family_rows), verified by synthetic cases.

// Batch 151: more members of the 0x088CEF48 family (tools.family_rows), verified by synthetic cases.

// Batch 151: more members of the 0x08946698 family (tools.family_rows), verified by synthetic cases.

// Batch 158: more members of the return_constant family (tools.family_rows), verified by synthetic cases.

// Batch 158: more members of the member_address family (tools.family_rows), verified by synthetic cases.

// Batch 164: more members of the 0x088A3F90 family (tools.family_rows), verified by synthetic cases.

// Batch 164: more members of the 0x088CEF50 family (tools.family_rows), verified by synthetic cases.

// Batch 164: more members of the 0x08BAE264 family (tools.family_rows), verified by synthetic cases.
