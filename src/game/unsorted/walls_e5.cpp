// Seven functions whose originals reach imports that block or have side effects (kernel locks, semaphores, thread waits), so
// the synthetic gate compares them by answering each import itself and checking the import calls of both runs. Hand-written
// from `tools.disasm`.
//
// 0x088D81C4 (a0 = loader object): the loading loop. Each pass runs 0x08B28C44 on +0x6CC and, while +0x14 is set and the byte
// +0x6F8 (quit) is clear, resolves the "crs/..." path, releases the previous shared resource, loads and builds the new one and
// hands it on. Ends when the quit byte is set.
// 0x088DD144 (a0 = race object, a1 = car index, a2 = word, a3 / t0 = flag bytes): sets up the state of one car's slot.
// 0x08862438 (a0 = object, a1 = slot, a2 = request): fills the 80-byte record of a slot (and mirrors it to a second one).
// 0x08862C90 (a0 = object): builds the sub-objects of a screen.
// 0x08874C04 (a0 = object, a1 = loader, a2 = path "name:ext%suffix"): splits the path and stores the file names.
// 0x088FCCCC (a0 = owner, a1 / a2 = words): creates a shared object, then runs a member function or queues it.
// 0x0897BC08 (a0 = object): pushes a `true` on the bit stack at +0x74 and pumps until it is popped.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call(rt, ctx, function, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// One more reference on a non-null control block (ll/sc: v0 = 1 afterwards).
void retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// Drops one reference of a non-null control block: at the last one slot +8 runs, then the weak count +8 drops and at its
// last one slot +0xC runs. v0 = 1 (the `sc`) unless a slot ran last.
void release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 count = word(rt, control + 4u);
    put(rt, control + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, control, 0x08u, {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, control, 0x0Cu, {control});
}

constexpr u32 kNew = 0x08B62344u;
constexpr u32 kLink = 0x08B8E380u;       // shared pointer set-up (&control, object, object)
constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kMemcpy = 0x08B7C830u;
constexpr u32 kEmptyText = 0x08D75298u;

// ---- 0x088DD144 ----
// Byte offset of a car's 760-byte record.
u32 car_offset(u32 index) { return ((index << 7) - (index << 5) - index) << 3; }

// ---- 0x088FCCCC ----

}  // namespace
}  // namespace walls_e5
}  // namespace gt::game

