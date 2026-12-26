// Hot batch 145: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_145 {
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

// pair_virtual(this, pair *a, pair *b) with the member's vtable slot: a and b copied to the stack (a at +0x10, b at
// +8), then this's virtual at that slot runs with (this, &a copy, &b copy); t2-t5 and v1 hold the words as the
// original leaves them.
void pair_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t table = word(rt, self);
    const std::uint32_t b0 = word(rt, ctx.gpr[6]), a1 = word(rt, ctx.gpr[5] + 4u), a0 = word(rt, ctx.gpr[5]);
    const std::uint32_t b1 = word(rt, ctx.gpr[6] + 4u);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x14u), a1);
    put(rt, frame.at(0x10u), a0);
    put(rt, frame.at(0xCu), b1);
    put(rt, frame.at(8u), b0);
    ctx.gpr[11] = table;
    ctx.gpr[13] = b0;
    ctx.gpr[3] = a1;
    ctx.gpr[10] = a0;
    ctx.gpr[12] = b1;
    const std::uint32_t target = word(rt, table + slot);
    ctx.gpr[2] = target;  // `lw v0, slot(t3); jalr v0`: an empty virtual returns its own address (live objects)
    call_set(rt, ctx, target, {self, frame.at(0x10u), frame.at(8u)});
}

// destroy_and_delete(this) with the member's vtable, member destructor and its offset, and the next destructor:
// *this = vtable; member(this + offset); next(this); then func_08B64654(this) (tail call: the delete).
void destroy_and_delete(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t member,
                        std::uint32_t offset, std::uint32_t next) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = vtable;
    put(rt, self, vtable);
    {
        GuestFrame frame(ctx, 0x10u);
        call_set(rt, ctx, member, {self + offset});
        call_set(rt, ctx, next, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// new_handle(out) with the member's size, cleared field and maker: p = func_08B62344(size) with p->field = 0; out = {0,
// 0, byte 0}; maker(out, p, 0); byte +8 of out = 1. Returns out.
void new_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t size, std::uint32_t field,
                std::uint32_t maker) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = call_set(rt, ctx, 0x08B62344u, {size}).v0;
    put(rt, object + field, 0u);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    rt.memory().store8(out + 8u, 0u);
    call_set(rt, ctx, maker, {out, object, 0u});
    rt.memory().store8(out + 8u, 1u);
    ctx.gpr[2] = out;
}

// facet(this) with the member's key: index = func_08B5C2B0(key); the table *this has (+4 entries, +8 count): entry
// `index` when it is in range and set, else func_08B5A9FC (it does not return: the original has no code after it).
void facet(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t key) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t index = call_set(rt, ctx, 0x08B5C2B0u, {key}).v0;
    ctx.gpr[4] = index;
    const std::uint32_t table = word(rt, self);
    const std::uint32_t entries = word(rt, table + 4u);
    ctx.gpr[3] = entries;
    if (index < word(rt, table + 8u)) {
        const std::uint32_t entry = word(rt, entries + index * 4u);
        ctx.gpr[2] = entry;
        if (entry != 0u) return;
    }
    call_set(rt, ctx, 0x08B5A9FCu, {index});
}

} // namespace

void func_08B0DCE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_and_delete(rt, ctx, 0x08CD7C08u, 0x08B0C24Cu, 248u, 0x08B0DDDCu); }
void func_08B1F8E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_and_delete(rt, ctx, 0x08CD9488u, 0x08B28DC4u, 12u, 0x08B1FD74u); }
void func_08B248BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_and_delete(rt, ctx, 0x08CD9610u, 0x08B28DC4u, 28u, 0x08B24A0Cu); }
void func_08BF97DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_and_delete(rt, ctx, 0x08CCED68u, 0x08A5B9ECu, 28u, 0x089FD82Cu); }
void func_08C3D818(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_and_delete(rt, ctx, 0x08CD6A18u, 0x08B28BE0u, 168u, 0x08AC0194u); }
void func_08C5AC7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { facet(rt, ctx, 0x08D77484u); }
void func_08C5AD90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { facet(rt, ctx, 0x08D7747Cu); }
void func_08C5ADEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { facet(rt, ctx, 0x08D77480u); }
} // namespace hot_batch_145
} // namespace gt::game

#define HOT145(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_145::name, gt::ReturnKind::kind)
// HOT145(0x08B0DCE0u, func_08B0DCE0, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT145(0x08B1F8E8u, func_08B1F8E8, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT145(0x08B248BCu, func_08B248BC, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT145(0x08BF97DCu, func_08BF97DC, Word);  // no comparable synthetic case yet
// HOT145(0x08C3D818u, func_08C3D818, Word);  // no comparable synthetic case yet
// HOT145(0x08C5AC7Cu, func_08C5AC7C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT145(0x08C5AD90u, func_08C5AD90, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT145(0x08C5ADECu, func_08C5ADEC, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
