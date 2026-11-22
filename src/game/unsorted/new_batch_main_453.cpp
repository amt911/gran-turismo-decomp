// ---- from main-session batch 440 (draft e925ebd8a3c7ebc9c9826beeb4fd1355a208805a) ----
// New batch, main session 440: the functions the fix-list of 2026-11-22 named, written by hand as structured C from
// `tools.disasm`. Most were drafted before and mismatched the original in the gate; each fix is named on the function.
// v0 is left as the original leaves it on every path: a callee that never writes v0 hands the caller's value on, and the
// call helpers (`call_full`, `call_virtual`) also keep v1 / f0, so a callee that leaves v1 alone leaves the caller's
// there (the `jalr` convention the asm relies on: v1 holds the vtable at the call, and a slot that never writes v1 hands
// it back — 0x08A83FB8 and 0x08B42618 store it).
//
// Skipped, with the reason read from the asm (do not draft these without a harness answer for them):
//   0x08BB1534: `j 0x08BB1534` (two instructions, a self jump) — an endless loop; a case can only hang.
//   0x08B35530: `break 0` then `jr $ra` — a trap on entry; the original faults, so no case compares.
//   0x08B7B2E4: setjmp (stores s0-s7, sp, fp, ra, f20-f31 into the buffer and returns 0) — out of scope by rule.
//   0x08B7B34C: the matching longjmp (reloads that block, including sp and ra, and returns a1 or 1) — out of scope.
//   0x08B17104: its first call is 0x08B7B34C(member + 0x2C, 1) — a context restore that reloads sp and ra before the
//     body runs, so a case jumps to whatever saved ra the synthetic record holds and never comes back.
//   0x08B6250C: an exception-registration walk with no `jr ra` and no epilogue: it ends by calling 0x08B6459C, which
//     calls through the handler at 0x08CE0E54 and never returns to it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_440 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values (call_guest's result keeps a1 too).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v1, (object); lw v0, slot(v1); jalr v0`: v0 holds the target at the call and v1 the vtable, so a slot that never
// writes v1 hands the vtable back to the caller.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The high half the loader leaves in a relocated `lui` (the low half is the `addiu`'s immediate): a function that returns
// with such a pair untouched leaves this value in v0.
constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// vmmul.q's source register operand as the instruction encodes it: matrix 2, column 0, transposed (E200).
constexpr u32 kTransposedMatrix2 = 0x28u;

// 0x0886A704 (a0 = object): stores the vtable 0x08CBF680, the handle 0x08B62344(0x4244) at +4 and a string table at +8;
// when the flag byte at 0x08D752D0 is clear it re-registers 0x08D752D8 first (0x08B6441C, 0x08B64494). A flag byte that
// is set returns with v0 = v1 = the relocated `lui` 0x08D70000, not its raw 0xA0000.
void func_0886A704(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 high = lui_of(0x08D752D8u);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0x08CBF680u;
    put(rt, self, 0x08CBF680u);
    const u32 handle = call_full(rt, ctx, 0x08B62344u, {0x4244u}).v0;
    call_full(rt, ctx, 0x0886A5C8u, {handle});
    put(rt, self + 4u, handle);
    ctx.gpr[3] = high;
    ctx.gpr[2] = high;
    const u32 flag = static_cast<u32>(signed_byte(rt, 0x08D752D0u));
    ctx.gpr[5] = flag;
    ctx.gpr[4] = 0x08D752D0u;
    if (flag != 0u) {
        put(rt, self + 8u, 0x08D752D8u);
        ctx.gpr[2] = high;
        return;
    }
    if (call_full(rt, ctx, 0x08B6441Cu, {0x08D752D0u}).v0 != 0u) {
        ctx.gpr[2] = 0x08CBF690u;
        put(rt, 0x08D752D8u, 0x08CBF690u);
        call_full(rt, ctx, 0x08B64494u, {0x08D752D0u});
    }
    put(rt, self + 8u, 0x08D752D8u);
}

// 0x0887336C (a0 = object): a destructor. It stamps 0x08CBFA2C at +0xC and 0x08CBFA00 at +0, releases the object at +0x60
// through its vtable slot 0 (the string at +0x5C goes as a1; both words are cleared), re-stamps +0xC with 0x08CD7310 and
// runs 0x08AF484C(+0xC), then leaves 0x08CBF428 in both +0 and v0.
void func_0887336C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 0xCu, 0x08CBFA2Cu);
    put(rt, self, 0x08CBFA00u);
    const u32 member = word(rt, self + 0x5Cu + 4u);  // s1 + 4: s1 is the object's +0x5C
    ctx.gpr[3] = member;
    if (member != 0u) {
        (void)call_virtual(rt, ctx, member, 0u, {member, word(rt, self + 0x5Cu)});
        put(rt, self + 0x5Cu + 4u, 0u);
        put(rt, self + 0x5Cu, 0u);
    }
    put(rt, self + 0xCu, 0x08CD7310u);
    call_full(rt, ctx, 0x08AF484Cu, {self + 0xCu});
    put(rt, self, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}

// 0x08A83FB8 (a0 = object, a1 = destination, a3 = holder of the value): the object at *a3 answers its virtual at +0x50
// with a 64-bit value that is xored with a0's +0x18 / +0x1C, turned into a new shared control block by 0x08A83160
// (v0/v1 of the slot are its high/low words) and assigned to a1 unless a1 is the frame, which is released instead.
// The slot's v1 is the vtable word when the slot leaves v1 alone; reading the callee's stale v1 here put another arena
// pointer into the block at +0x1C (the gate compared the block's word).

// 0x08AF2D20 (a0 = holder): 0x08AF296C(a0) answers holder[0] + 0x40, a record of three words; they move into the frame's
// stack triple (the record is left zeroed), the triple's first two words and its address go to 0x08C3F8BC, and a non-zero
// first word is released with 0x08B35254. v0 is 0 when there is nothing to release, else that call's answer.
void func_08AF2D20(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call_full(rt, ctx, 0x08AF296Cu, {holder}).v0;
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0xCu), 0u);
    const u32 first = word(rt, record);
    put(rt, frame.at(4u), first);
    put(rt, record, 0u);
    const u32 second = word(rt, record + 4u);
    put(rt, frame.at(8u), second);
    put(rt, record + 4u, 0u);  // the word the frame held there: the zero just stored
    const u32 third = word(rt, record + 8u);
    put(rt, frame.at(0xCu), third);
    put(rt, record + 8u, 0u);
    ctx.gpr[6] = frame.at(0u);
    call_full(rt, ctx, 0x08C3F8BCu, {first, second, frame.at(0u)});
    const u32 pending = word(rt, frame.at(4u));
    ctx.gpr[2] = pending;
    if (pending != 0u) {
        ctx.gpr[4] = pending;
        call_full(rt, ctx, 0x08B35254u, {pending});
    }
}

// 0x08B42618 (a0 = object, a1 = first, a2 = output, a3 = flag byte): the member at +0xB0's virtual at +0x3C answers a
// 64-bit word (member, a1) that goes to the output's +8 / +0xC; 0x08B3FF90(+sp, a1 + 0x12) and 0x08B3FA3C(+sp, 0x4E9D)
// build a record on the frame, and the member's virtual at +0x64 ends with (member, output, record, flag). The slot's v1
// is the member's vtable word when the slot leaves v1 alone — the output's +0xC takes it (the gate compared that word).

// 0x08B56D4C (a0 = object): with bit 10 of the word at +0xD1C set, clears it, takes the matrix 0x08B56A88(object) and the
// one at *(object + 0xD00), multiplies them (vmmul.q M000, E200, M100) and stores the four columns at +0x840 .. +0x870;
// v0 = object + 0x800 either way. The earlier draft loaded the second matrix into C000..C030 instead of C100..C130 and
// multiplied M200 (the untransposed operand), so C000 and the stored matrix came out zero.
void func_08B56D4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, self + 0xD1Cu);
    const u32 cleared = flags & ~0x400u;
    ctx.gpr[3] = cleared;  // `ins $v1, $zero, 10, 1`, in the branch's delay slot
    ctx.gpr[2] = flags & 0x400u;
    if ((flags & 0x400u) != 0u) {
        put(rt, self + 0xD1Cu, cleared);  // the jal's delay slot
        const u32 matrix = call_full(rt, ctx, 0x08B56A88u, {self}).v0;
        for (u32 column = 0u; column < 4u; ++column) gt::vfpu::load_quad(rt, ctx, 8u + column, matrix + 0x10u * column);
        const u32 other = word(rt, self + 0xD00u);
        for (u32 column = 0u; column < 4u; ++column) gt::vfpu::load_quad(rt, ctx, 4u + column, other + 0x10u * column);
        gt::vfpu::matrix_multiply(ctx, 0u, kTransposedMatrix2, 4u, 4u);
        for (u32 column = 0u; column < 4u; ++column) gt::vfpu::store_quad(rt, ctx, column, self + 0x840u + 0x10u * column);
    }
    ctx.gpr[2] = self + 0x800u;
}

// 0x08BE6D44 (dest = a0, count = a1, source = a2): fills `count` 0x28-byte records at dest (a null dest is skipped but
// still advances) from the same source record, stamping dest[0] = 0x08CCE6E0 and copying source +4 .. +0x24 (the two last
// words are read after the first seven stores, so overlapping source and dest copy as the original does). v0 / v1 are
// source +4 / +8 of the last copy; with count 0 v0 keeps the relocated `lui` 0x08CD0000 (the earlier draft returned its
// raw 0x4D0000).
void func_08BE6D44(Runtime &rt, AllegrexContext &ctx) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    ctx.gpr[2] = lui_of(0x08CCE6E0u);  // the first branch's delay slot
    if (count == 0u) return;
    for (u32 done = 1u;; ++done) {
        if (dest != 0u) {
            const u32 w1 = word(rt, source + 4u);
            const u32 w2 = word(rt, source + 8u);
            const u32 w3 = word(rt, source + 0xCu);
            const u32 w4 = word(rt, source + 0x10u);
            const u32 w5 = word(rt, source + 0x14u);
            const u32 w6 = word(rt, source + 0x18u);
            const u32 w7 = word(rt, source + 0x1Cu);
            put(rt, dest + 4u, w1);
            put(rt, dest + 8u, w2);
            put(rt, dest + 0xCu, w3);
            put(rt, dest + 0x10u, w4);
            put(rt, dest + 0x14u, w5);
            put(rt, dest + 0x18u, w6);
            put(rt, dest + 0x1Cu, w7);
            const u32 w8 = word(rt, source + 0x20u);
            const u32 w9 = word(rt, source + 0x24u);
            put(rt, dest, 0x08CCE6E0u);
            put(rt, dest + 0x20u, w8);
            put(rt, dest + 0x24u, w9);
            ctx.gpr[2] = w1;
            ctx.gpr[3] = w2;
        }
        dest += 0x28u;
        if (count == done) return;
    }
}

// 0x08C73920 (a0 = string, a1 / a3 = the two arguments of 0x08B36170, a2 = the start position): walks backwards from
// min(a2, length - a3) (the length is the word at data - 0xC) while 0x08B36170(data + position, a1, a3) answers non-zero,
// and answers the position where it answers 0, or -1 when a3 is longer than the string or the walk runs out.
void func_08C73920(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 position = ctx.gpr[6];
    const u32 count = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    const u32 data = word(rt, self);
    const u32 length = word(rt, data - 0xCu);
    if (length < count) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 last = length - count;
    put(rt, frame.at(0x10u), position);
    put(rt, frame.at(0u), last);
    const u32 start = position < last ? position : last;  // `movz $v0, $sp, $a2`: the frame word unless a2 is below it
    put(rt, frame.at(0x10u), start);
    u32 current = word(rt, frame.at(0x10u));  // `lw $s0, 0x10($sp)`: the position is lived in the frame
    for (;;) {
        if (call_full(rt, ctx, 0x08B36170u, {data + current, other, count}).v0 == 0u) break;
        const u32 next = current - 1u;
        put(rt, frame.at(0x10u), next);
        current = word(rt, frame.at(0x10u));
        if (current == 0xFFFFFFFFu) break;
    }
    ctx.gpr[2] = current;
}

// 0x08C73A98 (a0 = string, a1 = the string 0x08B79998 gets, a2 = the first position, a3 = its third argument): when the
// count is non-zero and the position is below the length (the word at data - 0xC), tests the signed byte at data + position
// forward until 0x08B79998 answers non-zero, and answers that position, else -1. A zero count answers -1 before the data
// word is read at all: dereferencing a0 first walked the arena at +0 (the earlier draft faulted at address 0).
void func_08C73A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 count = ctx.gpr[7];
    u32 position = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    u32 data = word(rt, self);
    ctx.gpr[3] = data;
    while (position < word(rt, data - 0xCu)) {
        const u32 character = static_cast<u32>(signed_byte(rt, data + position));
        if (call_full(rt, ctx, 0x08B79998u, {other, character, count}).v0 != 0u) {
            ctx.gpr[2] = position;
            return;
        }
        data = word(rt, self);
        ctx.gpr[3] = data;
        ++position;
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}

} // namespace
} // namespace new_batch_main_440
} // namespace gt::game

#define MAIN440(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_440::name, gt::ReturnKind::kind)
MAIN440(0x0886A704u, func_0886A704, Word);
MAIN440(0x0887336Cu, func_0887336C, Word);
MAIN440(0x08AF2D20u, func_08AF2D20, Word);
MAIN440(0x08B56D4Cu, func_08B56D4C, Word);
MAIN440(0x08BE6D44u, func_08BE6D44, Word);
MAIN440(0x08C73920u, func_08C73920, Word);
MAIN440(0x08C73A98u, func_08C73A98, Word);

// ---- from main-session batch 441 (draft bab1a5eb0b1703d7e33b0a7f17eb5055b70f8b5d) ----
// Main-session batch 441: functions re-drafted from tools.disasm after an earlier draft mismatched the
// original in the gate (the mismatch the gate reported is named in each function's comment) or was
// skipped twice as too hard. Structured C: named typed locals, guest memory through the helpers, every
// argument register a callee reads is passed, every exit leaves v0 as the asm leaves it.
//
// Every call goes through call_set / call_keep (the callee's v0 / v1 / f0 stay in the registers, as after
// a `jal`), the callee-saved registers the original keeps live across its calls are mirrored in ctx
// (SavedRegs restores the entry values on the way out), and a `jal`'s delay slot is run before its call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_441 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline std::int32_t signed_of(u32 value) { return static_cast<std::int32_t>(value); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline std::int8_t byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the registers like the original's after the `jal`.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// The same with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 holds the vtable and v0 the slot's address when the
// callee starts.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}

// The callee-saved registers s0-s7 and fp as they were at entry: the original saves them in its frame
// and restores them before it returns or tail-calls.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// The reference-count step of a shared object: `ll/sc` on a word of guest memory (single-threaded here,
// the host never preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address
// and v0 = 1 (the successful `sc`); true when the old value was 1.
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// The element index the iterator code computes: (node - word(word(self + 4))) >> 4 (arithmetic) times the
// inverse of 30 (0xEEEEEEEF), truncated to a signed halfword; -1 for a null node.
inline u32 node_index(Runtime &rt, u32 self, u32 node) {
    if (node == 0u) return 0xFFFFFFFFu;
    const u32 units = static_cast<u32>(signed_of(node - word(rt, word(rt, self + 4u))) >> 4);
    return sext16(units * 0xEEEEEEEFu);
}

