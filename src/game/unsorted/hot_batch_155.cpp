// Hot batch 155: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_155 {
namespace {

using namespace gt::game::hot;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
inline GuestResult call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                            std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// field_into_frame(this, other) with the member's callee and offsets: callee(this, other->[outer]->[inner], a
// scratch block on the stack); this back.
void field_into_frame(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee, std::uint32_t outer,
                      std::uint32_t inner) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = word(rt, ctx.gpr[5] + outer);
    call_set(rt, ctx, callee, {self, word(rt, ctx.gpr[2] + inner), frame.at(0u)});
    ctx.gpr[2] = self;
}

// slot_present(this) with the member's key: i = func_08B5C2B0(key); whether i is below the count at (*this)->+8 and
// the word i of the array at (*this)->+4 is non-zero.
void slot_present(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t index = call_set(rt, ctx, 0x08B5C2B0u, {key}).v0;
    const std::uint32_t table = word(rt, self);
    ctx.gpr[5] = index;
    ctx.gpr[3] = word(rt, table + 4u);
    if (index >= word(rt, table + 8u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[3] = word(rt, ctx.gpr[3] + index * 4u);
    ctx.gpr[2] = ctx.gpr[3] != 0u ? 1u : 0u;
}

// float_name_assign(this, _, other) with the member's message, slot, converter and maker: o = *other (null:
// func_08A5BB7C(message) first), t = maker(converter(o's float virtual at that slot (o))); unless this is t itself,
// func_08A5BAD8(this, t's word); t destroyed (func_08A5B9EC; its v0 back).
void float_name_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message, std::uint32_t slot,
                       std::uint32_t converter, std::uint32_t maker) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t temporary = frame.at(0u);
    const std::uint32_t object = word(rt, ctx.gpr[6]);
    ctx.gpr[4] = message;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    const GuestResult got = call_indirect(rt, ctx, ctx.gpr[2], {object}, {});
    ctx.gpr[2] = got.v0;
    ctx.gpr[3] = got.v1;
    ctx.fpr[0] = got.f0;
    const float converted = call_set(rt, ctx, converter, {}, {got.f0}).f0;
    call_set(rt, ctx, maker, {temporary}, {converted});
    ctx.gpr[4] = self;
    if (self != temporary) call_set(rt, ctx, 0x08A5BAD8u, {self, word(rt, temporary)});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}

// named_member_refresh(this) with the member's name, getter, field, table and callback: a std::string s(name) on the
// stack is handed to this's virtual slot 0x108 (this, &s) and released (libstdc++'s COW rep: refcount at -4, the
// shared empty rep 0x08D74FD0 never counted); o = getter() (non-null: func_08A5BA08(o), a reference taken); the
// old this->[field] (non-null: func_08A5B930, released) is replaced by o; then func_08B8850C(this, table, callback).
void named_member_refresh(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t name, std::uint32_t getter,
                          std::uint32_t field, std::uint32_t table, std::uint32_t callback) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t string = frame.at(4u);
    const std::uint32_t method = word(rt, word(rt, self) + 0x108u);
    ctx.gpr[2] = word(rt, self);
    call_set(rt, ctx, 0x08B85EB8u, {string, name, frame.at(1u)});  // `jalr $s1`: v0 stays the constructor's
    const GuestResult handed = call_guest(rt, ctx, method, {self, string}, {});
    ctx.gpr[2] = handed.v0;
    ctx.gpr[3] = handed.v1;
    ctx.fpr[0] = handed.f0;
    const std::uint32_t chars = word(rt, string);
    const std::uint32_t rep = chars - 12u;
    ctx.gpr[3] = chars;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[4] = chars - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep != 0x08D74FD0u) {
        const std::uint32_t old = call_set(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu}).v0;
        ctx.gpr[4] = rep;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<std::int32_t>(old) <= 0) call_set(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
    const std::uint32_t object = call_set(rt, ctx, getter, {}).v0;
    ctx.gpr[4] = object;
    if (object != 0u) call_set(rt, ctx, 0x08A5BA08u, {object});
    const std::uint32_t old_object = word(rt, self + field);
    ctx.gpr[2] = old_object;
    ctx.gpr[4] = old_object;
    if (old_object != 0u) call_set(rt, ctx, 0x08A5B930u, {old_object});
    put(rt, self + field, object);
    call_set(rt, ctx, 0x08B8850Cu, {self, table, callback});
}

} // namespace

void func_08AA3568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_name_assign(rt, ctx, 0x08CB2BB8u, 0x54u, 0x08B66524u, 0x08A87EECu); }
void func_08AA3758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_name_assign(rt, ctx, 0x08CB2BB8u, 0x54u, 0x08B66D54u, 0x08A87EECu); }
void func_08AA37D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_name_assign(rt, ctx, 0x08CB2BB8u, 0x54u, 0x08B65F0Cu, 0x08A87EECu); }
void func_08AA3CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_name_assign(rt, ctx, 0x08CB2BB8u, 0x54u, 0x08B6759Cu, 0x08A87EECu); }
void func_08AA3DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_name_assign(rt, ctx, 0x08CB2BB8u, 0x54u, 0x08B663B4u, 0x08A87EECu); }
void func_08AA3E4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_name_assign(rt, ctx, 0x08CB2BB8u, 0x54u, 0x08B664A0u, 0x08A87EECu); }
} // namespace hot_batch_155
} // namespace gt::game

#define HOT155(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_155::name, gt::ReturnKind::kind)
// HOT155(0x08AA3568u, func_08AA3568, Word);  // no comparable synthetic case yet
// HOT155(0x08AA3758u, func_08AA3758, Word);  // no comparable synthetic case yet
// HOT155(0x08AA37D4u, func_08AA37D4, Word);  // no comparable synthetic case yet
// HOT155(0x08AA3CD8u, func_08AA3CD8, Word);  // no comparable synthetic case yet
// HOT155(0x08AA3DD0u, func_08AA3DD0, Word);  // no comparable synthetic case yet
// HOT155(0x08AA3E4Cu, func_08AA3E4C, Word);  // no comparable synthetic case yet
