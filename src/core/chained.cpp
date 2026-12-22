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
GT_DECOMP_PTR_MEMBER_ADDRESS(0x0886B438u, 4, 136);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x088723E8u, 92, 8);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x088F4AA0u, 0, 2064);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x0892BB10u, 608, 4);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x08AF296Cu, 0, 64);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x08B0980Cu, 0, 256);

GT_DECOMP_PTR_SET_FLOAT(0x08AB8738u, 0, 600);
GT_DECOMP_PTR_SET_FLOAT(0x08AB8768u, 0, 608);
GT_DECOMP_PTR_SET_FLOAT(0x08AB8784u, 0, 592);
GT_DECOMP_PTR_SET_FLOAT(0x08AB879Cu, 0, 596);
GT_DECOMP_PTR_SET_FLOAT(0x08AB87B4u, 0, 612);
GT_DECOMP_PTR_SET_FLOAT(0x08AB8810u, 0, 652);
GT_DECOMP_PTR_SET_FLOAT(0x08AB8828u, 0, 656);
GT_DECOMP_PTR_SET_FLOAT(0x08AB8840u, 0, 664);
GT_DECOMP_PTR_SET_FLOAT(0x08AB8970u, 0, 580);

GT_DECOMP_PTR_SET_FIELD(0x0886AF24u, 4, 52);
GT_DECOMP_PTR_SET_FIELD(0x0886AF3Cu, 4, 68);
GT_DECOMP_PTR_SET_FIELD(0x0886AF48u, 4, 128);
GT_DECOMP_PTR_SET_FIELD(0x0886B074u, 4, 124);
GT_DECOMP_PTR_SET_FIELD(0x0886B098u, 4, 108);
GT_DECOMP_PTR_SET_FIELD(0x0887ACD0u, 4, 8);
GT_DECOMP_PTR_SET_FIELD(0x08AF11A0u, 4, 800);

GT_DECOMP_PTR_BYTE_GETTER(0x08ACB1BCu, 0, 140);
GT_DECOMP_PTR_BYTE_GETTER(0x0886B0E0u, 4, 332);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F0C0u, 0, 17912);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F0F4u, 0, 17914);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F154u, 0, 17944);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F184u, 0, 17952);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F1B4u, 0, 17960);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F2ACu, 0, 17980);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F328u, 0, 18002);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F340u, 0, 18003);
GT_DECOMP_PTR_BYTE_GETTER(0x0885F358u, 0, 18004);
GT_DECOMP_PTR_BYTE_GETTER(0x0887CA6Cu, 4, 1016);
GT_DECOMP_PTR_BYTE_GETTER(0x088B1A00u, 4, 809);
GT_DECOMP_PTR_BYTE_GETTER(0x088F1C8Cu, 8, 2500);
GT_DECOMP_PTR_BYTE_GETTER(0x08917AFCu, 12, 8455);
GT_DECOMP_PTR_BYTE_GETTER(0x08931694u, 4, 138);
GT_DECOMP_PTR_BYTE_GETTER(0x089316A0u, 4, 139);
GT_DECOMP_PTR_BYTE_GETTER(0x089316ACu, 4, 140);
GT_DECOMP_PTR_BYTE_GETTER(0x089316B8u, 4, 141);
GT_DECOMP_PTR_BYTE_GETTER(0x089316C4u, 4, 142);
GT_DECOMP_PTR_BYTE_GETTER(0x089316E8u, 4, 143);
GT_DECOMP_PTR_BYTE_GETTER(0x08931700u, 4, 145);
GT_DECOMP_PTR_BYTE_GETTER(0x089317B4u, 4, 99);
GT_DECOMP_PTR_BYTE_GETTER(0x089317C0u, 4, 100);
GT_DECOMP_PTR_BYTE_GETTER(0x089317D8u, 4, 102);
GT_DECOMP_PTR_BYTE_GETTER(0x089317E4u, 4, 103);
GT_DECOMP_PTR_BYTE_GETTER(0x089317F0u, 4, 104);
GT_DECOMP_PTR_BYTE_GETTER(0x089317FCu, 4, 105);
GT_DECOMP_PTR_BYTE_GETTER(0x08931808u, 4, 106);
GT_DECOMP_PTR_BYTE_GETTER(0x08931814u, 4, 107);
GT_DECOMP_PTR_BYTE_GETTER(0x08931888u, 4, 92);
GT_DECOMP_PTR_BYTE_GETTER(0x08931894u, 4, 93);
GT_DECOMP_PTR_BYTE_GETTER(0x089318A0u, 4, 95);
GT_DECOMP_PTR_BYTE_GETTER(0x089318ACu, 4, 96);
GT_DECOMP_PTR_BYTE_GETTER(0x08955390u, 8, 1693);
GT_DECOMP_PTR_BYTE_GETTER(0x0895539Cu, 8, 1694);
GT_DECOMP_PTR_BYTE_GETTER(0x08ACBA4Cu, 0, 164);
GT_DECOMP_PTR_BYTE_GETTER(0x08AF1330u, 4, 785);
GT_DECOMP_PTR_BYTE_GETTER(0x08AF133Cu, 4, 786);
GT_DECOMP_PTR_BYTE_GETTER(0x08AF1348u, 4, 787);
GT_DECOMP_PTR_BYTE_GETTER(0x08AF26CCu, 0, 84);
GT_DECOMP_PTR_BYTE_GETTER(0x08B08A24u, 0, 10);
GT_DECOMP_PTR_BYTE_GETTER(0x088A8568u, 8, 68);
GT_DECOMP_PTR_BYTE_GETTER(0x088C5700u, 4, 20);
GT_DECOMP_PTR_BYTE_GETTER(0x088CE638u, 8, 32);
GT_DECOMP_PTR_BYTE_GETTER(0x088CE95Cu, 4, 1462);
GT_DECOMP_PTR_BYTE_GETTER(0x08929620u, 4, 8468);
GT_DECOMP_PTR_BYTE_GETTER(0x0893A808u, 12, 5230);
GT_DECOMP_PTR_BYTE_GETTER(0x0893AD74u, 8, 1870);
GT_DECOMP_PTR_BYTE_GETTER(0x08AE3078u, 72, 0);

