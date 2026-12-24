// New batch, main session 524: 30 short functions drafted from `tools.disasm` (23 to 24 instructions each) that earlier
// batches wrote but the gate never ran with useful inputs. Every body is read from the asm address by address: a delay
// slot runs before its branch or call (a branch-likely delay slot only when taken), the callee-saved registers are set
// where the asm sets them and put back by an RAII helper, frames are the original's `addiu sp, sp, -N`, `v0` (with `v1` /
// `f0` where the code after a call reads them) ends as the asm leaves it on every path, and the address a `jal`/`jalr`
// reaches is the disasm's resolved target. No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_524 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A `jal`: afterwards v0 / v1 / f0 / a1 are the callee's, as the instruction after the call sees them.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, u32 mask) : ctx_(ctx), mask_(mask) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i)
            if (mask_ & (1u << i)) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 mask_;
    u32 saved_[8];
};

// The same for one float register (f20 and up are callee-saved).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned reg) : ctx_(ctx), reg_(reg), value_(ctx.fpr[reg]) {}
    ~SavedFloat() { ctx_.fpr[reg_] = value_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned reg_;
    float value_;
};

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 sign_extend8(u32 value) { return static_cast<s32>(static_cast<std::int8_t>(value & 0xFFu)); }

// 0x0880BAD8 (a0 = object, a1 = a slot, a2 = a slot, f12 = a scale): 0x08B344E0 locks the object, 0x08869BB4(self + 0x30,
// the words at a1 and a2) gets the scale as f12, and 0x08B3457C unlocks it (a tail call). f20 carries the scale over the
// calls; f12 is not reset before the tail call (the last callee's value goes on, as in the asm).

// 0x088BBCF8 (a0 unused, a1 = an object, a2 = an output float or 0): 0x088BBC40(a1) decides; when it answers, an output is
// asked for through 0x088BBC70(a1, 1) and the object's float field copied to it, and f0 = the float at
// word(a1 + 0x24) + 0x1C. Nothing found leaves f0 = 0.

// 0x088E4754 (a0 = object holding a lock at +0, a1 = an offset): the lock at word(self) + 0x1C8 is taken (0x08B344E0), the
// signed byte at a1 + word(self) + 0x460 is read and cleared, the lock is released (0x08B3457C); v0 = that byte.

// 0x089C6A58 (a0 = an object): installs the vtable 0x08CCD338 (in the first branch's delay slot), destroys the member at
// +0x240 through its first vtable word (unless it is empty or the end marker at +0x4D0), 0x08B22AF0(object + 0x208), then
// tail calls 0x08978B04(object).

// 0x08A13AD8 (a0 = an object, f12 = a value): 0x08B34888(object + 0x10) with f12 kept in f20, then, when the byte at
// +0x1F6 is non-zero, 0x08ACD1F8(object + 0x240, f12); tail call 0x08B34B24(object + 0x10) with f20 restored.

// 0x08A35894 (a0 = an object): installs the vtable 0x08CCE588 (in the first call's delay slot), 0x08A35114(object), closes
// the members at +0x1C, +0x18 and +0x14, 0x08A780B0(object), tail call 0x08A5BC54(object, 0x28, 4).

// 0x08A4CD1C (a0 = object): 0x08B2EEB8(0x08CF68F0) sets a resource up, 0x08B62344(0x2C) answers a block that 0x08A50A7C
// initializes and the object keeps at +0x78, then 0x08A50400 runs it and 0x08B6461C(0x1000) answers a second block kept at
// +0x98.

// 0x08A64198 (a0 = an argument): 0x08A61C18(scope) gives an object (assert 0x08CB02D0 when null), 0x08A640EC(object, a0),
// scope closed.

// 0x08AAD860 (a0 = a base address): 0x08AAD7A0(); for 0x800 blocks from base + 0x7FF0 down, 0x08A5B9EC(block + 0xC) and
// 0x08A69D68(block + 8). A zero base answers v0 = 0x8000 (the `ori` in the branch's delay slot).

