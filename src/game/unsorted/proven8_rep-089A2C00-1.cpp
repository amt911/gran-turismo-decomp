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