GT_DECOMP_PTR_FIELD_GETTER(0x08A189A8u, 96, 244);
GT_DECOMP_PTR_FIELD_GETTER(0x08A189B4u, 96, 240);
GT_DECOMP_PTR_FIELD_GETTER(0x08A7BDB0u, 24, 4);

GT_DECOMP_SET_TWO_FIELDS(0x088A1408u, 40, 36);
GT_DECOMP_SET_TWO_FIELDS(0x088AF2A4u, 28, 24);
GT_DECOMP_SET_TWO_FIELDS(0x088D2A68u, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x088DA770u, 292, 280);
GT_DECOMP_SET_TWO_FIELDS(0x088DA77Cu, 296, 284);
GT_DECOMP_SET_TWO_FIELDS(0x088E4114u, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x08929EF8u, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x08A128E0u, 16, 12);
GT_DECOMP_SET_TWO_FIELDS(0x08B2095Cu, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x08B218D4u, 4, 0);

// Batch 58 (tools.shapes clusters; offsets decoded from each function's own lw / sw immediates):
GT_DECOMP_PTR_FIELD_GETTER(0x0886B080u, 4, 124);
GT_DECOMP_PTR_FIELD_GETTER(0x0886BAECu, 4, 336);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x0885EE04u, 0, 16264);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x0886AFA8u, 4, 56);
GT_DECOMP_PTR_MEMBER_ADDRESS(0x0887C900u, 4, 1004);
GT_DECOMP_PTR_SET_FIELD(0x0885EFE0u, 0, 16280);
GT_DECOMP_PTR_SET_FIELD(0x0885E674u, 0, 16336);
GT_DECOMP_PTR_SET_FIELD(0x0885F118u, 0, 17932);
GT_DECOMP_PTR_SET_FIELD(0x0885F130u, 0, 17936);
GT_DECOMP_PTR_SET_FIELD(0x0885F148u, 0, 17940);
GT_DECOMP_PTR_SET_FIELD(0x0886B35Cu, 4, 236);
GT_DECOMP_PTR_SET_FIELD(0x088738F0u, 12, 4);
GT_DECOMP_PTR_SET_FIELD(0x08875114u, 0, 8);
GT_DECOMP_PTR_SET_FIELD(0x088852A8u, 12, 116);
GT_DECOMP_PTR_SET_FIELD(0x08889B84u, 0, 272);
GT_DECOMP_PTR_SET_FIELD(0x08889B90u, 0, 276);
GT_DECOMP_PTR_SET_FIELD(0x08889B9Cu, 0, 280);
GT_DECOMP_PTR_SET_FIELD(0x08889BA8u, 0, 284);
GT_DECOMP_PTR_SET_FIELD(0x088FE370u, 0, 48);
GT_DECOMP_PTR_SET_FIELD(0x08AF1360u, 4, 684);
GT_DECOMP_PTR_SET_FIELD(0x08AF2900u, 0, 8);
GT_DECOMP_PTR_SET_FIELD(0x08AF2918u, 0, 12);
GT_DECOMP_PTR_SET_FIELD(0x08AF29DCu, 0, 20);
GT_DECOMP_PTR_SET_FIELD(0x08AF2A3Cu, 0, 36);
GT_DECOMP_PTR_SET_FIELD(0x08899E44u, 0, 2944);
GT_DECOMP_PTR_SET_FIELD(0x088B19B0u, 4, 764);
GT_DECOMP_PTR_SET_FIELD(0x0885EFECu, 0, 16284);
GT_DECOMP_PTR_SET_FIELD(0x0886B2E8u, 4, 12);
GT_DECOMP_PTR_SET_FIELD(0x08875108u, 0, 4);
GT_DECOMP_PTR_SET_FIELD(0x08AF128Cu, 4, 696);

