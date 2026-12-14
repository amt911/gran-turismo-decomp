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

// func_088FED3C(this = a0): func_088FE308(this), then func_08963418(&result, &{0x03200000, 0x05A00000}) answers two
// (value, shared object) pairs that are assigned to the holders at this[0] + 0x10 and + 0x18; the temporaries are
// released and the byte this + 0xB is set. v0 = 1.
void func_088FED3C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    for (unsigned i = 0; i < 5u; ++i) put(rt, frame.at(0x20u + 4u * i), ctx.gpr[16u + i]);
    put(rt, frame.at(0x34u), ctx.gpr[31]);

    const u32 self = ctx.gpr[4];
    ctx.gpr[20] = self;
    call(rt, ctx, 0x088FE308u, {self});

    const u32 target = word(rt, self);
    ctx.gpr[16] = target;
    put(rt, frame.at(0u), 0x03200000u);
    ctx.gpr[2] = 0x05A00000u;
    put(rt, frame.at(4u), 0x05A00000u);
    call(rt, ctx, 0x08963418u, {frame.at(8u), frame.at(0u)});

    const u32 holders = target + 0x10u;
    ctx.gpr[18] = holders;
    const u32 first_value = word(rt, frame.at(8u));
    const u32 first_current = word(rt, target + 0x14u);
    const u32 first_object = word(rt, frame.at(0xCu));
    const u32 first_cell = target + 0x14u;
    ctx.gpr[17] = first_object;
    ctx.gpr[19] = first_cell;
    ctx.gpr[3] = first_current;
    ctx.gpr[2] = first_value;
    put(rt, target + 0x10u, first_value);
    if (first_object != first_current) {
        if (first_object != 0u) count_up(rt, ctx, first_object + 4u);
        const u32 old_object = word(rt, first_cell);
        ctx.gpr[16] = old_object;
        if (old_object != 0u) release_shared(rt, ctx, old_object);
        put(rt, first_cell, first_object);
    }

    const u32 second_value = word(rt, frame.at(0x10u));
    const u32 second_current = word(rt, holders + 0xCu);
    const u32 second_object = word(rt, frame.at(0x14u));
    const u32 second_cell = holders + 0xCu;
    ctx.gpr[16] = second_object;
    ctx.gpr[19] = second_cell;
    ctx.gpr[3] = second_current;
    ctx.gpr[2] = second_value;
    put(rt, holders + 8u, second_value);
    u32 second_temporary = second_object;
    if (second_object != second_current) {
        if (second_object != 0u) count_up(rt, ctx, second_object + 4u);
        const u32 old_object = word(rt, second_cell);
        ctx.gpr[17] = old_object;
        if (old_object != 0u) release_shared(rt, ctx, old_object);
        put(rt, second_cell, second_object);
        second_temporary = word(rt, frame.at(0x14u));
        ctx.gpr[16] = second_temporary;
    }

    ctx.gpr[3] = second_temporary + 4u;
    if (second_temporary != 0u) release_shared(rt, ctx, second_temporary);
    const u32 first_temporary = word(rt, frame.at(0xCu));
    ctx.gpr[16] = first_temporary;
    ctx.gpr[3] = first_temporary + 4u;
    if (first_temporary != 0u) release_shared(rt, ctx, first_temporary);

    ctx.gpr[2] = 1u;
    rt.memory().store8(self + 0xBu, 1u);
    ctx.gpr[31] = word(rt, frame.at(0x34u));
    for (unsigned i = 0; i < 5u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x20u + 4u * i));
}

// func_08B30660(this = a0, a1, offset = a2:a3, data = t0, size = t1, t2, flag = t3; stack: byte, byte pointer):
// a read-or-write request. With the stack byte set it goes straight to func_08B30538; otherwise func_08B2F704 is asked
// first, and then a message built on the stack is sent through the import 0x08C7AEC0 on the handle this[3]; on success
// the offset is noted in the first free of 16 slots at this + 0x95B8. v0 = v1 = the answer.

} // namespace
} // namespace new_batch_main_3582_f1
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3582_f1::name, gt::ReturnKind::kind)
NEWM(0x088FED3Cu, func_088FED3C, Word);