// The guarded static D_08D750F8 (guard byte, func_08B6441C / func_08B64494) holds D_08D75100 (set to
// D_08CBCD90 on the first call); then `slot` = D_08D75100. s1 = the guard, s2 = the holder, v0 = the lui
// of the high half (0x08D70000) when the guard was set or func_08B6441C answered 0, the last call's
// otherwise.
inline void guarded_holder(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 guard = 0x08D750F8u, holder = 0x08D75100u;
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = static_cast<u32>(byte_at(rt, guard));
    ctx.gpr[17] = guard;
    bool acquired = false;
    if (ctx.gpr[2] == 0u) {
        const u32 answer = call_set(rt, ctx, 0x08B6441Cu, {guard});
        if (answer != 0u) acquired = true;
        else ctx.gpr[2] = 0x08D70000u;
    } else {
        ctx.gpr[2] = 0x08D70000u;
    }
    ctx.gpr[18] = holder;
    if (acquired) {
        ctx.gpr[2] = 0x08CBCD90u;
        put(rt, holder, 0x08CBCD90u);
        call_set(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, slot, holder);
}

// ---------------------------------------------------------------------------------------------------------
// func_08B2E620 (a0 = a stack object the initializer at 0x08B7A13C fills, a1 = a thread record):
// func_08B7A13C(frame), func_08C7A8E0() (the module id, stored at frame + 0x37C), the frame pointer goes
// to the thread context at $k0 + 4, func_08B2E434(), FCSR = 0, then the callback at a1[1] runs with
// a1[2]; func_08B1B87C(), func_08B2E55C(), func_08C7AA50(a1[0], 1). With the byte at a1 + 0xC clear
// v0 = 0; otherwise func_08B2E1AC(a1, 1), func_08C7AA68(0) and v0 = -1.

// ---------------------------------------------------------------------------------------------------------
// func_08BE834C (a0 = destination array, a1 = count, a2 = source array): copies `count` records of 0x40
// bytes - the two words at +4/+8, the five float words at +0xC..+0x1C, the vtable 0x08CCFC90 at +0, and
// the two 0x10-byte members at +0x20 and +0x30. A zero count does nothing (the earlier draft's do-while
// ran once and walked the destination off RAM). v0 is the last 0x089FA280 result (untouched when the
// count is zero or the destination is 0).
void func_08BE834C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    ctx.gpr[17] = source;
    ctx.gpr[19] = count;
    ctx.gpr[20] = 0x08CCFC90u;
    if (count == 0u) return;
    u32 destination = ctx.gpr[4];
    u32 index = 0u;
    do {
        ctx.gpr[16] = destination;
        ctx.gpr[18] = index;
        ++index;
        ctx.gpr[4] = destination + 0x20u;
        ctx.gpr[5] = source + 0x20u;
        if (destination != 0u) {
            put(rt, destination + 4u, word(rt, source + 4u));
            put(rt, destination + 8u, word(rt, source + 8u));
            for (u32 offset = 0xCu; offset <= 0x1Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
            put(rt, destination, 0x08CCFC90u);
            call_set(rt, ctx, 0x089FA280u, {destination + 0x20u, source + 0x20u});
            ctx.gpr[16] = destination;
            call_set(rt, ctx, 0x089FA280u, {destination + 0x30u, source + 0x30u});
        }
        destination += 0x40u;
    } while (index != count);
}

// ---------------------------------------------------------------------------------------------------------
// func_08BF6664 (a0 = self, a1 = holder, a2 = argument): two tagged member-function pointers. The tag at
// self + 0x18 picks its object (`word(holder) + (tag >> 1)`, bit 0 = the object form) and the slot at
// self + 0x14 the function; the result plus the tag at self + 0x28 (slot at self + 0x24) gives the tail
// target, and func_08B8C590(argument) its a1. (The earlier draft used a `tagged_int` template of another
// shape.)

// ---------------------------------------------------------------------------------------------------------
// func_0882D4BC (a0 = record, a1 = a first key, a2 = a second key, a3 = a third):
// func_08B85EB8(&temporary, a2, &byte), func_0899C764(&value, a0, a1, &temporary, a3),
// func_089A9324(a0, &value), then the string releases. The release takes the reference count at
// data - 4 (0x08B60804) and frees the body at data - 0xC (0x08B8542C) - the earlier draft passed the body
// to 0x08B60804, which answered 8 where the original answers 0. When the body is the shared empty one
// (0x08D74FD0) v0 keeps that address.
void func_0882D4BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const u32 temporary = frame.at(4u);
    const u32 value = frame.at(8u);
    ctx.gpr[20] = record;
    ctx.gpr[17] = first;
    ctx.gpr[19] = third;
    ctx.gpr[18] = temporary;
    ctx.gpr[16] = value;
    call_set(rt, ctx, 0x08B85EB8u, {temporary, second, frame.at(1u)});
    call_set(rt, ctx, 0x0899C764u, {value, record, first, temporary, third});
    call_set(rt, ctx, 0x089A9324u, {record, value});
    call_set(rt, ctx, 0x08A5B9ECu, {value});
    const u32 data = word(rt, temporary);
    const u32 body = data - 0xCu;
    ctx.gpr[16] = body;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;
    if (body != 0x08D74FD0u) {
        const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (signed_of(references) <= 0) call_set(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
}

// ---------------------------------------------------------------------------------------------------------
// func_08877354 (a0 = a factory): func_08AB85F0(&temporary), func_08AB856C(&temporary),
// func_08B77BF4(key) whose v0/v1 pair goes to func_08B71EC8 as a float; when the word at temporary + 8 is
// positive, func_088757B0(factory, 0x08CA0074) and its +0xC member through func_08AF4458 with the float
// (f12); then the string release of the temporary. When the body is the shared empty one (0x08D75298) v0
// keeps that address - the earlier draft left 0 there.
void func_08877354(Runtime &rt, AllegrexContext &ctx) {
    const u32 factory = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    const u32 temporary = frame.at(4u);
    ctx.gpr[17] = factory;
    ctx.gpr[16] = temporary;
    call_set(rt, ctx, 0x08AB85F0u, {temporary});
    call_set(rt, ctx, 0x08AB856Cu, {temporary});
    const GuestResult pair = call_keep(rt, ctx, 0x08B77BF4u, {ctx.gpr[2]});
    const GuestResult measured = call_keep(rt, ctx, 0x08B71EC8u, {pair.v0, pair.v1});
    const float value = measured.f0;
    ctx.gpr[4] = factory;
    ctx.gpr[5] = 0x08CA0074u;
    if (signed_of(word(rt, temporary + 8u)) > 0) {
        const u32 found = call_set(rt, ctx, 0x088757B0u, {factory, 0x08CA0074u});
        if (found != 0u) {
            ctx.fpr[12] = value;
            call_keep(rt, ctx, 0x08AF4458u, {found + 0xCu});
        }
    }
    const u32 data = word(rt, temporary);
    const u32 body = data - 0xCu;
    ctx.gpr[16] = body;
    ctx.gpr[2] = 0x08D75298u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;
    if (body != 0x08D75298u) {
        const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = body;
        ctx.gpr[5] = frame.at(0u);
        if (signed_of(references) <= 0) call_set(rt, ctx, 0x08B93554u, {body, frame.at(0u)});
    }
}

// ---------------------------------------------------------------------------------------------------------
// func_08A58394 (a0 = self, a1 = an owner): func_08A76ACC(self), vtable 0x08CB7730 at self,
// func_08A52A98(self + 0x14, owner), the owner's object (word at owner) through its slot 0x120 - with the
// old use count func_08A52A98 leaves in a1, which the original passes on -, func_08A5BC20(0x18, 4),
// func_08A56018(block, 0, answer, 0, 0) stored at self + 0x18 through func_08A5BAB8, and self + 0x1C = 0.

// ---------------------------------------------------------------------------------------------------------
// func_08BF9F3C (a0/a1 = first sorted range's [start,end), a2/a3 = second's, t0 = destination): the merge
// of two arrays of 8-byte records (record[0] -> the object whose key at +0x134 is compared signed,
// record[1] the tie breaker). The original's entry sits on the loop test at 0x08BF9F3C and jumps back
// into the shared loop head at 0x08BF9ED4; when one range runs out the rest of the other is copied.
// v0 = the destination after the last copied record.

// ---------------------------------------------------------------------------------------------------------
// func_08B1F2B8 (a0 = self): walks a list of string segments: each entry is looked up
// (0x08B1F67C(self + 0x10, &index)), its length taken (0x08B1F4DC) and a comparison run (0x08B1F4F4,
// 0x08B1F5DC); on a match the last entry advances (0x08B1F1C4(self, current) - its a1 is the entry, not
// the leftover register: the earlier draft corrupted the object with a wrong a1) until the entry is the
// one at self + 0x20. v0 = the matching entry, or 0.

// ---------------------------------------------------------------------------------------------------------
// func_08B34B2C (a0 = self): snapshots the state words +0x18..+0x24 into the frame, resets them (+0x20 = 1,
// +0x1C/+0x24 = -1, +0xC = the frame), runs 0x08B349C4/0x08B34748 between 0x08C7A888 (CpuSuspendIntr) and
// 0x08C7A8A8 (CpuResumeIntr, with the state the suspend left in a0) and restores the snapshot. v0 is the
// last call's (the earlier draft answered the local flag instead of 0x0B).

// ---------------------------------------------------------------------------------------------------------
// func_0887C6AC (a0 = a holder, a1 = a value): vtable 0x08CBFE88 at the holder, func_08B62344(0x368)
// (the object; its word 0 = a1), 0x18 12-byte slots from +4 zeroed through func_08AC26A4(slot + 8, 0), 0x30
// more from +0x124, two halfwords at +0x364/+0x366 cleared, holder + 4 = the object, then the guarded
// static 0x08D753F8 (0x08D75400 set to 0x08CBFED8 on the first call) goes to holder + 8. v0 is the lui
// 0x08D70000 when the guard was already set or func_08B6441C answered 0 (the earlier draft answered the
// unrelocated 0x000A0000), the last call's otherwise.
void func_0887C6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[19] = self + 4u;
    ctx.gpr[16] = value;
    put(rt, self, 0x08CBFE88u);
    const u32 object = call_set(rt, ctx, 0x08B62344u, {0x368u});
    put(rt, object, value);
    ctx.gpr[18] = object;
    u32 cursor = object + 4u;
    ctx.gpr[16] = cursor;
    for (u32 index = 0x18u; index != 0u; --index) {
        call_set(rt, ctx, 0x08AC26A4u, {cursor + 8u, 0u});
        cursor += 0xCu;
        ctx.gpr[16] = cursor;
        ctx.gpr[17] = index - 1u;
    }
    cursor = object + 0x124u;
    ctx.gpr[16] = cursor;
    for (u32 index = 0x30u; index != 0u; --index) {
        call_set(rt, ctx, 0x08AC26A4u, {cursor + 8u, 0u});
        cursor += 0xCu;
        ctx.gpr[16] = cursor;
        ctx.gpr[17] = index - 1u;
    }
    rt.memory().store16(object + 0x364u, 0u);
    rt.memory().store16(object + 0x366u, 0u);
    put(rt, self + 4u, object);
    // The guarded static: the guard byte at 0x08D753F8, func_08B6441C / func_08B64494, holder 0x08D75400.
    const u32 guard = 0x08D753F8u;
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[16] = guard;
    ctx.gpr[2] = signed_of(byte_u(rt, guard));
    bool acquired = false;
    if (ctx.gpr[2] == 0u) {
        const u32 answer = call_set(rt, ctx, 0x08B6441Cu, {guard});
        if (answer != 0u) acquired = true;
        else ctx.gpr[2] = 0x08D70000u;
    } else {
        ctx.gpr[2] = 0x08D70000u;
    }
    ctx.gpr[17] = 0x08D75400u;
    if (acquired) {
        ctx.gpr[2] = 0x08CBFED8u;
        put(rt, 0x08D75400u, 0x08CBFED8u);
        call_set(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, self + 8u, 0x08D75400u);
}

// ---------------------------------------------------------------------------------------------------------
// func_08875138 (a0 = a holder): with the block word(a0) set, the shared pointers of the 5-slot array at
// block + 0x830 (8 bytes each, object at +4) are released from the last down (0x088B- style use count at
// +4, weak count at +8 and slots 8 / 0xC), then func_0887BEB0(block + 0x814), func_08AD0574(block + 0x3E0),
// func_08AD0700(block + 0x10) and a tail jump to func_08B64654(block). v0 = block + 0x830 on the null path
// (the `beqz` delay computes it; the earlier draft returned the entry v0).
void func_08875138(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = block + 0x830u;
    if (block == 0u) return;
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = block;
    const u32 first = block + 0x830u;
    ctx.gpr[19] = first;
    u32 slot = block + 0x858u;
    ctx.gpr[17] = slot;
    while (slot != first) {
        slot -= 8u;
        ctx.gpr[17] = slot;
        const u32 object = word(rt, slot + 4u);
        ctx.gpr[16] = object;
        if (object != 0u) {
            if (count_down(rt, ctx, object + 4u)) {
                call_virtual_at(rt, ctx, object, 8u, {object});
                if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
            }
        }
    }
    call_set(rt, ctx, 0x0887BEB0u, {block + 0x814u});
    call_set(rt, ctx, 0x08AD0574u, {block + 0x3E0u});
    call_set(rt, ctx, 0x08AD0700u, {block + 0x10u});
    tail_call(ctx, 0x08B64654u, {block});
}

// ---------------------------------------------------------------------------------------------------------
// func_08C48EC4 (a0 = self, a1 = a source iterator, a2 = a target iterator): the 16 bytes of the source are
// copied into the frame. Without a node in target (+0xC), func_08C48CDC(self, &copy, target).
// Otherwise, unless target + 8 is the source's node: func_08C46DAC(self + 0xC, index of the source's node,
// self) when self + 0xC is set, then a tail jump to func_08C46DAC(target + 0xC, index of self + 8,
// self, self). The index computation leaves v0 = 0xEEEEEEEF (the multiplier), which the tail call carries
// when the callee never writes v0 - the earlier draft's v0 was the first call's answer.
void func_08C48EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 target = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    ctx.gpr[17] = target;
    const u32 copy = frame.at(0u);
    const u32 last = word(rt, source + 0xCu);
    const u32 node = word(rt, source + 8u);
    put(rt, copy, word(rt, source));
    put(rt, copy + 4u, word(rt, source + 4u));
    put(rt, copy + 0xCu, last);
    put(rt, copy + 8u, node);
    if (word(rt, target + 0xCu) == 0u) {
        call_set(rt, ctx, 0x08C48CDCu, {self, copy, target});
        return;
    }
    ctx.gpr[2] = word(rt, target + 8u);
    if (ctx.gpr[2] == node) return;
    u32 target_last = word(rt, target + 0xCu);
    const u32 own = word(rt, self + 0xCu);
    if (own != 0u) {
        const u32 index = node_index(rt, self, node);
        if (node != 0u) ctx.gpr[2] = 0xEEEEEEEFu;
        // func_08C46DAC also spills a3 (= the source's last word) and t0-t3 (= the source's node, the
        // target's last word and the entry t2/t3); 08C46DA4 reads only a0/a1, but the original passes them.
        call_set(rt, ctx, 0x08C46DACu, {own, index, self, last, node, target_last, ctx.gpr[10], ctx.gpr[11]});
        target_last = word(rt, target + 0xCu);
    }
    const u32 next = word(rt, self + 8u);
    const u32 index = node_index(rt, self, next);
    if (next != 0u) ctx.gpr[2] = 0xEEEEEEEFu;
    tail_call(ctx, 0x08C46DACu, {target_last, index, self, self, node, target_last, ctx.gpr[10], ctx.gpr[11]});
}

// ---------------------------------------------------------------------------------------------------------
// func_0897FB14 (a0 = a receiver): func_0896BF44(a0), then for every item of the list func_08BEEA3C(0)
// returns (item = word(item + 0xC)): func_08B85EB8(&name, word(item), &end), func_08B88F44(&value, &name),
// func_08BE9D90(receiver, &value) and the release of both temporaries (0x08B60804(data - 4, -1), then
// 0x08B8542C(body, sp + 1) for the value and 0x08B8542C(body, sp) for the name). v0 is the last call's.

// ---------------------------------------------------------------------------------------------------------
// func_0880D478 (a0 = this, a1 = an argument): func_0896B0E4(this, a1); source = func_089BD4DC(this),
// block = func_08B62344(0x210), func_0880BF70(block, source). With block different from the word at 0xE8:
// the object at 0xEC, when set, has its vtable slot 0 called with (object) and both words are cleared; the
// word at 0xE8 = block; the guarded static 0x08D750F8 (0x08D75100 set to 0x08CBCD90 on the first call) and
// the word at 0xEC = 0x08D75100; the tail call is func_0880B5E8(the word at 0xE8, a1). (Same body as the
// fixed draft of hot_batch_87: the allocation must not be captured in the delay slot of the next call.)
void func_0880D478(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegs saved(ctx);
        ctx.gpr[18] = self;
        ctx.gpr[19] = argument;
        call_set(rt, ctx, 0x0896B0E4u, {self, argument});
        ctx.gpr[4] = self;
        const u32 source = call_set(rt, ctx, 0x089BD4DCu, {self});
        ctx.gpr[4] = 0x210u;
        ctx.gpr[16] = source;
        const u32 block = call_set(rt, ctx, 0x08B62344u, {0x210u});
        ctx.gpr[4] = block;
        ctx.gpr[5] = source;
        ctx.gpr[17] = block;
        call_set(rt, ctx, 0x0880BF70u, {block, source});
        const u32 current = word(rt, self + 0xE8u);
        ctx.gpr[5] = current;
        ctx.gpr[16] = self + 0xE8u;
        if (block != current) {
            const u32 object = word(rt, self + 0xECu);
            ctx.gpr[4] = object;
            if (object == 0u) {
                put(rt, self + 0xE8u, block);
            } else {
                const u32 table = word(rt, object);
                const u32 function = word(rt, table);
                ctx.gpr[3] = table;
                ctx.gpr[2] = function;
                (void)call_keep(rt, ctx, function, {object});
                put(rt, self + 0xECu, 0u);
                put(rt, self + 0xE8u, 0u);
                put(rt, self + 0xE8u, block);
            }
            guarded_holder(rt, ctx, self + 0xECu);
        }
        ctx.gpr[4] = word(rt, self + 0xE8u);
        ctx.gpr[5] = argument;
    }
    tail_call(ctx, 0x0880B5E8u, {word(rt, self + 0xE8u), argument});
}

} // namespace
} // namespace new_batch_main_441
} // namespace gt::game

