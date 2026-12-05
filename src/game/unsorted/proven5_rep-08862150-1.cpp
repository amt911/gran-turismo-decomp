// Main-session batch 3574: functions no route reaches, structured C from tools.disasm, to be verified by proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3574_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct call: v0, v1 and f0 are afterwards the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` with a0 = object.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + slot), {object});
}
// ll / addiu / sc: returns the value before the change.
u32 atomic_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (int i = 0; i < 8; ++i) saved[i] = c.gpr[16 + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (int i = 0; i < 8; ++i) ctx.gpr[16 + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// 0x08A58634 (a0 = object, a1 = destination): copies a name into the object, then the data to a1; v0 = a1 + the size rounded to 16.

// 0x089E02C4 (a0 = settings, a1 = object, a2 = source, a3 = argument of the object's virtual +0x110): sets the object up.

// 0x08A4F8B4 (a0 = object, a1 = handle, a2 = option): a non-zero a2 makes one call; else a parameter block is picked from a table.

// A direct call made with the caller's $a0-$a3 and $t0-$t1 as they stand now: the callee sees them, afterwards
// v0, v1 and f0 are the callee's and $a1 is the callee's own last value (GuestResult::a1), which the next call reads.
u32 call_held(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const GuestResult result = call_guest(rt, ctx, target,
                                          {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9]}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// 0x08862150 (a0 = owner, a1 = slot index): builds the request of the slot's 392-byte record and submits it.
void func_08862150(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    const u32 owner = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    ctx.gpr[20] = owner;
    ctx.gpr[16] = slot;
    const u32 root = word(rt, owner);
    const u32 holder = word(rt, root + 0x3F50u);
    const u32 base = word(rt, holder);
    const u32 record = base + slot * 392u;
    ctx.gpr[17] = record;
    ctx.gpr[4] = root + 0x401Cu;
    ctx.gpr[6] = holder;
    ctx.gpr[7] = base;
    const u32 found = call_held(rt, ctx, 0x08866434u);
    ctx.gpr[19] = found;
    ctx.gpr[4] = record;
    const u32 kind = call_held(rt, ctx, 0x0885D5B0u);
    put(rt, frame.at(0u), slot);
    ctx.gpr[18] = kind;
    const u32 flag = rt.memory().load8(record + 0x15u);
    rt.memory().store8(frame.at(0xAu), static_cast<std::uint8_t>(kind));
    put(rt, frame.at(4u), flag != 0u ? 1u : 0u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = record + 4u;
    call_held(rt, ctx, 0x08866654u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = record;
    call_held(rt, ctx, 0x088666B4u);
    const u32 byte_value = word(rt, record + 0x28u);
    rt.memory().store8(frame.at(0xBu), static_cast<std::uint8_t>(byte_value));
    const u32 low = word(rt, record + 0x38u);
    const u32 high = word(rt, record + 0x3Cu);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x14u), high);
    put(rt, frame.at(0x18u), word(rt, record + 0x18u));
    // The loop at 0x08862208 stores 0xFF at frame+0x20 and frame+0x21 and leaves $a1 = frame+0x22 (= $a3).
    rt.memory().store8(frame.at(0x20u), 0xFFu);
    rt.memory().store8(frame.at(0x21u), 0xFFu);
    ctx.gpr[5] = frame.at(0x22u);
    ctx.gpr[6] = 0xFFFFFFFFu;
    ctx.gpr[7] = frame.at(0x22u);
    if (rt.memory().load8(record + 0x15u) != 0u) {
        rt.memory().store8(frame.at(8u), 0u);
        rt.memory().store8(frame.at(9u), 0u);
    } else {
        rt.memory().store8(frame.at(9u), 1u);
        rt.memory().store8(frame.at(8u), 1u);
    }
    ctx.gpr[4] = record;
    const u32 extent = call_held(rt, ctx, 0x0885D54Cu);
    ctx.gpr[16] = extent;
    put(rt, record + 0x4Cu, 2u);
    const u32 queue = call_held(rt, ctx, 0x08866174u);
    ctx.gpr[5] = queue;
    ctx.gpr[4] = found;
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[7] = extent;
    ctx.gpr[8] = kind;
    ctx.gpr[9] = record + 0x58u;
    call_held(rt, ctx, 0x088661B8u);
    const u32 target = word(rt, word(rt, owner) + 0x5ACu);
    ctx.gpr[16] = target;
    const u32 again = call_held(rt, ctx, 0x08866174u);
    ctx.gpr[4] = target;
    ctx.gpr[5] = found;
    ctx.gpr[6] = again;
    ctx.gpr[7] = 0u;
    const u32 sent = call_held(rt, ctx, 0x088DEA1Cu);
    ctx.gpr[3] = 3u;
    if (sent == 0u) put(rt, record + 0x4Cu, 3u);
}

// Releases a reference-counted control block (use count +4, weak count +8; virtual +8 disposes, +0xC destroys).
void release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (atomic_add(rt, block + 4u, 0xFFFFFFFFu) != 1u) return;
    virtual_call(rt, ctx, block, 8u);
    if (atomic_add(rt, block + 8u, 0xFFFFFFFFu) != 1u) return;
    virtual_call(rt, ctx, block, 0xCu);
}

// 0x08BA9710 (a0 = vector, a1 = first, a2 = last): erases a range of shared pointers (8 bytes each); v0 = first.

// Destroys an array backwards: virtual +0 of every element from `end - size` down to `begin`.
void destroy_array(Runtime &rt, AllegrexContext &ctx, u32 begin, u32 end, u32 size) {
    u32 element = end - size;
    ctx.gpr[17] = begin;
    bool more;
    do {
        ctx.gpr[16] = element;
        virtual_call(rt, ctx, element, 0u);
        more = element != begin;
        element -= size;
        ctx.gpr[16] = element;
    } while (more);
}

// 0x088845A0 (a0 = object): destructor body; releases three owned objects, two member arrays and a shared block (tail call).
} // namespace
} // namespace new_batch_main_3574_p5
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3574_p5::name, gt::ReturnKind::Word)
NEWM(0x08862150u, func_08862150);
