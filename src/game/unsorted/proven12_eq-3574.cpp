// Main-session batch 3574: functions no route reaches, structured C from tools.disasm, to be verified by proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3574_p12 {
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
void func_08A58634(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 member = self + 0x18u;
    const u32 text = frame.at(4u);
    ctx.gpr[21] = destination;
    ctx.gpr[20] = member;
    ctx.gpr[18] = self;
    u32 source = word(rt, self + 0x14u);
    ctx.gpr[16] = source;
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    ctx.gpr[19] = text;
    const u32 length = virtual_call(rt, ctx, source, 0x120u);
    ctx.gpr[16] = length;
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    ctx.gpr[17] = block;
    call(rt, ctx, 0x08A56018u, {block, 0u, length, 0u, 0u});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A5BAB8u, {text, frame.at(0u)});
    const u32 made = word(rt, frame.at(4u));
    ctx.gpr[5] = made;
    if (member != text) call(rt, ctx, 0x08A5BAD8u, {member, made});
    call(rt, ctx, 0x08A5B9ECu, {text});
    u32 target = word(rt, self + 0x1Cu);
    ctx.gpr[2] = target;
    ctx.gpr[17] = target;
    if (target == 0u) {
        source = word(rt, self + 0x18u);
        ctx.gpr[16] = source;
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF7A0u});
        target = word(rt, source + 0xCu);
        ctx.gpr[17] = target;
    }
    source = word(rt, self + 0x14u);
    ctx.gpr[16] = source;
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 size = virtual_call(rt, ctx, source, 0x120u);
    call(rt, ctx, 0x08B79A88u, {target, destination, size});
    source = word(rt, self + 0x14u);
    ctx.gpr[16] = source;
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 copied = virtual_call(rt, ctx, source, 0x120u);
    ctx.gpr[2] = destination + ((copied + 0xFu) & ~0xFu);
}

// 0x089E02C4 (a0 = settings, a1 = object, a2 = source, a3 = argument of the object's virtual +0x110): sets the object up.

// 0x08A4F8B4 (a0 = object, a1 = handle, a2 = option): a non-zero a2 makes one call; else a parameter block is picked from a table.

// 0x08862150 (a0 = owner, a1 = slot index): builds the request of the slot's 392-byte record and submits it.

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
} // namespace new_batch_main_3574_p12
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3574_p12::name, gt::ReturnKind::Word)
NEWM(0x08A58634u, func_08A58634);
