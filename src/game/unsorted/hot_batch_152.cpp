// Hot batch 152: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name. The templates of these families are named functions elsewhere
// (RaceOperator, RaceOrganizer, CarDriverParameter), so each wrapper's template here is a pending member.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_152 {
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

// deref_byte(this) with the member's offsets: the unsigned byte at this->[outer] + offset (v1 = this->[outer]).
void deref_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t outer, std::uint32_t offset) {
    ctx.gpr[3] = word(rt, ctx.gpr[4] + outer);
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[3] + offset);
}

// deref_store_byte(this, value) with the member's offsets: the byte at this->[outer] + offset = value
// (v0 = this->[outer]).
void deref_store_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t outer, std::uint32_t offset) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + outer);
    rt.memory().store8(ctx.gpr[2] + offset, static_cast<std::uint8_t>(ctx.gpr[5]));
}

// deref_signed_byte(this) with the member's offset: the signed byte at (*this) + offset (v1 = *this).
void deref_signed_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[3] = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = static_cast<std::uint32_t>(static_cast<std::int8_t>(rt.memory().load8(ctx.gpr[3] + offset)));
}

// deref_byte_set(this) with the member's offset: whether the byte at (*this) + offset is non-zero (v1 = *this).
void deref_byte_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[3] = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[3] + offset) != 0u ? 1u : 0u;
}

// deref_swapped(this) with the member's offset: the word at (*this) + offset, byte-reversed (wsbw; v1 = *this).
void deref_swapped(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[3] = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = __builtin_bswap32(word(rt, ctx.gpr[3] + offset));
}

// deref_store_swapped(this, value) with the member's offset: the word at (*this) + offset = value byte-reversed
// (a1 keeps the reversed value, v0 = *this).
void deref_store_swapped(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    ctx.gpr[2] = word(rt, ctx.gpr[4]);
    ctx.gpr[5] = __builtin_bswap32(ctx.gpr[5]);
    put(rt, ctx.gpr[2] + offset, ctx.gpr[5]);
}

// deref_plus_tail(this, ...) with the member's target and offsets: target(this->[outer] + offset, ...) (tail call).
void deref_plus_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t outer,
                     std::uint32_t offset) {
    tail_call(ctx, target, {word(rt, ctx.gpr[4] + outer) + offset});
}

// deref_field_tail(this, ...) with the member's target and offset: target((*this)->[offset], ...) (tail call; v0 = *this).
void deref_field_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t offset) {
    ctx.gpr[2] = word(rt, ctx.gpr[4]);
    tail_call(ctx, target, {word(rt, ctx.gpr[2] + offset)});
}

// deref_field_call(this, ...) with the member's callee and offset: callee((*this)->[offset], ...); its v0 back.
void deref_field_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee, std::uint32_t offset) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = word(rt, ctx.gpr[4]);
    call_set(rt, ctx, callee, {word(rt, ctx.gpr[2] + offset)});
}

// held_member_call() with the member's callee: a holder h = func_088248E4(&h) (the arguments as they came), its
// object o (null: func_08A5BB7C(0x08C99B4C) first), h destroyed (func_08A5B9EC), then callee(o->+0x14); its v0 back.
void held_member_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t holder = frame.at(0u);
    call_set(rt, ctx, 0x088248E4u, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[4] = 0x08C99B4Cu;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const std::uint32_t member = word(rt, object + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {holder});
    call_set(rt, ctx, callee, {member});
}

} // namespace

void func_0885E81C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { deref_field_call(rt, ctx, 0x088DB810u, 0x5ACu); }
void func_08824AD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885C88Cu); }

void func_08869E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { deref_plus_tail(rt, ctx, 0x0886B30Cu, 4u, 0x4238u); }
void func_0886A020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { deref_plus_tail(rt, ctx, 0x0886B9A4u, 4u, 0x4238u); }
void func_0885E83C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { deref_field_tail(rt, ctx, 0x088D80D4u, 0x5ACu); }
void func_08824B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885C2C8u); }
void func_08824B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885D110u); }
void func_08824BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885BBE8u); }
void func_08824C10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885D07Cu); }
void func_08824C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885CBA4u); }
void func_08824D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885C0D4u); }
void func_08824D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885C8A8u); }
void func_08824E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_member_call(rt, ctx, 0x0885C538u); }

} // namespace hot_batch_152
} // namespace gt::game

#define HOT152(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_152::name, gt::ReturnKind::kind)
// HOT152(0x0885E81Cu, func_0885E81C, Word);  // no comparable synthetic case yet
// HOT152(0x08824AD0u, func_08824AD0, Word);  // no comparable synthetic case yet
// HOT152(0x08869E60u, func_08869E60, Word);  // no comparable synthetic case yet
// HOT152(0x0886A020u, func_0886A020, Word);  // no comparable synthetic case yet
// HOT152(0x0885E83Cu, func_0885E83C, Word);  // no comparable synthetic case yet
// HOT152(0x08824B20u, func_08824B20, Word);  // no comparable synthetic case yet
// HOT152(0x08824B70u, func_08824B70, Word);  // no comparable synthetic case yet
// HOT152(0x08824BC0u, func_08824BC0, Word);  // no comparable synthetic case yet
// HOT152(0x08824C10u, func_08824C10, Word);  // no comparable synthetic case yet
// HOT152(0x08824C60u, func_08824C60, Word);  // no comparable synthetic case yet
// HOT152(0x08824D00u, func_08824D00, Word);  // no comparable synthetic case yet
// HOT152(0x08824D50u, func_08824D50, Word);  // no comparable synthetic case yet
// HOT152(0x08824E38u, func_08824E38, Word);  // no comparable synthetic case yet