#define MAIN441(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_441::name, gt::ReturnKind::kind)
MAIN441(0x0882D4BCu, func_0882D4BC, Word);
MAIN441(0x08877354u, func_08877354, Word);
MAIN441(0x0880D478u, func_0880D478, Word);
MAIN441(0x0887C6ACu, func_0887C6AC, Word);
MAIN441(0x08875138u, func_08875138, Word);
MAIN441(0x08BE834Cu, func_08BE834C, Word);
MAIN441(0x08C48EC4u, func_08C48EC4, Word);

// ---- from main-session batch 442 (draft 4f9ab7cda59e83ff6ff239f82a66a91fc94d4017) ----
// Main-session batch 442: functions an earlier draft mismatched in the gate (fix_info), rewritten by hand from
// `tools.disasm`. Three shapes:
//  - the "register every name of a list" tail (seven instances that differ only in their two getters), where the earlier
//    draft dropped the pair's second member (the node stored at sp + 0x14, i.e. in the `jal`'s delay slot) and so its
//    inserts wrote none of the map nodes the original writes;
//  - the `movz`-heavy scaling loops (0x08C4FD6C, 0x088D4014), where the earlier draft read `movz rd, rs, rt` backwards
//    ("move if rt != 0"): `movz` writes rd only when rt is ZERO, so the clamp arms were swapped;
//  - the singletons whose last register is a leftover (0x08B34748's `lw v0, 0x24(s0)` before the resume, 0x08B03CE4's
//    12 * next index) and the float one (0x08B6C020), whose negative arm divides 0/0 and must leave the host's NaN.
// Delay slots are read as "before the branch / call"; v0 (and f0 for the float function) ends exactly as the asm leaves
// it on every exit. Callee-saved registers the body writes are restored at the end. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_442 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Callee-saved registers: the body writes them where the original does (a callee may read them) and the caller's values
// come back at the end, as the original's prologue/epilogue pair does.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.gpr[reg];
            ++index;
        }
    }
    ~SavedRegisters() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.gpr[registers_[index]] = saved_[index];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    unsigned registers_[10]{};
    u32 saved_[10]{};
};

// $f20-$f31 are callee-saved and compared.
class SavedFloats {
public:
    SavedFloats(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.fpr[reg];
            ++index;
        }
    }
    ~SavedFloats() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.fpr[registers_[index]] = saved_[index];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    unsigned registers_[4]{};
    float saved_[4]{};
};

// A guest call; afterwards `v0` holds its answer, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same with the argument registers set as the original sets them right before the `jal`; the ones the call leaves
// out keep the caller's value (EABI: a0-a3, t0-t3).
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_set(rt, ctx, target, arguments).v0;
}
// A `jalr` through a register: v1 = the vtable the slot was read from, v0 = the slot (a callee that never writes v0
// hands its own address back).
GuestResult call_indirect(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                          std::initializer_list<float> floats = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 sext16(u32 value) { return static_cast<std::int16_t>(value & 0xFFFFu); }
s32 sext8(u32 value) { return static_cast<std::int8_t>(value & 0xFFu); }

// --- the "register every name of a list" tail (seven instances) ------------------------------------------------------
// a0 = self. base(self) prepares the object and head(0) answers the first node of a singly linked list (next at +0x0C).
// For every node: its word at +0 goes through two string temporaries on the stack (0x08B85EB8(&text, node[0], &flag),
// then 0x08B88F44(&pair.name, &text)), the node itself is stored next to the name (the pair's second member at
// sp + 0x14, in the insert's delay slot) and 0x08BE9D90(self, &pair) inserts the pair into self's map. Both temporaries
// are then released: a temporary that is not the shared empty cell 0x08D74FD0 has 0x08B60804(&temporary - 4, -1) drop a
// reference and, when that answers not-positive, 0x08B8542C(&temporary - 0xC, scratch) frees it. v0 is whatever the last
// call left (the first getter's answer, 0, when the list is empty).
inline void release_temporary(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyCell = 0x08D74FD0u;
    if (data - 0xCu == kEmptyCell) return;
    const u32 references = call_set_value(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
}
inline void register_names(Runtime &rt, AllegrexContext &ctx, u32 base, u32 head) {
    constexpr u32 kEmptyCell = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x50u);
    const u32 text = frame.at(4u);
    const u32 flag = frame.at(2u);
    const u32 pair = frame.at(0x10u);
    ctx.gpr[21] = self;  // s5
    ctx.gpr[19] = text;  // s3
    ctx.gpr[22] = flag;  // s6
    ctx.gpr[20] = kEmptyCell;
    ctx.gpr[18] = pair;
    (void)call_set(rt, ctx, base, {self});
    u32 node = call_set_value(rt, ctx, head, {0u});
    ctx.gpr[17] = node;
    if (node == 0u) return;
    for (;;) {
        (void)call_set(rt, ctx, 0x08B85EB8u, {text, word(rt, node), flag});
        (void)call_set(rt, ctx, 0x08B88F44u, {pair, text});
        put(rt, frame.at(0x14u), node);  // the pair's second member, in the insert's delay slot
        (void)call_set(rt, ctx, 0x08BE9D90u, {self, pair});
        release_temporary(rt, ctx, word(rt, pair), frame.at(1u));
        ctx.gpr[2] = word(rt, text);
        release_temporary(rt, ctx, word(rt, text), frame.at(0u));
        node = word(rt, node + 0xCu);
        if (node == 0u) return;
        ctx.gpr[17] = node;
    }
}
void func_089A4AE4(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A0DF1Cu, 0x08BF5A9Cu); }
void func_089B8580(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A0DF1Cu, 0x08BFDEDCu); }
void func_089B9B48(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x089BCCDCu, 0x08BFE5A4u); }
void func_089D0A5C(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x089958A0u, 0x08C02400u); }
void func_089F88A0(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x089D7BE0u, 0x08C0C34Cu); }
void func_089FFE38(Runtime &rt, AllegrexContext &ctx) { register_names(rt, ctx, 0x08A10020u, 0x08C0EF40u); }

// --- 0x088D4014 -----------------------------------------------------------------------------------------------------
// (a0 = the output record, a1 = a holder, a2 = an index; a3 is only passed on) 0x088D2F9C(sp, a1, a2, a3) prepares a
// projection block, 0x088DB5C4(holder[0]) answers a count and 0x088D9F80(holder[0]) a total. With the count zero
// 0x088D3E98(a0, a1, a2, a3) runs and a0 comes back. Otherwise the total (1.0f when it is not positive) scales the two
// clamps and 0x088FB028(holder[0])'s answer: ratio = its float / scale, the index clamped to at most total - 1 gives
// ratio * index, which is spilled at sp + 0x18 and handed as $f12 (with $f13 = 0) to
// 0x088D390C(holder[0][0x61C], sp, sp + 0xC, 6), whose block the record copies: floats at +0..+0x14 from sp + 0..0x14,
// the spilled float at +0x18, the word at +0x1C, byte +0x20 = 1. v0 = the record.

// --- 0x089EC820 -----------------------------------------------------------------------------------------------------
// (a0 = self, a1 = the destination buffer, a2..t3 = the variadic arguments, spilled into the frame at sp + 0x238) The
// byte at self + 0x24 picks the first half: when it is set and the count at self + 0x20 is positive, each round takes
// the stream at self + 0x10 (asserting when it is null, 0x08A5BB7C(0x08CA7CD0)), passes it to 0x08A71AB8(stream, 9) and
// bumps self + 0x28 by one. 0x08B375C8(buffer, 0x200, a1, &arguments) then formats the text (its length is s2), the
// stream's virtual slot 0x10C receives (stream, buffer, length), self + 0x28 grows by the length and
// 0x08B35F60(buffer) answers the number of bytes to skip: the byte at self + 0x24 becomes (buffer[used - 1] == '\n').
// v0 = buffer + used.
void func_089EC820(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 buffer = ctx.gpr[5];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u});
    GuestFrame frame(ctx, 0x250u);
    ctx.gpr[19] = buffer;  // s3
    ctx.gpr[17] = self;    // s1
    const u32 finished = byte_u(rt, self + 0x24u);
    put(rt, frame.at(0x238u), ctx.gpr[6]);
    put(rt, frame.at(0x23Cu), ctx.gpr[7]);
    put(rt, frame.at(0x240u), ctx.gpr[8]);
    put(rt, frame.at(0x244u), ctx.gpr[9]);
    put(rt, frame.at(0x248u), ctx.gpr[10]);
    put(rt, frame.at(0x24Cu), ctx.gpr[11]);
    u32 rounds = 0u;  // s2
    if (finished != 0u && static_cast<s32>(word(rt, self + 0x20u)) > 0) {
        for (;;) {
            const u32 stream = word(rt, self + 0x10u);
            ++rounds;
            ctx.gpr[16] = stream;  // s0
            if (stream == 0u) {
                ctx.gpr[4] = 0x08CA7CD0u;
                (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7CD0u});
            }
            (void)call_set(rt, ctx, 0x08A71AB8u, {stream, 9u});
            put(rt, self + 0x28u, word(rt, self + 0x28u) + 1u);
            if (!(static_cast<s32>(rounds) < static_cast<s32>(word(rt, self + 0x20u)))) break;
        }
    }
    ctx.gpr[20] = frame.at(4u);  // s4
    ctx.gpr[6] = buffer;         // a2 = s3, in the format call's delay slot
    put(rt, frame.at(0u), frame.at(0x238u));
    const u32 length = call_set_value(rt, ctx, 0x08B375C8u,
                                      {frame.at(4u), 0x200u, buffer, frame.at(0x238u)});
    ctx.gpr[18] = length;  // s2
    const u32 stream = word(rt, self + 0x10u);
    ctx.gpr[16] = stream;  // s0
    if (stream == 0u) {
        ctx.gpr[4] = 0x08CA7CD0u;
        (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7CD0u});
    }
    const u32 table = word(rt, stream);
    ctx.gpr[3] = table;
    (void)call_indirect(rt, ctx, word(rt, table + 0x10Cu), {stream, frame.at(4u), length});
    const u32 advanced = length + word(rt, self + 0x28u);
    put(rt, self + 0x28u, advanced);
    const u32 used = call_set_value(rt, ctx, 0x08B35F60u, {buffer});
    const u32 end = buffer + used;
    const s32 last = sext8(byte_u(rt, end - 1u));
    rt.memory().store8(self + 0x24u, static_cast<std::uint8_t>(last == 0xA ? 1u : 0u));
    ctx.gpr[2] = end;
}

// --- 0x08B03CE4 -----------------------------------------------------------------------------------------------------
// (a0 = the object (its table at +0x60, its base at +0), a1 = an index into a 240-byte stride, a2 = an argument passed
// on, a3 = a record whose signed halfword at +4 is an index, t0 = an object with a vtable) A negative index ends the
// function with v0 = that index. Otherwise the record at object[0x60] + 84 * index is walked: while it exists, when its
// byte +0x50 is below 3 the virtual slot at vtable + 8 runs with (t0, object[0] + 240 * a1, a2, record + 0x18,
// record + 0xC, record) and $f12/$f13/$f14 = its floats at +0x34 / +0x24 / +0x2C; then the signed halfword at +0x52 is
// the next index, and a negative one ends the function with v0 = 12 * it.
void func_08B03CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 table_index = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 record = ctx.gpr[7];
    const u32 source = ctx.gpr[8];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u});
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[19] = source;    // s3
    ctx.gpr[20] = argument;  // s4
    const s32 index = sext16(half_u(rt, record + 4u));
    if (index < 0) {
        ctx.gpr[2] = static_cast<u32>(index);
        return;
    }
    const u32 base = word(rt, object);
    const u32 secondary = base + ((table_index << 8) - (table_index << 4));
    const u32 first = 84u * static_cast<u32>(index);
    u32 current = word(rt, object + 0x60u) + first;
    if (current == 0u) {
        ctx.gpr[2] = first;
        return;
    }
    for (;;) {
        ctx.gpr[6] = argument;
        s32 next;
        if (byte_u(rt, current + 0x50u) < 3u) {
            const u32 table = word(rt, source);
            ctx.gpr[3] = table;
            ctx.fpr[12] = float_at(rt, current + 0x34u);
            ctx.fpr[13] = float_at(rt, current + 0x24u);
            ctx.fpr[14] = float_at(rt, current + 0x2Cu);
            (void)call_indirect(rt, ctx, word(rt, table + 8u),
                                {source, secondary, argument, current + 0x18u, current + 0xCu, current});
            next = sext16(half_u(rt, current + 0x52u));
        } else {
            next = sext16(half_u(rt, current + 0x52u));
        }
        if (next < 0) {
            ctx.gpr[2] = static_cast<u32>(next) * 12u;
            return;
        }
        current = word(rt, object + 0x60u) + static_cast<u32>(next) * 84u;
        if (current == 0u) {
            ctx.gpr[2] = static_cast<u32>(next) * 12u;
            return;
        }
    }
}

// --- 0x08B34748 -----------------------------------------------------------------------------------------------------
// (a0 = the lock, a1 = a flag byte) thread = 0x08B2E6DC(lock); with the flag set an id comes from 0x08B2E0B0().
// Round: with the flag set the id is refreshed, the interrupts are masked (0x08C7A888), and with lock[0x20] == 0 the
// owner word lock[0x18] takes the thread and lock[0x20] = 1 (nothing queued); when lock[0x18] is already the thread only
// lock[0x20] goes up by one; otherwise the node {0, thread, -1, 0, -1} on the stack is queued behind lock[4] (or as
// lock[0] when there is no tail) and lock[4] = sp. With the flag set and nothing queued, a negative lock[0x24] takes
// lock[0x20] into it and the id into lock[0x1C], and v0 = lock[0x24] (the `lw v0` before the resume: the resume import
// writes nothing, so that word is the answer). 0x08C7A8A8(mask) resumes; a queued node calls 0x08B2E0A4(id) when the
// flag is set, then 0x08C7AA98() (sleep) and the round starts again; nothing queued returns.
void func_08B34748(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kFlagMask = 0xFFu;
    const u32 lock = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & kFlagMask;
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[19] = lock;      // s0
    ctx.gpr[17] = flag;      // s1
    ctx.gpr[22] = 1u;        // s6
    ctx.gpr[21] = 0xFFFFFFFFu;  // s5
    ctx.gpr[20] = 0xFFFFFFFFu;  // s4
    const u32 thread = call_set_value(rt, ctx, 0x08B2E6DCu, {lock});
    ctx.gpr[19] = thread;  // s3
    for (;;) {
        // The prologue falls straight into the round's top (0x08B34788), so the id refresh below is the only one.
        if (flag != 0u) ctx.gpr[20] = call_set_value(rt, ctx, 0x08B2E0B0u, {});
        const u32 mask = call_set_value(rt, ctx, 0x08C7A888u, {});
        const u32 state = word(rt, lock + 0x20u);
        ctx.gpr[4] = mask;
        u32 answer;    // v0 before the resume (the resume import writes nothing)
        bool queued;   // s2
        if (state == 0u) {
            queued = false;
            answer = mask;
            put(rt, lock + 0x18u, thread);
            put(rt, lock + 0x20u, 1u);
        } else if (word(rt, lock + 0x18u) != thread) {
            const u32 tail = word(rt, lock + 4u);
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), thread);
            put(rt, frame.at(8u), 0xFFFFFFFFu);
            put(rt, frame.at(0xCu), 0u);
            put(rt, frame.at(0x10u), 0xFFFFFFFFu);
            if (tail != 0u) {
                put(rt, tail, frame.at(0u));
            } else {
                put(rt, lock, frame.at(0u));
            }
            put(rt, lock + 4u, frame.at(0u));
            queued = true;
            answer = tail;
        } else {
            queued = false;
            answer = state + 1u;
            put(rt, lock + 0x20u, answer);
        }
        if (flag != 0u && !queued) {
            answer = word(rt, lock + 0x24u);
            if (static_cast<s32>(answer) < 0) {
                put(rt, lock + 0x24u, state);
                put(rt, lock + 0x1Cu, ctx.gpr[20]);
            }
        }
        ctx.gpr[2] = answer;
        (void)call_set(rt, ctx, 0x08C7A8A8u, {mask});
        if (!queued) return;
        if (flag != 0u) (void)call_set(rt, ctx, 0x08B2E0A4u, {ctx.gpr[20]});
        (void)call_set(rt, ctx, 0x08C7AA98u, {});
        ctx.gpr[20] = 0xFFFFFFFFu;
    }
}

