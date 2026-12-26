// New batch main 1587: functions drafted before and re-derived from `tools.disasm` (main session writes, the verifier
// gates). Structured C: named locals, `G[n]` only at the call boundary, every exit's v0/v1 as the asm leaves them, the
// callee-saved registers the original saves restored, signed/unsigned as the instruction used.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1587 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 are the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The same with float arguments (EABI: they go in $f12-$f15).
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, offset(v1); jalr v0`: v1 holds the vtable and v0 the slot's address when the callee starts.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table + offset);
    return callf(rt, ctx, ctx.gpr[2], arguments, {});
}
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

u32 signed_remainder(s32 dividend, s32 divisor) {
    if (divisor == 0) return static_cast<u32>(dividend);
    if (dividend == static_cast<s32>(0x80000000u) && divisor == -1) return 0u;
    return static_cast<u32>(dividend % divisor);
}

// The callee-saved registers the original stores in its prologue and reloads before it returns: their exit value is the
// entry one (the harness compares s0-s7 / fp / ra).
struct SavedRegs {
    AllegrexContext &ctx;
    u32 regs[10];
    u32 values[10];
    unsigned count = 0u;
    SavedRegs(AllegrexContext &c, std::initializer_list<unsigned> list) : ctx(c) {
        for (const unsigned r : list) {
            regs[count] = r;
            values[count] = c.gpr[r];
            ++count;
        }
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < count; ++i) ctx.gpr[regs[i]] = values[i];
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;
};

// The "release a counted block" tail four of these share: `v = *ptr; inner = v - 0xC; if (inner != 0x08D74FD0 &&
// 0x08B60804(v - 4, -1) <= 0) 0x08B8542C(inner, release_argument);`.
void release_block(Runtime &rt, AllegrexContext &ctx, u32 value, u32 release_argument) {
    const u32 inner = value - 0xCu;
    if (inner == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {inner, release_argument});
}

// 0x088E5AE8 (a0 = object with a member pointer at +0 and another at +4): the two setup calls, then the member at +0's
// word +0xA4 is torn down through its virtual +0x2C after 0x08B2E2B8(0x4E20) and cleared, the member at +4 goes through
// its virtual +4, and the member at +0 is disposed of by a tail call to its virtual +4. v0 = 0 when that member is null.

// 0x089E6EEC: the same shape as 0x089CF190 with the indices at +0x1A4 / +0x19C, its own gates (0x089E6218, 0x089E6E60,
// 0x089E6D0C twice with the low bit of +0x150) and the flag at +0x1D8.

// The guarded construction three instances share (0x08848A48, 0x0884F2C4, 0x08857D64): 0x08A76ACC(a0), the vtable at +0,
// 0x08B62344(size) allocates and `ctor` builds it with (allocation, argument), the allocation goes at +0x14, and the static
// guard byte at `guard` gates 0x08B6441C / the guard word `guard_value` at `slot` / 0x08B64494. `slot` goes at +0x18 and
// v0 is 0x08D70000 when the guard was already set, else the guard call's answer.
void guarded_init(Runtime &rt, AllegrexContext &ctx, u32 argument, u32 vtable, u32 size, u32 ctor, u32 guard, u32 slot,
                  u32 guard_value) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegs saved(ctx, {16u, 17u, 18u});
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, vtable);
    const u32 allocated = call(rt, ctx, 0x08B62344u, {size});
    call(rt, ctx, ctor, {allocated, argument});
    put(rt, self + 0x14u, allocated);
    u32 result = 0x08D70000u;  // the asm's leftover `lui v0, 0xA` on the already-initialised path
    if (rt.memory().load8(guard) == 0u) {
        result = call(rt, ctx, 0x08B6441Cu, {guard});
        if (result != 0u) {
            put(rt, slot, guard_value);
            result = call(rt, ctx, 0x08B64494u, {guard});
        }
    }
    put(rt, self + 0x18u, slot);
    ctx.gpr[2] = result;
}


// 0x0885DF24 (a0 = object with a member at +0x5B4 and a table at +0x5BC, a1/a2/a3/t0 = the descriptor, t1 = a byte):
// 0x08896CD8(a0 + 0x5BC, a3, a1, t0, t1) creates the node; on success its word +4 is a2, 0x088F9480(a0's +0x5B4) runs,
// 0x0889717C(a3) gates 0x088F8924(node), and the byte at +0x50 is t1.

// 0x0888ACDC (a0 = object): 20, 4, 3 and 4 members of 0xA8 bytes each from +0, +0xD78, +0x1018 and +0x12B8 go through
// 0x0888A86C, the byte at +0x1C34 is cleared, and the object tail-calls 0x0888AB4C with 0.

// 0x088F0A20 (a0 = object): the destructor: vtable 0x08CC3A50, the blocks at +0xDC and +0xD4 released (their counts at
// +0xE0 / +0xD8 cleared), the table at +0xD0 released through its virtual 0, 0x088AFB14(+0xBC) runs and the vtable becomes
// 0x08CC3AA8. v0 = 0x088AFB14's answer.

// 0x089BA420 (a0 = object, a1 = an argument object): when the object's virtual +0x178 answers non-zero, the argument
// object's word +0x17C is called with (a1, the same virtual's answer); the same for virtual +0x16C and the word at
// +0x170, which is the function's tail call.

