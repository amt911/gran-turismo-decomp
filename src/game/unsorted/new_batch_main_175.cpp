// New batch 175 (main session): functions that no src/ file registers, written by hand from `tools/disasm` as
// structured C (named locals, `G[n]` only at the call boundary). Draft batch, not yet verified by the differential
// gate; the input shapes of its arguments live in config/synth_shapes.txt (or GT_SYNTH_SHAPES). Three shapes repeat:
// the destructor body (vtables stored, members released, a tail call), the scope body (a holder opened on the frame,
// its object asserted non-null, a getter's value handed to an action) and the two virtual-call dispatchers.
// `tools.sp_loads` lists 21 `lw $s0, 0x0($sp)` in the scope bodies: s0 is reused there as the opened object (the
// caller's s0 is restored from 0x10($sp) at the end), which the scope helper models as a local, so the flag is benign.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_175 {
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
// The same where the code after the call reads v1 / f0: those are the callee's, as after the `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Saves the caller's callee-saved registers (16 = s0 ... 18 = s2) and restores them on scope exit: a callee may read
// them, and they are part of what the function leaves behind.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx) {
        for (const unsigned reg : registers) {
            indexes_[count_] = reg;
            values_[count_] = ctx.gpr[reg];
            ++count_;
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < count_; ++i) ctx_.gpr[indexes_[i]] = values_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned indexes_[8]{};
    u32 values_[8]{};
    unsigned count_{};
};

// The scope shape: open(&holder), the object it produced (a null one asserts with `message`), the getter's value, the
// holder released (0x08A5B9EC), then the action; v0 is the action's result.
void scope_action(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 open, u32 message, u32 getter, u32 action) {
    call(rt, ctx, open, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = message;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 value = call(rt, ctx, getter, {object});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, action, {value});
}

// 0x08ABB298: for every node of the global list 0x08D77184 (next at +0, object at +4) the object's vtable slot 0x64 is
// called with the object; then 0x08ABA360 as a tail call, a0 still the last object the walk read.

// 0x089BFD4C (a0 = this): the vtable words 0x08CCA568 at +0 and 0x08CCA7A8 at +0x38 are stored, the container at +0x2B0
// and the members at +0x264 / +0x22C released (0x08B28DC4, 0x08A5B9EC, 0x08A19DD4), then 0x089E2430(this) as a tail call.

// 0x0881800C: 0x08817FCC(scope), 0x08817A54(scope) -> 0x08817A0C; the assert message is 0x08C98D6C.

// 0x0882994C: 0x088297A8(scope), 0x088294D0(scope) -> 0x0885EEE0; the assert message is 0x08C9A2F8.

// 0x08829E58: the same scope and getter, action 0x0885F46C.

// 0x08829EB0: action 0x0885EBB0.

// 0x08829F08: action 0x0885E414.

// 0x08829F60: action 0x0885F460.

// 0x08829FB8: action 0x0885F444.

// 0x0882A010: action 0x0885EA48.

// 0x0882A068: action 0x0885E940.

// 0x0882A118: action 0x0885E8DC.

// 0x0882A170: action 0x0885E878.

// 0x0882A220: action 0x0885E7DC.

// 0x0882A480: action 0x0885E764.

// 0x0882A4D8: action 0x0886006C.

// 0x0882A588: action 0x088622B8.

// 0x0882A5E0: action 0x08863340.

// 0x08847580: 0x08847008(scope), 0x08846E50(scope) -> 0x088D5AFC; the assert message is 0x08C9CBBC.

// 0x08847958: the same scope and getter, action 0x088D4D24.

// 0x088479B0: action 0x088D59B8.

// 0x088548B0: 0x088547C4(scope), 0x08854678(scope) -> 0x088A719C; the assert message is 0x08C9E188.

// 0x08A1C3B0: 0x08A1C370(scope), 0x08A1C0F4(scope) -> 0x08A1C0FC; the assert message is 0x08CAA224.

// 0x08AC0388 (a0 = this, a1 = an argument): the vtable slots 0x0C (this, a1) and 0x10 (this, vtable) are called,
// 0x08B15B10(this->+8, this + 0x10, -1) runs, then the vtable slot 8 of this->+8 as a tail call with that object in a0.

// 0x08B0E560 (a0 = this, a1 = other): 0x08B34888(this + 4), other->+0x58 = this, 0x08B1FBEC(this + 0xF8, other + 0x5C),
// this->+0xA4 = 0, then 0x08B34B24(this + 4) as a tail call.

// 0x088D2C30 (a0 = this, a1 = an argument): the object at this->vtable[0x14C] answers its vtable slot 0x2C with
// (that object, a1); when the answer is non-null its slot 0x18 runs with (answer, a1) and its v0 is the result, else 0.
void func_088D2C30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(ctx, {16u});
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = argument;
    ctx.gpr[4] = word(rt, word(rt, self) + 0x14Cu);
    ctx.gpr[3] = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x2Cu);
    const u32 answer = call_keep(rt, ctx, ctx.gpr[2], {ctx.gpr[4], argument}).v0;
    u32 result = 0u;
    if (answer != 0u) {
        ctx.gpr[3] = word(rt, answer);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x18u);
        result = call_keep(rt, ctx, ctx.gpr[2], {answer, argument}).v0;
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

// 0x0899E24C (a0 = this): the vtable words 0x08CCB5F8 at +0 and 0x08CCB850 at +0x38 are stored, the members at +0x16C,
// +0x168, +0x164 and +0x160 released (0x08A5B9EC), then 0x089A29E4(this) as a tail call.

// 0x089C69FC (a0 = this): the vtable word 0x08CCD338 is stored; the object at +0x240, unless it is the one at +0x4D0,
// is released through its vtable's first word with (it, this + 0x4D0); 0x08B22AF0(this + 0x208) runs and
// 0x08978B04(this) finishes as a tail call.

// 0x0883D988 (a0 = destination, a1 = count, a2 = key): with a positive count, 0x0883B848(key, count) answers a pair that
// 0x08930DD8 turns into a value; the value is built at sp through 0x08A85B1C and assigned to the destination through
// 0x08A5BAD8 unless the destination is sp itself; sp is then released. A count of 0 or less leaves v0 untouched.

// 0x0887E6F0 (a0 = this): the vtable word 0x08CC1058 is stored; when the member at +0x74 is non-null it is released
// through its vtable's first word with (it, this->+0x70) and both words are cleared; then 0x0886A858(this) as a tail call.
} // namespace
} // namespace new_batch_main_175
} // namespace gt::game

#define NEW175(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_175::name, gt::ReturnKind::kind)
NEW175(0x088D2C30u, func_088D2C30, Word);