// --- 0x08B6C020 -----------------------------------------------------------------------------------------------------
// (x = $f12) The library square root on single floats, bit by bit. |x| above 0x7F7FFFFF (infinity, NaN): f0 = f12 =
// x + x * x. +-0: f0 = x. A negative x: f0 = f12 = (x - x) / (x - x), the host's division of two zeroes (0xFFC00000).
// Otherwise the exponent (a value below 0x800000 is shifted up first, counting the shifts, and its biased exponent is
// rebuilt from them) and the 24-bit significand give 25 rounds of the restoring square root; a remainder left over
// rounds the result up when its last bit is set; the result bits are (root >> 1) + 0x3F000000 + (half exponent << 23).
void func_08B6C020(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const float x = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits & ~(1u << 31);  // `ins v1, zero, 31, 1`: the sign bit cleared
    const auto finish = [&](float value) {
        ctx.fpr[12] = value;
        ctx.fpr[0] = value;
    };
    if (magnitude > 0x7F7FFFFFu) {
        const float square = psp_mul(x, x);
        ctx.gpr[2] = 1u;  // the sltu above the branch
        finish(x + square);
        return;
    }
    if (magnitude == 0u) {
        ctx.gpr[2] = 0u;
        ctx.fpr[0] = x;
        return;
    }
    if (static_cast<s32>(bits) < 0) {
        ctx.gpr[2] = 0u;
        const float zero = x - x;
        finish(zero / zero);
        return;
    }
    s32 exponent = static_cast<s32>(bits) >> 23;
    u32 mantissa = bits;
    if (magnitude <= 0x7FFFFFu) {
        u32 shifts = 0u;
        if ((bits & 0x800000u) == 0u) {
            do {
                mantissa <<= 1;
                ++shifts;
            } while ((mantissa & 0x800000u) == 0u);
        }
        exponent = exponent - static_cast<s32>(shifts) + 1;
    }
    const u32 significand = (mantissa & 0x7FFFFFu) | 0x800000u;
    const s32 unbiased = exponent - 0x7F;
    // `movn`: doubled only when the unbiased exponent is odd.
    const u32 scaled = (unbiased & 1) != 0 ? significand << 1 : significand;
    u32 remainder = scaled << 1;
    const s32 half = unbiased >> 1;
    u32 root = 0u, accumulated = 0u, bit = 0x1000000u;
    for (unsigned rounds = 0x19u; rounds != 0u; --rounds) {
        const u32 trial = root + bit;
        if (!(static_cast<s32>(remainder) < static_cast<s32>(trial))) {
            remainder -= trial;
            accumulated += bit;
            root = trial + bit;
        }
        remainder <<= 1;
        bit >>= 1;
    }
    if (remainder != 0u) accumulated += accumulated & 1u;
    const u32 result = (static_cast<u32>(static_cast<s32>(accumulated) >> 1)) + 0x3F000000u +
                       (static_cast<u32>(half) << 23);
    ctx.gpr[2] = result;
    finish(std::bit_cast<float>(result));
}

// --- 0x08C4FD6C -----------------------------------------------------------------------------------------------------
// (a0 = the value handed to the callback, a1 = a count, a2 = a source, a3 = the callback, t0 = a pair of bounds: the
// limit at +0, the span at +4) The count (minus the span when it is not below the limit) gives (rounds + 1); nothing
// when that is zero, and v0 = count - span then. Otherwise each round takes index from the last one down:
// 0x08B1EF70(source, rounds + 1) answers a scale, the index + 1 its factor (doubled through the halved word when the
// index + 1 is negative), the scale * factor is truncated the signed way and the integer offset by the span when it is
// not below the limit; the callback receives (a0, the index or its shifted form, 84-style wrapped index, a3). The three
// clamps are `movz`s: they act when the unsigned / signed test is FALSE.
void func_08C4FD6C(Runtime &rt, AllegrexContext &ctx) {
    constexpr float kHalf = 2147483648.0f;  // 0x4F000000
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 callback = ctx.gpr[7];
    const u32 bounds = ctx.gpr[8];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 30u});
    GuestFrame frame(ctx, 0x40u);
    const u32 limit = word(rt, bounds);
    const u32 span = word(rt, bounds + 4u);
    const u32 adjusted = count < limit ? count : count - span;
    const u32 rounds = adjusted - 1u;
    ctx.gpr[30] = source;   // fp
    ctx.gpr[23] = callback; // s7
    ctx.gpr[19] = limit;    // s3
    ctx.gpr[18] = span;     // s6
    ctx.gpr[21] = rounds;   // s5
    put(rt, frame.at(0u), self);
    if (rounds == 0u) {
        ctx.gpr[2] = count - span;
        return;
    }
    u32 index = rounds;
    u32 wrapped = rounds + span;
    u32 step = 0u;
    for (;;) {
        const u32 argument = index < limit ? index : wrapped;
        ctx.gpr[16] = argument;  // s0
        ctx.gpr[17] = index;     // s1
        ctx.gpr[18] = wrapped;   // s2
        ++step;                  // s4
        const float scale = call_set(rt, ctx, 0x08B1EF70u, {source, adjusted}).f0;
        const u32 next = index + 1u;
        float factor;
        if (static_cast<s32>(next) < 0) {
            const u32 halved = (next >> 1) | (next & 1u);
            factor = static_cast<float>(static_cast<s32>(halved)) * 2.0f;
        } else {
            factor = static_cast<float>(static_cast<s32>(next));
        }
        const float product = psp_mul(scale, factor);
        const float shifted = product - kHalf;
        const bool at_least = kHalf <= product;
        u32 converted = ctx.fpu_float_to_word_ct<1u>(product);
        ctx.fpr[0] = std::bit_cast<float>(converted);
        if (at_least) {
            const u32 upper = ctx.fpu_float_to_word_ct<1u>(shifted);
            ctx.fpr[1] = std::bit_cast<float>(upper);
            converted = upper | 0x80000000u;
        }
        const u32 target = converted < limit ? converted : converted + span;
        --index;    // before the callback, as the original's s1 / s2 decrements are
        --wrapped;
        ctx.gpr[17] = index;
        ctx.gpr[18] = wrapped;
        (void)call_indirect(rt, ctx, callback, {word(rt, frame.at(0u)), argument, target, callback});
        if (step == rounds) {
            ctx.gpr[2] = index < limit ? 1u : 0u;
            return;
        }
    }
}

} // namespace
} // namespace new_batch_main_442
} // namespace gt::game

#define MAIN442(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_442::name, gt::ReturnKind::kind)
MAIN442(0x089A4AE4u, func_089A4AE4, Word);
MAIN442(0x089B8580u, func_089B8580, Word);
MAIN442(0x089B9B48u, func_089B9B48, Word);
MAIN442(0x089D0A5Cu, func_089D0A5C, Word);
MAIN442(0x089F88A0u, func_089F88A0, Word);
MAIN442(0x089FFE38u, func_089FFE38, Word);
MAIN442(0x089EC820u, func_089EC820, Word);
MAIN442(0x08B03CE4u, func_08B03CE4, Word);
MAIN442(0x08B34748u, func_08B34748, Word);
MAIN442(0x08B6C020u, func_08B6C020, Float);
MAIN442(0x08C4FD6Cu, func_08C4FD6C, Word);

// ---- from main-session batch 443 (draft 34cc791a883329476de159d9355e29a929660fde) ----
// Batch 443 (main session): functions an earlier gate run compared wrong, or that two drafts skipped, written again from
// the asm. Structured C: named locals, G[n] only at the call boundary. Not registered as verified: the gate decides.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_443 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the functions below use, put back on every exit (the gate compares s0-s7; a function that
// saves them in its prologue and leaves them changed is a mismatch even when its arithmetic is right).
struct SavedCalleeSaved {
    AllegrexContext &ctx;
    u32 saved[4];
    explicit SavedCalleeSaved(AllegrexContext &c) : ctx(c), saved{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19]} {}
    ~SavedCalleeSaved() {
        ctx.gpr[16] = saved[0];
        ctx.gpr[17] = saved[1];
        ctx.gpr[18] = saved[2];
        ctx.gpr[19] = saved[3];
    }
    SavedCalleeSaved(const SavedCalleeSaved &) = delete;
    SavedCalleeSaved &operator=(const SavedCalleeSaved &) = delete;
};

// --- 0x08B636A0 / 0x08B72830 / 0x08B75DA0: the same "read one value" body three times (79 instructions, only the
// dispatch table and the two varint helpers differ). a0 = the format code byte, a1 = a base, a2 = the data cursor,
// a3 = the output word. Reads the value the low nibble of the code selects, advances the cursor by its size and stores
// either the value itself or, when bit 7 of the code is set, the word it points to (relative to a1, or to the cursor
// itself when bits 4-6 of the code are 0x10). v0 = the advanced cursor on every path.
struct ValueParser {
    u32 table;          // the 16-entry jump table the code's low nibble indexes
    u32 word_handler;   // its entry 0 (`lwl` reads this address as the register's old value)
    u32 varint_small;   // the varint reader of case 1
    u32 varint_large;   // the varint reader of case 9
};

// Case 13 and up (and 5-8, whose table entries point at the error call): the original calls the same abort and then
// indexes the table with whatever the abort left in v0, which faults; the abort itself never returns.
constexpr u32 kValueCodeError = 0x08B77B04u;

// The 32-bit read cases 0/3/4/11/12 make: `lwl` from cursor+3 keeps the low bits of the register it reads (its address
// is not 4-aligned in general), then `lwr` from the cursor completes them — so the register's old value is part of the
// answer unless the cursor is 4-aligned. `existing` is that old value.
u32 unaligned_word(Runtime &rt, u32 cursor, u32 existing) {
    const u32 left = rt.memory().load_word_left(cursor + 3u, existing);
    return rt.memory().load_word_right(cursor, left);
}

u32 little_half(Runtime &rt, u32 cursor) {
    return (static_cast<u32>(rt.memory().load8(cursor + 1u)) << 8u) | rt.memory().load8(cursor);
}

void read_value(Runtime &rt, AllegrexContext &ctx, const ValueParser &parser) {
    const u32 code = ctx.gpr[4] & 0xFFu;
    const u32 data = ctx.gpr[6];
    u32 base = ctx.gpr[5];
    const u32 out = ctx.gpr[7];
    u32 cursor = data;
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[16] = data;
    ctx.gpr[18] = base;
    ctx.gpr[19] = out;
    if (code == 0x50u) {
        // 'P': the word at the cursor rounded down to a 4-byte boundary (`ins` clears its two low bits).
        const u32 aligned = (data + 3u) & ~3u;
        const u32 value = word(rt, aligned);
        cursor = aligned + 4u;
        put(rt, out, value);
        ctx.gpr[2] = cursor;
        return;
    }
    const u32 index = code & 0xFu;
    u32 value;
    switch (index) {
    case 0u:
    case 3u:
    case 11u:
        value = unaligned_word(rt, data, parser.word_handler);
        cursor = data + 4u;
        break;
    case 4u:
    case 12u:
        // v0 held the table entry's own address when the handler started, and that is what `lwl` reads.
        value = unaligned_word(rt, data, parser.table + index * 4u);
        cursor = data + 8u;
        break;
    case 2u:
        value = little_half(rt, data);
        cursor = data + 2u;
        break;
    case 10u:
        value = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(little_half(rt, data))));
        cursor = data + 2u;
        break;
    case 1u:
        cursor = call(rt, ctx, parser.varint_small, {data, frame.at(0u)});
        value = word(rt, frame.at(0u));
        break;
    case 9u:
        cursor = call(rt, ctx, parser.varint_large, {data, frame.at(0u)});
        value = word(rt, frame.at(0u));
        break;
    default:
        (void)call(rt, ctx, kValueCodeError);
        return;  // the original's next instruction indexes the table with the abort's answer and faults
    }
    if (value == 0u) {
        put(rt, out, 0u);
        ctx.gpr[2] = cursor;
        return;
    }
    if ((code & 0x70u) == 0x10u) base = data;  // movz s2, s0
    const u32 address = value + base;
    if ((code & 0x80u) == 0u) put(rt, out, address);  // seb + bgez: a negative code byte dereferences
    else put(rt, out, word(rt, address));
    ctx.gpr[2] = cursor;
}

void func_08B636A0(Runtime &rt, AllegrexContext &ctx) {
    read_value(rt, ctx, ValueParser{0x08C95EF8u, 0x08B63734u, 0x08B63614u, 0x08B63648u});
}
void func_08B72830(Runtime &rt, AllegrexContext &ctx) {
    read_value(rt, ctx, ValueParser{0x08C967C8u, 0x08B728C4u, 0x08B727A4u, 0x08B727D8u});
}
void func_08B75DA0(Runtime &rt, AllegrexContext &ctx) {
    read_value(rt, ctx, ValueParser{0x08C96B60u, 0x08B75E34u, 0x08B75D14u, 0x08B75D48u});
}

// --- 0x08B2A0EC: HSV to RGB. f12 = hue, f13 = saturation, f14 = value; a0/a1/a2 = the three output floats.
// With a zero saturation all three outputs are the value (written third, second, first — the order the asm uses).
// Otherwise the hue is wrapped into [0, 1), scaled by 6 and split into a sector (hue * 6 mod 6) and its fraction; the six
// sectors store permutations of the value, the low value (1 - saturation) * value and the two interpolated ones.
// v0 on every exit: the table path leaves the sector entry's address there (the jump through the table does), 0 when
// the sector is not 0..5, and untouched (whatever the caller had) when the saturation is zero.
constexpr u32 kHsvSectorTable = 0x08C93A40u;

void func_08B2A0EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const float value = ctx.fpr[14];
    if (ctx.fpr[13] == 0.0f) {  // c.eq.s f13, 0 (false for NaN, like the FPU compare)
        put_float(rt, third, value);
        put_float(rt, second, value);
        put_float(rt, first, value);
        return;
    }
    float hue = ctx.fpr[12];
    if (1.0f < hue) hue = hue - 1.0f;
    if (hue < 0.0f) hue = hue + 1.0f;
    const float saturation = ctx.fpr[13];
    const float low = psp_mul(1.0f - saturation, value);
    const float scaled = psp_mul(hue, 6.0f);
    // trunc.w.s then the compiler's divide by 6 (magic 0x2AAAAAAB): the quotient, then the remainder as the sector.
    const s32 whole = std::bit_cast<s32>(ctx.fpu_float_to_word(scaled, 1u));
    const s32 quotient = whole / 6;
    const u32 sector = static_cast<u32>(whole - quotient * 6);
    const float fraction = scaled - static_cast<float>(static_cast<s32>(sector));
    const float complement = 1.0f - fraction;
    const float at_fraction = psp_mul(value, 1.0f - psp_mul(saturation, fraction));
    const float at_complement = psp_mul(value, 1.0f - psp_mul(saturation, complement));
    if (sector >= 6u) {
        ctx.gpr[2] = 0u;  // sltiu v0, sector, 6: the sector's entry was never reached
        return;
    }
    ctx.gpr[2] = kHsvSectorTable + sector * 4u;
    switch (sector) {
    case 0u:
        put_float(rt, first, value);
        put_float(rt, second, at_complement);
        put_float(rt, third, low);
        break;
    case 1u:
        put_float(rt, first, at_fraction);
        put_float(rt, second, value);
        put_float(rt, third, low);
        break;
    case 2u:
        put_float(rt, first, low);
        put_float(rt, second, value);
        put_float(rt, third, at_complement);
        break;
    case 3u:
        put_float(rt, first, low);
        put_float(rt, second, at_fraction);
        put_float(rt, third, value);
        break;
    case 4u:
        put_float(rt, first, at_complement);
        put_float(rt, second, low);
        put_float(rt, third, value);
        break;
    default:
        put_float(rt, first, value);
        put_float(rt, second, low);
        put_float(rt, third, at_fraction);
        break;
    }
}

// --- 0x08ADCF48 (a0 = a record, a2/a3 = a 64-bit accumulator, t0 = flags): keeps the accumulator inside the record's
// range. The range is the word at +0x24 (base) and the word at +0x28 (limit), sign-extended to 64 bits; flags bit 4
// replaces it with 0..+0x20 and bit 5 with -1..-1. When the range is not a forward interval, or the accumulator is
// already below the limit, the accumulator passes through, capped at the record's ceiling word at +0x20 (a signed 64-bit
// comparison): v0 is the low word. Otherwise the record's signed byte +0xA is the step count: zero wraps the accumulator
// modulo the range length, a negative count or an accumulator that a positive count overshoots re-bases it through the
// 64-bit modulo of 0x08B6FBA4, and a positive count that lands inside the range moves it by that many range lengths.
constexpr u32 kModulo64 = 0x08B6FBA4u;

