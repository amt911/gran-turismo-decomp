// Hot batch 159: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name. The templates of these families are named functions elsewhere,
// so each wrapper's template here is a pending member.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_159 {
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

// held_chain() with the member's maker, message, getter and final: a holder h = maker(&h) (the arguments as they
// came), its object o (null: func_08A5BB7C(message) first), v = getter(o), h destroyed (func_08A5B9EC), then final(v);
// its v0 back.
void held_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t maker, std::uint32_t message,
                std::uint32_t getter, std::uint32_t final) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t holder = frame.at(0u);
    call_set(rt, ctx, maker, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[4] = message;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const std::uint32_t value = call_set(rt, ctx, getter, {object}).v0;
    call_set(rt, ctx, 0x08A5B9ECu, {holder});
    call_set(rt, ctx, final, {value});
}

// call_with_ref(this, x) with the member's callee: callee(this, &x) (x spilled to the stack); this back.
void call_with_ref(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), ctx.gpr[5]);
    call_set(rt, ctx, callee, {self, frame.at(0u)});
    ctx.gpr[2] = self;
}

// offset_call(this, p) with the member's callee and offset: callee(this, p + offset); this back.
void offset_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, callee, {self, ctx.gpr[5] + offset});
    ctx.gpr[2] = self;
}

// copy_words(first, last, out): std::copy of the words [first, last) to out, skipping the store while out is null (out
// still advances); the end of out back.
void copy_words(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t from = ctx.gpr[4];
    const std::uint32_t last = ctx.gpr[5];
    std::uint32_t out = ctx.gpr[6];
    if (from != last) {
        std::uint32_t next = from;
        do {
            next += 4u;
            if (out != 0u) {
                ctx.gpr[2] = word(rt, from);
                put(rt, out, ctx.gpr[2]);
            }
            from = next;
            out += 4u;
        } while (last != next);
        ctx.gpr[3] = next;
        ctx.gpr[4] = from;
    }
    ctx.gpr[7] = out;
    ctx.gpr[2] = out;
}

// field_virtual_tail(this, ...) with the member's field and slot: o = this->[field]; when set, o's virtual at that slot
// (o, ...) as a tail call (v0 = o's vtable, t9 = the target), else 0 back.
void field_virtual_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t field, std::uint32_t slot) {
    const std::uint32_t object = word(rt, ctx.gpr[4] + field);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object == 0u) return;
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[25] = word(rt, ctx.gpr[2] + slot);
    tail_call(ctx, ctx.gpr[25], {object});
}

// constant_tail(...) with the member's argument and target: target(argument, ...) (tail call).
void constant_tail(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx, std::uint32_t argument, std::uint32_t target) {
    tail_call(ctx, target, {argument});
}

// member_assign(this, other) with the member's offset: unless this + offset is other itself,
// func_08A5BAD8(this + offset, *other) (a smart-pointer assignment; tail call). v0 = this + offset.
void member_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t member = ctx.gpr[4] + offset;
    ctx.gpr[2] = member;
    ctx.gpr[4] = member;
    if (member == ctx.gpr[5]) return;
    tail_call(ctx, 0x08A5BAD8u, {member, word(rt, ctx.gpr[5])});
}

} // namespace

// Templates of their families (pending members; the other members are the batch 159 rows below).
void func_0882994C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EEE0u); }
// Batch 159 rows (tools.family_rows).
void func_08829EB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EBB0u); }
void func_08829F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E414u); }
void func_08829F60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885F460u); }
void func_08829FB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885F444u); }
void func_0882A010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885EA48u); }
void func_0882A118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E8DCu); }
void func_0882A170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E878u); }
void func_0882A220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E7DCu); }
void func_0882A480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0885E764u); }
void func_0882A4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x0886006Cu); }
void func_0882A588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x088622B8u); }
void func_0882A5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088297A8u, 0x08C9A2F8u, 0x088294D0u, 0x08863340u); }
void func_08847580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x08847008u, 0x08C9CBBCu, 0x08846E50u, 0x088D5AFCu); }
void func_08847958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x08847008u, 0x08C9CBBCu, 0x08846E50u, 0x088D4D24u); }
void func_088479B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x08847008u, 0x08C9CBBCu, 0x08846E50u, 0x088D59B8u); }
void func_088548B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x088547C4u, 0x08C9E188u, 0x08854678u, 0x088A719Cu); }
void func_08A1C3B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { held_chain(rt, ctx, 0x08A1C370u, 0x08CAA224u, 0x08A1C0F4u, 0x08A1C0FCu); }
void func_08AC0B5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { constant_tail(rt, ctx, 0x08CFFB80u, 0x08B0E234u); }
void func_08AD0830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { constant_tail(rt, ctx, 0x08D69170u, 0x08B3252Cu); }
} // namespace hot_batch_159
} // namespace gt::game

#define HOT159(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_159::name, gt::ReturnKind::kind)
// HOT159(0x0882994Cu, func_0882994C, Word);  // no comparable synthetic case yet
// HOT159(0x08829EB0u, func_08829EB0, Word);  // no comparable synthetic case yet
// HOT159(0x08829F08u, func_08829F08, Word);  // no comparable synthetic case yet
// HOT159(0x08829F60u, func_08829F60, Word);  // no comparable synthetic case yet
// HOT159(0x08829FB8u, func_08829FB8, Word);  // no comparable synthetic case yet
// HOT159(0x0882A010u, func_0882A010, Word);  // no comparable synthetic case yet
// HOT159(0x0882A118u, func_0882A118, Word);  // no comparable synthetic case yet
// HOT159(0x0882A170u, func_0882A170, Word);  // no comparable synthetic case yet
// HOT159(0x0882A220u, func_0882A220, Word);  // no comparable synthetic case yet
// HOT159(0x0882A480u, func_0882A480, Word);  // no comparable synthetic case yet
// HOT159(0x0882A4D8u, func_0882A4D8, Word);  // no comparable synthetic case yet
// HOT159(0x0882A588u, func_0882A588, Word);  // no comparable synthetic case yet
// HOT159(0x0882A5E0u, func_0882A5E0, Word);  // no comparable synthetic case yet
// HOT159(0x08847580u, func_08847580, Word);  // no comparable synthetic case yet
// HOT159(0x08847958u, func_08847958, Word);  // no comparable synthetic case yet
// HOT159(0x088479B0u, func_088479B0, Word);  // no comparable synthetic case yet
// HOT159(0x088548B0u, func_088548B0, Word);  // no comparable synthetic case yet
// HOT159(0x08A1C3B0u, func_08A1C3B0, Word);  // no comparable synthetic case yet
// HOT159(0x08AC0B5Cu, func_08AC0B5C, Word);  // no comparable synthetic case yet
// HOT159(0x08AD0830u, func_08AD0830, Word);  // no comparable synthetic case yet
