// New batch main-114 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the
// differential gate (unverified: Claude runs the gates afterwards).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_114_p8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The intrusive reference counts of the engine's smart pointers: strong count at +4, weak count at +8 of the control block, the
// dispose virtual at vtable +8 and the destroy virtual at vtable +0xC. An `ll/sc` pair is a plain read-modify-write here and leaves v0 = 1
// (the sc result, or the `addiu v0, zero, 1` in the branch's delay slot).
void retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}
void drop(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    u32 old = word(rt, control + 4u);
    put(rt, control + 4u, old - 1u);
    ctx.gpr[2] = 1u;
    if (old != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    old = word(rt, control + 8u);
    put(rt, control + 8u, old - 1u);
    ctx.gpr[2] = 1u;
    if (old != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}
// Replaces the control block held at `slot`: the new one is retained first, the old one dropped, then the slot is stored.
void assign_control(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 control) {
    retain(rt, ctx, control);
    const u32 old = word(rt, slot);
    drop(rt, ctx, old);
    put(rt, slot, control);
}

// 0x08863348 (a0 = object, a1, a2 = key words): when 0x089624FC(object + 0x44BC) is 0, builds the pair of smart pointers with
// 0x08963418 and stores them at +0x44BC/+0x44C0 and +0x44C4/+0x44C8 (replacing the controls held there), then drops the temporaries.

// 0x089A2C00 (a0 = phase, a1 = key): the static initialiser/finaliser of a module. Only key 0xFFFF acts: phase 1 registers the module's
// 0x14 named entries, phase 0 tail calls the finaliser 0x08B28DC4(0x08CF4950). v0 = 0xFFFF for other phases or another key,
// else the last call's result.
struct NamedEntry {
    u32 source;
    u32 name;
    u32 label;
    u32 slot;
};
void func_089A2C00(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    static const NamedEntry entries[] = {
        {0x08C8C5E8u, 0x08CF4938u, 0x08CA4C08u, 0x68u}, {0x08C8C5E0u, 0x08CF4928u, 0x08CA4C14u, 0x60u},
        {0x08C8C5D8u, 0x08CF4918u, 0x08CA4C28u, 0x58u}, {0x08C8C5D0u, 0x08CF4908u, 0x08CA4C38u, 0x50u},
        {0x08C8C5C8u, 0x08CF48F8u, 0x08CA4C4Cu, 0x48u}, {0x08C8C5C0u, 0x08CF48E8u, 0x08CA4C50u, 0x40u},
        {0x08C8C5B8u, 0x08CF48D8u, 0x08CA4C58u, 0x38u}, {0x08C8C5B0u, 0x08CF48C8u, 0x08CA4C6Cu, 0x30u},
        {0x08C8C5A8u, 0x08CF48B8u, 0x08CA4C74u, 0x28u}, {0x08C8C5A0u, 0x08CF48A8u, 0x08CA4C8Cu, 0x20u},
        {0x08C8C598u, 0x08CF4898u, 0x08CA4CA0u, 0x18u}, {0x08C8C590u, 0x08CF4888u, 0x08CA4CB4u, 0x10u},
        {0x08C8C588u, 0x08CF4878u, 0x08CA4CCCu, 0x08u}, {0x08C8C580u, 0x08CF4868u, 0x08CA4CE0u, 0x00u},
    };
    GuestFrame frame(ctx, 0x80u);
    ctx.gpr[2] = 1u;
    if (phase != 1u) {
        // 0x089A2F7C `ori v0, zero, 0xFFFF` is the delay slot of `bnez a0`, so it runs on both paths (phase 0 and the others).
        ctx.gpr[2] = 0xFFFFu;
        if (phase != 0u) return;
        if (key != 0xFFFFu) return;
        tail_call(ctx, 0x08B28DC4u, {0x08CF4950u});
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (key != 0xFFFFu) return;
    call(rt, ctx, 0x08B28DCCu, {0x08CF4950u});
    call(rt, ctx, 0x08B2095Cu, {0x08CF4948u, 0x08C8C55Cu, 3u});
    call(rt, ctx, 0x08A92114u, {0x08CF484Cu, 0x08CA4BFCu, 0x190u, 0x089A2B64u, 0x089A4AD8u, 0x089A2B88u});
    call(rt, ctx, 0x0897D534u, {0x08CF483Cu, 0x08CA4BFCu, 0x089A4C9Cu, 0x089A4C58u});
    for (const NamedEntry &entry : entries) {
        const u32 low = word(rt, entry.source);
        const u32 high = word(rt, entry.source + 4u);
        put(rt, frame.at(entry.slot), low);
        put(rt, frame.at(entry.slot + 4u), high);
        call(rt, ctx, 0x08BF5AC0u, {entry.name, entry.label, frame.at(entry.slot), 0x08CF483Cu});
    }
}

// 0x088627F4 (a0 = object): when the world at object[0] + 0x3F80 passes the two checks, builds the three transforms (sp, sp+8, sp+0x10),
// then for each of the byte-swapped count of entries at the record's +0xD8 builds two 0x30-byte slots, runs 0x08862150 and destroys them;
// v0 = 0 when a check fails or an entry fails, else the result of 0x088622CC (a failed entry leaves 0).

// The engine's null check on a smart pointer dereference: 0x08A5BB7C(message) when the pointer is null (the code goes on afterwards).
void check_not_null(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}
// The copy loop of 0x08C23B9C: the elements of a vector of 12-byte records (begin at `list`, end at list + 4) are assigned (holder reset
// 0x08A5BAD8 on the record's +8 field) from the words of the destination array, skipping a field that already is that word. The count
// is recomputed each time: (end - begin) >> 2, times 0xAAAAAAAB (an exact division by 3).
void assign_records(Runtime &rt, AllegrexContext &ctx, u32 list, u32 begin, u32 end, u32 destination) {
    u32 offset = 0;
    u32 index = 0;
    for (;;) {
        const u32 count = (static_cast<u32>(static_cast<s32>(end - begin) >> 2)) * 0xAAAAAAABu;
        const u32 field = begin + offset + 8u;
        offset += 0xCu;
        const bool more = index < count;
        index++;
        if (!more) break;
        if (field != destination) {
            call(rt, ctx, 0x08A5BAD8u, {field, word(rt, destination)});
            end = word(rt, list + 4u);
            begin = word(rt, list);
        }
        destination += 4u;
    }
}

// 0x08C23B9C (a0 = object, a1 = target): builds a new 0x34-byte node from the object's member at +8, then copies the two record lists of
// it (at +0x24 and +0x18) into the target's arrays, and finally registers a derived 0x1C-byte holder with the target.

// 0x0888C2B8 (a0 = object, a1 = key): copies the placement entries of the list at +0x10 to the object at +4, resets the mode at +0x1C,
// then sets up the per-slot state; v0 = the result of the last call (0x088936A4).

} // namespace
} // namespace new_batch_main_114_p8
} // namespace gt::game

#define NEW114(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_114_p8::name, gt::ReturnKind::kind)
NEW114(0x089A2C00u, func_089A2C00, Word);
