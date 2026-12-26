// Hot batch 144: shapes no route reaches, decompiled once as a parameterised wrapper and instanced for every member of
// their family (rows from tools.family_rows), verified by synthetic cases; written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_144 {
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

// handle_from(out, -, key, ...) with the member's lookup and maker: found = lookup(key); out = {0, 0, byte 0}; when
// found, maker(out, found, 0) (a3 as it came). Returns out.
void handle_from(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t lookup, std::uint32_t maker) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t found = call_set(rt, ctx, lookup, {ctx.gpr[6]}).v0;
    ctx.gpr[4] = out;
    ctx.gpr[5] = found;
    ctx.gpr[6] = 0u;
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    rt.memory().store8(out + 8u, 0u);
    if (found != 0u) call_set(rt, ctx, maker, {out, found, 0u});
    ctx.gpr[2] = out;
}

// name_reset(this): *this = 0x08CCD990, then the shared string whose data pointer is at +4 released (libstdc++
// copy-on-write: unless it is the empty rep 0x08D74FD0, func_08B60804(&count, -1), and func_08B8542C(rep, sp) when the
// old count was not positive). v0 is the vtable on the early return.
void name_reset(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t text = word(rt, self + 4u);
    const std::uint32_t rep = text - 0xCu;
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[6] = self;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<std::int32_t>(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
}

// release_and_destroy(this, ...) with the member's vtable and base destructor: *this = vtable; when the holder at
// this + 0x14 has an object (+4), its first virtual runs with (object, this->+0x14), then the object and
// +0x14 are cleared; then the base destructor (tail call).
void release_and_destroy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t destroy) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t holder = self + 0x14u;
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
    const std::uint32_t object = word(rt, holder + 4u);
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object != 0u) {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t table = word(rt, object);
        ctx.gpr[3] = table;
        call_set(rt, ctx, word(rt, table), {object, word(rt, self + 0x14u)});
        put(rt, holder + 4u, 0u);
        put(rt, self + 0x14u, 0u);
    }
    tail_call(ctx, destroy, {self});
}

} // namespace

} // namespace hot_batch_144
} // namespace gt::game

#define HOT144(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_144::name, gt::ReturnKind::kind)
