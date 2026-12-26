// Main-session batch 1588: 20 functions drafted from tools.disasm (unverified, draft only).
// Conventions as in the other hot batches: `call_set` writes the argument registers the original sets before the `jal` and
// keeps v0/v1/f0 of the callee; a `jal`'s delay slot runs BEFORE the call; a register the original does not set before a call
// is passed as the value it holds at that point (ctx.gpr), never a guess.
// Not drafted (read, left for another pass): 0x0886A3A4 (ll/sc reference counts), 0x088941A0 (swl/swr copy), 0x088DAC34 (64-bit
// subtract), 0x088B4CF4 (busy-wait loop), 0x08900350, 0x089FA130, 0x08ABF24C, 0x089A8F34 (float), 0x0892FCE0 (callee leftovers
// in a0/a1), 0x08B0EC60 (not reached in this pass).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1588 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0.. set like the original sets them before the jal; v0/v1/f0 of the callee stay in the registers.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `object->slot(args)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}

inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 signed_half(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}
inline u32 signed_byte(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}

// Callee-saved registers the original saves in its prologue (s0..s7), restored on every exit.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 regs[8];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) regs[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = regs[i];
    }
};

constexpr u32 kGuardAcquire = 0x08B6441Cu;
constexpr u32 kGuardRelease = 0x08B64494u;
constexpr u32 kAssertNull = 0x08A5BB7Cu;

// A function-local static built once: while the guard byte is zero, the acquire decides; when it returns non-zero the
// vtable goes into `storage` and the release runs.
void build_static_once(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 storage, u32 vtable) {
    if (rt.memory().load8(guard) != 0u) return;
    if (call_set(rt, ctx, kGuardAcquire, {guard}) == 0u) return;
    put(rt, storage, vtable);
    (void)call_set(rt, ctx, kGuardRelease, {guard});
}

enum class Field { UnsignedHalf, SignedHalf, SignedByte, Word };

// The four `object->slot()` then divide shapes. The object is `*a3` (a null one calls the assert), the virtual `slot` is
// called on it twice around the read of the field at self+0x14; the field is divided by the second answer, and the quotient
// (or remainder) goes to `callee` as an out-parameter at the frame's sp, which is then copied to `out` (a1) unless `out` is
// the frame itself, and `release` runs on the frame. A zero divisor leaves HI/LO unspecified on the PSP; drafted as 0.
void divide_field_by_virtual(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 slot, Field field, bool is_signed,
                             bool remainder, u32 callee) {
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 pointer = ctx.gpr[7];
    const u32 sp = frame.at(0u);

    u32 object = word(rt, pointer);
    if (object == 0u) (void)call_set(rt, ctx, kAssertNull, {guard});
    (void)call_virtual(rt, ctx, object, slot, {object});

    object = word(rt, pointer);
    u32 numerator = 0u;
    switch (field) {
    case Field::UnsignedHalf: numerator = rt.memory().load16(self + 0x14u); break;
    case Field::SignedHalf: numerator = signed_half(rt, self + 0x14u); break;
    case Field::SignedByte: numerator = signed_byte(rt, self + 0x14u); break;
    case Field::Word: numerator = word(rt, self + 0x14u); break;
    }
    if (object == 0u) (void)call_set(rt, ctx, kAssertNull, {guard});
    (void)call_virtual(rt, ctx, object, slot, {object});

    const u32 divisor = ctx.gpr[2];
    // Allegrex by zero: the remainder is the dividend; the quotient is -1, or 1 for a negative signed dividend.
    u32 result = remainder ? numerator : (is_signed && static_cast<s32>(numerator) < 0 ? 1u : 0xFFFFFFFFu);
    if (divisor != 0u) {
        if (is_signed) {
            const s32 n = static_cast<s32>(numerator);
            const s32 d = static_cast<s32>(divisor);
            if (d == -1) {
                result = remainder ? 0u : 0u - numerator;
            } else {
                result = static_cast<u32>(remainder ? n % d : n / d);
            }
        } else {
            result = remainder ? numerator % divisor : numerator / divisor;
        }
    }
    (void)call_set(rt, ctx, callee, {sp, result});
    if (out != sp) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {sp});
}

// 0x08B821A4: a table lookup of a pair for a0 < 0x18; otherwise the pair from the globals is passed through a0 times
// (each call's v0/v1 become the next call's a0/a1). Returns the pair in v0/v1.
void func_08B821A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = ctx.gpr[4];
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) < 0x18) {
        const u32 entry = 0x08C97640u + (count << 3);
        ctx.gpr[2] = word(rt, entry);
        ctx.gpr[3] = word(rt, entry + 4u);
        return;
    }
    u32 lo = word(rt, 0x08CB6998u);
    u32 hi = word(rt, 0x08CB699Cu);
    const u32 k2 = word(rt, 0x08CB69A0u);
    const u32 k3 = word(rt, 0x08CB69A4u);
    for (u32 i = 0u; i != count; ++i) {
        (void)call_set(rt, ctx, 0x08B71394u, {lo, hi, k2, k3});
        lo = ctx.gpr[2];
        hi = ctx.gpr[3];
    }
    ctx.gpr[2] = lo;
    ctx.gpr[3] = hi;
}

// 0x088452D4: fills the object at a0 (+0x14 the new object, +0x4 the shared static at 0x08D751A8).

// 0x08A6BB28: a0 = the object (its word at +0 is the owner), a1 = a text; builds into a temporary and releases it.

// 0x0888A490: a0 = owner (its word is a block), a1 = a record, a2 = an optional object with a virtual test at 0x68.

// 0x088E4DFC: copies a 0x30-byte record out of the owner (a half, two words, a half, sixteen words) and returns whether the
// owner's update call answer plus one is non-zero.

// 0x08962520: two owned sub-objects of a0 are each refreshed (the first at +0x6C, the second, tail, at +0x40).

// 0x08AB06CC: remainder of the unsigned half field (0x08A85B1C takes the remainder) over the virtual slot +0x48.

// 0x08A7372C: signed half field over the virtual slot +0x38; signed quotient to 0x08A85B1C.

// 0x08A964A0: signed byte field over the virtual slot +0x34; signed quotient to 0x08A85B1C.

}  // namespace
}  // namespace new_batch_main_1588
}  // namespace gt::game

#define NEW1588(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1588::name, gt::ReturnKind::kind)
NEW1588(0x08B821A4u, func_08B821A4, DoubleWord);
