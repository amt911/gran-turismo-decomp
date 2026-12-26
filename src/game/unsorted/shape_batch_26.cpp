// shape_batch_26: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_26 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Registers the script methods and properties of one object class after building its base name.
void func_08A22E38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_string, 0x08CAAA84u, frame.at(1u)});
    call_indirect(rt, ctx, base_setup, {self, name_string});
    const u32 data = word(rt, name_string);
    const u32 rep = data - 12u;
    if (rep != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
    const u32 held = call(rt, ctx, 0x08A76A94u);
    if (held != 0u) call(rt, ctx, 0x08A5BA08u, {held});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, held);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A2240Cu});
    const auto method = [&](u32 name, u32 code) { call(rt, ctx, 0x08B878E8u, {self, name, code, code}); };
    const auto property = [&](u32 name, u32 code) { call(rt, ctx, 0x08B87108u, {self, name, code}); };
    method(0x08CAAADCu, 0x08A224C8u);
    method(0x08CAAAF0u, 0x08A225B0u);
    method(0x08CAAB08u, 0x08A22698u);
    method(0x08CAAB1Cu, 0x08A22210u);
    method(0x08CAAB30u, 0x08A22780u);
    method(0x08CAAB4Cu, 0x08A22868u);
    method(0x08CAAB5Cu, 0x08A22950u);
    method(0x08CAAB6Cu, 0x08A22A38u);
    method(0x08CAAB80u, 0x08A22B20u);
    method(0x08CAAB94u, 0x08A22C08u);
    property(0x08CAABA4u, 0x08A22090u);
    method(0x08CAABB8u, 0x08A235F8u);
    method(0x08CAABC8u, 0x08A22E28u);
    method(0x08CAABDCu, 0x08A22E18u);
    method(0x08CAABF0u, 0x08A22E08u);
    property(0x08CAAC04u, 0x08A233B0u);
    property(0x08CAAC1Cu, 0x08A23118u);
    property(0x08CAAC34u, 0x08A21ED4u);
    property(0x08CAAC3Cu, 0x08A21EDCu);
}

// Registers the script methods and properties of another object class.
void func_08836544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_string, 0x08C9B7B8u, frame.at(1u)});
    call_indirect(rt, ctx, base_setup, {self, name_string});
    const u32 data = word(rt, name_string);
    const u32 rep = data - 12u;
    if (rep != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
    const u32 held = call(rt, ctx, 0x08A76A94u);
    if (held != 0u) call(rt, ctx, 0x08A5BA08u, {held});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, held);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08835DDCu});
    const auto method = [&](u32 name, u32 code) { call(rt, ctx, 0x08B878E8u, {self, name, code, code}); };
    const auto property = [&](u32 name, u32 code) { call(rt, ctx, 0x08B86FB0u, {self, name, code}); };
    property(0x08C9B810u, 0x088359E0u);
    property(0x08C9B82Cu, 0x0883728Cu);
    property(0x08C9B840u, 0x0883712Cu);
    method(0x08C9B854u, 0x08835C58u);
    method(0x08C9B85Cu, 0x08835E1Cu);
    method(0x08C9B86Cu, 0x08835F04u);
    method(0x08C9B87Cu, 0x08835F8Cu);
    method(0x08C9B88Cu, 0x08836014u);
    method(0x08C9B8A4u, 0x0883609Cu);
    method(0x08C9B8BCu, 0x088362A0u);
    method(0x08C9B8CCu, 0x08836538u);
    method(0x08C9B8DCu, 0x08836294u);
    method(0x08C9B8ECu, 0x0883652Cu);
    method(0x08C9B8FCu, 0x08837120u);
    method(0x08C9B90Cu, 0x08836288u);
    method(0x08C9B920u, 0x08836520u);
    method(0x08C9B934u, 0x0883627Cu);
    method(0x08C9B948u, 0x08836514u);
    method(0x08C9B95Cu, 0x08837114u);
    property(0x08C9B970u, 0x08836844u);
}

} // namespace shape_batch_26
} // namespace gt::game

#define SHAPE26(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_26::name, gt::ReturnKind::kind)
SHAPE26(0x08A22E38u, func_08A22E38, Void);
SHAPE26(0x08836544u, func_08836544, Void);
