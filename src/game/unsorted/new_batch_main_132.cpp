// New batch main-132 (main session): large functions emitted by the recompiler that no src/ file defines. Written by hand from
// `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate. The helpers cover the idioms the
// bodies repeat: the guest call that leaves v0/v1/f0 as the callee left them, the compiler's virtual call, the inlined
// intrusive-counted release (use count at +4, weak count at +8, virtual dispose at +8 and destroy at +0xC) and the inlined
// copy-on-write string release.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_132 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its result.
struct Env {
    Runtime &rt;
    AllegrexContext &ctx;

    u32 call(u32 target, std::initializer_list<u32> arguments = {}) {
        ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
        return ctx.gpr[2];
    }
    // The callee's v0/v1/f0 stay in the context, as after the original's `jal`.
    GuestResult call_keep(u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
        const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        return result;
    }
    // The compiler's virtual call: the callee is the word at `offset` of the table at *object.
    GuestResult vcall(u32 object, u32 offset, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
        const u32 table = word(rt, object);
        const u32 function = word(rt, table + offset);
        ctx.gpr[2] = table;
        return call_keep(function, arguments, floats);
    }
    u32 w(u32 address) { return word(rt, address); }
    void set(u32 address, u32 value) { put(rt, address, value); }
    u32 byte(u32 address) { return rt.memory().load8(address); }
    void set_byte(u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
    float f(u32 address) { return float_at(rt, address); }
    // The null-object assert before a dereference: the message at a0.
    void check(u32 pointer, u32 message) {
        if (pointer == 0u) call(0x08A5BB7Cu, {message});
    }
    // The inlined release of an intrusive-counted block (ll/sc loops on the use count at +4 and the weak count at +8).
    void release_counted(u32 block) {
        if (block == 0u) return;
        const u32 uses = w(block + 4u);
        set(block + 4u, uses - 1u);
        ctx.gpr[2] = 1u;
        if (uses != 1u) return;
        vcall(block, 8u, {block});
        const u32 weaks = w(block + 8u);
        set(block + 8u, weaks - 1u);
        ctx.gpr[2] = 1u;
        if (weaks != 1u) return;
        vcall(block, 0xCu, {block});
    }
    // The inlined copy-on-write string release: the data pointer is the representation + 0xC; the shared empty
    // representation is never touched, else the count at data - 4 goes through 0x08B60804 and a non-positive answer frees it.
    void release_string(u32 data, u32 empty, u32 free_function, u32 allocator) {
        const u32 representation = data - 0xCu;
        if (representation == empty) return;
        const u32 left = call(0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) > 0) return;
        call(free_function, {representation, allocator});
    }
    // 0x08A5B9EC on the slot at `address` (the smart pointer's release).
    void release_slot(u32 address) { call(0x08A5B9ECu, {address}); }
};

constexpr u32 kEmptyRepresentation = 0x08D74FD0u;

// 0x088B0C18 (a0 = state object): drives the object's list cursor. In state 0 or 0xDF it asks the list object at +0x38 (vtable
// +8 / +0xC / +0x10 / +0x30) for the current entry, keeps the entry's counted pointer at +0x50/+0x54 and walks the entries
// until one yields a name (+0x58) or the cursor ends; the handle built at sp+0x10 is released at the end. v0 is not
// meaningful (the original leaves the last release's).


// 0x088BEC3C (a0 = controller): returns the speed factor in f0 (1.0 when the body's mode byte is 4). The body at +0x24 keeps a gear
// index byte at +0x11 that steps toward the target the object at +0x1C reports (limit, compared with the speed value read through
// 0x088DF13C); once the lateral distance to the path point is inside the allowed reach the mode byte at +0x12 advances (3 or 4) and
// the factor stays 1.0; the result is scaled by the tuning word at +0x40.

// 0x08B5D788 (a0 = registry, a1 = owner word): the module's static initialiser. Clears the two 14-word tables, publishes the
// registry's fields, then builds each singleton in .bss (vtable word, count 1, zeroed members), registers it through 0x08B5D3DC
// under its id word and finally stores each singleton at the registry slot 0x08B5C2B0 finds for its id. v0 is the address of the
// last slot written.


// 0x088DD144 (a0 = world, a1 = car index, a2 = value, a3 = "held" flag byte, t0 = second flag byte): refreshes one car slot
// (760-byte records at world+0xC0): picks the action from the controller's mode (0x088D6358), updates the slot's state through
// 0x088E7F.. / 0x088E8A44, mirrors the result into the entry holder's virtuals (+0x24 / +0x30 / +0x34 / +0x44) and then runs the
// follow-up hooks. v0 is the last call's.


} // namespace
} // namespace new_batch_main_132
} // namespace gt::game

#define NEW132(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_132::name, gt::ReturnKind::kind)
