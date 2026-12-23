// Main-session batch 3582: functions no route reaches, drafted for the formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3582_p47 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A jal with the argument registers set as the original sets them; v0 / v1 / f0 stay as the callee left them.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) ctx.gpr[reg++] = argument;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `v1 = object[0]; v0 = v1[slot]; jalr v0` with a0 = object.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    call(rt, ctx, function, {object});
}

// The `ll/sc` steps of a reference count (single-threaded here): v1 = the word's address, v0 = the successful `sc`.
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}

// One use of a shared object goes away: use count (+4), at zero slot 8, then the weak count (+8), at zero slot 0xC.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_slot(rt, ctx, object, 8u);
    if (!count_down(rt, ctx, object + 8u)) return;
    call_slot(rt, ctx, object, 0xCu);
}

// func_088FED3C(this = a0): func_088FE308(this), then func_08963418(&result, &{0x03200000, 0x05A00000}) answers two
// (value, shared object) pairs that are assigned to the holders at this[0] + 0x10 and + 0x18; the temporaries are
// released and the byte this + 0xB is set. v0 = 1.

} // namespace
} // namespace new_batch_main_3582_p47
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3582_p47::name, gt::ReturnKind::kind)