void func_08ADCF48(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 value_lo = ctx.gpr[6];
    const u32 value_hi = ctx.gpr[7];
    const u32 flags = ctx.gpr[8];
    const u32 ceiling = word(rt, record + 0x20u);
    u32 base = word(rt, record + 0x24u);  // the asm's load order: +0x20, +0x24, then +0x28 in the branch's delay slot
    u32 limit = word(rt, record + 0x28u);
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    if ((flags & 0x10u) != 0u) {
        base = 0u;
        limit = ceiling;
    }
    if ((flags & 0x20u) != 0u) {
        base = 0xFFFFFFFFu;
        limit = 0xFFFFFFFFu;
    }
    const s32 ceiling_high = static_cast<s32>(ceiling) >> 31;
    const s32 value_high = static_cast<s32>(value_hi);
    // The ceiling clamp (the shared tail of both range shapes): the accumulator, or the ceiling word when it is above it.
    const auto capped = [&]() -> u32 {
        if (value_high > ceiling_high) return ceiling;
        if (value_high < ceiling_high) return value_lo;
        return ceiling < value_lo ? ceiling : value_lo;
    };
    if (static_cast<s32>(~(limit | base)) >= 0) {  // either bound has bit 31 set: not a forward interval
        ctx.gpr[2] = capped();
        return;
    }
    if (!(static_cast<s32>(base) < static_cast<s32>(limit))) {
        ctx.gpr[2] = capped();
        return;
    }
    const s32 limit_high = static_cast<s32>(limit) >> 31;
    const u32 length = limit - base;
    if (value_high < limit_high) {
        ctx.gpr[2] = value_lo;
        return;
    }
    if (value_high == limit_high && value_lo < limit) {
        ctx.gpr[2] = value_lo;
        return;
    }
    const s32 base_high = static_cast<s32>(base) >> 31;
    // The step count's modulo path: base + ((value - base) % length), the 64-bit signed remainder of 0x08B6FBA4.
    const auto rebased = [&]() -> u32 {
        const u32 difference_lo = value_lo - base;
        const u32 borrow = value_lo < base ? 1u : 0u;
        const u32 difference_hi = value_hi - static_cast<u32>(base_high) - borrow;
        const u32 remainder = call(rt, ctx, kModulo64,
                                   {difference_lo, difference_hi, length, static_cast<u32>(static_cast<s32>(length) >> 31)});
        return base + remainder;
    };
    // The wrapped path: limit + low(value_lo - length * steps).
    const auto unrolled = [&](s32 steps) -> u32 {
        const s64 product = static_cast<s64>(static_cast<s32>(length)) * steps;
        return limit + (value_lo - static_cast<u32>(product));
    };
    const s32 steps = static_cast<std::int8_t>(rt.memory().load8(record + 0xAu));
    if (steps == 0) {
        ctx.gpr[2] = rebased();
        return;
    }
    if (steps < 0) {
        ctx.gpr[2] = unrolled(steps + 1);
        return;
    }
    const s64 product = static_cast<s64>(static_cast<s32>(length)) * steps;
    const u32 sum_lo = limit + static_cast<u32>(product);
    const u32 carry = sum_lo < static_cast<u32>(product) ? 1u : 0u;
    const u32 sum_hi = static_cast<u32>(limit_high) + static_cast<u32>(static_cast<u64>(product) >> 32u) + carry;
    if (value_high < static_cast<s32>(sum_hi)) {
        ctx.gpr[2] = rebased();
        return;
    }
    if (value_high != static_cast<s32>(sum_hi) || value_lo >= sum_lo) {
        ctx.gpr[2] = unrolled(steps + 1);
        return;
    }
    ctx.gpr[2] = rebased();
}

} // namespace
} // namespace new_batch_main_443
} // namespace gt::game

#define NEW443(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_443::name, gt::ReturnKind::kind)
NEW443(0x08ADCF48u, func_08ADCF48, Word);
NEW443(0x08B2A0ECu, func_08B2A0EC, Word);
NEW443(0x08B636A0u, func_08B636A0, Word);
NEW443(0x08B72830u, func_08B72830, Word);
NEW443(0x08B75DA0u, func_08B75DA0, Word);

// ---- from main-session batch 444 (draft e497f4c2bd35f02220287fbf3cb1b965220ef271) ----
// New batch main-444 (main session): re-drafts of ten functions whose earlier drafts mismatched the original in the
// synthetic gate (or were skipped twice as too hard). Structured C written from `tools.disasm`; a `jal` / `jalr` delay
// slot runs BEFORE the call, a branch's delay slot before the branch is decided. Callee-saved registers are set where
// the asm sets them (a callee may read them) and the entry values come back at the end; `v0` (and `v1` / `f0` where the
// asm leaves them) end as the asm leaves them on every exit. No names: none has evidence.
//
// What the gate saw for the earlier drafts, and what changed here:
//  0x089DBCE8 s0 differed at the exit: the counted block's header (pointer - 0xC) and the range cursors live in s0 and
//             s1/s2 across the release calls; the body now sets them where the asm does (`release_string` / the range
//             walker keep the header and the cursor in s0 and the markers in s1/s2).
//  0x08B48A74 s0 differed: s0 holds sp + 0x80 / sp + 0xC0 (the two 0x3C-byte blocks) and sp + 0xF0 + 0x10 during the
//             calls, and v0 is v1 at the exit (1 normally, 0 on the two early exits, the `v1 = 0` sits in the branch
//             delay slots); both modelled.
//  0x088D0DC4 s0 differed: s0 = this, s1 = this + 4 * slot (stride 4, up to +0x184), s2 = the object argument, s4 =
//             source + 4, s5 = the holder, s6 = 4, s7 = 0x481907FF, fp = 1; and the two `cvt.s.w` of this's words run in
//             the delay slots, so the products use the values loaded before each call.
//  0x089A54A0 s0 differed: s0 walks the key's count, the difference and then the temporary local; s1/s2/s5/s6 hold the
//             two temporaries, the map, the found record and the insertion's answer.
//  0x08AC9B54 s0 differed: s0 is the record the lookup answers and then the new record; v0 = record + 0x28 on both the
//             early exit and the end, 0 on the two failure exits.
//  0x088B0AA0 s0 differed: s0 is the local string (sp + 4), then its block header, then the last character's index.
//  0x08AE1D6C s0 differed: s0 is the table cursor inside the inner walk; s1 the entry index, s2 the span, s3 the span's
//             end, s4 the start, s5 the end position, s6 the length, s7 the position, fp the count, and s1 / s0 are
//             post-incremented in the delay slots of the reporting call.
//  0x088726B8 the RAM at this + 0x2C differed: the matrix column took `angles` (a2) instead of the position argument
//             (a1, `lwc1 f0, 0($s3)`), and the second 0x08B4E648 call takes the $a1 the previous callee left in it (the
//             original never reloads $a1). Both fixed.
//  0x08ABEF54 v0 differed (0 instead of the vtable 0x08CD63D8): the vtable is stored at this + 0 last, which is the
//             register the asm returns; the sixteen-entry walk keeps s3/s4/s5/s6/s7 and fp on the entry's words.
//  0x08B65728 the decompiled run reached the stdio import the original did not: the index test is signed (`slti
//             a1, 8`), s3 is 8 on the inline path and index + 1 on the allocation path, and the 0x7FFFFFFF path only
//             reports when bit 0 is already shared between this + 0x10 and this + 0x14.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_444 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's, as after the original's `jal`, and a1 too (the next
// instruction sees the callee's leftover in a caller-saved register).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A guest call whose argument registers are set in the context as the original sets them before the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s8 sbyte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
s32 swd(Runtime &rt, u32 address) { return static_cast<s32>(word(rt, address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }

// s0-s7, fp and ra are callee-saved: the body sets them where the original does and the entry values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// f20-f31 are callee-saved too (the originals spill the ones they use to their frame).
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

// Copies 0x3C bytes (the original moves four words per round, then three): `from` to `to`.
void copy_block_3C(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// The compiler's string release: header = pointer - 0xC (kept in the callee-saved register `header_register`); unless it
// is the shared empty block 0x08D74FD0, 0x08B60804(pointer - 4, -1) drops a reference and a non-positive answer goes on
// to 0x08B8542C(header, marker).
constexpr u32 kEmptyString = 0x08D74FD0u;
void release_string(Runtime &rt, AllegrexContext &ctx, unsigned header_register, u32 pointer, u32 marker) {
    const u32 header = pointer - 0xCu;
    ctx.gpr[header_register] = header;
    if (header == kEmptyString) return;
    call_keep(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(ctx.gpr[2]) <= 0) call_keep(rt, ctx, 0x08B8542Cu, {header, marker});
}
// The same release with another shared block and another freer (0x08B93554 here): v0 = the shared block when it is.
void release_block_with(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 shared, u32 release, u32 marker) {
    const u32 header = pointer - 0xCu;
    ctx.gpr[16] = header;  // s0
    ctx.gpr[2] = shared;
    if (header == shared) return;
    call_keep(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(ctx.gpr[2]) > 0) return;
    call_keep(rt, ctx, release, {header, marker});
}

// One 0xC-byte element of the ranges 0x089DBCE8 destroys: `release(word, word + 4, marker)` and then 0x08B35254 for the
// element's first word when it is not null; s0 is the element at the call.
void destroy_element(Runtime &rt, AllegrexContext &ctx, u32 element, u32 marker, u32 release) {
    ctx.gpr[16] = element;
    call_keep(rt, ctx, release, {word(rt, element), word(rt, element + 4u), marker});
    const u32 held = word(rt, element);
    ctx.gpr[2] = held;
    if (held != 0u) call_keep(rt, ctx, 0x08B35254u, {held});
}
// The walk the three ranges share: last, last - 0xC, ... down to `first` (the loop test is after the body).
void destroy_elements(Runtime &rt, AllegrexContext &ctx, u32 last, u32 first, u32 marker, u32 release) {
    for (u32 element = last;; element -= 0xCu) {
        destroy_element(rt, ctx, element, marker, release);
        if (element == first) break;
    }
}

// 0x089DBCE8 (a0 = this): the vtable words 0x08CBC738 (at +0) and 0x08CBC970 (at +0x38) are stored, this + 0x13C and
// +0x138 are released (0x08A5B9EC), the counted block at this + 0x134 is freed, then three ranges of two 0xC-byte
// elements — [this + 0x11C, this + 0x134) through 0x08C06684, [this + 0x104, this + 0x11C) and [this + 0xEC, this + 0x104)
// through 0x08BF0BF0 — are destroyed from their last element down; 0x0896BC0C(this) finishes.
void func_089DBCE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = self;  // s3
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    call_keep(rt, ctx, 0x08A5B9ECu, {self + 0x13Cu});
    call_keep(rt, ctx, 0x08A5B9ECu, {self + 0x138u});
    ctx.gpr[17] = self + 0x11Cu;  // s1, the first range's begin
    release_string(rt, ctx, 16u, word(rt, self + 0x134u), frame.at(3u));
    ctx.gpr[18] = frame.at(2u);   // s2, the first range's marker
    destroy_elements(rt, ctx, self + 0x128u, self + 0x11Cu, frame.at(2u), 0x08C06684u);
    ctx.gpr[18] = self + 0x104u;
    ctx.gpr[17] = frame.at(1u);
    destroy_elements(rt, ctx, self + 0x110u, self + 0x104u, frame.at(1u), 0x08BF0BF0u);
    ctx.gpr[17] = self + 0xECu;
    destroy_elements(rt, ctx, self + 0xF8u, self + 0xECu, frame.at(0u), 0x08BF0BF0u);
    call_keep(rt, ctx, 0x0896BC0Cu, {self});
}

// 0x08B48A74 (a0 = this, a1 = an argument of 0x08B0EC60, a2 = a count, a3 = a limit): with this's word +0 set the answer is
// 1; otherwise 0x08B0EC60(&record, a1, a2, a3) fills 0x3C bytes at sp + 0x80 that are copied to sp, the count becomes
// 0x08B35DA0(word sp+0x10) when a2 is zero (and this's byte +4 becomes 1) or the answer is 0 when the limit is smaller
// than that word; 0x08B100D0(&output, a1, &record-with-both-counts, 1) fills 0x3C bytes at sp + 0xC0 that are copied to
// sp + 0x40, a non-zero first word there answers 0, else 0x08B48A68(this, count) runs and the answer is 1.
void func_08B48A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x120u);
    u32 &s0 = ctx.gpr[16], &s1 = ctx.gpr[17], &s2 = ctx.gpr[18], &s3 = ctx.gpr[19];
    u32 &s4 = ctx.gpr[20], &s5 = ctx.gpr[21];
    ctx.gpr[3] = 1u;  // v1
    s5 = ctx.gpr[5];
    s4 = ctx.gpr[7];
    s3 = ctx.gpr[6];
    s1 = self;
    if (word(rt, self) == 0u) {
        s0 = frame.at(0x80u);
        call_set(rt, ctx, 0x08B0EC60u, {s0});
        copy_block_3C(rt, frame.at(0u), frame.at(0x80u));
        s0 = frame.at(0xB0u) + 0x10u;
        s2 = word(rt, frame.at(0x10u));
        ctx.gpr[3] = 0u;
        bool proceed = true;
        if (s3 == 0u) {
            s3 = call_set(rt, ctx, 0x08B35DA0u, {s2});
            put_byte(rt, s1 + 4u, 1u);
        } else {
            ctx.gpr[2] = signed_of(s4) < signed_of(s2) ? 1u : 0u;
            if (ctx.gpr[2] != 0u) proceed = false;
        }
        if (proceed) {
            s0 = frame.at(0xC0u);
            put(rt, frame.at(4u), s2);
            put(rt, frame.at(0u), s3);
            call_set(rt, ctx, 0x08B100D0u, {s0, s5, frame.at(0u), 1u});
            copy_block_3C(rt, frame.at(0x40u), frame.at(0xC0u));
            s0 = frame.at(0xF0u) + 0x10u;
            ctx.gpr[2] = word(rt, frame.at(0x40u));
            ctx.gpr[3] = 0u;
            if (ctx.gpr[2] == 0u) {
                call_set(rt, ctx, 0x08B48A68u, {s1, s3});
                ctx.gpr[3] = 1u;
            }
        }
    }
    ctx.gpr[2] = ctx.gpr[3];
}

// 0x088D0DC4 (a0 = this, a2 = a source, a3 = a holder whose byte +0 says whether to look at all, t0 = an object): with the
// byte set, this+0x1C (its bits an integer) times 0x088FB028(object) plus this+0x20 is compared with this+0x18 (an
// integer) times 0x088FB028(object) plus this+0; unless the second is below the first, each of the four slots
// (0x088D6218(source + 4, index) read as an integer converted to float) that is not negative goes 0x088FB0C8(object) ->
// 0x088FB144(object, .., this+4, this+0) and, when that answers positively and the slot's word at this + 0x184 + 4 * index
// is 0x481907FF, 0x088FB17C(object, ..) with this's byte +0x5A set and 0x088D0C80(this, holder), whose answer becomes that
// word. v0 is what the last call left (the holder's byte when it is 0).
void func_088D0DC4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    SavedFloats floats(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    const u32 object = ctx.gpr[8];
    ctx.gpr[21] = holder;  // s5
    ctx.gpr[18] = object;  // s2
    ctx.gpr[17] = source;  // s1
    ctx.gpr[16] = self;    // s0
    ctx.gpr[2] = byte_at(rt, holder);
    if (ctx.gpr[2] == 0u) return;
    const float width = static_cast<float>(std::bit_cast<s32>(float_at(rt, self + 0x1Cu)));
    ctx.fpr[21] = width;
    GuestResult scale = call_guest(rt, ctx, 0x088FB028u, {object}, {});
    ctx.gpr[2] = scale.v0;
    ctx.gpr[3] = scale.v1;
    ctx.fpr[0] = scale.f0;
    const float height = static_cast<float>(std::bit_cast<s32>(float_at(rt, self + 0x18u)));
    const float upper = psp_mul(width, scale.f0) + float_at(rt, self + 0x20u);
    ctx.fpr[21] = upper;
    ctx.fpr[20] = height;
    scale = call_guest(rt, ctx, 0x088FB028u, {object}, {});
    ctx.gpr[2] = scale.v0;
    ctx.gpr[3] = scale.v1;
    ctx.fpr[0] = scale.f0;
    const float lower = psp_mul(height, scale.f0) + float_at(rt, self);
    ctx.fpr[20] = lower;
    if (lower < upper) return;
    ctx.fpr[21] = 0.0f;
    ctx.gpr[20] = source + 4u;    // s4
    ctx.gpr[23] = 0x481907FFu;    // s7
    ctx.gpr[17] = self;           // s1 walks this + 4 * index
    ctx.gpr[30] = 1u;             // fp
    ctx.gpr[22] = 4u;             // s6
    for (u32 index = 0u; index != 4u; ++index) {
        ctx.gpr[19] = index;  // s3
        const u32 raw = call(rt, ctx, 0x088D6218u, {source + 4u, index});
        const float value = static_cast<float>(std::bit_cast<s32>(raw));
        ctx.gpr[19] = index + 1u;
        if (!(value < 0.0f)) {
            GuestResult refined = call_guest(rt, ctx, 0x088FB0C8u, {object}, {value});
            ctx.gpr[2] = refined.v0;
            ctx.gpr[3] = refined.v1;
            ctx.fpr[0] = refined.f0;
            ctx.fpr[20] = refined.f0;
            GuestResult found =
                call_guest(rt, ctx, 0x088FB144u, {object}, {refined.f0, float_at(rt, self + 4u), float_at(rt, self)});
            ctx.gpr[2] = found.v0;
            ctx.gpr[3] = found.v1;
            ctx.fpr[0] = found.f0;
            if (static_cast<s32>(found.v0) > 0) {
                const u32 slot = word(rt, ctx.gpr[17] + 0x184u);  // `lw v0, 0x184(s1)`
                ctx.gpr[2] = slot;
                if (slot == 0x481907FFu) {
                    rt.memory().store8(self + 0x5Au, 1u);
                    GuestResult reach = call_guest(rt, ctx, 0x088FB17Cu, {object},
                                                   {refined.f0, float_at(rt, self + 4u), float_at(rt, self)});
                    ctx.gpr[2] = reach.v0;
                    ctx.gpr[3] = reach.v1;
                    ctx.fpr[0] = reach.f0;
                    refined = call_guest(rt, ctx, 0x088D0C80u, {self, holder}, {reach.f0});
                    ctx.gpr[2] = refined.v0;
                    ctx.gpr[3] = refined.v1;
                    ctx.fpr[0] = refined.f0;
                    put(rt, ctx.gpr[17] + 0x184u, refined.v0);
                }
            }
        }
        ctx.gpr[17] += 4u;
    }
}

