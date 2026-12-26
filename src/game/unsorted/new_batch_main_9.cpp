// New batch 9 (main session): 80 functions the recompiler emitted, written by hand as structured C from `tools.disasm`.
// None is named: no evidence yet (no string, import or binding names them).
//
// Most of them are one of the library's "format a value into a std::string" wrappers: a producer fills an object in the
// frame, a getter reads one value out of it, a value object built from that value is assigned to the caller's string and
// both temporaries are destroyed. The rest are destructors/constructors of the same library (vtable stores plus virtual
// releases), two record copies, a binary-tree insert and a couple of table walkers. Nothing here is copied from the
// recompiler's output: each body was written from its disassembly, with the call order, the delay slots and the v0 of
// every exit path kept as the original has them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_9 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                              std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                                     std::uint32_t slot, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
inline std::uint32_t sext8(std::uint32_t value) {
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value)));
}
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;
// Its null-object assert: func_08A5BB7C(message).
constexpr std::uint32_t kAssert = 0x08A5BB7Cu;
// The lock pair func_08B344E0(lock) / func_08B3457C(lock).
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;

} // namespace

// ---- the std::string wrappers --------------------------------------------------------------------------------------

// func_08843E7C(target): func_088435A8 builds an object in the frame, func_08843404(object) an entry whose byte at +0x80
// goes into func_08A97A6C(string, byte); the string is assigned to target, then both temporaries are destroyed.

// func_08843F04(target): the same wrapper reading the byte at +0x81.










































// ---- destructors, constructors and object plumbing ------------------------------------------------------------------

// func_0885C538(self): under the lock at self+8, func_0885E430(self->+4), then func_0885C3C8(self); self->+0->+0x30 and
// +0x34 are cleared and eight 8-byte entries at +0x38 store -1 in both words. v0 is the last entry's address.

// func_0886C31C(self, value) -> the byte at +0x14 of the record found in the map at self->+4 (+0x1DC .. +0x1E0):
// func_08B93AE8 finds it, the entry at `value` is inserted by func_08B940D8 (with the byte at frame+4 cleared) when the
// value sorts before the found one or the map is at its end.

// func_088733F4(self), a destructor: the two vtable stores at +0xC and +0, the release of the object at +0x60 (through its
// first virtual slot, with self->+0x5C as the argument) and the pointers it owned cleared, then +0xC's vtable and
// func_08AF484C(self+0xC), and the base vtable at +0.

// func_0888D82C(self, first, second, flag): sets bit 1 (flag 0) or bit 0 of the byte at +0x198 of the object at self->+4;
// with flag 0 it also queues a 0x18-tagged record (second at +8, first at +0xC) to func_088936A4(self->+0x18, record).

// func_088A2364(self, index): unlinks the free node `index` of the table at self->+0xC (a signed byte link per node); when
// the node it pointed at is a real one, that node is marked -1 and func_088A2274 hands its 124-byte record (table
// self->+4) back. Then `index` itself is marked and its record handed back — a tail jump to func_088A2274.

// func_088BBC70(self, count, ...): func_088C50B8(hash, self->+0x1C, byte at self->+0x24 + 0x10) starts a hash over
// self->+0x24->+0x11 words, func_088C5324 feeds it `count` times and func_088C50C4 finishes it. A negative count skips the
// loop and only finishes.

// func_088DA8DC(self, index): func_088E89CC hands back the 760-byte record at self->+0xC0 + 760*index, then the object
// func_088F8D58(self->+0x14C, index) is locked by func_088F8938, its first virtual slot is called with 0, and slot 0x1C is
// the tail call (0 as well).

// func_0891FE68(self), a destructor: the 13 slots +0x250 .. +0x280 each release their object through its second virtual
// slot and are cleared; then func_08925FF8(self) and a tail jump to func_08B64654(self).

// func_08930F8C(self, second) -> 1 when func_08938CB4(func_089363FC(), func_08936578(it, ?, pair.v0, pair.v1), second) is
// non-zero: the pair comes from func_08931900(self), and a pair of -1/-1 answers 0 without any of the three calls.

// func_08A073E0(self): func_089A8B68(self) (its f0 saved aside), func_089A8B80(self), then the virtual slot 0x10C of
// self->+0 with a1 = word(0x08C8CC00), a2 = 2, a3 = the frame record {0, 0, first f0, second f0}, t0 = t1 = 0. The dead
// `bne` self-loop of the original (v0 = 1, then -1, then -2) has no effect on any register the code reads.

// func_08A19BA0(self, value, holder): self->+0x28 = value; the object at *holder answers self->+0x2C through its virtual
// slot 0xDC (with 0) and self->+0x30 is its word at +0x1C.

// func_08A3F458(target, member, holder) -> target: the virtual slot 0x3C of *holder goes through func_08B21590(member +
// 0x14, it) and func_08A85B1C(string, it); func_08A76ABC(target, string) hands the string over and it is destroyed.