// 0x08AC2D10 (a0 = a block): when the word at +0 is negative 0x08AC2CDC(object) runs first; 0x08C7A850(object + 0xC) is
// stored at +0, +8 is cleared (always), and a negative answer also gets +4 = -1, byte +0xC = 0 and answers 0, else 1.

// 0x08AC7428 (a0 = object, a1 = an argument): the lock is taken (0x08B344E0(self)), 0x08C7AB58(word(self + 0x2C), a1)
// decides: a negative answer marks the object (byte +0x28 = 1) and answers 0, anything else answers 1; the lock is released.

// 0x08AF1068 (a0 = a pair of words, a1 = an argument, a2 = a mode byte): a non-zero mode converts the pair with
// 0x08C3EACC(frame + 4, frame, a1, a1), mode 0 with 0x08C3EB78(word, second word, a1).

// 0x08B2DD88: a handle at 0x08CE0C78 that is not negative is closed (0x08C7AF68) and set to -1, then a positive counter at
// 0x08D68D64 is released (0x08C7A9C0) and cleared.

// 0x08B2DF58: 0x08C7B008(frame) then 0x08C7B010(frame + 8, frame); either failure answers v0 = v1 = -1, success runs
// 0x08B2DE94(frame + 8) and keeps its v0 / v1.

// 0x08B340D0: a counter at 0x08D69274: while it is positive, the block (0x08CB54FC, 0x02415822, &local, 4, 0, 0) is
// finished by 0x08C7A820 and the counter's value is released by 0x08C7A9C0, then the counter is cleared.

// 0x08B343D0: 0x08B3433C(&local) fills a 16-byte block; for a negative answer v0 / v1 = -1, otherwise v0 / v1 is the low 64
// bits of (word(+8) * word(+0xC)) * word(+4): multu, then the low word times word(+4) while `madd` adds word(+4) * the
// first product's high word into the high half.

// 0x08BDDC68 (a0 = first record, a1 = end): each 16-byte record of [a0, a1) is handed to 0x08BDD7D8(word +4, word +8,
// &local) and the record's word +4, when it is still set, released by 0x08B35254.

// 0x08C0E814 (a0 = first element, a1 = end, a2 = an element to skip): every 12-byte element of [a0, a1) except a2 goes to
// 0x08C0E654(element, a2); v0 = the end of the walk (an early a0 == a1 leaves the caller's v0 alone).

// 0x08C4AD04 (a0 = source, a1 = end, a2 = destination): copies records of 0x70 bytes from [a0, a1) to a2 and answers the end
// of the destination. A zero destination skips its first record (the test runs at the loop head only) and writes from 0x70
// on; v0 = a2 + records * 0x70. A leaf: no frame.

// Three functions (a0 = an object, a1 = a {word, byte} pair, a2 passed on, a3 sign-extended to a byte): the pair is copied
// into a local at frame + 8 (word at +0, byte at +4) and the target gets (a0, &local, a2, a3). Afterwards the callee's v1
// low byte lands at local - 4 and is read back as the word starting there (the other three bytes are the frame's own
// content, as in the original), s0 keeps v0, and v0 = s0 / v1 = that word.
void call_through_pair(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = static_cast<u32>(sign_extend8(ctx.gpr[7]));
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[7] = fourth;
    const u32 local = frame.at(8u);
    put_byte(rt, frame.at(0xCu), byte_at(rt, pair + 4u));
    put(rt, local, word(rt, pair));
    const GuestResult result = call_full(rt, ctx, target, {self, local, third, fourth});
    ctx.gpr[16] = result.v0;
    put(rt, frame.at(0x14u), result.v1);
    put_byte(rt, frame.at(4u), byte_at(rt, frame.at(0x14u)));
    ctx.gpr[2] = ctx.gpr[16];
    ctx.gpr[3] = word(rt, frame.at(4u));
}
void func_08C67778(Runtime &rt, AllegrexContext &ctx) { call_through_pair(rt, ctx, 0x08C67404u); }

} // namespace
} // namespace new_batch_main_524
} // namespace gt::game

#define NEW524(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_524::name, gt::ReturnKind::kind)
NEW524(0x08C67778u, func_08C67778, DoubleWord);