// 0x089A54A0 (a0 = this, a1 = a key, a2 = an output): nothing (v0 = 0) when the output's first word is null; with
// this + 0x16C as the map, 0x08BF63A8(map) must answer this + 0x170 (the end), else v0 is its answer. 0x08BF6308(map, key)
// answers the record; when it is the end, or when the key's block (word [key]) compares smaller than the record's block
// (word +0x10) through 0x08B36170 (the difference of their counts at -0xC, the call's non-zero answer replacing it), a
// local pair is built (0x08A5BAB8(&local, 0x08CF6ED8), 0x08B88F44(&other, key), 0x089FE2F0(&third, &local)) and
// 0x08BF76A8(map, record, &other) inserts, then the temporaries are released and the record becomes the insertion's answer.
// The record's word +0x14 is finally assigned the output's word unless that is the same address.
void func_089A54A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 output = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[20] = output;  // s4
    ctx.gpr[19] = key;     // s3
    ctx.gpr[2] = word(rt, output);
    ctx.gpr[16] = self;    // s0
    if (ctx.gpr[2] == 0u) return;
    const u32 map = self + 0x16Cu;
    ctx.gpr[18] = map;     // s2
    call_keep(rt, ctx, 0x08BF63A8u, {map});
    ctx.gpr[16] = self + 0x170u;
    if (ctx.gpr[2] != self + 0x170u) return;
    const u32 found = call(rt, ctx, 0x08BF6308u, {map, key});
    ctx.gpr[22] = found;   // s6
    u32 target = found + 0x14u;
    bool insert = found == self + 0x170u;
    if (!insert) {
        ctx.gpr[21] = found;  // s5
        const u32 key_block = word(rt, key);
        const u32 key_count = word(rt, key_block - 0xCu);
        ctx.gpr[16] = key_count;
        put(rt, frame.at(8u), key_count);
        const u32 record_block = word(rt, found + 0x10u);
        const u32 record_count = word(rt, record_block - 0xCu);
        ctx.gpr[17] = record_count;
        const u32 smaller = record_count < key_count ? record_count : key_count;
        put(rt, frame.at(0xCu), record_count);
        s32 difference = static_cast<s32>(key_count - record_count);
        ctx.gpr[16] = static_cast<u32>(difference);
        const u32 compared = call(rt, ctx, 0x08B36170u, {key_block, word(rt, found + 0x10u), smaller});
        if (compared != 0u) difference = static_cast<s32>(compared);
        ctx.gpr[16] = static_cast<u32>(difference);
        insert = difference < 0;
    }
    if (insert) {
        const u32 local = frame.at(4u);
        const u32 other = frame.at(0x10u);
        const u32 third = frame.at(0x14u);
        ctx.gpr[21] = local;  // s5
        ctx.gpr[17] = other;  // s1
        call_keep(rt, ctx, 0x08A5BAB8u, {local, 0x08CF6ED8u});
        ctx.gpr[16] = third;  // s0
        call_keep(rt, ctx, 0x08B88F44u, {other, key});
        call_keep(rt, ctx, 0x089FE2F0u, {third, local});
        const u32 inserted = call(rt, ctx, 0x08BF76A8u, {map, found, other});
        ctx.gpr[17] = inserted;
        call_keep(rt, ctx, 0x08A5B9ECu, {third});
        release_string(rt, ctx, 16u, word(rt, other), frame.at(0u));
        call_keep(rt, ctx, 0x08A5B9ECu, {local});
        ctx.gpr[21] = inserted;  // s5
        target = inserted + 0x14u;
    }
    if (output != target) call_keep(rt, ctx, 0x08A5BAD8u, {target, word(rt, output)});
}

// 0x08AC9B54 (a0 = this, a1 = a pointer to a 64-bit key whose low word is read and whose high word is its sign, `sra 31`):
// 0x08AC99A4(key) answers a record whose +0x28 is the answer when found; otherwise 0x08AC99F4(key) answers a new one,
// 0x08B62344(0x14) a block that 0x08AD5590 sets up and 0x08AD5524(block, a1) fills: failing, the block is released through
// its virtual +4 and 0x08AC9240(record) runs, v0 = 0; succeeding, 0x08AD542C(block), 0x08ADC988(block[+0x10], &local)
// answers an entry that goes to 0x08AD36AC(record, entry), the block is appended to the record's list at +0x30 (0x08C3D12C
// when it is full), 0x08AC963C(record, block[+0x10], &local, entry, 0, 0) runs and the record gets this at +0x28 and itself
// at +0x2C. v0 = record + 0x28, or 0.
void func_08AC9B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x830u);
    ctx.gpr[19] = self;      // s3
    ctx.gpr[17] = argument;  // s1
    const u32 low = word(rt, argument);
    const u32 sign = static_cast<u32>(static_cast<s32>(low) >> 31);
    const u32 existing = call(rt, ctx, 0x08AC99A4u, {low, sign});
    ctx.gpr[16] = existing;  // s0
    ctx.gpr[2] = existing + 0x28u;
    if (existing != 0u) return;
    const u32 key = word(rt, argument);
    const u32 record = call(rt, ctx, 0x08AC99F4u, {key, static_cast<u32>(static_cast<s32>(key) >> 31)});
    ctx.gpr[16] = record;
    const u32 block = call(rt, ctx, 0x08B62344u, {0x14u});
    ctx.gpr[18] = block;  // s2
    call_keep(rt, ctx, 0x08AD5590u, {block});
    if (call(rt, ctx, 0x08AD5524u, {block, argument}) == 0u) {
        if (block != 0u) {
            ctx.gpr[3] = word(rt, block);
            call_indirect(rt, ctx, word(rt, word(rt, block) + 4u), {block});
        }
        call_keep(rt, ctx, 0x08AC9240u, {record});
        ctx.gpr[2] = 0u;
        return;
    }
    call_keep(rt, ctx, 0x08AD542Cu, {block});
    const u32 payload = word(rt, block + 0x10u);
    ctx.gpr[20] = payload;       // s4
    ctx.gpr[21] = frame.at(4u);  // s5
    const u32 entry = call(rt, ctx, 0x08ADC988u, {payload, frame.at(4u)});
    ctx.gpr[17] = entry;         // s1
    call_keep(rt, ctx, 0x08AD36ACu, {record, entry});
    put(rt, frame.at(0u), block);
    const u32 list = record + 0x30u;
    const u32 end = word(rt, list + 4u);
    if (end == word(rt, list + 8u)) {
        call_keep(rt, ctx, 0x08C3D12Cu, {list, end, frame.at(0u)});
    } else if (end == 0u) {
        put(rt, list + 4u, 4u);  // `beql $a1, $zero` runs `$a1 += 4` and skips the store
    } else {
        put(rt, end, block);
        put(rt, list + 4u, word(rt, list + 4u) + 4u);
    }
    call_keep(rt, ctx, 0x08AC963Cu, {record, payload, frame.at(4u), entry, 0u, 0u});
    if (record == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = record + 0x28u;
    put(rt, record + 0x28u, self);
    put(rt, record + 0x2Cu, record);
}

// 0x088B0AA0 (a0 = a string object, a1 = a source that may be null): the object's word 0 becomes the shared empty string
// 0x08D752A4 (and nothing else runs when the source is null); otherwise 0x088B04F4(&local, source) and 0x08B957D8(object,
// &local) build the string and the local's block is released (0x08B93554). Then, refreshing the object's word after every
// 0x08BAFF30(object) call (the word -4's sign says one is needed), a leading '/' skips the '~' check that would else run
// 0x08BAFD74(object, 0, 0x08CA0A24, 10); while the last character (0x08B99E48(object, length - 1, 0) shortens the string) is
// '/' or ' ' the object is trimmed, and any other character answers the object itself.
void func_088B0AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;         // s1
    ctx.gpr[18] = 0x08D75298u;  // s2, the shared empty block
    put(rt, self, 0x08D752A4u);
    if (source == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    ctx.gpr[16] = frame.at(4u);  // s0, the local string
    call_set(rt, ctx, 0x088B04F4u, {frame.at(4u)});
    call_set(rt, ctx, 0x08B957D8u, {self, frame.at(4u)});
    release_block_with(rt, ctx, word(rt, frame.at(4u)), 0x08D75298u, 0x08B93554u, frame.at(0u));
    u32 text = word(rt, self);
    if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
        call_keep(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    if (sbyte_at(rt, text) != '/') {
        if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
            call_keep(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
        if (sbyte_at(rt, text) != '~') {
            call_keep(rt, ctx, 0x08BAFD74u, {self, 0u, 0x08CA0A24u, 0xAu});
            text = word(rt, self);
        }
    }
    u32 last = word(rt, text - 0xCu) - 1u;  // s0
    ctx.gpr[16] = last;
    if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
        call_keep(rt, ctx, 0x08BAFF30u, {self});
        text = word(rt, self);
    }
    for (;;) {
        const s8 character = sbyte_at(rt, text + last);
        if (character != '/' && character != ' ') {
            ctx.gpr[2] = self;
            return;
        }
        call_keep(rt, ctx, 0x08B99E48u, {self, word(rt, text - 0xCu) - 1u, 0u});
        text = word(rt, self);
        last = word(rt, text - 0xCu) - 1u;
        ctx.gpr[16] = last;
        if (static_cast<s32>(word(rt, text - 4u)) >= 0) {
            call_keep(rt, ctx, 0x08BAFF30u, {self});
            text = word(rt, self);
        }
    }
}

// 0x08AE1D6C (a0 = an argument the callback gets, a1 = a limit kept aside, a2 = an end position, a3 = a table, t0 = a
// count, t1 = a start position, t2 = a length, t3 = a flags pointer that may be null): when a1 | a2 is zero both become -1;
// while the position is below the length (signed; the loop is skipped when the length is not positive), the span is the
// rest (capped, `min`, by a2 - start when a2 is not negative), every table entry (0xC bytes apart, its word +4) at or after
// the start and before start + span is reported through 0x08AE0CD8(a0, index) while the table, the span and the count are
// all positive; the start then becomes start + span, except that when a2 is not negative and start + span >= a2 it becomes
// the a1 limit and the flags word (when there is one) gets bit 8 set. v0 = the final start.
void func_08AE1D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback_argument = ctx.gpr[4];
    u32 limit = ctx.gpr[5];
    u32 end = ctx.gpr[6];
    const u32 table = ctx.gpr[7];
    const s32 count = static_cast<s32>(ctx.gpr[8]);
    u32 start = ctx.gpr[9];
    const s32 length = static_cast<s32>(ctx.gpr[10]);
    const u32 flags = ctx.gpr[11];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[30] = static_cast<u32>(count);   // fp
    ctx.gpr[22] = static_cast<u32>(length);  // s6
    ctx.gpr[21] = end;                       // s5
    ctx.gpr[20] = start;                     // s4
    if ((limit | end) == 0u) {
        limit = 0xFFFFFFFFu;
        end = 0xFFFFFFFFu;
        ctx.gpr[21] = end;
    }
    ctx.gpr[23] = 0u;  // s7, the position
    if (length > 0) {
        s32 position = 0;
        const bool end_is_set = static_cast<s32>(end) >= 0;
        const bool has_table = table != 0u;
        const bool has_count = count > 0;
        do {
            s32 span = length - position;
            if (end_is_set) {
                const s32 room = static_cast<s32>(end - start);
                if (room < span) span = room;
            }
            ctx.gpr[18] = static_cast<u32>(span);  // s2
            const u32 span_end = start + static_cast<u32>(span);
            ctx.gpr[19] = span_end;                // s3
            if (has_table && span > 0 && has_count) {
                for (s32 index = 0; index < count; ++index) {
                    const s32 value = swd(rt, table + 4u + static_cast<u32>(index) * 0xCu);
                    if (value >= static_cast<s32>(start) && value < static_cast<s32>(span_end)) {
                        ctx.gpr[17] = static_cast<u32>(index) + 1u;  // s1, the delay slot of the call
                        ctx.gpr[16] = table + 4u + (static_cast<u32>(index) + 1u) * 0xCu;
                        call_keep(rt, ctx, 0x08AE0CD8u, {callback_argument, static_cast<u32>(index)});
                    }
                }
            }
            start = span_end;
            if (end_is_set && static_cast<s32>(span_end) >= static_cast<s32>(end)) {
                start = limit;
                if (flags != 0u) put(rt, flags, word(rt, flags) | 0x100u);
            }
            ctx.gpr[20] = start;
            position += span;
            ctx.gpr[23] = static_cast<u32>(position);
        } while (position < length);
    }
    ctx.gpr[2] = start;
}

