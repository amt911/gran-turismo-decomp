// New batch 8: small functions with branches, a loop-free float conversion and indirect calls that the extra seeds made emittable, written by
// hand from `tools.disasm` and verified by synthetic cases (some through corpus recipes, config/synth_corpus/<ADDRESS>.txt).
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps values in are set where the asm sets
// them (a callee may read them) and put back at the end; `v0` (or `f0` for the float ones) ends as the asm leaves it. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_8_p7 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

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

// 0x08B830D0 (a0 = a slot number): slots 0-7 of a table of 64-byte records. A record whose word +0x1C is nonzero gets 0x00140000 ORed
// into its word +0x18 and the companion word +0x1C (0x08D73ED4 + slot * 64) cleared. Returns 0 for a valid slot (the result register is
// zeroed in a delay slot whatever the record holds) and 0x80440005 for a slot number of 8 or more.

// 0x0899CA9C (a0 = this): the vtable word 0x08CBCAB0 is stored, the members at +0x28 and +0x24 are released (0x08A5B9EC), the object held
// at +0x20, if any, is released too (0x08A5B930) and 0x089BA380(this) finishes.

// 0x08B015D4 (a0 = this, a1 = a value): the value is kept in a local; 0x08C47338(word +0x38, word +0x3C, &local) answers a replacement,
// and when it differs from the word +0x3C, 0x08C471AC(this + 0x38, answer) is called. v0 = the answer or the second call's result.

// 0x08AD1AB8, 0x08AD1B14 and 0x08AD1B70 (a0 = this): the record at this + 0x80 + index * 80 (index = the word +0x1C0) is handed to a
// function (0x08B4F2E4 / 0x08B4F3B0 / 0x08B4F47C), then 0x08B4E994(this, this + 0x40, that record) finishes.
void handle_indexed_record(Runtime &rt, AllegrexContext &ctx, u32 first_call) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, first_call, {self + word(rt, self + 0x1C0u) * 80u + 0x80u});
    }
    const u32 index = word(rt, self + 0x1C0u);
    ctx.gpr[2] = index << 6;  // `sll v0, index, 6`: v0 still holds it when the tail call starts
    tail_call(ctx, 0x08B4E994u, {self, self + 0x40u, self + index * 80u + 0x80u});
}

// 0x08AE18A0 (a0 passed on): looks the name 0x08C912FC up (0x08ADDCD4); f0 = 0 when nothing is found, else the halfword at +0x2A of the
// object scaled by the float at 0x08CB6100.

// 0x08AE18E0 (a0 passed on): looks the name 0x08C9130C up; f0 = 0 when nothing is found, else the float at 0x08CB6104 when the object's
// float at +0x34 is zero, otherwise the object's float at +0x30 divided by it.

// 0x08927AC0 (f12 = a scale): 0x08927120() answers an object; the float at 0x08C8A884 times the scale, truncated, is passed with the
// object to the virtual at +0x3C of the object's vtable (a tail call).

// 0x08890C38 (a0 passed on): 0x08890B44(a0, 0) answers a pointer; v0 = the word it points to with its bytes swapped.

// 0x08ACC944 (a0 = this): 0x08ACC6B4(this) decides: a nonzero answer is returned, zero goes on in 0x08ACC93C(this) (a tail call).

// 0x089C69FC (a0 = this): the vtable word 0x08CCD338 is stored; the object at this + 0x240, unless it is the one at this + 0x4D0, is
// released through its vtable's first virtual (called with this + 0x240); 0x08B22AF0(this + 0x208) runs and 0x08978B04(this) finishes.
void func_089C69FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CCD338u);
        const u32 member = self + 0x240u;
        ctx.gpr[2] = 0x08CCD338u;
        if (member != 0u && member != self + 0x4D0u) {
            const u32 function = word(rt, word(rt, self + 0x240u));
            call_indirect(rt, ctx, function, {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
    }
    tail_call(ctx, 0x08978B04u, {self});
}

// 0x0886A348 (a0 = this): the vtable word 0x08CBF680 is stored; a helper object held at this + 8 is released through its vtable's first
// virtual (with the word at this + 4) and both fields are cleared. v0 = the call's result, or the vtable word when there is no helper.

// 0x0880A7C4 (a0 = this): 0x08A5BC20(0xF0, 4) answers a block, 0x0880A574 is called with it, and the block is stored in a local that
// 0x08969190(this, &local) receives. v0 = that last call's result.

// A held helper object at `self + offset` (the object's address is the word at +4 of the slot, a value is the word at +0): released through the
// first virtual of its vtable, called with the helper and the value, and both words cleared. The shape of many destructors.
void release_held(Runtime &rt, AllegrexContext &ctx, u32 self, u32 offset) {
    const u32 held = word(rt, self + offset + 4u);
    ctx.gpr[3] = held;
    if (held == 0u) return;
    const u32 function = word(rt, word(rt, held));
    call_indirect(rt, ctx, function, {held, word(rt, self + offset)});
    put(rt, self + offset + 4u, 0u);
    put(rt, self + offset, 0u);
}

// Seven functions (a0 = this): a first vtable word is stored, the helper at `offset` is released, a second vtable word is stored; v0 = the second.
void release_between_vtables(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 offset, u32 second_vtable) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = self + offset;
    ctx.gpr[16] = self;
    put(rt, self, first_vtable);
    ctx.gpr[2] = first_vtable;
    release_held(rt, ctx, self, offset);
    put(rt, self, second_vtable);
    ctx.gpr[2] = second_vtable;
}

// Four functions (a0 = this): two vtable words (at +0 and +0x38) are stored, the helper at `offset` is released and a base finishes (tail call).
void release_with_two_vtables_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 offset, u32 second_vtable, u32 tail_target) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = self + offset;
        ctx.gpr[16] = self;
        put(rt, self, first_vtable);
        put(rt, self + 0x38u, second_vtable);
        ctx.gpr[2] = second_vtable;
        release_held(rt, ctx, self, offset);
    }
    tail_call(ctx, tail_target, {self});
}

// 0x0882C16C (a0 = this): the vtable word 0x08CBBBC0 is stored, the field +0x14 cleared, the helper at +0x18 released and 0x08A2A4B0(this) finishes.

} // namespace
} // namespace new_batch_8_p7
} // namespace gt::game

#define NEW8(address, name, kind) GT_DECOMP(address, gt::game::new_batch_8_p7::name, gt::ReturnKind::kind)
NEW8(0x089C69FCu, func_089C69FC, Word);
