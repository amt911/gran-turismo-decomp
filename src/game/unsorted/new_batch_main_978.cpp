// New batch main 978: functions drafted from tools.disasm, structured C, no names (none has evidence).
// Every body follows the asm: the delay slot runs before the jump/call, v0 ends as every exit path leaves it,
// every argument register the callee reads is passed, callee-saved registers go back as the asm restores them.
// 0x08C71A7C starts from the batch 23 draft (95814e4) and was re-read against the asm (same body, slot 0x20).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_978 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and fp are callee-saved: the body sets them like the original (a callee may read them) and the caller's
// values come back, as the original's epilogue restores them.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    std::uint32_t saved_[9]{};
};

// --- 0x08C71A7C: one entry of an object's update path (slot 0x20, two extra arguments) ---------------------------------
// 0x08C70314 fills a local guard at sp+0x10 (byte) and the guard object at sp+0x14. When the byte says the object is
// alive, `this + word(word(this) - 0xC)` is the derived object: its word +0x80 (null is 0x08B5A9FC), its word +0x78 is
// both copied to sp+8 as a count and tested (sltiu, empty when < 1) for the byte at sp+0xC, and its byte +0x75 gates a
// one-time 0x08C5477C(this + 0x20) call whose low byte lands at +0x74. Then its word +0x80's vtable slot 0x20 is called
// with (host, sp+8, derived, sign-extended byte +0x74, a2, a3); a non-zero low byte of its v1 sets bit 0 of the derived
// object's flags through 0x08C54CFC. The guard object's flags at +0xC are tested for 0x2000: with them set 0x08B62318
// decides whether to stop, and the guard's inner object at +0x78 (if any) is asked with its virtual +0x18 — -1 from it
// sets the flags again. v0 = this on every path that returns.

// --- 0x0893B824: step a weighted target (a0 object, a1 mode, a2 extra, f12 weight) --------------------------------------
// word(a0+8) is the record: byte +3 (sign-extended) must be 4 for either helper (0x089596B0 when a1 == 0, 0x0895936C when
// a1 < 2), both with word(a0) and the record's byte +0. The weight is divided by the float at word(a0+0xC)+0x68 (mode 0),
// multiplied by 100 (mode 1) or kept (other), truncated with trunc.w.s, and only for mode 0 a value >= 4 stores 0xD in the
// byte at +0x74E. The byte at +0x74A below 0xD calls 0x0893B6EC(a0, a1, a2) with f12 = the weight; the returned v0 becomes
// this function's v0. Then weight * 0x38D1B717 in [0.2, +inf) is clamped to 1 and stored as the float at +0x744 with 0x18
// at +0x74A, unless a previous nonzero +0x74A holds a float already above it.

// --- 0x08B14A18: read a run of blocks through a stream (a0 stream, a1 owner, a2 param block) ---------------------------
// word(a1+0x10) is the block list, word(a2) an output pointer and word(a2+4) the wanted byte count (capped by the list's
// word +0xC). 0x08B14724 (clamped to 0, 0x08B129F4 when it differs from the list's count). Then the child scan over the
// 16-bit indices word(list+4) >> 16 .. (count-1 + word(list+4)) >> 16 calls 0x08B12D50 until one answers 0 (0x08B1297C
// then the read) or the range ends, which falls into the read 0x08B33E50(list data, output, count); a short read goes to
// 0x08B1297C and a full one re-checks 0x08B14724 against the list count. A negative result maps to -1 through
// 0x08B1830C with its error code stored at a1+4; zero returns 0; otherwise 0x08B13DC8 fills the list, 0x08C7AAF8 consumes
// the output and the list's cursor/current move by the amount, which is also v0.