// 0x088726B8 (a0 = this, a1 = the position (three floats, read into the second matrix's last column), a2 = the three
// angles, f12 = an angle that is negated first): a 4x4 matrix at sp (a translation of the negated angle at +8, ones on its
// diagonal) is built with 0x08B4E648(matrix, a1) and a second at sp + 0x60 (ones on its diagonal, the position in its last
// column) with 0x08B4E9D4(matrix, &second); the three rotations 0x08B4F3B0(matrix, a2 + 4), 0x08B4F2E4(matrix, a2),
// 0x08B4F47C(matrix, a2 + 8) and 0x08B4A774(&first, matrix, &first) compose them, then the same rotations and
// 0x08B4A774(&second, matrix, &second) do it again; 0x08AF43B4(this + 0xC, a1), 0x08AF43D0(this + 0xC, &first) and
// 0x08AF43EC(this + 0xC, &second) finish.
void func_088726B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 angles = ctx.gpr[6];
    const float value = -ctx.fpr[12];
    SavedRegisters saved(ctx);
    SavedFloats floats(ctx);
    GuestFrame frame(ctx, 0xD0u);
    ctx.fpr[20] = 1.0f;
    ctx.gpr[18] = self + 0xCu;      // s2
    ctx.gpr[19] = position;         // s3
    ctx.gpr[17] = angles;           // s1
    ctx.gpr[16] = frame.at(0x20u);  // s0, the matrix
    ctx.gpr[20] = frame.at(0x10u);  // s4, the composed matrix
    put_float(rt, frame.at(8u), value);
    put_float(rt, frame.at(0xCu), 1.0f);
    put_float(rt, frame.at(0x14u), 1.0f);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    call_set(rt, ctx, 0x08B4E648u, {frame.at(0x20u), position});
    put_float(rt, frame.at(0x90u), float_at(rt, position));
    put_float(rt, frame.at(0x94u), float_at(rt, position + 4u));
    put_float(rt, frame.at(0x98u), float_at(rt, position + 8u));
    put_float(rt, frame.at(0x9Cu), 1.0f);
    put_float(rt, frame.at(0x60u), 1.0f);
    put_float(rt, frame.at(0x74u), 1.0f);
    put_float(rt, frame.at(0x88u), 1.0f);
    put(rt, frame.at(0x70u), 0u);
    put(rt, frame.at(0x80u), 0u);
    put(rt, frame.at(0x64u), 0u);
    put(rt, frame.at(0x84u), 0u);
    put(rt, frame.at(0x68u), 0u);
    put(rt, frame.at(0x78u), 0u);
    put(rt, frame.at(0x6Cu), 0u);
    put(rt, frame.at(0x7Cu), 0u);
    put(rt, frame.at(0x8Cu), 0u);
    call_set(rt, ctx, 0x08B4E9D4u, {frame.at(0x20u), frame.at(0x60u)});
    ctx.fpr[12] = float_at(rt, angles + 4u);
    call_set(rt, ctx, 0x08B4F3B0u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles);
    call_set(rt, ctx, 0x08B4F2E4u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles + 8u);
    call_set(rt, ctx, 0x08B4F47Cu, {frame.at(0x20u)});
    // The second 0x08B4E648 takes the $a1 the previous callee left in it: the original never reloads $a1.
    const GuestResult composed =
        call_keep(rt, ctx, 0x08B4A774u, {frame.at(0u), frame.at(0x20u), frame.at(0u)});
    call_set(rt, ctx, 0x08B4E648u, {frame.at(0x20u), composed.a1});
    ctx.fpr[12] = float_at(rt, angles + 4u);
    call_set(rt, ctx, 0x08B4F3B0u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles);
    call_set(rt, ctx, 0x08B4F2E4u, {frame.at(0x20u)});
    ctx.fpr[12] = float_at(rt, angles + 8u);
    call_set(rt, ctx, 0x08B4F47Cu, {frame.at(0x20u)});
    call_set(rt, ctx, 0x08B4A774u, {frame.at(0x10u), frame.at(0x20u), frame.at(0x10u)});
    call_set(rt, ctx, 0x08AF43B4u, {self + 0xCu, position});
    call_set(rt, ctx, 0x08AF43D0u, {self + 0xCu, frame.at(0u)});
    call_set(rt, ctx, 0x08AF43ECu, {self + 0xCu, frame.at(0x10u)});
}

// 0x08ABEF54 (a0 = this): the vtable word 0x08CD6390 is stored at +0, 0x08ABF6C0(this + 0x144) and 0x08B28DC4(this + 0x11C)
// run, then sixteen 0x10-byte entries are walked downwards from +0x110 / +0x114 / +0x118: the word at +0x110 - 0x10 * i is
// cleared whatever happens (it sits in the delay slot of the entry's test), and when the +0x118 word is set and the +0x114
// array pointer is not null, the array of 0x20-byte elements (their count in the word before it) is destroyed from the last
// element down through the first virtual of each (v0 = the vtable, v1 = the slot; the loop stops when the element reaches
// the array start), its storage (the last element - 4) is freed (0x08B61FC0), the +0x118 block too when set, and both words
// are cleared. The vtable word 0x08CD63D8 is stored last and stays in v0.
void func_08ABEF54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), self);
    put(rt, self, 0x08CD6390u);
    ctx.gpr[2] = self;                // v0 = the reloaded `this` (the asm's `lw v0, 4(sp)`)
    ctx.gpr[17] = self + 0x11Cu;      // s1, in the delay slot of the first call
    call_keep(rt, ctx, 0x08ABF6C0u, {self + 0x144u});
    ctx.gpr[4] = ctx.gpr[17];         // a0 = this + 0x11C
    const u32 begin = word(rt, frame.at(4u)) + 0x1Cu;  // s0, in the delay slot of the second call
    ctx.gpr[16] = begin;
    call_keep(rt, ctx, 0x08B28DC4u, {ctx.gpr[17]});
    if (begin != 0u && begin != ctx.gpr[17]) {
        u32 remaining = 0x10u;
        u32 cleared_at = self + 0x110u;  // s3
        u32 array_at = self + 0x114u;    // s5 / s7 / s2
        u32 flag_at = self + 0x118u;     // s4 / fp / s6
        do {
            const u32 slot = word(rt, flag_at);
            put(rt, cleared_at, 0u);
            if (slot != 0u) {
                const u32 array = word(rt, array_at);
                if (array != 0u) {
                    const u32 end = array + (word(rt, array - 4u) << 5);
                    u32 last = end;  // s0: the element being destroyed, or the end when the range is empty
                    if (array != end) {
                        for (u32 element = end - 0x20u;; element -= 0x20u) {
                            const u32 virtual_table = word(rt, element);
                            ctx.gpr[2] = virtual_table;            // v0 = the vtable
                            ctx.gpr[3] = word(rt, virtual_table);  // v1 = the slot
                            const GuestResult result = call_guest(rt, ctx, ctx.gpr[3], {element}, {});
                            ctx.gpr[2] = result.v0;
                            ctx.gpr[3] = result.v1;
                            ctx.fpr[0] = result.f0;
                            last = element;
                            if (word(rt, array_at) == element) break;
                        }
                    }
                    call_keep(rt, ctx, 0x08B61FC0u, {last - 4u});
                    const u32 block = word(rt, flag_at);
                    if (block != 0u) call_keep(rt, ctx, 0x08B61FC0u, {block});
                    put(rt, array_at, 0u);
                    put(rt, flag_at, 0u);
                }
            }
            remaining -= 1u;
            cleared_at -= 0x10u;
            array_at -= 0x10u;
            flag_at -= 0x10u;
        } while (remaining != 0u);
    }
    put(rt, self, 0x08CD63D8u);
    ctx.gpr[2] = 0x08CD63D8u;
}

// 0x08B65728 (a0 = an object {+0x10 / +0x14 flag words, +0x1C / +0x20 slots, +0x24 inline table of 8 entries, +0x64
// capacity, +0x68 table pointer}, a1 = a wanted index, a2 = a flag kept as a byte): an index below 8 (signed `slti`) uses the
// inline table (capacity 8). 0x7FFFFFFF marks the special slot: bit 0 is set in the word at +0x14 and, when the word at
// +0x10 shares it, 0x08B5AA30(0x08CB5BA8) reports (the original does not return from there); otherwise the slot at +0x20
// (flag set) or +0x1C is cleared and v0 = object + 0x1C. Any other index allocates (index + 1) 8-byte entries with
// 0x08B6461C, zeroes them (unless the index is -1), copies the old table's capacity entries over, frees an old table that is
// not the inline one with 0x08B61FC0 and stores capacity / table. v0 = the table + index * 8.

} // namespace
} // namespace new_batch_main_444
} // namespace gt::game

#define NEW444(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_444::name, gt::ReturnKind::kind)
NEW444(0x088726B8u, func_088726B8, Word);
NEW444(0x088B0AA0u, func_088B0AA0, Word);
NEW444(0x088D0DC4u, func_088D0DC4, Word);
NEW444(0x089A54A0u, func_089A54A0, Word);
NEW444(0x089DBCE8u, func_089DBCE8, Word);
NEW444(0x08ABEF54u, func_08ABEF54, Word);
NEW444(0x08AC9B54u, func_08AC9B54, Word);
NEW444(0x08AE1D6Cu, func_08AE1D6C, Word);
NEW444(0x08B48A74u, func_08B48A74, Word);

// ---- from main-session batch 445 (draft 9c0a646aa54b5c469b7b12846bc0c5fb484455c4) ----
// Main-session batch 445: drafts whose earlier versions mismatched the differential gate, rewritten from `tools.disasm`
// as structured C (named typed locals, `if`/loops, guest memory through the existing helpers). The gate detail each one
// had is quoted above its body, and the fix is the instruction the earlier draft read wrong. Not verified yet.
//
// 0x08B754C4 and 0x08B75B04 (also on this batch's list) are `setjmp`-shaped: they store s0-s7, fp, sp, ra and f20-f31
// into the caller's record and restore `sp` from a register at the end, so they are not drafted here.
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps a live value in are
// set where the asm sets them (a callee may read them) and put back at the end; `v0` ends as the asm leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_445 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call with the argument registers the original sets before the `jal` (a0-a3, t0-t3 in order); arguments the
// callee reads but the original left alone keep the context's value. Afterwards v0 / v1 and a1 hold the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// The same with float arguments ($f12-$f19) and a float result.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the object's first word is its vtable.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
// `lw v0, 0(holder); lw v1, slot(v0); jalr v1`: the vtable word is already in v0 before the slot goes to v1.
u32 call_slot_in_v1(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = word(rt, holder);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call_set(rt, ctx, ctx.gpr[3], arguments);
}
u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u8 value) { rt.memory().store8(address, value); }
// The `lui` half of a `lui`/`addiu` pair: what the register holds between the two instructions.
constexpr u32 high_half(u32 value) { return (value + 0x8000u) & 0xFFFF0000u; }

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee reads them from the caller's
// context) and the caller's values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// --- 0x08865FF4 -----------------------------------------------------------------------------------------------------
// a0 = this. Nothing when this's word +8 or its byte +0x18 is clear (v0 keeps the caller's); with a zero word +4 too.
// With the byte +0x19 set, 0x0892BB10(this's word +4) answers a state whose words +0x20 / +0x28 are kept, and bit 7 of
// (the state's +0x20, except this's +0x1C) picks whether 0x088DE9CC(this's word +8) and 0x088D9CCC select the flag from
// the byte +0x24; without it the same two calls answer the flag and this's +0x1C / +0x20 are cleared. A set flag runs
// 0x088DA0BC(this's word +8), then 0x08865F7C(this, the kind) or 0x088D7744(this's word +8, the kind) and, when this's
// word +0x10 is set, 0x088936A4(word +0x10, &record of the kind and the 0x088DE9CC answer). v0 is the last call's.
//
// Gate detail of the earlier draft: `v0: original 0x00000070, decompiled 0x00000000`. The first call of the +0x19 path
// takes this's word +4 in a0 (`lw a0, 4(a0)` at 0x08866028, kept across the beql), not this; and the exit at 0x0886612C
// loads this's word +0x10 into v0 before it tests it, so a zero there returns 0, not the previous call's answer.

// --- 0x08891F04 -----------------------------------------------------------------------------------------------------
// a0 = this. Nothing when its word 0 is clear (v0 = 0); otherwise 0x088F8BAC(word +0x94, 0, 0) and
// 0x0888F53C(this + 8, word 0, word +4) answer a count, 0x0888FBF8(this + 8, words +0x8C..+0x9C, count, -1 when the byte
// +0x10 is clear else 0) runs, a buffer of ((count * 4) + 0x1E) with its low four bits cleared is taken from the stack
// (below the fixed frame, sp only restored by `sp = fp` at the end) and filled by 0x088F8BAC(word +0x94, buffer, count);
// for every entry, 0x08890C5C(this + 8, index) and 0x08890B20(this + 8, index) answer two objects that
// 0x08896040(entry, first answer, second answer) gets. Then the object at word +0x94 gets its virtual +0x1C, this's byte
// +0xA0 becomes 1 and 0x088910B8(this + 0x14) runs. v0 = 1 (0 when there was nothing to do).
//
// Gate detail of the earlier draft: `s0: original 0x08D691D8, decompiled 0x08D691D9`. In the loop the first answer goes
// to s0 in the *second* call's delay slot (`addu s0, v0` at 0x08892008) and is the third argument, while a2 is the
// second answer: 0x08896040(entry, first answer, second answer). The draft passed the second answer twice.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[30] = ctx.gpr[29];  // fp = sp
    ctx.gpr[18] = self;
    u32 result = 0u;            // v1, the answer
    if (word(rt, self) != 0u) {
        call_set(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
        const u32 count = call_set(rt, ctx, 0x0888F53Cu, {self + 8u, word(rt, self), word(rt, self + 4u)});
        ctx.gpr[22] = count;
        ctx.gpr[21] = self + 8u;
        const u32 last = byte_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
        call_set(rt, ctx, 0x0888FBF8u, {self + 8u, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u),
                                    word(rt, self + 0x98u), word(rt, self + 0x9Cu), count, last});
        const u32 size = ((count << 2) + 0x1Eu) & ~15u;
        // The original lowers sp by `size` here and restores it with `sp = fp` at the very end.
        GuestFrame array(ctx, size);
        const u32 base = array.at(0u);
        call_set(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), base, count});
        if (static_cast<s32>(count) > 0) {
            u32 element = base;  // s3
            for (u32 index = 0u; index != count; ++index) {
                const u32 entry = word(rt, element);  // s1
                ctx.gpr[19] = element;
                const u32 first = call_set(rt, ctx, 0x08890C5Cu, {self + 8u, index});  // s0, in the next call's delay
                ctx.gpr[16] = first;
                const u32 second = call_set(rt, ctx, 0x08890B20u, {self + 8u, index});
                call_set(rt, ctx, 0x08896040u, {entry, first, second});
                element += 4u;
            }
        }
        const u32 listener = word(rt, self + 0x94u);
        call_virtual(rt, ctx, listener, 0x1Cu, {listener});
        put_byte(rt, self + 0xA0u, 1u);
        call_set(rt, ctx, 0x088910B8u, {self + 0x14u});
        result = 1u;
    }
    ctx.gpr[2] = result;
}

// --- 0x08AF5164 -----------------------------------------------------------------------------------------------------
// a0 = this, a1 = a flag kept as a byte. With this's byte +0x426 set and the flag clear, the views at this + 0x1A8 and
// this + 0x27C get their virtual +0x14 (v0 = the vtable word first for the first one, the slot in v1). With the byte
// clear and the flag set, both views get 0x08AFAD8C(view, 0x1E0, 0x110, 3, 0, 0), then for (view + 0x1A8, this) and
// (view + 0x27C, this + 0xD4): the view's virtual +0x18, the object's virtual +0x3C(object, 0, 0) and
// 0x08AF5040(object, 0, 0, f12..f19 = 0, 0, 480, 272, 0, 0, 1, 1). Then, under the lock 0x08D470C4,
// this's byte +0x427 takes the flag and 0x08B3457C(0x08D470C4) finishes (a tail call).
//
// Gate detail of the earlier draft: `s0: original 0x08D691D8, decompiled 0x08D691D9` (no other register or byte of this
// function differed). The viewport's third float is 480.0f (0x43F00000 at 0x08AF5244), not 1440.0f.
void func_08AF5164(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08B344E0u;
    constexpr u32 kUnlock = 0x08B3457Cu;
    constexpr u32 kLockWord = 0x08D470C4u;
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 first = self + 0x1A8u;
    const u32 second = self + 0x27Cu;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = flag;  // s2
    ctx.gpr[17] = self;  // s1
    const auto viewport = [&](u32 object) {
        call_floats(rt, ctx, 0x08AF5040u, {object, 0u, 0u},
                    {0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f, 1.0f, 1.0f});
    };
    if (byte_at(rt, self + 0x426u) != 0u) {
        if (flag == 0u) {
            ctx.gpr[16] = first;  // s0 = the view, kept for both calls
            call_slot_in_v1(rt, ctx, first, 0x14u, {first});
            call_slot_in_v1(rt, ctx, second, 0x14u, {second});
        }
    } else if (flag != 0u) {
        ctx.gpr[16] = first;
        call_set(rt, ctx, 0x08AFAD8Cu, {first, 0x1E0u, 0x110u, 3u, 0u, 0u});
        ctx.gpr[16] = second;
        call_set(rt, ctx, 0x08AFAD8Cu, {second, 0x1E0u, 0x110u, 3u, 0u, 0u});
        call_virtual(rt, ctx, first, 0x18u, {first});
        call_virtual(rt, ctx, self, 0x3Cu, {self, 0u, 0u});
        viewport(self);
        call_virtual(rt, ctx, second, 0x18u, {second});
        call_virtual(rt, ctx, self + 0xD4u, 0x3Cu, {self + 0xD4u, 0u, 0u});
        viewport(self + 0xD4u);
    }
    call_set(rt, ctx, kLock, {kLockWord});
    put_byte(rt, self + 0x427u, static_cast<u8>(flag));
    tail_call(ctx, kUnlock, {kLockWord});
}

