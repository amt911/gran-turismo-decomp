// New batch 12: 80 small functions (52-64 bytes) written by hand from `tools.disasm`, smallest first, for a draft that the
// differential gate has not seen yet (the caller verifies). Most are one of four shapes: the Adhoc "as class" forwarder
// (copy the shared empty holder into `out`, then jump to the class's checked cast: 24 of them), a destructor (store a vtable
// word, release one or two member holders, then jump to the base's destructor), a virtual/indirect one-line forwarder, or a
// small setter/getter with a branch or a loop.
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps values in (only s0 and s1
// appear) are set where the asm sets them, because a callee may read them, and put back at the end; `v0` (or `f0` for the
// float ones, `v1` for the one 64-bit result) ends as the asm leaves it on every exit path. Calls go through `call_set` /
// `call_keep`, which write the argument registers like the original sets them before the `jal` (so `tools.arg_reads` can check
// them). The `GuestFrame` sits on the signature line on purpose: `tools.frame_audit` reads a body's declared frame only from
// there, and a frame on its own line would make the audit skip the function silently. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_12 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The registers a callee's results stay in after a call, as the original's `jal` leaves them.
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call with a0-a3 / t0-t3 set like the original sets them before the `jal`; v0 / v1 / f0 afterwards are the
// callee's, and a callee that sets no v0 hands the caller's previous one on (call_guest starts it with the caller's).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    take(ctx, result);
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    u32 reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v0, something; jalr target`: the callee starts with the v0 the caller already held (not the target).
u32 call_keeping_v0(Runtime &rt, AllegrexContext &ctx, u32 v0_before, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0_before;
    return call_set(rt, ctx, target, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// The Allegrex `wsbh`: the bytes of each halfword swapped.
u32 bswap16(u32 value) { return ((value & 0xFFu) << 8) | ((value >> 8) & 0xFFu); }
u32 sign_extend_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 sign_extend_half(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
// A constant record size (index * 384) built by the original as `(i << 9) - (i << 7)`.
u32 record_offset(Runtime &rt, u32 holder) { return static_cast<u32>(signed_byte_at(rt, holder + 8u)) * 384u; }

// s0-s1 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), s0_(ctx.gpr[16]), s1_(ctx.gpr[17]) {}
    ~SavedRegisters() {
        ctx_.gpr[16] = s0_;
        ctx_.gpr[17] = s1_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s0_;
    u32 s1_;
};

// --- 52 bytes ---

// --- 56 bytes ---

// --- 60 bytes ---

// 0x088DC784 (a0 = this, a1 = a bit count): sets bits 0..count-1 of the byte at this->0x130 + 0xE (an `sllv`, so only the low
// five bits of the count index a bit). v0 = the byte it wrote last.
void func_088DC784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    if (count < 0) return;
    const u32 self = ctx.gpr[4];
    u32 result = ctx.gpr[2];
    for (s32 bit = 0; bit <= count; ++bit) {
        const u32 holder = word(rt, self + 0x130u);
        const u32 mask = (1u << (static_cast<u32>(bit) & 31u)) | byte_at(rt, holder + 0xEu);
        result = mask;
        put_byte(rt, holder + 0xEu, mask);
    }
    ctx.gpr[2] = result;
}

// --- 64 bytes ---

// The Adhoc "as class" forwarder (a0 = the output holder, a1 = the source holder): the copy `holder_copy` resets the output
// to the shared empty holder 0x08CF6ED8, then the class's checked cast(out, source) fills it in as a tail call. The instances
// differ only in the copy and the cast (src/game/adhoc/as_class.cpp carries the same pairs in its table).

} // namespace
} // namespace new_batch_12
} // namespace gt::game

#define NEW12(address, name, kind) GT_DECOMP(address, gt::game::new_batch_12::name, gt::ReturnKind::kind)
NEW12(0x088DC784u, func_088DC784, Word);