// Batch 164: more members of the 0x08AB8738 family (tools.family_rows), verified by synthetic cases.
GT_DECOMP_PTR_SET_FLOAT(0x0886B0ECu, 4, 328);
GT_DECOMP_PTR_SET_FLOAT(0x0885F178u, 0, 17948);
GT_DECOMP_PTR_SET_FLOAT(0x0885F1A8u, 0, 17956);
GT_DECOMP_PTR_SET_FLOAT(0x0885F1D8u, 0, 17964);
GT_DECOMP_PTR_SET_FLOAT(0x0885F2A0u, 0, 17976);
GT_DECOMP_PTR_SET_FLOAT(0x088703C8u, 12, 132);
GT_DECOMP_PTR_SET_FLOAT(0x08AB8750u, 0, 604);
GT_DECOMP_PTR_SET_FLOAT(0x08AF29F4u, 0, 24);
GT_DECOMP_PTR_SET_FLOAT(0x08AF2A0Cu, 0, 28);
GT_DECOMP_PTR_SET_FLOAT(0x08AF2A24u, 0, 32);
GT_DECOMP_PTR_SET_FLOAT(0x08AF2AB0u, 0, 88);
GT_DECOMP_PTR_SET_FLOAT(0x08AF2AC8u, 0, 92);
GT_DECOMP_PTR_SET_FLOAT(0x08AF2AE0u, 0, 96);
GT_DECOMP_PTR_SET_FLOAT(0x08870464u, 12, 48);
GT_DECOMP_PTR_SET_FLOAT(0x08870470u, 12, 52);
GT_DECOMP_PTR_SET_FLOAT(0x0887047Cu, 12, 56);
GT_DECOMP_PTR_SET_FLOAT(0x08881D04u, 12, 5860);
GT_DECOMP_PTR_SET_FLOAT(0x08947B44u, 8, 1912);

// Batch 164: more members of the 0x0886AF24 family (tools.family_rows), verified by synthetic cases.
GT_DECOMP_PTR_SET_FIELD(0x088723DCu, 92, 16);
GT_DECOMP_PTR_SET_FIELD(0x088738DCu, 12, 8);
GT_DECOMP_PTR_SET_FIELD(0x08AF2828u, 0, 16);
GT_DECOMP_PTR_SET_FIELD(0x08AF2948u, 0, 56);
GT_DECOMP_PTR_SET_FIELD(0x08AF2960u, 0, 60);

// Batch 164: more members of the 0x088A1408 family (tools.family_rows), verified by synthetic cases.
GT_DECOMP_SET_TWO_FIELDS(0x0888F53Cu, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x088D2A5Cu, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x088E4108u, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x08929EECu, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x08AD067Cu, 1060, 1056);
GT_DECOMP_SET_TWO_FIELDS(0x08B20950u, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x08B218C8u, 4, 0);
GT_DECOMP_SET_TWO_FIELDS(0x088A1414u, 48, 44);
GT_DECOMP_SET_TWO_FIELDS(0x088A152Cu, 56, 52);
GT_DECOMP_SET_TWO_FIELDS(0x08B47CBCu, 8, 4);
GT_DECOMP_SET_TWO_FIELDS(0x08B47CC8u, 28, 24);
GT_DECOMP_SET_TWO_FIELDS(0x08B47CD4u, 36, 32);
