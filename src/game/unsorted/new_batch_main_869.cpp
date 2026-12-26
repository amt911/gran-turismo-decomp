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

// ---- 0x088800F4 ----
// a0 = the object (whose word at +0x74 is a resource), a1 / a2 = two arguments for the builders. Two probes refuse the
// call (their non-zero answer is returned). Otherwise a local holder is set up (0x08AC26D4), the word at self+0x38 is
// fetched and the tag of a2 selects a builder: MVAR walks it through 0x088852B4, SLOD / TWLM through the string
// helpers, ANIM sets bits 5..7 of a stack word and (when the fetched object is live) builds with it, and anything
// else builds nothing. Every temporary is destroyed (0x08AC26DC); v0 = what the chosen path left (the destructor is an empty function).
void func_088800F4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x80u);
    const u32 self = ctx.gpr[4];
    const u32 argument1 = ctx.gpr[5];
    const u32 argument2 = ctx.gpr[6];
    u32 result = call_set(rt, ctx, 0x08870A38u, {word(rt, self + 0x74u) + 0x3Cu, argument1, argument2});
    if (result != 0u) {
        ctx.gpr[2] = result;
        return;
    }
    result = call_set(rt, ctx, 0x08884788u, {word(rt, self + 0x74u) + 0x28u, argument1, argument2});
    if (result != 0u) {
        ctx.gpr[2] = result;
        return;
    }
    const u32 holder = frame.at(0x14u);
    call_set(rt, ctx, 0x08AC26D4u, {holder, 0u});
    const u32 fetched = call_set(rt, ctx, 0x0886A9A0u, {self, 5u});
    const u32 live = call_set(rt, ctx, 0x08BA4A78u, {fetched});
    const u32 tag = call_set(rt, ctx, 0x08AC2690u, {argument2});
    auto destroy = [&](u32 offset) { call_set(rt, ctx, 0x08AC26DCu, {frame.at(offset)}); };
    u32 value;
    if (tag == 0x4D564152u) {
        call_set(rt, ctx, 0x08AC2730u, {frame.at(4u), argument2, 0u});
        call_set(rt, ctx, 0x08AC2964u, {frame.at(4u), frame.at(0x18u), 0u});
        destroy(4u);
        value = call_set(rt, ctx, 0x088852B4u, {word(rt, self + 0x74u) + 4u, word(rt, frame.at(0x18u))});
    } else if (tag > 0x4D564152u) {
        if (tag == 0x534C4F44u) {
            call_set(rt, ctx, 0x08AC2730u, {frame.at(0xCu), argument2, 0u});
            call_set(rt, ctx, 0x08AC2910u, {frame.at(0xCu), frame.at(0u), 0u});
            destroy(0xCu);
            call_set(rt, ctx, 0x08AC2730u, {frame.at(8u), argument2, 1u});
            call_set(rt, ctx, 0x08AC2964u, {frame.at(8u), frame.at(0x18u), 0u});
            destroy(8u);
            const u32 has_value = byte_u(rt, frame.at(0u));
            const u32 stored = word(rt, frame.at(0x18u));
            const u32 argument = has_value != 0u ? stored : 0xFFFFFFFFu;
            value = call_set(rt, ctx, 0x088852DCu, {word(rt, self + 0x74u) + 4u, argument});
        } else if (tag == 0x54574C4Du) {
            call_set(rt, ctx, 0x08AC2730u, {frame.at(0x10u), argument2, 0u});
            call_set(rt, ctx, 0x08AC2910u, {frame.at(0x10u), frame.at(0u), 1u});
            destroy(0x10u);
            value = call_set(rt, ctx, 0x08885288u, {word(rt, self + 0x74u) + 4u, byte_u(rt, frame.at(0u))});
        } else {
            value = 0x54574C4Du;
        }
    } else if (tag == 0x414E494Du) {
        const u32 object = frame.at(0x1Cu);
        value = word(rt, object);
        if (live != 0u) {
            put(rt, object, (value & ~0xE0u) | 0x20u);
            call_set(rt, ctx, 0x0886F854u, {object, argument1, argument2});
            value = call_set(rt, ctx, 0x0886F894u, {live, object});
        }
    } else {
        value = 0x414E494Du;
    }
    ctx.gpr[2] = value;
    destroy(0x14u);
}

} // namespace
} // namespace new_batch_main_869
} // namespace gt::game

#define MAIN869(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_869::name, gt::ReturnKind::kind)
MAIN869(0x088800F4u, func_088800F4, Word);
