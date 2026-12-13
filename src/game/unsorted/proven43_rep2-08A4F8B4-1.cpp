// Main-session batch 3574: functions no route reaches, structured C from tools.disasm, to be verified by proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3574_p43 {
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
void func_08A4F8B4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0xD0u);
    const u32 self = ctx.gpr[4];
    const u32 handle = ctx.gpr[5];
    const u32 option = ctx.gpr[6];
    const u32 status = frame.at(0u);
    u32 answer;
    ctx.gpr[19] = self;
    ctx.gpr[18] = handle;
    if (option != 0u) {
        answer = call(rt, ctx, 0x08C7AC90u, {handle, option, 0u, status});
        if (word(rt, status) != 0u) answer = 0u;
    } else {
        constexpr u32 kTable = 0x08CDF64Cu;
        const u32 block = frame.at(4u);
        ctx.gpr[21] = block;
        ctx.gpr[20] = 0x08CE0000u;
        call(rt, ctx, 0x08B36018u, {block, 0u, 0xA8u});
        u32 key = word(rt, kTable + 0x10u);
        // v0, v1 and f0 reach the next call as set here: a callee that leaves them alone hands them back.
        ctx.fpr[0] = std::bit_cast<float>(0x41200000u);
        ctx.gpr[2] = 2u;
        ctx.gpr[3] = kTable;
        put(rt, block, 0x41200000u);
        rt.memory().store16(frame.at(0x1Eu), 2u);
        rt.memory().store16(frame.at(0x18u), 0u);
        rt.memory().store16(frame.at(0x1Au), 0u);
        if (key != 0u) {
            u32 cursor = 0x08CDF670u;
            u32 index = 0u;
            ctx.gpr[16] = cursor;
            ctx.gpr[17] = index;
            ctx.gpr[2] = 0x08CE0000u;
            for (;;) {
                if (call(rt, ctx, 0x08C1CDCCu, {self, key}) == 0u) {
                    const u32 entry = index * 20u + kTable;
                    const u32 third = word(rt, entry + 0xCu);
                    const u32 scale = word(rt, entry + 4u);
                    const u32 first = word(rt, entry);
                    const u32 second = word(rt, entry + 8u);
                    ctx.fpr[0] = std::bit_cast<float>(scale);
                    ctx.gpr[2] = entry;
                    ctx.gpr[3] = first;
                    put(rt, block, scale);
                    rt.memory().store16(frame.at(0x1Eu), static_cast<std::uint16_t>(first));
                    rt.memory().store16(frame.at(0x18u), static_cast<std::uint16_t>(second));
                    rt.memory().store16(frame.at(0x1Au), static_cast<std::uint16_t>(third));
                    break;
                }
                key = word(rt, cursor);
                ++index;
                cursor += 0x14u;
                ctx.gpr[17] = index;
                ctx.gpr[16] = cursor;
                if (key == 0u) break;
            }
        }
        const u32 prepared = call(rt, ctx, 0x08C7AC70u, {handle, block, status});
        answer = 0u;
        if (word(rt, status) == 0u) {
            ctx.gpr[2] = 0u;
            ctx.gpr[3] = 0u;
            answer = call(rt, ctx, 0x08C7ACA0u, {handle, prepared, 0u, status});
            if (word(rt, status) != 0u) answer = 0u;
        }
    }
    ctx.gpr[3] = answer;
    ctx.gpr[2] = answer;
}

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
} // namespace new_batch_main_3574_p43
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3574_p43::name, gt::ReturnKind::Word)
NEWM(0x08A4F8B4u, func_08A4F8B4);
