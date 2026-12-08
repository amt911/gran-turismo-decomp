// New batch main-3479 (draft, for formal proof with tools.equiv). Structured C from tools.disasm.
// Skipped (not drafted): 0892FDA0 (jump table), 08B57F2C (VFPU), 088809E8 (ll/sc atomics),
// 08A09DD0 and 08A09648 (container loops with movz), 08B46AA0 (long call sequence with stack buffers).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3479_p17 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// 08873634: constructor. Sets the vtables, builds a 0x170-byte object, installs it at self+0x5C,
// runs the once-only init of the shared table at 0x08D75398, then tail-calls 08872548(object, self+0xC).
void func_08873634(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = self + 0x0Cu;
    const u32 slot = self + 0x5Cu;
    {
    // The frame lives until the tail call's delay slot restores sp (asm: addiu $sp in the j delay slot),
    // so 08872548 runs with the caller's sp, not this function's.
    GuestFrame frame(ctx, 0x20u);

    call(rt, ctx, 0x0887E1E0u, {self});
    call(rt, ctx, 0x08AF464Cu, {member});
    put(rt, self, 0x08CBFA00u);
    put(rt, self + 0x0Cu, 0x08CBFA2Cu);
    const u32 obj = call(rt, ctx, 0x08B62344u, {0x170u});
    put(rt, obj, 0u);
    put(rt, obj + 4u, 0u);
    call(rt, ctx, 0x0890B2F4u, {obj + 8u});

    const u32 v3 = obj + 0x24u;
    const u32 table_flag = 0x08D75398u;
    const u32 vt_b = 0x08D753ACu;
    const u32 name_a1 = 0x08D75298u + 0xCu;

    put_float(rt, obj + 0x14u, std::bit_cast<float>(0x40400000u));
    put(rt, obj + 0x10u, 0u);
    put(rt, v3, 0u);
    put_float(rt, v3 + 8u, std::bit_cast<float>(0x3F800000u));
    put(rt, v3 + 0xCu, 0u);
    const u32 f_a2 = word(rt, v3 + 8u);
    const u32 f_a3 = word(rt, v3 + 0xCu);
    put(rt, v3 + 0x20u, (word(rt, v3 + 0x20u) >> 3) << 3);
    put(rt, v3 + 0x10u, f_a2);
    put(rt, v3 + 0x14u, f_a3);
    put_float(rt, v3 + 4u, std::bit_cast<float>(0x3F800000u));
    put(rt, v3 + 0x18u, f_a2);
    put(rt, v3 + 0x1Cu, f_a3);
    put(rt, obj + 0x100u, (word(rt, obj + 0x100u) >> 4) << 4);
    put(rt, obj + 0x10Cu, name_a1);
    put(rt, obj + 0x104u, name_a1);
    put(rt, obj + 0x108u, name_a1);
    rt.memory().store8(obj + 0x74u, 0u);
    put(rt, obj + 0x18u, 0u);
    put(rt, obj + 0x18u + 8u, 0u);
    put(rt, obj + 0x18u + 4u, 0u);
    put(rt, v3 + 0x20u, word(rt, v3 + 0x20u) | 4u);
    put(rt, slot, obj);

    if (signed_byte(rt, table_flag) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {table_flag}) != 0) {
            put(rt, vt_b, 0x08CBFA60u);
            call(rt, ctx, 0x08B64494u, {table_flag});
        }
    }
    put(rt, slot + 4u, vt_b);

    call_indirect(rt, ctx, 0x08AF4468u, {member}, {std::bit_cast<float>(0x3F800000u)});
    call_indirect(rt, ctx, 0x08AF4470u, {member}, {std::bit_cast<float>(0x43480000u)});
    call_indirect(rt, ctx, 0x08AF4460u, {member}, {std::bit_cast<float>(0x3FE1E1E2u)});
    }

    call(rt, ctx, 0x08872548u, {word(rt, slot), member});
}

// 08B8F4B0: once-only setup of six guarded static tables (guard bytes at 0x08D75148, 0x08D75158, 0x08D74FF0,
// 0x08D75150, 0x08D75138, 0x08D75140; init = 0x08B6441C, register = 0x08B64494). Returns the
// last table's address, or 0 when the last guard's init failed.

}  // namespace
}  // namespace new_batch_main_3479_p17
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3479_p17::name, gt::ReturnKind::kind)
NEW3(0x08873634u, func_08873634, Word);