// --- 0x08A9C340 -----------------------------------------------------------------------------------------------------
// a0 = this. Nothing (with v0 = the byte) when this's byte +0x7C is already set; else it is set and 0x08A920E0(0)
// answers a list whose nodes (through their word +0x10) get their +4 virtuals called, then their +8 virtuals.
// 0x08AA0AA4(&local) answers an object that replaces this + 0x34 unless it already is that address;
// 0x08A5BC20(0x38, 4) answers an object that 0x08A7E914 initializes with 0x08CF6F0C, and this + 0x38 adopts it through
// 0x08A76AB4(&second, object). Then 0x08A7BE18(this + 0x38, this + 0x34) and 0x08A7BFD0(this + 0x34, this + 0x3C,
// 0x08CF6F38) / 0x08A7BFD0(this + 0x34, this + 0x40, 0x08CF6FEC) run; a missing this + 0x38 or + 0x34 first calls
// 0x08A5BB7C(0x08CB2570). v0 = the last call's.
//
// Gate detail of the earlier draft: `v0: original 0x0000006E, decompiled 0x00000000`. The one-time flag test is on the
// byte itself (`lbu v0, 0x7C(a0); bnez v0, epilogue`), so a set byte returns its value, not an untouched v0.
// Left unregistered (see the MAIN445 block at the end): registering it drops ~390 callees' evidence.
[[maybe_unused]] void func_08A9C340(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[18] = self;  // s2
    const u32 flag = byte_at(rt, self + 0x7Cu);
    ctx.gpr[2] = flag;
    if (flag != 0u) return;
    put_byte(rt, self + 0x7Cu, 1u);
    const u32 list = call_set(rt, ctx, 0x08A920E0u, {0u});
    ctx.gpr[17] = list;  // s1
    if (list != 0u) {
        u32 node = list;
        for (;;) {
            ctx.gpr[16] = node;
            call_indirect(rt, ctx, word(rt, node + 4u), {0u});
            node = word(rt, node + 0x10u);
            if (node == 0u) break;
        }
        node = list;
        for (;;) {
            ctx.gpr[16] = node;
            call_indirect(rt, ctx, word(rt, node + 8u), {0u});
            node = word(rt, node + 0x10u);
            if (node == 0u) break;
        }
    }
    const u32 first_slot = frame.at(8u);   // s0
    const u32 second_slot = frame.at(4u);  // s1
    call_set(rt, ctx, 0x08AA0AA4u, {first_slot});
    if (self + 0x34u != first_slot) call_set(rt, ctx, 0x08A5BAD8u, {self + 0x34u, word(rt, first_slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {first_slot});
    const u32 object = call_set(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    ctx.gpr[16] = object;
    call_set(rt, ctx, 0x08A7E914u, {object, 0x08CF6F0Cu});
    put(rt, frame.at(0u), object);
    call_set(rt, ctx, 0x08A76AB4u, {second_slot, frame.at(0u)});
    if (self + 0x38u != second_slot) call_set(rt, ctx, 0x08A5BAD8u, {self + 0x38u, word(rt, second_slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {second_slot});
    if (word(rt, self + 0x38u) == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    call_set(rt, ctx, 0x08A7BE18u, {word(rt, self + 0x38u), word(rt, self + 0x34u)});
    if (word(rt, self + 0x34u) == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    call_set(rt, ctx, 0x08A7BFD0u, {word(rt, self + 0x34u), self + 0x3Cu, 0x08CF6F38u});
    if (word(rt, self + 0x34u) == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    call_set(rt, ctx, 0x08A7BFD0u, {word(rt, self + 0x34u), self + 0x40u, 0x08CF6FECu});
}

// --- 0x0885FAA4 -----------------------------------------------------------------------------------------------------
// a0 = this, a1 = an index, a2 = an argument. The record this + index * 0x50 + 0x4120 is taken, 0x088A79AC(sp, 0)
// fills the frame's first record and the two 0x30-byte records at sp + 0x40 / sp + 0x70 are built (0x08897B8C);
// 0x08866510(record + 0x44, record + 0x48, sp + 8, sp, sp + 0x40) answers two objects the byte at sp + 0x11 selects.
// When it is set: 0x0885F938(this, index, sp + 0x40, 0x088DCD28(this + 0x5AC, index), (a2 == -1 ? record + 0x24 : -1),
// record + 0x1B, record + 0x18); when a2 is -1 the object 0x088F8CC0(this + 0x5B4, index, record + 0x24) gets its
// +0x10(0) and +0x1C(0) virtuals and its byte +0xB cleared; the record's byte +0x19 becomes 1 and
// 0x088F8A84(this + 0x5B4, index, record + 0x24) runs. Finally both 0x30-byte records are destroyed (0x088978B4 at
// sp + 0x70, then at sp + 0x40) and 0x088A7548(sp) finishes.
// v0 = 1 when the byte was set, else 0.
//
// Gate detail of the earlier draft: `RAM at 0x092486F0: original 60, decompiled 18 (7 bytes differ)`. Its cleanup loop
// was read as a single 0x088978B4(sp + 0x70) call. The decrement sits in the *branch's* delay (0x0885FBF0), so the
// `bne sp + 0x40` at 0x0885FBEC compares the already decremented register: the first iteration's branch is taken and
// sp + 0x40 is destroyed too (two destructors for two constructors, as in the siblings in hot_batch_337).
void func_0885FAA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0xD0u);
    const u32 first_record = frame.at(0x40u);           // s5
    const u32 second_record = frame.at(0xA0u - 0x30u);  // the constructor loop's `s0 += 0x30`
    const u32 record_end = frame.at(0xA0u);             // s7
    const u32 record = self + (index << 6) + (index << 4) + 0x4120u;  // a1 * 0x50, as the two shifts
    ctx.gpr[19] = self;            // s3
    ctx.gpr[18] = index;           // s2
    ctx.gpr[22] = argument;        // s6
    ctx.gpr[21] = first_record;    // s5
    ctx.gpr[23] = record_end;      // s7
    ctx.gpr[17] = record;          // s1
    call_set(rt, ctx, 0x088A79ACu, {frame.at(0u), 0u});
    ctx.gpr[16] = first_record;
    call_set(rt, ctx, 0x08897B8Cu, {first_record});
    ctx.gpr[16] = second_record;
    call_set(rt, ctx, 0x08897B8Cu, {second_record});
    ctx.gpr[16] = record_end;
    call_set(rt, ctx, 0x08866510u, {word(rt, record + 0x44u), word(rt, record + 0x48u), frame.at(8u), frame.at(0u),
                                first_record});
    u32 result = 0u;  // s4
    if (signed_byte_at(rt, frame.at(0x11u)) != 0) {
        const u32 value = call_set(rt, ctx, 0x088DCD28u, {word(rt, self + 0x5ACu), index});
        const u32 limit = argument == 0xFFFFFFFFu ? word(rt, record + 0x24u) : 0xFFFFFFFFu;
        call_set(rt, ctx, 0x0885F938u, {self, index, first_record, value, limit, byte_at(rt, record + 0x1Bu),
                                    byte_at(rt, record + 0x18u)});
        if (argument == 0xFFFFFFFFu) {
            const u32 object = call_set(rt, ctx, 0x088F8CC0u, {word(rt, self + 0x5B4u), index, word(rt, record + 0x24u)});
            ctx.gpr[16] = object;
            call_virtual(rt, ctx, object, 0x10u, {object, 0u});
            call_virtual(rt, ctx, object, 0x1Cu, {object, 0u});
            put_byte(rt, object + 0xBu, 0u);
        }
        put_byte(rt, record + 0x19u, 1u);
        result = 1u;
        call_set(rt, ctx, 0x088F8A84u, {word(rt, self + 0x5B4u), index, word(rt, record + 0x24u)});
    }
    ctx.gpr[16] = second_record;
    for (u32 part = second_record;; part -= 0x30u) {
        ctx.gpr[16] = part;
        call_set(rt, ctx, 0x088978B4u, {part});
        if (part == first_record) break;
    }
    ctx.gpr[16] = first_record - 0x30u;  // the last branch's delay
    call_set(rt, ctx, 0x088A7548u, {frame.at(0u)});
    ctx.gpr[2] = result;
}

// --- 0x08A243FC -----------------------------------------------------------------------------------------------------
// a0 = a destination value, a1 = a count, a2 = two source objects. Nothing when the count (signed) is below 2.
// Otherwise the holders sp + 0x10 and sp + 0x14 are built from a2's two objects with 0x08A6C410, 0x08ABB9E8(0) answers
// a record, and each holder's object (a missing one reports 0x08CAACD8 first) gets its virtual +0xC filling a local;
// 0x08ABBAE0(record, first local, second local) answers a value that 0x08A97A6C(&result, value) hands to the
// destination (0x08A5BAD8 unless it already is the destination). The two strings and the three locals are released.
//
// Gate detail of the earlier draft: `decompiled run faulted: call_guest(0x08A6C410): no function at 0x14820006`. The
// count test was read inverted (`slti a1, a1, 2; bnez a1, epilogue` leaves with a count *below* 2), so the body ran on
// the inputs the original returns on, with garbage pointer arguments. The three `lw $s0/$s1, off($sp)` the prologue did
// not save (0x08A24454, 0x08A24480, 0x08A24488) read the frame's own slots: sp + 0x10 and sp + 0x14 hold the two holder
// objects 0x08A6C410 filled, sp + 0xC the destination of the first virtual (`word(rt, ...)` below).
void func_08A243FC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 args = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[19] = out;   // s3
    ctx.gpr[16] = args;  // s0
    if (static_cast<s32>(count) < 2) return;
    const u32 first_slot = frame.at(0x10u);   // s5
    const u32 second_slot = frame.at(0x14u);  // s4
    ctx.gpr[21] = first_slot;
    ctx.gpr[20] = second_slot;  // the jal's delay
    call_set(rt, ctx, 0x08A6C410u, {first_slot, args});
    call_set(rt, ctx, 0x08A6C410u, {second_slot, args + 4u});
    const u32 record = call_set(rt, ctx, 0x08ABB9E8u, {0u});
    ctx.gpr[18] = record;  // s2, the bnez's delay
    u32 object = word(rt, first_slot);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAACD8u});
    call_virtual(rt, ctx, object, 0xCu, {frame.at(0xCu), object});
    object = word(rt, second_slot);
    ctx.gpr[16] = object;
    ctx.gpr[17] = word(rt, frame.at(0xCu));  // s1, the bnez's delay
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAACD8u});
    call_slot_in_v1(rt, ctx, object, 0xCu, {frame.at(8u), object});
    const u32 value = call_set(rt, ctx, 0x08ABBAE0u, {record, ctx.gpr[17], word(rt, frame.at(8u))});
    // The string at sp + 8 and then the one at sp + 0xC: the shared empty representation is left alone, otherwise
    // 0x08B60804(&count, -1) steps the count and 0x08B8542C(rep, frame) frees it when the old count was not positive.
    for (unsigned pass = 0u; pass < 2u; ++pass) {
        const u32 slot = pass == 0u ? frame.at(8u) : frame.at(0xCu);
        const u32 rep = word(rt, slot) - 0xCu;
        ctx.gpr[16] = rep;                     // s0
        ctx.gpr[17] = kEmpty;                  // s1, compared by the beql
        ctx.gpr[2] = high_half(kEmpty);        // v0 = the `lui` half, as the pair leaves it
        if (rep != kEmpty &&
            static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {word(rt, slot) - 4u, 0xFFFFFFFFu})) <= 0) {
            call_set(rt, ctx, 0x08B8542Cu, {rep, pass == 0u ? frame.at(1u) : frame.at(0u)});
        }
    }
    const u32 local = frame.at(4u);
    call_set(rt, ctx, 0x08A97A6Cu, {local, value});
    if (out != local) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, local)});
    call_set(rt, ctx, 0x08A5B9ECu, {local});
    call_set(rt, ctx, 0x08A5B9ECu, {second_slot});
    call_set(rt, ctx, 0x08A5B9ECu, {first_slot});
}

// --- the 0x08C70FE8 / 0x08C71D00 pair ------------------------------------------------------------------------------
// Five functions of this family (0x08C70FE8, 0x08C71544, 0x08C717C8, 0x08C71A7C, 0x08C71D00) hold the same body and
// differ in the vtable slot it calls (0x8, 0x18, 0x1C, 0x20, 0x24) and in the argument that reaches t0 (the caller's a1,
// masked to a byte for 0x08C70FE8). 0x08C70314(&guard, this) fills a local {byte valid, this}; when the byte is set, the
// object derived from this's vptr (this + word(vptr - 0xC)) hands its word +0x80 to the virtual with
// (host, &{count, empty}, derived, the signed byte at +0x74, the argument), where count = derived +0x78 and empty =
// count < 1; the byte at +0x75 makes 0x08C5477C(derived, 0x20) fill +0x74 once. A nonzero v1 from the virtual sets bit 0
// of the derived object's flags at +0x14 (0x08C54CFC). Then the derived object's flags at +0xC are tested for 0x2000:
// with it set, 0x08B62318 asks whether to go on and the object at +0x78 (if any) is asked with its virtual +0x18; -1
// from that virtual sets the flags too. A missing host (word +0x80 is 0) goes to 0x08B5A9FC, which does not return.
// v0 = this on every exit that returns.
//
// Gate detail of the earlier drafts: `import replay: the decompiled run called StdioForUser::0xF78BA90A`, on all five.
// The virtual is called through `lw v1, 0(host); lw v0, slot(v1); jalr v0` (0x08C71068), so v1 holds the *vtable* when
// the callee starts; the drafts left the earlier call's v1 in it. Both slot calls now go through call_virtual.
void update_through_vtable(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 argument) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[18] = self;      // s2
    ctx.gpr[21] = argument;  // s5
    call_set(rt, ctx, 0x08C70314u, {frame.at(0x10u), self});
    if (byte_at(rt, frame.at(0x10u)) != 0u) {
        const u32 derived = self + word(rt, word(rt, self) - 0xCu);  // s0
        ctx.gpr[16] = derived;
        const u32 host = word(rt, derived + 0x80u);  // s1
        ctx.gpr[17] = host;
        if (host == 0u) {
            call_set(rt, ctx, 0x08B5A9FCu, {});
            return;
        }
        const u32 count = word(rt, derived + 0x78u);  // s3
        ctx.gpr[19] = count;
        const u32 empty = count < 1u ? 1u : 0u;       // s4, `sltiu` in the bnez's delay
        ctx.gpr[20] = empty;
        if (byte_at(rt, derived + 0x75u) == 0u) {
            put_byte(rt, derived + 0x74u, static_cast<u8>(call_set(rt, ctx, 0x08C5477Cu, {derived, 0x20u})));
            put_byte(rt, derived + 0x75u, 1u);
        }
        put(rt, frame.at(8u), count);                     // the {word count; byte empty} local
        put_byte(rt, frame.at(0xCu), static_cast<u8>(empty));
        call_virtual(rt, ctx, host, slot,
                     {host, frame.at(8u), derived, static_cast<u32>(signed_byte_at(rt, derived + 0x74u)), argument});
        put(rt, frame.at(0x20u), ctx.gpr[2]);
        if ((ctx.gpr[3] & 0xFFu) != 0u) {
            const u32 owner = self + word(rt, word(rt, self) - 0xCu);
            call_set(rt, ctx, 0x08C54CFCu, {owner, word(rt, owner + 0x14u) | 1u});
        }
    }
    const u32 guard = word(rt, frame.at(0x14u));
    const u32 derived = guard + word(rt, word(rt, guard) - 0xCu);
    if ((word(rt, derived + 0xCu) & 0x2000u) == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    if (call_set(rt, ctx, 0x08B62318u, {}) != 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 again = word(rt, frame.at(0x14u));
    const u32 inner = again + word(rt, word(rt, again) - 0xCu);
    const u32 held = word(rt, inner + 0x78u);
    if (held == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    if (call_virtual(rt, ctx, held, 0x18u, {held}) != 0xFFFFFFFFu) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 last = word(rt, frame.at(0x14u));
    const u32 flags = last + word(rt, word(rt, last) - 0xCu);
    call_set(rt, ctx, 0x08C54CFCu, {flags, word(rt, flags + 0x14u) | 1u});
    ctx.gpr[2] = self;
}
// 0x08C70FE8 (a0 = this, a1 = the argument, masked to a byte): slot 0x8.
void func_08C70FE8(Runtime &rt, AllegrexContext &ctx) { update_through_vtable(rt, ctx, 0x8u, ctx.gpr[5] & 0xFFu); }
// 0x08C71D00 (a0 = this, a1 = the argument): slot 0x24.

} // namespace
} // namespace new_batch_main_445
} // namespace gt::game

#define MAIN445(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_445::name, gt::ReturnKind::kind)
MAIN445(0x0885FAA4u, func_0885FAA4, Word);
MAIN445(0x08891F04u, func_08891F04, Word);
MAIN445(0x08A243FCu, func_08A243FC, Word);
// 0x08A9C340 stays unregistered: the routes reach this one-time setup and registering it un-verifies ~390 callees
// (docs/FINDINGS.md, "Registering a one-shot boot function can silently un-verify what it calls"; hot_batch_310 holds an
// older unregistered register-level version of the same address that this body replaces). Gate it with GT_DECOMP_ONLY.
MAIN445(0x08AF5164u, func_08AF5164, Word);
MAIN445(0x08C70FE8u, func_08C70FE8, Word);

