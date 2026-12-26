// Main-session batch 1624: 14 functions retried from earlier drafts (and new ones the extra seeds made emittable), written by
// hand from `tools.disasm`. Every body is structured C: branches and loops as they read, named typed locals, guest memory
// through the batch helpers, and a call only at the original's `jal` (the argument registers the asm sets, a delay slot's
// work done before the call). Callee-saved registers are set where the original sets them (a callee may read them) and put
// back at the end; `v0` ends as every exit path of the asm leaves it. No names: none has evidence.
// Skipped: 0x08A63C5C (jump table over 0x08CFF278, function body longer than the disassembler's boundary), 0x08B754C4 and
// 0x08B75B04 (epilogue adds a callee's answer to $sp: `jr $ra; addu $sp, $sp, $v1`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1886 {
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
// A call whose arguments are floats ($f12...) and whose answer may be in $f0.
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// s0-s7 and fp are callee-saved: the body sets them like the original and the caller's values come back.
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
    u32 saved_[9];
};

// $f20-$f31 are callee-saved the same way.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// 0x08ACEBC4 (a0 = this): the constructor. Vtable 0x08CD6B28 at +0, 0x08B2EE10(this + 4, 2, 0x300) and
// 0x08B2EE10(this + 0x18, 2, 0x303), 0x08B2EDD4(this + 0x2C, 0x08CB49D4), 0x08B0CC04(this + 0x40), two zero bytes at +0x160
// and +0x162, 0x08B28DCC(this + 0x164), this + 0x240 stored at +0x244, zeros at +0x300, +0x30C, +0x314, +0x31C, +0x328,
// +0x32C and +0x330, 0x08B28D34 on +0x334, +0x360, +0x38C, +0x448 and +0x474, 0x08B28DCC on +0x3B8, +0x420 and +0x4A0,
// 4 at +0x510, -1 at +0x514, 0 at +0x518, 0x08B2EEB8 on +4, +0x18 and +0x2C, 0x08C7AD70(), and 0 at +0x240. v0 = its answer.

// 0x08918498 (a0 = an array, a1 = an index, a2 = three floats, a3 = two floats out): word(a0 + index * 4 + 8) is the
// object. 0x08927A88(sp + 0x60, object) and 0x08B4A774(sp + 0x10, sp + 0x60, {x, y, z, 1}) build a matrix,
// 0x08928D74(sp + 0x20, object) a second one that 0x08B4A774(sp, sp + 0x20, the first) combines. With the combined w
// negative the answer is (0, 0) and v0 = 0; otherwise out[0] = x/z * 0.5 + 0.5, out[1] = 0.5 - y/z * 0.5 and v0 = 1.

// 0x089BB55C (a0 = this, a1 = another): 0x089BA708(this, another) first. While word(this + 0x44) is set, the lists at its
// +0xC and at word(another + 0x44) + 0xC are walked in lockstep by +0x54 and each pair goes through this function again,
// then both holders advance by +0x18. The two 0x08A76AA0(sp + 8) / 0x08A5D438(sp + 0xC) locals are filled, the second
// hands (this + 0x1C...) to the virtual +0x10C with 0x08CF6F30, and word(sp + 0xC) goes through 0x089BAC3C(sp + 4, sp) and
// its virtual +0x1C(sp + 8, sp + 4). Then word(sp + 8)'s virtual +0xCC(sp + 0x10, 0, 0) runs (0x08A5BB7C when it is
// missing) and the three locals are released with 0x08A5B9EC. v0 = the last release's answer.

// 0x089E02C4 (a0 = a state block, a1 = an object, a2 = a vector, a3 = an argument): after two timing spins (0x089E0300 and
// 0x089E030C, no memory touched) 0x089A8B68(object) and 0x089A8B80(object) answer two floats that scale the block's +0x1E8
// / +0x1EC (the vector's +0x18) and +0x1F8 / +0x1FC (the vector's +0x1C) into the eight words at sp: 0, 0, the two answers,
// the four products. The virtual +0x110(object, a3, a2, a3) runs, the byte at +0x118 is set, bits 7, 8 and 9 of
// word(block + 0x1B0) go to +0x150, +0x151 and +0x152, 0x089641C4(object + 0x160, block + 0x1C0), +0x170 / +0x174 take
// the block's +0x1E0 / +0x1E4, +0x11C takes a2, 0x089A932C(object, sp, sp + 0x10), 0x089A8C24(object) and the virtual
// +0x114(object). v0 = the last virtual's answer.

// 0x08A4F8B4 (a0 = a table key, a1 = an object, a2 = a record or zero): with a2 set, 0x08C7AC90(a1, a2, 0, sp) answers a
// result that stands unless word(sp) reports an error (then 0). Without a2 the 0xA8-byte request at sp + 4 is cleared, its
// float at +0 is 20.0 and its u16s at +0x14, +0x16 and +0x1A are 0, 0 and 2; when word(0x08CDF65C) is set the 0x14-byte
// entries of 0x08CDF670 are walked (0x08C1CDCC(a0) asking whether to go on) and the first entry it accepts fills that
// request from 0x08CDF64C + index * 0x14 (float +4, u16s from +0, +8 and +0xC). 0x08C7AC70(a1, sp + 4, sp) then
// 0x08C7ACA0(a1, its answer, 0, sp) run; word(sp) reporting an error answers 0. v0 = the answer.

// 0x08862150 (a0 = an owner, a1 = an index): the record is word(word(word(a0) + 0x3F50)) + index * 392 and
// 0x08866434(word(a0) + 0x401C, index, word(word(a0) + 0x3F50), its first word) answers s3. 0x0885D5B0(record) answers s2.
// The 0x24-byte request at sp gets the index at +0, s2's low byte at +0xA, "record's byte +0x15 is set" at +4,
// 0x08866654(sp, record + 4), 0x088666B4(sp, record), record's +0x28 low byte at +0xB, its +0x38 / +0x3C at +0x10 / +0x14,
// its +0x18 at +0x18 and -1 bytes at +0x20..+0x22; +8 / +9 are 0 or 1 by that byte at +0x15. 0x0885D54C(record) answers s0,
// +0x4C is 2, and 0x088661B8(s3, 0x08866174(), sp, s0, s2, record + 0x58) runs. 0x08866174() then goes with
// word(word(a0) + 0x5AC) and s3 to 0x08DEA1C; a zero answer sets +0x4C to 3. v0 = its answer.

// 0x089795AC (a0 = an object): 0x08978000(sp + 0x14) fills a first smart pointer (0x08A5BB7C when it came out empty), and
// 0x089772F4(it, sp + 0x18, sp + 0x1C, sp + 0x20, sp + 0x24) and 0x08A98C1C(sp + 0x28, 4) fill the four floats and the list.
// Each of the four (temp sp + 0x10, +0xC, +8, +4; float sp + 0x18, +0x1C, +0x20, +0x24; slot word(word(sp + 0x28) + 0x14)
// + 0, +4, +8, +0xC) goes through 0x08A87EEC(temp, float), 0x08A5BAD8(slot, word(temp)) when they differ, and
// 0x08A5B9EC(temp). 0x08A983E8(sp, sp + 0x28) then moves into the object (0x08A5BAD8 when they differ) and the three locals
// are released. v0 = the last release's answer.

} // namespace
} // namespace new_batch_main_1886
} // namespace gt::game

#define NEW1624(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1886::name, gt::ReturnKind::kind)
