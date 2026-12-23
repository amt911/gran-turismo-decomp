// Main-session batch 3582: functions no route reaches, drafted for the formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3582_f1 {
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

// func_08B30660(this = a0, a1, offset = a2:a3, data = t0, size = t1, t2, flag = t3; stack: byte, byte pointer):
// a read-or-write request. With the stack byte set it goes straight to func_08B30538; otherwise func_08B2F704 is asked
// first, and then a message built on the stack is sent through the import 0x08C7AEC0 on the handle this[3]; on success
// the offset is noted in the first free of 16 slots at this + 0x95B8. v0 = v1 = the answer.

} // namespace
} // namespace new_batch_main_3582_f1
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3582_f1::name, gt::ReturnKind::kind)