void func_08A2D930(Runtime &rt, AllegrexContext &ctx) {
    guarded_init(rt, ctx, ctx.gpr[5], 0x08CBE6A0u, 0x28u, 0x08B0A0CCu, 0x08D77148u, 0x08D77150u, 0x08CD1E00u);
}
// func_08A2D930 with other constants:
void func_08844180(Runtime &rt, AllegrexContext &ctx) {
    guarded_init(rt, ctx, ctx.gpr[5], 0x08CBD898u, 0x88u, 0x088D4508u, 0x08D75190u, 0x08D75198u, 0x08CBEC08u);
}
void func_0884607C(Runtime &rt, AllegrexContext &ctx) {
    guarded_init(rt, ctx, ctx.gpr[5], 0x08CBD678u, 0x8u, 0x08894574u, 0x08D751B0u, 0x08D751B8u, 0x08CBED68u);
}

// 0x08A90F2C (a0 = object, a1 = a word stored at +0x34 of the member at +0x30): vtable 0x08CB6C98, the members at +0x14
// and +0x18 / +0x24 (words +0x1C / +0x20 and +0x28 / +0x2C) cleared, 0x08A5BC20(0x3C, 4) and 0x08AB50FC(v0) build a value
// object, 0x08A5BAB8(+0x30, sp) assigns it, and the member at +0x30 (reported through 0x08A5BB7C(0x08CB1E08) when null) gets
// a1 at +0x34.

// 0x08AE10E8 (a0 = object, a1 = a value, f12 = a float): 0x08AEB808(a0) runs, a buffer of ((word 0x08D4069C) * 4 + 0xF)
// rounded down to 16 is carved off the stack, 0x08ADE328(buffer, a0, 0) fills it and 0x08AEB82C(buffer) prepares it; the
// value is clamped to [-0x80, 0x80], 0x08ADFC5C(clamped) converts it, and 0x08AE0F64(buffer, prepared, converted, float)
// is the tail of the work.

// 0x08AE1554: the same shape as 0x08AE10E8 with 0x08ADE4AC filling the buffer.

// A counted-range description (two instances: 0x0881888C subtracts the range's ends, 0x08818948 adds them; a0 =
// destination, a1 = a count, a2 = a pointer to the holder pointer): with a positive count the holder (reported through
// 0x08A5BB7C(0x08C98D34) when null) answers the range's end through its virtual +0x3C and the start through 0x08817924,
// and 0x08A85B1C(sp + 4, end +/- start) describes it; otherwise 0x08A76AAC(sp, 0x08CF6ED8) builds an empty description.
// 0x08A5BAD8 assigns it to a0 unless it is its own frame cell and 0x08A5B9EC releases it.
void counted_range(Runtime &rt, AllegrexContext &ctx, bool sum) {
    const u32 out = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 holder_ref = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx, {16u, 17u, 18u});
    u32 cell = frame.at(0u);
    if (count > 0) {
        cell = frame.at(4u);
        const u32 object = word(rt, holder_ref);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98D34u});
        const u32 end = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        const u32 begin = call(rt, ctx, 0x08817924u, {object});
        call(rt, ctx, 0x08A85B1Cu, {cell, sum ? end + begin : end - begin});
    } else {
        call(rt, ctx, 0x08A76AACu, {cell, 0x08CF6ED8u});
    }
    if (out != cell) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, cell)});
    call(rt, ctx, 0x08A5B9ECu, {cell});
}

// Divide the field at +0x14 of a0 by a virtual getter's answer (two instances: 0x08A737EC reads the signed halfword and
// slot 0x38, 0x08A96560 the signed byte and slot 0x34). a3 points at the holder pointer; a null holder is reported through
// 0x08A5BB7C(guard_text) and read anyway. a1's remainder is built by 0x08A85B1C(sp, value), assigned to a1 (a1 = b) unless
// a1 is that cell, and released.
enum class Field { SignedHalf, SignedByte };

void divide_through(Runtime &rt, AllegrexContext &ctx, u32 vtable_offset, u32 guard_text, Field kind) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder_ref = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx, {16u, 17u, 18u, 19u});
    u32 holder = word(rt, holder_ref);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    call_slot(rt, ctx, holder, vtable_offset, {holder});
    holder = word(rt, holder_ref);
    const u32 dividend = kind == Field::SignedHalf ? sext16(rt.memory().load16(self + 0x14u))
                                                   : sext8(rt.memory().load8(self + 0x14u));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    const u32 divisor = call_slot(rt, ctx, holder, vtable_offset, {holder}).v0;
    const u32 value = signed_remainder(static_cast<s32>(dividend), static_cast<s32>(divisor));
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08A9C594 (a0 = object with a container at +0x4C and a member pointer at +0x78, a1 = a value): under
// 0x08B344E0 / 0x08B3457C, the member at +0x78 (reported through 0x08A5BB7C(0x08CB25E0) when null) plus 0x14 holds a
// vector whose words at +4 / +8 are compared: at the end 0x08B8A03C(member, first, sp) appends, else 0x08A76ABC moves the
// cell and the cursor at +4 advances. 0x08A6D2D4(sp, a1) builds the value and 0x08A5B9EC(sp) releases it.

} // namespace
} // namespace new_batch_main_1587
} // namespace gt::game

#define NEW1587(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1587::name, gt::ReturnKind::kind)
NEW1587(0x08A2D930u, func_08A2D930, Word);
NEW1587(0x08844180u, func_08844180, Word);
NEW1587(0x0884607Cu, func_0884607C, Word);
