// Main-session batch 333: a state-machine method written from `tools.disasm` (structured C, not an emitter draft).
//
// 0x08BD8780 is a virtual method of the 0x16C-byte state object built by func_0890A188 (its slot at +0x30 is this
// function; the object's own vtable is 0x08CC5588). `this` at +0 holds a vtable and +4 holds a state word the method
// dispatches on: 0 processes one step, 0xF5 advances a prepared frame and 0x144 retries it; any other value returns.
// The body is dominated by the standard library's refcounted strings (COW rep 12 bytes before the data, empty rep
// 0x08D75298) and shared objects (use count at +4, weak count at +8, virtual slots 8 and 0xC), plus the object's
// shared_ptr members at 0x20, 0x40, 0x44, 0x140, 0x148, 0x150, 0x15C, 0x164 and 0x168. The recurring blocks are
// modelled with the helpers below (single-threaded ll/sc == plain load/store; the harness never preempts inside one).
//
// Fixed against the asm after the fuzzer found it DIFFERENT (batch 333 draft): func_08BD7828 and 0x089624EC are real calls (not
// inlined), the shared_ptr releases re-read the frame slots the asm re-reads after a call, s4 / s0 are the values the asm keeps in
// registers across calls, +0xE8 reaches +0x74 in a delay slot, calls pass a0-a3 and leave v0 / v1 / a1 as the callee left them,
// and the method has no result (Void). Verified by hand-built synthetic cases (config/synth_corpus/08BD8780.txt): the early state
// returns, the 0x144 retry with an empty box and the 0xF5 exits before the first read; the state 0 body and the 0xF5 body past the
// first read need the game's object registry and pool allocator and are not reached.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BD8780 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call the way the original makes it: the arguments are written to a0-a3 / t0-t3 first, and v0, v1 and a1 are
// left as the callee left them (a1 is caller-saved, but the next call of the original reads it when it sets no a1).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 / v0 hold the table and the slot target like the original.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}

// One reference-count step of a shared object (`ll/sc` increment of the use count at `address`, single-threaded here).
// Leaves v1 = the address and v0 = the new count, as the emitted loop leaves them.
u32 count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    const u32 next = old + 1u;
    ctx.gpr[3] = address;
    ctx.gpr[2] = next;
    put(rt, address, next);
    return next;
}

// The `ll/sc` decrement: leaves a0 = the old value, v1 = the address, v0 = 1 (the successful `sc`); true when the old
// value was 1, i.e. the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// A shared object's release: the use count goes down; at zero the virtual slot 8 runs, then the weak count goes down
// and at zero slot 0xC runs (a0 = the object for both). A null control block does nothing.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (count_down(rt, ctx, object + 4u)) {
        (void)call_virtual(rt, ctx, object, 8u, {object});
        if (count_down(rt, ctx, object + 8u)) (void)call_virtual(rt, ctx, object, 0xCu, {object});
    }
}

// The inlined shared_ptr copy assignment: the object word is stored unconditionally, the control word only when it
// changes. `pre_ref` reproduces the assignment whose first use-count increment sits before the self-assignment test
// (the object's +0x140 / +0x148 members); the other one increments after it.
void assign_shared(Runtime &rt, AllegrexContext &ctx, u32 object_address, u32 control_address, u32 new_object,
                   u32 new_control, bool pre_ref) {
    const u32 old_control = word(rt, control_address);
    if (pre_ref) {  // `lw a0, 0x15C(s2); addiu a1, s2, 0x140`: the inlined operator= takes (object, this) in a0 / a1
        ctx.gpr[4] = new_object;
        ctx.gpr[5] = object_address;
    }
    put(rt, object_address, new_object);
    if (pre_ref && new_control != 0u) (void)count_up(rt, ctx, new_control + 4u);
    if (new_control == old_control) return;
    if (new_control != 0u) (void)count_up(rt, ctx, new_control + 4u);
    if (old_control != 0u) release_shared(rt, ctx, old_control);
    put(rt, control_address, new_control);
}

// The release of a COW string cell: nothing when data - 0xC is the shared empty rep `empty`, otherwise the reference
// count at data - 4 goes down and, when it is no longer positive, the rep is destroyed by `dispose`(data - 0xC, flag).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag, u32 empty, u32 dispose) {
    if (data - 0xCu == empty) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<std::int32_t>(references) <= 0) (void)call(rt, ctx, dispose, {data - 0xCu, flag});
}

// The shared_ptr the object at +0x40 reports: *(this->0x40) = this->0x140 with the standard assignment copy step.
void store_output_shared(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 holder = word(rt, self + 0x40u);
    assign_shared(rt, ctx, holder, holder + 4u, word(rt, self + 0x140u), word(rt, self + 0x144u), false);
}

} // namespace
} // namespace big_08BD8780
} // namespace gt::game


#define BIG_08BD8780(address, name, kind) GT_DECOMP(address, gt::game::big_08BD8780::name, gt::ReturnKind::kind)
// A virtual method with no result: every exit leaves a scratch v0 (the last ll/sc success flag or callee answer), never a value.