// --- 0x08991140 / 0x089912E8: identical destructor bodies of one class -------------------------------------------------
// Stores two vtables (0x08CCC840 at +0, 0x08CCCA9C at +0x38) and a third at +0x130 (0x08CCE158); 0x08A399C0 builds a
// temporary at sp+4 from 0x08CF6ED8 whose first word 0x08A5BAD8 copies into this+0x12C, then 0x08A5B9EC destroys it.
// The 128 pointers from this+0x228 to this+0x428 are released one by one: a pointer that is not the global sentinel
// 0x08D74FD0 at (pointer-0xC) asks 0x08B60804(pointer-4, -1) and 0x08B8542C(control, sp+3) when the count reads <= 0.
// Then the two containers at +0x214 and +0x1FC are disposed with 0x08BEEA84 and 0x08A5BC54, the single holder at +0x160
// is released the same way, 0x0897D548(this+0x130) and 0x08A5B9EC(this+0x12C) run, and v0 is 0x08995714's answer.
void destroy_object_08C_11(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 array_end = self + 0x12Cu;
    const u32 temporary = frame.at(4u);
    put(rt, self, 0x08CCC840u);
    put(rt, self + 0x38u, 0x08CCCA9Cu);
    call(rt, ctx, 0x08A399C0u, {temporary, 0x08CF6ED8u});
    if (array_end != temporary) call(rt, ctx, 0x08A5BAD8u, {array_end, word(rt, temporary)});
    const u32 pointers = self + 0x228u;
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 last = self + 0x428u;
    if (pointers != 0u && pointers != last) {
        u32 cursor = last;
        for (;;) {
            const u32 pointer = word(rt, cursor - 4u);
            const u32 control = pointer - 0xCu;
            if (0x08D74FD0u != control) {
                if (static_cast<std::int32_t>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) <= 0) {
                    call(rt, ctx, 0x08B8542Cu, {control, frame.at(3u)});
                }
            }
            const u32 next = cursor - 4u;
            if (pointers == next) break;
            cursor = next;
        }
    }
    put(rt, self + 0x130u, 0x08CCE158u);
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x214u), word(rt, self + 0x218u), frame.at(2u)});
    const u32 block = word(rt, self + 0x214u);
    if (block != 0u) {
        const u32 span = static_cast<u32>(static_cast<s32>(word(rt, self + 0x21Cu) - block) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {block, span, 4u});
    }
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1FCu), word(rt, self + 0x200u), frame.at(1u)});
    const u32 block2 = word(rt, self + 0x1FCu);
    if (block2 != 0u) {
        const u32 span = static_cast<u32>(static_cast<s32>(word(rt, self + 0x204u) - block2) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {block2, span, 4u});
    }
    const u32 holder = word(rt, self + 0x160u);
    const u32 holder_control = holder - 0xCu;
    if (0x08D74FD0u != holder_control) {
        if (static_cast<std::int32_t>(call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {holder_control, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x0897D548u, {self + 0x130u});
    call(rt, ctx, 0x08A5B9ECu, {array_end});
    ctx.gpr[2] = call(rt, ctx, 0x08995714u, {self});
}

// --- 0x08A1CECC: start a job on an object (a0 this, a1 value, a2 params, a3 extra, t0 out, t1 flag) --------------------
// 0x08A1CDBC(this+8, a1, a2, a3) first; the params' words +0, +4, +8 go to 0x08B7C830 at this+0x44 (13), this+0x54 (20)
// and this+0x6C (13) with a1 at this+0x38 and a3 at this+0x68, the params' +0xC/+0x10 at this+0x7C/+0x80, a 16-byte
// constant from 0x08C8E450 at this+0x5E4 and a zero at this+0x5F4. 0x08ACB5B4(this, this+8) then 0x08ACB1BC(this) spun
// to zero. A non-zero 0x08A1CB1C(this) stores 0 in *t0 and returns it. Otherwise *t0 = this+0x84 and 0 is returned, or
// for a set flag byte: *t0 = this+0x84 and 0 when it is 0x7530 or when this+0x3C & 3 == 1, else *t0 = 0 and 0xE.

// --- 0x08978950: re-pack a bit set, then hand a vector to a new object (a0 = this) --------------------------------------
// The set is data at +0x74, its first bit at +0x78, its end at +0x7C, and the used bits of the last word at +0x80 (the
// distance to +0x74's word +0x10 << 3 decides). Below 0x20 bits a four-word block is allocated with 0x08A5BC20(4, 4) and
// the bits from +0x78 up to +0x80 + (end - data)*8 are copied one by one into it; the old block goes through 0x08A5BC54
// and the four fields are replaced. Then the vtable slot 0x110 answers, its answer is kept at +0x180 and given to
// 0x08A5BA28, 0x089A94B8(answer, {0, 0, float 0x08CDE760, float 0x08CDE764}) runs, the object's slot 0x18C answers
// (v0) and the byte at +0x1B4 is cleared.

} // namespace
} // namespace new_batch_main_978
} // namespace gt::game

#define NEWM978(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_978::name, gt::ReturnKind::kind)
