// New batch, main session 869: functions a previous draft got wrong (the gate's register / memory difference is fixed
// against the asm) or that were skipped twice, written by hand as structured C from `tools.disasm`. Draft only: the
// differential gate (fast, sabotage, synthetic) is run by the verifier, not here.
//
// Conventions, as in hot_batch_102: every `call_set` writes the argument registers the original sets before the `jal`
// (a0-a3, t0-t3); the ones it leaves alone keep the caller's value. The delay slot of a `jal` runs BEFORE the call; a
// `bnel` / `beql` / `bc1fl` / `bc1tl` delay slot only runs when the branch is taken; a plain branch's delay slot runs
// on both paths. `v0` (and `v1` / `f0` where a caller reads them) is set as the original leaves it on every exit path.
// The dead stack is not reproduced; the frames callees read or write are (`GuestFrame`, size = the original's
// `addiu sp, sp, -N`). Callee-saved registers are restored (`SavedRegs`) where the original saves them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_869 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The argument registers set as the original sets them: a0-a3, t0-t3 in order.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call(rt, ctx, address, arguments);
}

// Callee-saved registers (s0-s7, fp) as the original's prologue / epilogue save and restore them.
struct SavedRegs {
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx_.gpr[16u + i];
        saved_fp_ = ctx_.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8]{};
    u32 saved_fp_ = 0u;
};

inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline u32 swapped(u32 value) { return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24); }
// The 13-bit signed field the ins / sh pairs carry.
inline s32 sext13(u32 value) { return static_cast<s32>(value << 19) >> 19; }

// ---- 0x08890068 ----
// Applies the load delta (the header's address minus its byte-swapped link address at +4) to the pointer fields of the
// module header and to the three section-record tables it points at, then records the header's new address. Returns 1
// when there was work (a non-zero delta) and 0 when the module sits where it was linked. Every pointer in these tables
// is stored byte-swapped.
u32 swap_relocate(Runtime &rt, u32 address, u32 delta) {
    const u32 value = swapped(word(rt, address)) + delta;
    put(rt, address, swapped(value));
    return value;
}

// ---- 0x0892AB78 ----
// a0 = the object, a1 = a selector 0..0x2C, a2 = a flag: the object's setter switch. When a2 is set and the selector
// is in range, the 45-entry table at 0x08C8A8E0 picks one small setter: a bit of the flag word at +0x20 / +0x24 /
// +0x28 / +0x38, a byte flag at +7, a halfword at +8 / +0xA / +0xC / +0xE, a signed byte at +2, or a bit of the byte at
// +0 together with the 16-bit counter at +4. v0 = the value written; the no-op entries leave v0 alone.

// ---- 0x08890554 ----
// The inverse of func_08890068: undoes the load relocation. The byte-swapped address at +4 is the delta to subtract,
// the field is cleared, and the three tables and the header's pointer fields get the delta removed (the first table
// with 0x10-byte records at +8, the second with 0x20-byte records at +8, the third with 0x20-byte records whose +0x14
// pointer leads to 0x10-byte records of two pointers, plus the record's own +4 / +8 / +0xC / +0x14). Returns 0 when
// the header was not relocated, 1 otherwise.
inline void unswap_sub(Runtime &rt, u32 address, u32 delta) {
    put(rt, address, swapped(swapped(word(rt, address)) + delta));
}

} // namespace
} // namespace new_batch_main_869
} // namespace gt::game

#define MAIN869(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_869::name, gt::ReturnKind::kind)