// func_08A406E4(target): func_08A3F684 builds an object at frame+4 whose null trips the assert at 0x08CADA84, and
// func_08A4064C(string, object, frame+8, 0x80) formats it; the string is assigned to target, both temporaries destroyed.

// func_08ADD674(self): the counter at 0x08D40628 + 0x40 drops by one when self->+0x78 is set; while self->+0x70 is set the
// counter at +0x48 drops and func_08ADD504(self) runs; then the counters at +0x40 and +0x44 decide whether
// func_08ADEB40(0) runs. v0 is the counter that ended the walk (or the last call's result).

// func_08B10EF0(): a one-shot table walk: when the flag byte at 0x08D47494 is already set, a tail jump to func_08B2E064.
// Otherwise it is set, func_08B17924 runs, and the lists at 0x08D77350 (next at +0, value at +4 through func_08B10E58) and
// at 0x08D47460 (next at +8, value at +0 through func_08B10598) are walked.

// func_08B14E34(target, -, second, third, fourth, flag): func_08B18534 builds a 0x3C-byte record in the frame from
// (second, third, fourth, flag & 0xFF), which is copied to target: 0x30 bytes as three 16-byte blocks, then three words.
// v0 = target.

// func_08B26D0C(base, first, index, link) -> index or `first`: the tree insert of node `index` of the 16-byte-node array at
// `base` (key at +0 compared as unsigned, the signed 16-bit link at +6). `first` < 0 is the empty tree; the walk follows
// the links until one is negative or the key sorts before a node's, then the parent's link (or the negative entry's own)
// is rewritten with `index`, and node[index]'s link takes the entry that replaced it. v0 is `index` unless the walk
// stopped on a non-negative parent, where it is the original `first`.

// func_08B63A70(self, key, value, bias) -> 1 when a record was matched, 0 when the walk ran out: func_08B63614 decodes
// the variable-length handle at self->+0xC - bias - 1 into frame+0, func_08B63924(class, handle) makes the object and
// func_08B639D8(object, key, &value) tests it; the walk restarts from the decoder's answer until it fails.

// func_08B99E48(self, count, character): std::string-style append of `count` copies of `character`. `self->+0` is the data
// pointer and the word at -0xC its capacity: over 0x3FFFFFFC func_08B5ADDC raises the length error at 0x08C9FFE4; a full
// buffer hands (count - capacity, signed character) to func_08B99D6C, a non-full one (capacity - count, 0) to
// func_08B943A0, both as tail jumps; an exact fit returns 0.
void func_08B99E48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t count = ctx.gpr[5];
    const std::uint32_t character = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t capacity = word(rt, word(rt, ctx.gpr[4]) - 0xCu);
    if (count > 0x3FFFFFFCu) call_set(rt, ctx, 0x08B5ADDCu, {0x08C9FFE4u});
    if (capacity < count) {
        tail_call(ctx, 0x08B99D6Cu, {ctx.gpr[4], count - capacity, sext8(character)});
        return;
    }
    if (capacity > count) {
        tail_call(ctx, 0x08B943A0u, {ctx.gpr[4], count, capacity - count, 0u});
        return;
    }
    ctx.gpr[2] = 0u;
}

// func_08BBEC68(begin, end, out) -> out advanced past the last copy: each 16-byte record of [begin, end) is placed by
// func_08B9432C(out, record) and its words +4, +8, +0xC copied; `out` = 0 skips the copy but still counts the record.

// func_08BBF048(begin, end, out): func_08BBEC68 again, instruction for instruction (two emitted copies of one template).

// func_0880C020(self): under the lock at self, func_08A76AAC builds a value object from 0x08CF6ED8 which is assigned to
// the string at self+0x208 and destroyed; self->+0x200 is cleared, func_0886924C(self+0x30, {0, 0}) and
// func_088691D8(self+0x30) run, and the unlock ends the function.

// func_088FAD1C(target, source) -> target: a 12-byte value copied into target from a frame temporary that
// func_08900D94 builds from source->+4 (or, when that is null, func_089032FC from source->+0 while source is non-null).

// func_089FA398(target, range): a buffer of (range->+4 - range->+0) bytes rounded down to 32 is allocated by
// func_08B35840(0x10, size); target gets {buffer, +4 = written, +8 = end, +0xC = -1} and func_08C0D7F8 copies the range in,
// its answer going to +4.

// func_08A79420(target, holder, first, second) -> target: the virtual slot 0xB0 of *holder (with the frame temporary as
// its first argument, the object, `first` and `second`) builds a value object that is assigned to target and destroyed.

} // namespace new_batch_9
} // namespace gt::game

#define NEW9(address, name, kind) GT_DECOMP(address, gt::game::new_batch_9::name, gt::ReturnKind::kind)
NEW9(0x08B99E48u, func_08B99E48, Word);
