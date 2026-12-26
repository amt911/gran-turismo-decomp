// Two-step leaf functions (`lw` a pointer member, `jr $ra`, one access through it), one body per
// shape and a table with each instance's two offsets (`outer` in this, `inner` in the pointee):
//   ptr_member_address       return (char *)this->ptr + inner;
//   ptr_field_getter         return this->ptr->field;              (word)
//   ptr_byte_getter          return this->ptr->byte_field;         (unsigned)
//   ptr_signed_byte_getter   return this->ptr->signed_byte_field;
//   ptr_float_getter         return this->ptr->float_field;
//   ptr_set_field            this->ptr->field = value;             (word)
//   ptr_set_byte             this->ptr->byte_field = value;
//   ptr_set_float            this->ptr->float_field = value;       (value in $f12)
//   set_two_fields           this->a = second; this->b = first;    (`sw $a2, outer; sw $a1, inner`)
// Listed: the ones the routes call (the harness compared them equal); the others stay recompiled
// until a run reaches them.

#include "decomp_registry.hpp"

#include <bit>
#include <unordered_map>
#include <utility>

namespace gt::core {
namespace {

std::unordered_map<std::uint32_t, std::pair<std::int32_t, std::int32_t>> &chained_table() {
    static std::unordered_map<std::uint32_t, std::pair<std::int32_t, std::int32_t>> table;
    return table;
}

// this->ptr (the member at `outer`).
std::uint32_t pointer(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    return rt.memory().load32(ctx.gpr[4] + static_cast<std::uint32_t>(chained_table().at(ctx.pc).first));
}

// The pointee's address of the inner member: this->ptr + inner.
std::uint32_t inner_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    return pointer(rt, ctx) + static_cast<std::uint32_t>(chained_table().at(ctx.pc).second);
}

} // namespace

struct ChainedRegistrar {
    ChainedRegistrar(std::uint32_t entry, std::int32_t outer, std::int32_t inner) { chained_table()[entry] = {outer, inner}; }
};

void ptr_member_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = inner_address(rt, ctx); }
void ptr_field_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = rt.memory().load32(inner_address(rt, ctx)); }
void ptr_byte_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = rt.memory().load8(inner_address(rt, ctx)); }
void ptr_signed_byte_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(rt.memory().load8(inner_address(rt, ctx)))));
}
void ptr_float_getter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[0] = std::bit_cast<float>(rt.memory().load32(inner_address(rt, ctx)));
}
// The setters leave this->ptr in v0, as the originals do (they load it into $v0).
void ptr_set_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store32(inner_address(rt, ctx), ctx.gpr[5]);
    ctx.gpr[2] = pointer(rt, ctx);
}
void ptr_set_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store8(inner_address(rt, ctx), static_cast<std::uint8_t>(ctx.gpr[5]));
    ctx.gpr[2] = pointer(rt, ctx);
}
void ptr_set_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rt.memory().store32(inner_address(rt, ctx), std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.gpr[2] = pointer(rt, ctx);
}
void set_two_fields(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const auto &[outer, inner] = chained_table().at(ctx.pc);
    rt.memory().store32(ctx.gpr[4] + static_cast<std::uint32_t>(outer), ctx.gpr[6]);
    rt.memory().store32(ctx.gpr[4] + static_cast<std::uint32_t>(inner), ctx.gpr[5]);
}

} // namespace gt::core

#define GT_DECOMP_CHAINED_(fn, returns, entry, outer, inner)                                              \
    static const ::gt::core::ChainedRegistrar GT_DECOMP_CAT(gt_chained_, __LINE__){(entry), (outer), (inner)}; \
    GT_DECOMP(entry, gt::core::fn, returns)
#define GT_DECOMP_PTR_MEMBER_ADDRESS(e, o, i) GT_DECOMP_CHAINED_(ptr_member_address, gt::ReturnKind::Word, e, o, i)
#define GT_DECOMP_PTR_FIELD_GETTER(e, o, i) GT_DECOMP_CHAINED_(ptr_field_getter, gt::ReturnKind::Word, e, o, i)
#define GT_DECOMP_PTR_BYTE_GETTER(e, o, i) GT_DECOMP_CHAINED_(ptr_byte_getter, gt::ReturnKind::Word, e, o, i)
#define GT_DECOMP_PTR_SIGNED_BYTE_GETTER(e, o, i) GT_DECOMP_CHAINED_(ptr_signed_byte_getter, gt::ReturnKind::Word, e, o, i)
#define GT_DECOMP_PTR_FLOAT_GETTER(e, o, i) GT_DECOMP_CHAINED_(ptr_float_getter, gt::ReturnKind::Float, e, o, i)
#define GT_DECOMP_PTR_SET_FIELD(e, o, i) GT_DECOMP_CHAINED_(ptr_set_field, gt::ReturnKind::Word, e, o, i)
#define GT_DECOMP_PTR_SET_BYTE(e, o, i) GT_DECOMP_CHAINED_(ptr_set_byte, gt::ReturnKind::Word, e, o, i)
#define GT_DECOMP_PTR_SET_FLOAT(e, o, i) GT_DECOMP_CHAINED_(ptr_set_float, gt::ReturnKind::Word, e, o, i)
#define GT_DECOMP_SET_TWO_FIELDS(e, o, i) GT_DECOMP_CHAINED_(set_two_fields, gt::ReturnKind::Void, e, o, i)

// 0x0885C380: gt::game::race_operator::get_memory_assign_standard (src/game/race/race_operator.cpp).
// 0x0885C38C: gt::game::race_operator::get_memory_assign_with_ghost.






// Batch 58 (tools.shapes clusters; offsets decoded from each function's own lw / sw immediates):

// Batch 164: more members of the 0x08AB8738 family (tools.family_rows), verified by synthetic cases.

// Batch 164: more members of the 0x0886AF24 family (tools.family_rows), verified by synthetic cases.

// Batch 164: more members of the 0x088A1408 family (tools.family_rows), verified by synthetic cases.
