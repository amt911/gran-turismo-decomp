// ---- from main-session batch 199 (draft a22f6841914861b3873e964780c872f307d1c1f4) ----
// Main-session batch 199 (draft, UNVERIFIED): 440-460 byte functions written by hand from `tools.disasm` as structured C.
// Delay slots are read as "before the branch / call" (a value stored there is the one from before the call), `v0` ends as
// the asm leaves it, and every callee-saved register the original keeps a value in is set where the asm sets it. No names:
// none has evidence beyond what its comment says.
//
// Skipped on purpose:
//   0x08B57F2C - a VFPU 4x4 matrix inverse (lv.q / wm32-style prefix tricks, vtfm4, vrcp, vmscl on quaternion pairs). Its
//                intermediate VFPU layouts are what the vfpu helpers cannot model yet (same reason as func_08B54104 in
//                new_batch_16.cpp); a portable rewrite would be a guess.
//   0x08B63AF8 - ends without an epilogue: every path ends in func_08B6250C, a noreturn helper (`jal` and no `jr $ra`
//                after it), so the function never returns - a throw-like shape, which the batch rules skip.
//   0x08BF9F3C - the entry block's `bne $a2, $a3` jumps *backwards* to 0x08BF9ED4, i.e. into the body of func_08BF9ECC
//                (itself an 8-byte thunk at 0x08BF9ECC that jumps to 0x08BF9F3C). The function list disagrees with the code
//                there (216 bytes from 0x08BF9F3C runs past the `jr $ra` at 0x08BF9FA4 and into the next function at
//                0x08BF9FAC), so which unit owns the block is unknown and the recompiled original may not even contain it.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_199 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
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

// --- the graphics library's state block set up (no arguments) ----------------------------------------------------------
// 0x08B5A344: a flag at 0x08D6E0F0 and the block at 0x08D6CE00 cleared with 0x08B36018, the fields 0x400/density/table of
// the display list filled, a loop writing 0xC0..0xCB as bytes 0xC0..0xCB of 0x08D6D048 (an index table at +0x3C of each
// 4-byte word), four more commands (0x08C7AC00, 0x08C7AC40, 0x08C7AC30, 0x08C7AC50, 0x08C7AAB0, 0x08B84B5C, 0x08C7AC38),
// and two buffers handed to 0x08B56B70 and 0x08B59C90 with the second one's word +0x2C rounded up to a multiple of 0x2000.

// --- two sorted-list inserts of one 0x14-byte node (0x08BD0978, 0x08BE191C) --------------------------------------------
// The list hangs at owner + 0x98 (a sentinel node whose word +0 is the first one); every node's word +8 points 0xC bytes
// before its key. The arguments reach the compare helper func_08B36170 as (node's payload, the word the caller's a1 points
// at, the larger of the two keys - `movz v0, sp, v1` picks the slot holding the key when the caller's is smaller). A node
// whose byte +0x14 is set gets a new 0x14-byte node from func_08B62344 with the vtable below, holding a3, a2's second word
// and a2's first word, appended at node + 0x18; otherwise the function pointer in a2's first word (offset by a2's second
// word through the table at a3, when that word is odd) is called with a3 + (a2's second word >> 1). func_08BBCFA0(owner)
// runs last and v0 = 1 when something was inserted or called.
void insert_into_sorted_list(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 key_source = ctx.gpr[5];
    const u32 description = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 first_word = word(rt, description);
    const u32 second_word = word(rt, description + 4u);  // the beqz's delay slot: read before the branch
    u32 inserted = 0u;
    ctx.gpr[22] = self;
    ctx.gpr[17] = key_source;
    ctx.gpr[30] = argument;
    ctx.gpr[16] = 0u;
    if (word(rt, self) == 0u) {
        ctx.gpr[2] = inserted;
        return;
    }
    call_set(rt, ctx, 0x08B34888u, {word(rt, self) + 0x6Cu});
    const u32 owner = word(rt, self);
    const u32 sentinel = owner + 0x98u;
    u32 node = word(rt, sentinel);
    u32 current = sentinel;
    if (node != sentinel) {
        const u32 key_owner = word(rt, key_source);     // s4, read once before the loop
        const u32 wanted = word(rt, key_owner - 0xCu);  // s0
        for (;;) {
            current = node;
            const u32 payload = word(rt, node + 8u);
            const u32 key = word(rt, payload - 0xCu);
            const u32 larger = (wanted < key) ? key : wanted;  // `movz v0, sp, v1`
            // a3..t3 are the caller's registers, passed on as they are (the callee copies t3 only to compare it with itself)
            const u32 answer = call_set(rt, ctx, 0x08B36170u, {payload, key_owner, larger, ctx.gpr[7], ctx.gpr[8],
                                                              ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
            ctx.gpr[16] = wanted;
            if (answer != 0u || key != wanted) {
                const u32 next = word(rt, current);  // the bnel's delay slot
                current = next;
                if (next == sentinel) break;
                node = next;
                continue;
            }
            break;
        }
    }
    if (current != sentinel) {
        if (byte_u(rt, current + 0x14u) != 0u) {
            const u32 item = call_set(rt, ctx, 0x08B62344u, {0x14u});
            put(rt, item, vtable);
            put(rt, item + 8u, argument);
            put(rt, item + 0x10u, second_word);
            put(rt, item + 4u, 0u);
            put(rt, item + 0xCu, first_word);
            const u32 list = current + 0x18u;
            const u32 last = word(rt, list + 4u);
            put(rt, list + 4u, item);  // the beqz's delay slot: the tail is written for an empty list too
            if (last != 0u) {
                put(rt, last + 4u, item);
            } else {
                put(rt, list, item);
            }
            put(rt, item + 4u, 0u);
            inserted = 1u;
            put(rt, list + 8u, word(rt, list + 8u) + 1u);
        } else {
            const u32 position = argument + static_cast<u32>(signed_of(second_word) >> 1);  // `sra`, not `srl`
            u32 target = first_word;
            if ((second_word & 1u) != 0u) target = word(rt, word(rt, position) + first_word);
            inserted = 1u;
            call_indirect(rt, ctx, target, {position});
        }
    }
    call_set(rt, ctx, 0x08BBCFA0u, {self});
    ctx.gpr[2] = inserted;
}
void func_08BD0978(Runtime &rt, AllegrexContext &ctx) { insert_into_sorted_list(rt, ctx, 0x08CC53F8u); }
void func_08BE191C(Runtime &rt, AllegrexContext &ctx) { insert_into_sorted_list(rt, ctx, 0x08CC68C0u); }

// --- a pair of shared-pointer pairs assigned into self (0x0887B980) -------------------------------------------------------
// func_0887B980(self = a0, source = a1, second = a2): the caller's a1 / a2 go to self +0x2C / +0x30, a pair of
// shared-pointer pairs built by func_08963418 into a temporary (frame +8) is assigned to self +0/+4 and +8/+0xC (use count
// up, the old block released: use count, virtual slot 8, weak count and slot 0xC on the last), then the temporary is
// released (func_08B8ED98) and func_0887B40C(self, 0, 0) finishes. v0 = that last call's result.

// --- the display list's block set up (0x08ACC704) ------------------------------------------------------------------------
// func_08ACC704(self = a0, mode = a1, third = a2, fourth = a3, fifth = t0): under the lock self + 0x60 (func_08B34888,
// released by the tail jump to func_08B34B24) a block at self + 0x98 is set up: func_08ACC640(self), the word self + 0x94
// becomes -1, self + 0x90 zero, and the word self + 0x9C takes 0 for a word 0x08D69524 of 13 or more, else the table at
// 0x08C9070C (0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0xB). Then func_08B2ED74(9, block + 8), block[0] = 0x2C4,
// func_08B2E314(5, 1), (1, 2), (1, 1), (6, 0) into block + 0xC, +0x10, +0x14, +0x18, block + 0x23C = third, block + 0x38 =
// fourth, block + 0x34 = mode; for mode 1, func_08B7C830(block + 0x3C, fifth, 0x200) and block's byte +0x23B cleared.
// Bytes +0x284 and +0x244, word +0x240 cleared, then the self virtual slot 0x1C runs with self and byte self + 0x8C
// becomes 1. v0 = that virtual call's, and the tail jump keeps it.

// --- a horizontal probe search (0x088BF1FC) -------------------------------------------------------------------------------
// func_088BF1FC(self = a0, mode = a1, untraced = a2, reference = a3, output = t0, f12 = a scale): at most ten probes (one
// when the scale is zero, ten from anything else - `bc1f`'s delay slot sets the count on both paths - with the scale
// clamped to 5 below that) of the object at self + 0x1C: its virtual slot 0x1C answers an object whose virtual slot 8
// fills the frame's position at sp + 0x28 (count 1 at sp, the mode, a2, self's word +0x18's byte +0x94 (1 for exactly 1)
// or 2 for mode 4, and the float func_088DF13C(self->+0xC, self->+0x10) points at). The horizontal distance from
// (reference[0], reference[1]) ends the loop at 25 (5 squared); the scale grows by 1 per probe that continues.
// output[0] = dx, output[1] = dy, f0 = the scale.

// --- a bit string decoded onto an object (0x08879190) ---------------------------------------------------------------------
// --- a format-and-append loop over NUL-separated pieces (0x08C6F004) ------------------------------------------------------
// func_08C6F004(output = a0, source = a1, begin = a2, end = a3): formats the pieces of `source` (separated by NULs, from
// func_08C74968(slot, begin, end, slot2)) into `output`, which starts as the empty string 0x08D77498 + 0xC. Each pass
// formats one piece into a stack buffer of 2*(end-begin)+0x1E bytes (func_08B60890(source, buffer, piece, span)) - grown
// to the written count + 1 when that is short - and appends it (func_08C75AF8); a pass whose piece ends exactly at the
// pattern's end stops, otherwise the fill byte at 0x08CDBE28 is appended (growing through func_08C75840 when the capacity
// is short or the word -4 of the data is positive) at data + (length + 1) and the piece moves past its NUL
// (func_08B35F60). The temporary format at frame +4 is released at the end. v0 = output.

// --- the length/byte step of a string replace (0x08C74B68) ---------------------------------------------------------------
// func_08C74B68(self = a0, position = a1, count = a2, inserted = a3): the new length is length + inserted - count; when the
// capacity is short or the word -4 of the data is positive, func_08C74398(new length, capacity, frame) reallocates and the
// head [0, position) and the tail [position + count, ..) (one byte inline, else func_08B79A88) move into the new block;
// otherwise, with inserted equal to count the tail already sits right, else it moves by (inserted - count) bytes
// (func_08B79BAC). The old rep is released (empty rep 0x08D77498) and the new length and the terminator byte at
// 0x08CDBE28 are stored. v0 = data + new length.

// --- a constructor of two shared-pointer pairs and a 0x3C-byte member (0x0889F010) ---------------------------------------
// func_0889F010(self = a0, first = a1, source_a = a2, source_b = a3, second = t0, third = t1): the vtable word 0x08CC2420,
// two {pointer, control block} pairs from source_a (+0/+4, +8/+0xC) at self +4/+8 and +0xC/+0x10, two more from source_b
// (+0/+4, +8/+0xC) at self +0x14/+0x18 and +0x1C/+0x20 (each block's count at +4 incremented with `ll/sc`), then a
// 0x3C-byte object (func_08B62344, func_08B28D34, words +0x2C/+0x34/+0x38 and byte +0x30 cleared) built by
// func_0889C2C0(self + 0x28, first, source_a, source_b, t0 & 0xFF, self + 0x24) and kept at self + 0x24;
// func_08912E08(self + 0x30) runs and, unless t1 & 0xFF is set, the function ends in a tail jump to
// func_08911D80(self + 0x30, self + 0x24, source_a, first).

// --- a mode word mapped through two tables (0x08AB7754) ------------------------------------------------------------------
// No arguments. func_08B2ED74(8, sp) writes two words; func_08ABD974 -> func_08B35FD8(that, 0x08CB42D0) answers a flag and
// the first word picks a case from the 12-entry table at 0x08C904B4 (index 0 -> 0, 1 -> flag ? 1 : 2, 2..11 -> index + 1,
// 12 and up -> 0). func_08ABD5EC(sp + 8, 0xE) then fills up to 0xE ids (count in v0, the first at sp + 8): when the picked
// value is not one of the first count-1 following ids it falls back to the first one. func_08B49858(0x08D69524, value)
// runs, func_08B2ED74(9, sp + 4) writes one more word, the 13-entry table at 0x08C904E4 maps the value (0, 1, 1, 2, ... 0xB;
// 0 from 13 up) and func_08C7AC60(mapped, word(sp + 4)) answers v0.

} // namespace
} // namespace new_batch_main_199
} // namespace gt::game

#define MAIN199(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_199::name, gt::ReturnKind::kind)
MAIN199(0x08BD0978u, func_08BD0978, Word);
MAIN199(0x08BE191Cu, func_08BE191C, Word);

// ---- from main-session batch 200 (draft 0c2af54dd0c1835c8459485170d907aa182e6760) ----
// New batch main 200: twelve functions of 116-124 instructions, written by hand from `tools/disasm` (the old drafts of
// 2026-11-20/21 where one existed, re-read against the asm and corrected). Every step is the original's, in the
// original's order: a delay slot runs before its branch / call (a branch-likely delay slot only when the branch is
// taken), `lui [HI]` immediates are the relocated high half of the printed `[LO]` address, callee-saved registers are
// set where the asm sets them and put back at the end, and v0 ends as the asm leaves it on every exit path. No names:
// none has evidence.
//
// The element-count idioms are the original's own arithmetic, not a rewrite: `(end - begin) >> 2` times 0x2FA0BE83
// (43's inverse modulo 2^32: 0xAC-byte records) and `(node - base) >> 4` times 0xEEEEEEEF (15's inverse: 0xF0-byte
// records) both take the low product word, so a non-multiple pointer difference gives the original's own answer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_200 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the registers like the original's.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers written as the original writes them before its `jal` (a0-a3, t0-t3 in
// order); a register the call does not name keeps what an earlier step left there.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// A virtual call the way the compiler issues it: v1 = vtable (object[0]), v0 = the slot's function, then `jalr v0`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments);
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s16>(value))); }

// s0-s7 and fp are callee-saved: the body sets them where the original sets them and the caller's values come back.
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
// f20 is callee-saved too.
class SavedFloat20 {
public:
    explicit SavedFloat20(AllegrexContext &ctx) : ctx_(ctx), f20_(ctx.fpr[20]) {}
    ~SavedFloat20() { ctx_.fpr[20] = f20_; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_;
};

// --- 0x08A5159C ---------------------------------------------------------------------------------------------------
// (self = a0): under the lock 0x08CF6D34 (func_08B344E0 / func_08B3457C) byte self + 0x5C cleared, then the entries of
// the ring self + 0x10 (halfword each) / self + 0x28 (flag byte) are walked from index (word +0x24) down to that index
// plus one modulo the halfword count +0x1C inclusive: a flag byte whose bit 0 is clear and a non-zero entry halfword
// pick the object (word self, or word self + 4 when bits 1-2 of the flag are 3), which is asked through
// func_08C7ACB0(object, entry, frame + 0x18) and then gets func_08C7ACA8(object, entry again, a record built at frame
// +0: word +0x20 of the answer shifted 6, the byte +9 / byte +0xB difference shifted 6, the byte +8 / +9 / (+8 >> 1)
// halves, zero, and word self + 0xC plus index * halfword self + 0x1E). The flag byte then gets bit 0 and self + 0x24
// steps down (wrapping to count - 1). func_08B28C44(self + 0x30) follows the unlock; the whole round repeats while
// byte self + 0x5C stays clear. v0 = that byte (non-zero on the exit), v1 untouched.

// --- 0x088E6250 ---------------------------------------------------------------------------------------------------
// (self = a0): runs the state machine of the two objects word self and word self + 4 in turn. Per object: with the word
// at +0x50C equal to 1 the lock word at +0x508 is taken when it is zero (an `ll`/`sc` test-and-set), then on the word
// at +0x530: 0 stores 0 back; 1 asks the virtual at vtable +0x90 with 1 (only for the first object, and only when its
// word +0x534 is not 1) or 0; 2..5 ask the virtuals at vtable +0x94 / +0x98 / +0x9C / +0xA0 with no argument; 6 (and
// every value above 6) first calls func_088E60B4(self) and func_088EE660(object) when the first object's second word
// holds an object whose state is 6, and asks the virtual at vtable +0x8C if that answered non-zero. The answer goes
// back to +0x530: non-zero calls func_088ECAC8(object), zero clears the byte at +0x525. The lock word is then set back
// to zero when it reads 1. v0 = 2 on the normal exit.
void func_088E6250(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    u32 index = 0u;
    u32 object = word(rt, self);
    for (;;) {
        if (object == 0u) {
            ++index;
            if (index == 2u) break;
            object = word(rt, self + 4u);
            continue;
        }
        const u32 lock = object + 0x508u;
        if (word(rt, object + 0x50Cu) == 1u) {
            if (word(rt, lock) == 0u) put(rt, lock, 1u);  // the original's ll/sc test-and-set
            const u32 state = word(rt, object + 0x530u);
            u32 flag = 0u;
            u32 answer = 0u;
            if (state < 7u) {
                switch (state) {
                case 1u: {
                    const u32 table = word(rt, object);
                    u32 argument = 0u;
                    if (index == 0u && word(rt, object + 0x534u) != 1u) argument = 1u;
                    ctx.gpr[2] = table;  // v0 still holds the vtable when the `jalr` runs
                    ctx.gpr[3] = table;
                    answer = call_keep(rt, ctx, word(rt, table + 0x90u), {object, argument}).v0;
                    flag = 1u;
                    break;
                }
                case 2u: answer = call_virtual(rt, ctx, object, 0x94u, {object}).v0; flag = 1u; break;
                case 3u: answer = call_virtual(rt, ctx, object, 0x98u, {object}).v0; flag = 1u; break;
                case 4u: answer = call_virtual(rt, ctx, object, 0x9Cu, {object}).v0; flag = 1u; break;
                case 5u: answer = call_virtual(rt, ctx, object, 0xA0u, {object}).v0; flag = 1u; break;
                case 6u: {
                    bool ask = true;
                    if (index == 0u) {
                        const u32 second = word(rt, self + 4u);
                        if (second == 0u || word(rt, second + 0x530u) == 6u) {  // any other state goes straight to the virtual
                            call(rt, ctx, 0x088E60B4u, {self});
                            if (call(rt, ctx, 0x088EE660u, {object}) == 0u) {
                                flag = 1u;
                                ask = false;
                            }
                        }
                    }
                    if (ask) {
                        answer = call_virtual(rt, ctx, object, 0x8Cu, {object}).v0;
                        flag = 1u;
                    }
                    break;
                }
                default: break;
                }
            }
            put(rt, object + 0x530u, answer);  // the delay slot of the test below
            if (answer != 0u) {
                call(rt, ctx, 0x088ECAC8u, {object});
            } else if (flag != 0u) {
                put8(rt, object + 0x525u, 0u);  // the delay slot of the branch-likely, so only when the flag is set
            }
        }
        if (word(rt, lock) == 1u) put(rt, lock, 0u);
        ++index;
        if (index == 2u) break;
        object = word(rt, self + 4u);
    }
    ctx.gpr[2] = 2u;
}

// --- 0x089A9E58 ---------------------------------------------------------------------------------------------------
// (self = a0, pairs = a1, extra = a2, f12 = a scale): builds two point pairs and hands them to the virtual at vtable
// +0x10C of self. With a positive scale: the direction from pairs[0]/pairs[1] to pairs[2]/pairs[3] times the scale
// halved and divided by its length gives (step_x, step_y), and two steps along pairs (8 bytes each, two points per
// step: (x + step_y, y - step_x) then (x - step_y, y + step_x)) fill frame +0..+0x1F while extra's 16-byte records
// fill frame +0x20..+0x3F; the call gets (self, word 0x08C8CC14, 4, frame, extra ? frame + 0x20 : 0). Otherwise the
// frame gets extra's first and second records around pairs' two points and the call gets (self, word 0x08C8CC24, 2,
// frame + 0x20, extra ? frame : 0). v0 = that answer. The register spins before each block only spend time.

// --- 0x0888A2A8 ---------------------------------------------------------------------------------------------------
// (self = a0, other = a1): with other null, func_088BA... the pair of words self + 0x40 (begin / end of a vector of
// 0xAC-byte records) is emptied first: a non-empty one through func_08BAAD9C(begin, end), an empty one through
// func_08BAB0A0(end, 0, frame + 0xAC), and a local {vtable 0x08CC3528, 0} at frame +0x150 is turned into {0x08CC1AA8, 0}
// (the same local at frame +0xA4 is built on the way). func_088CD73C(self, other) then runs, other's virtual at vtable
// +8 answers a count: below the vector's size the records from begin + count * 0xAC to end move down through
// func_08BAAD9C, otherwise count - size records are appended through func_08BAB0A0(end, count - size, frame). Then for
// every record (begin + i * 0xAC): other's virtual at vtable +0x18 is asked, and a non-zero answer gets
// func_088CD9C8(record, that answer, other's virtual at vtable +0x3C). v0 = 0.

// --- 0x089C8818 ---------------------------------------------------------------------------------------------------
// (out = a0, first = a1, second = a2): *first / *second are std::string-like: the word before the data pointer holds
// the length. func_08B88F44(frame + 0xC, first) builds a temporary first. When *first is shorter than *second the
// empty representation 0x08D74FD0 takes first's place and the compare flag comes from the caller's s5, which this path
// never writes. Otherwise func_08B8D96C(frame + 8, first, len(*first) - len(*second), len(*second)) slices *first,
// func_08B36170(*second, that slice, the smaller length, that length's slot) compares them, and the slice is released
// (unless it is the empty representation 0x08D74FD0, and unless func_08B60804(slice - 4, -1) answers above zero:
// func_08B8542C(slice - 0xC, frame + 2)). func_08B89054(frame + 0xC, second) runs when the compare answered non-zero
// or the lengths were equal. Unless func_08AA43CC(frame + 0xC) answers non-zero: func_08A5CC40(out),
// func_08B89124(frame + 4, it, frame + 0xC), func_08B855E0(frame + 0xC, frame + 4) and the release of frame + 4.
// func_08AA58D4(out, frame + 0xC) and the release of frame + 0xC finish. v0 = out, except on the last release path,
// whose call's answer is what the asm leaves in v0.

// --- 0x08B0029C ---------------------------------------------------------------------------------------------------
// (self = a0, record = a1, pair = a2, quad = a3, triple = t0, triple_b = t1, flag_a = t2, flag_b = t3, then the
// caller's stack words at +0, +4, +8): quad's four floats go to self + 0..+0xC, pair's three to self + 0x20, triple's
// three to self + 0x38 (three zeros when triple is null), self + 0x80 / +0x8C are zeroed and the halfword +0xE2 gets
// flag_a | (flag_b ? 0x10 : 0) | (stack byte +0 ? 0x20 : 0) | (stack byte +8 ? 0 : 0x80); +0xE0 gets the stack word +4's
// low half, +0xEA / +0xEC / +0xD0 become -1, +0xD8 the record, +0xD4 / +0xDC zero. func_08BAE278(self, frame + 0x14:
// the record's +0x24, +0x28, +0x2C) forwards (self, frame + 0x14), and its v0 / v1 pairs go to frame +0 / +4 and
// frame +0x30 / +0x34 before func_08BAC284(frame + 0x20, v0, v1); func_08C46508(self + 0x20, frame + 0x20), +0xE6
// becomes 0x7FFF, func_08AFEA88(self), func_08AFEB98(self, frame + 8: triple_b's three floats or zeros),
// func_08B055EC(self + 0xB0) and func_08AFFCF4(self) follow. v0 = its answer.

// --- 0x08902F00 ---------------------------------------------------------------------------------------------------
// (out = a0, self = a1, other = a2, f12 = a position): with a position at or below zero, or above self's word +0x14,
// *other's 12 bytes are copied to frame + 0x14, its +4 float raised by 0.5, frame +0x50 / +0x54 set to 0 / -1 and
// func_08902554(self, frame + 0x20, frame + 0x14) run; func_0890265C(self, frame + 0x14, {frame + 0x50, frame + 0x54})
// then answers the value that is used as the position (zero when it is not positive); a negative one writes 0 to out
// and -1.0 to out + 4. func_08900F94(self) is asked with that position, and with a positive count at self + 0x54 the
// records at word(self + 0x58) (+ i * 0x28) are tried in a zig-zag walk over the indices (i & 1 ? sum : difference,
// wrapped into [0, count) by the count): func_08902C00(frame + 0xC, self, other, record, the next record or the first)
// writes a float at frame + 0x10, and the walk ends when it is at least zero (out + 4 = it, out = frame + 0xC). An
// exhausted walk writes out + 4 = -1.0 and out = 0. v0 = out.
void func_08902F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    const u32 other = ctx.gpr[6];
    const float position = ctx.fpr[12];
    SavedRegisters saved(ctx);
    SavedFloat20 saved_float(ctx);
    GuestFrame frame(ctx, 0x90u);
    float used = position;
    if (position <= 0.0f || float_at(rt, self + 0x14u) < position) {
        call(rt, ctx, 0x08B79BACu, {frame.at(0x14u), other, 0xCu});
        put_float(rt, frame.at(0x18u), float_at(rt, frame.at(0x18u)) + 0.5f);
        put(rt, frame.at(0x50u), 0u);
        put(rt, frame.at(0x54u), 0xFFFFFFFFu);
        call(rt, ctx, 0x08902554u, {self, frame.at(0x20u), frame.at(0x14u)});
        put(rt, frame.at(4u), word(rt, frame.at(0x50u)));
        put(rt, frame.at(8u), word(rt, frame.at(0x54u)));
        const float value = call_keep(rt, ctx, 0x0890265Cu, {self, frame.at(0x14u), frame.at(4u)}).f0;
        put_float(rt, frame.at(0xCu), value);
        if (value < 0.0f) {
            put(rt, out, 0u);
            put_float(rt, out + 4u, -1.0f);
            ctx.gpr[2] = out;
            return;
        }
        put_float(rt, frame.at(0u), 0.0f);
        used = 0.0f < value ? float_at(rt, frame.at(0xCu)) : float_at(rt, frame.at(0u));
    }
    ctx.fpr[12] = used;
    const u32 first = call(rt, ctx, 0x08900F94u, {self});
    s32 count = static_cast<s32>(word(rt, self + 0x54u));
    if (count <= 0) {
        put_float(rt, out + 4u, -1.0f);
        put(rt, out, 0u);
        ctx.gpr[2] = out;
        return;
    }
    u32 cursor = first;
    u32 index = 0u;
    u32 sum = cursor + index;  // v1: the sum, recomputed in the loop's back branch delay slot
    for (;;) {
        cursor = (index & 1u) != 0u ? sum : cursor - index;
        const u32 adjusted = static_cast<s32>(cursor) < 0 ? cursor + static_cast<u32>(count) : cursor;
        const u32 slot = static_cast<u32>(static_cast<s32>(adjusted) % count);
        const u32 table = word(rt, self + 0x58u);
        const u32 record = table + slot * 0x28u;
        const s32 following = static_cast<s32>(slot) + 1;
        const u32 next = count == following ? table : table + static_cast<u32>(following) * 0x28u;
        call(rt, ctx, 0x08902C00u, {frame.at(0xCu), self, other, record, next});
        const float value = float_at(rt, frame.at(0x10u));
        if (0.0f <= value) {
            put_float(rt, out + 4u, value);
            put_float(rt, out, float_at(rt, frame.at(0xCu)));
            ctx.gpr[2] = out;
            return;
        }
        ++index;
        count = static_cast<s32>(word(rt, self + 0x54u));
        if (!(static_cast<s32>(index) < count)) break;
        sum = cursor + index;
    }
    put_float(rt, out + 4u, -1.0f);
    put(rt, out, 0u);
    ctx.gpr[2] = out;
}

// --- 0x08A4D0E8 ---------------------------------------------------------------------------------------------------
// (self = a0, text = a1, a2 = the draw selector, a3 = the number of lines, t0 = a flag byte, t1 = a second flag byte,
// f12 = f20 the line step): lays out `a3` lines of text (the prologue stores a3 and t1's byte at frame +0 / +4): each
// round cuts the line at the cursor up to '\n' or the terminator (the length is the characters after the first, so a
// line starting with '\n' or a terminator is empty), allocates 0x1E + length + 1 bytes rounded down to a 16-byte
// multiple on the guest stack, copies the line there through func_08B7C830 and terminates it, stores a zero float at
// self + 0x28 and calls func_08A4CFCC(self, copy, a2, t0's byte, 1). Then self + 0x34 rises to self + 0x28 when it was
// lower, and self + 0x28 becomes (self + 0x50 - self + 0x48) - self + 0x28, halved when the low two bits of the byte
// self + 0x58 are 1 (left alone for 0 and 3). When the second flag byte is set, func_08A4CFCC(self, copy, a2, t0's
// byte, 0) runs again, then func_08A4CF24(self) ends the round; the next line starts after the '\n'. v0 = the line
// count the loop's last test loads (the a3 argument).

// --- 0x08B5A018 ---------------------------------------------------------------------------------------------------
// (self = a0, want = a1): the pool of 0xFF 16-byte entries at self (heads at self + 0x200 / +0x204, the spare index at
// +0x206, the used count at +0x208). With the used count below want the list at self + 0x204 is walked: each round
// func_08B59BC0(self, self + 0x204, entry) publishes and func_08B59D6C(self, entry) collects the entry, the round
// repeats while the count is still short (an exhausted list answers 0xFF). From the list at self + 0x200 the first
// entry whose count (halfword +6) reaches want is taken, keeping the largest count seen (short ones are walked through
// the byte +3 links), the tail of that chain raises the used count and stores it at self + 0x208; an entry whose count
// is exactly want is published with func_08B59BC0(self, self + 0x200, it) and answers that entry. Otherwise the spare
// entry at index (signed) byte self + 0x206 takes the remainder: its byte +3 moves to self + 0x206, +5 = the found
// entry, +4 = the found entry's +4, +6 = want, +8 = the found entry's +8; the previous entry's +5 is re-linked, the
// found entry keeps count - want with its +8 advanced by want * 0x2000, and its +4 becomes the spare index's low byte.
// v0 = the spare index (signed) or 0xFF.

// --- 0x08C55DF0 ---------------------------------------------------------------------------------------------------
// (out = a0, text = a1, flag = a2's low byte): *out cleared, the record at text + word(word(text) - 0xC) inspected.
// When its word +0x14 is zero the object at +0x70 (when set) is asked through func_08C70238 and the record reloaded;
// with `flag` set, or with bit 0x1000 of its word +0xC clear, the flags step follows. Otherwise the record's word +0x78
// is a byte cursor (words +8 / +0xC; exhausted asks the virtual +0x24, advancing asks +0x28) and the record's word
// +0x7C a table whose byte +0x18 array (sign-extended) tests bit 8 of the character and of each following one, the
// cursor advancing; -1 or a character without bit 8 ends the run. The flags step reloads the record: a non-zero word
// +0x14 ends the function with a tail call to func_08C54CFC(record, that word | 4); otherwise *out becomes 1 and v0 = 1.

// --- 0x08B01D1C ---------------------------------------------------------------------------------------------------
// (a0 = a pointer to the container, a1 = where the result goes, a2..a3, t0..t3 and the caller's stack words +0x40,
// +0x44, +0x48, +0x4C complete the element description): the element is looked up, or inserted. With *out null,
// func_08B01804(container, a3, t3) is asked and its answer stored at *out; zero asks func_08B01934(container, a3, t3)
// the same way, and an answer there moves the base entry's halfword +0xEC into the new element's +6 and the element's
// index ((*out - container[0x44]) >> 3) into the base's +0xEC. An existing element whose halfword 0 has bit 0 clear
// goes through func_08B01154(element, container). func_08B011F0(element, container, a2, t0, t1, stack +0x40,
// stack +0x44, t3) then looks it up; zero asks func_08B01B2C(container, a2, t0, t1, stack +0x40, stack +0x44) to build
// one, which also gets the previous entry's halfword +4 into its +0x52 and its own index ((element - container[0x60]) >>
// 2 times 0x3CF3CF3D) into that halfword. The element's byte +0x51 becomes 1 and the three descriptors (t2's, stack
// +0x48's and stack +0x4C's first three words) land at +0x0C / +0x14, +0x18 / +0x20 and +0x00 / +0x08. v0 = the
// element, or 0 when neither call made one.

} // namespace
} // namespace new_batch_main_200
} // namespace gt::game

#define MAIN200(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_200::name, gt::ReturnKind::kind)
MAIN200(0x088E6250u, func_088E6250, Word);
MAIN200(0x08902F00u, func_08902F00, Word);

// ---- from main-session batch 201 (draft 12681f9bb7caf2a6da12ed4855057c60fdbbc7c1) ----
// Main-session batch 201: nine functions written by hand from `tools/disasm` (drafts — the gate runs after this
// session). No name has evidence, so they keep the recompiler's func_XXXXXXXX names. Every step is the original's,
// in the original's order: a delay slot runs before its call / branch (a branch-likely delay slot only when the
// branch is taken), callee-saved registers and floats are set where the asm sets them and put back at the end, and
// v0 / f0 end as the asm leaves them on every exit path (untouched where the original never writes v0).
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main201.txt (and config/synth_shapes.txt when
// this file lands).
// Static audits on this file: frame_audit 0 wrong (the seven GuestFrame sizes match their prologues; 0x088F2D98 has
// no frame), literal_check 0 missing, sp_loads none, arg_reads 1 — 0x08B36170 copies t3 to t2 only to compare them
// with each other before writing either, so the argument is not read (the batch-95 verdict for the same callee).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_201 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using s8 = std::int8_t;
using s16 = std::int16_t;

// A guest call with the argument registers written to ctx exactly as the original writes them before its `jal`
// (a0-a3, t0-t3 in order); a register the call does not name keeps what an earlier call left there. Afterwards v0
// holds the result, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, leaving v0/v1/f0 as the callee left them: the original reads those after the `jal` where a shape needs
// the answer more than a pointer (the float getters of 0x089ACEE8, 0x08B498AC in 0x0895B8C4).
GuestResult call_set_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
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
// The same with float arguments (f12, f13, ...), v0/v1/f0 as the callee left them.
GuestResult call_setf_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                           std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned float_reg = 12u;
    for (const float argument : float_arguments) {
        if (float_reg <= 19u) ctx.fpr[float_reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }

// s0-s7 and fp are callee-saved: the body sets them where the original sets them (a callee may read them) and the
// caller's values come back at the end.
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

// f20-f23 are callee-saved too.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx)
        : ctx_(ctx), f20_(ctx.fpr[20]), f21_(ctx.fpr[21]), f22_(ctx.fpr[22]), f23_(ctx.fpr[23]) {}
    ~SavedFloats() {
        ctx_.fpr[20] = f20_;
        ctx_.fpr[21] = f21_;
        ctx_.fpr[22] = f22_;
        ctx_.fpr[23] = f23_;
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_, f21_, f22_, f23_;
};

// 0x08AF5D60 (a0 = owner, its word at +0x9C is the entry table; a1 = entry index; a2 = a 4-float destination, a3 =
// a 3-float destination; t0 and t1 = two per-entry tables): reads the 0x80-byte entry at table + index*0x80. A
// non-negative s16 at +8 recurses first with copies of the two vectors; then the 0x20-byte slot at table1 + index*0x20
// (a byte at +0x1C picks the way) either copies its two vectors straight out or takes copies through 0x08B4BAA8 /
// 0x08B4AA34 / 0x08B4B858; 0x08C3FBBC and 0x08C3FB94 publish the two vectors at table0 + index*0x20 (+0x10 for the
// second); a non-negative s16 at +6 recurses last with the results. v0 is the last call's result, as the asm leaves it.

// The stream buffer 0x08C57080 walks: +8 is the read cursor, +0xC the end; the virtual at +0x24 answers the current
// character when the cursor reached the end (the peek), the one at +0x28 the next character and advances (the take).
u32 stream_peek(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) return rt.memory().load8(cursor);
    const u32 table = word(rt, buffer);
    return call_indirect(rt, ctx, word(rt, table + 0x24u), {buffer});
}
u32 stream_take(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) {
        put(rt, buffer + 8u, cursor + 1u);
        return rt.memory().load8(cursor);
    }
    const u32 table = word(rt, buffer);
    return call_indirect(rt, ctx, word(rt, table + 0x28u), {buffer});
}

// 0x088C10B0 (a0 = a wheel-like object: +8 is a settings block, +0x24 a state block; a1 = an output block: word +0xC
// and +0x10 cleared, the float answer at +8): 0x08B4A430(self, out, -a1[0], a1[4]) answers a float that 0x0893C60C
// (sp + 4, sp) turns into the stored value. With the state block's byte +0xF equal to 1 the settings' +0x6C4 picks a
// steering angle (0.1745, or 0.1745 - x*0.8727/8.3333 when it is below -8.3333, with the output word at +0xC = -1 or
// the settings pointer); otherwise the magnitude of the answer against 1.0472 and the byte +0xF == 2 select a branch
// that sets +0xC / +0x10 from the same value's sign. A non-zero counter at state +0x6C is decremented and returned;
// else 0x088C0DCC(self, 0, state[0x97] & 1, state[0x97] & 2) with the angle in f13 decides, and v0 = -0x4C.

// 0x088C6CB8 (a0 = a record: word +0 the element count, +4 the array of 0x40-byte elements whose float at +0x14 is
// ordered, 0x088C50C4(elements, index) answering an element; a1 = the start index, a2 / a3 = two output words, f12 =
// the value being located): with fewer than 2 elements it tail-calls 0x088C6B34 with the same arguments (f12 too).
// Otherwise, when the second-to-last element's value is not above the last's, a value below the first element answers
// (last, 0) type 1, one not below element count-2 answers (count-2, 0) type 2, and the spiral (offsets 0, +1, -2,
// +3, ... around a1) answers (predecessor, element) type 3 for the element whose predecessor is above the value and
// which is not; count+1 steps without one answer 0. v0 = the type, or the tail callee's answer.

// 0x088F2D98 (a0 = a particle-like record: the s16 at +8 is the first entry index, the word at +4 the entry table of
// 0x40-byte entries, the u16 at +0xA an entry index written back; f12 = a time step): walks the entry chain the low
// 13 bits of each entry's first word links. Each entry integrates four floats (the settings' +0x54 / +0x60 / +0x6C and
// the 360 wrap of +0x14, the -9.81 term of +0x18 with the sub-object at self + byte[3]*56), picks the table float at
// 0x08C8A364 + (byte[2] & 7) * 4 over the max of its +8 and 1, and when the resulting +0x24 value reaches that entry's
// +0x2C remembers the entry; the remembered index goes into the next entry's low 13 bits, or back to self's +8 when
// none was, and the next entry's index into the low 13 bits of the current entry's first word. v0 is not set on the
// path the original never writes it on (the gate compares none).

// 0x08AC3DDC (a0 = self, a1 = a name): takes the lock at self + 0x18C (0x08B344E0), copies the name into
// self + 0x1B6 and self + 0x236 (0x80 bytes each, the byte at +0x235 cleared), marks self + 0x1B5, and when the name's
// length is 1..0x7E and the character at self + 0x236 + length - 1 is not '/' runs 0x08B7B9AC(self + 0x236,
// "off"). Then 0x08B2DE00 picks the 0x3C-byte block: zero, 0x08B0EC60(sp + 0xC0, self + 0x1B6) fills it, otherwise
// 0x08B0CE58(sp + 0x80) with word 5 at its head. The block moves to sp + 0x40; self + 0x1B4 becomes 1 when its first
// word is zero and its second is 3, else 0. The byte at +0x2B5 is cleared and v0 = self[0x1B4] after the lock's
// release (0x08B3457C).

// 0x08B2FC48 (a0 = self: word +0xC is the source id, +0xA0 the compared key, +0x928 a 16-entry table of 0x98-byte
// records (the last one ends at +0x1218), +0x1C a name field; a1 = an array of 0x98-byte output records, a2 = the
// entry limit, a3 / t0 = two flag bytes): asks 0x08C7AEA0(self + 0xC, sp, sp + 0x84) for a list of keys (word 0xC0 at
// sp before the call), then walks it. Each step clears the record at a1 + index*0x98, copies the six key bytes at
// list + 4 into it and puts -1 at +8; the table entry whose +0x928 / +0x92C words both match the key's first two words
// supplies the word at +0x930, and the key is compared with self + 0xA0 (0x08B36170); with the flags set the record's
// +0x10 takes the name (self + 0x1C or 0x08C7AF00(list + 4)'s text) and its byte +0x90 is marked. v0 = the index
// reached (0, -1 or the count).

} // namespace
} // namespace new_batch_main_201
} // namespace gt::game

#define MAIN201(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_201::name, gt::ReturnKind::kind)

// ---- from main-session batch 202 (draft 63662175d3be76c2677e812138152e2ec1403843) ----
// Main-session batch 202: functions no gate could give useful inputs before, written as structured C from `tools.disasm`.
// Each body keeps the original's input-output contract: every argument register a callee reads is passed, the delay slots
// that run before a call or a branch are honoured, and `v0` ends as the asm leaves it.
//
// 0x08B65A7C  the C++ runtime's verbose terminate handler (its strings: "terminate called recursively",
//             "terminate called after throwing an instance of '", "terminate called without an active exception");
//             the once-flag is the byte at 0x08D72BA8.
// 0x08B7527C  a driver loop: it runs the state pass 0x08B7394C over a 0xF20-byte local state block, calls the caller's
//             callback (a0) with the block as its a0 when the pass answers 0 or 5, and ends 3 when either answers non-zero.
// 0x08911B80  formats two names from a source object's vtable answers and installs two counted holders (+0x34, +0x3C).
// 0x08B01934  the record of one key in the object's 8-byte member container (vector at +0x44, s16 key at +0x50, table
//             at +0x58); 0x08B0225C is the same body over the 6-byte container (vector +0x7C, key +0x88, table +0x90).
// 0x0893ECC4  the piecewise curve keyed by the byte at word(a0 + 0xC) + 0x282 (f12 in, f0 out, v0 = 3).
//
// Not drafted here (unsure, left for a later pass): 0x08A63C5C (state machine dispatching through `jr` to its own
// internal labels), 0x08ADCF48 (64-bit clamp), 0x08B43FC8 (linked-list walk handing a stack structure to three callees),
// 0x08C16480 / 0x08C47728 (sorted-array insert / vector growth). 0x08BB2B00 and 0x08C496A4 already have bodies in
// hot_batch_336.cpp and hot_batch_97.cpp (unregistered), so they are not duplicated here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_202 {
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

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B65A7C — __gnu_cxx::__verbose_terminate_handler.

constexpr u32 kTerminateCalled = 0x08D72BA8u;  // one byte: the recursion guard of the terminate handler


// ---------------------------------------------------------------------------------------------------------------------
// 0x08B7527C — run the state pass until it or the callback answers.


// ---------------------------------------------------------------------------------------------------------------------
// 0x08911B80 — format two names from a source object and install two counted holders.

constexpr u32 kFormatSuffix = 0x08C8A5F8u;    // the fifth/sixth argument of both format calls
constexpr u32 kKindNames = 0x08CDD8E4u;       // word table indexed by the source's type answer (its low two bits are kept)


// ---------------------------------------------------------------------------------------------------------------------
// 0x08B01934 / 0x08B0225C — the record of one key in the object's two member containers.
//
// One member: a vector of fixed-size records at `vector` (begin, end, cap at +0, +4, +8), an s16 key at `index` (-1 =
// empty) whose table object sits 8 bytes further (the base pointer at the table's +0, records of the same size indexed
// by the key), the record size in bytes, the vector's growth function and the table's updater. The body answers the
// record for the key: with key -1 the record (`record`, built on the stack by the caller as the asm does) is appended
// to the vector - through the growth function when the vector is full - and with any other key the record at that index
// of the table is refreshed through the updater and then overwritten with `record`.

struct Member {
    u32 vector;       // begin, end, cap
    u32 index;        // the s16 key; the table object at index + 8
    u32 element_size; // 8 (0x08B01934) or 6 (0x08B0225C)
    u32 grow;         // the vector's growth function (0x08C47C08 / 0x08C47728)
    u32 update;       // the table's updater (0x08C46854 / 0x08C47DFC)
};

// The 0x08B01934 record's fields: a 15-bit value above bit 0, a 16-bit tag, then the sentinel the asm builds from
// `addiu $v0, $zero, -1` (its `ins` masks print no hex 0x7FFF / 0xFFFF in the words themselves).
constexpr u32 kRecordValueMask = 0x7FFFu;
constexpr u32 kHalfWordMask = 0xFFFFu;
constexpr u32 kRecordSentinel = 0xFFFFu;

// The record copy the asm writes: two words for an 8-byte record, a word and a halfword for a 6-byte one (its sixth
// byte is never part of the record).
void copy_record(Runtime &rt, u32 destination, u32 source, u32 element_size) {
    put(rt, destination, word(rt, source));
    if (element_size == 8u) put(rt, destination + 4u, word(rt, source + 4u));
    else rt.memory().store16(destination + 4u, rt.memory().load16(source + 4u));
}

u32 member_record(Runtime &rt, AllegrexContext &ctx, const Member &member, u32 frame, u32 record) {
    const s32 key = static_cast<std::int16_t>(rt.memory().load16(member.index));
    if (key == -1) {
        const u32 end = word(rt, member.vector + 4u);
        if (end == word(rt, member.vector + 8u)) {
            call(rt, ctx, member.grow, {member.vector, end, record});
        } else if (end != 0u) {
            copy_record(rt, end, record, member.element_size);
            put(rt, member.vector + 4u, end + member.element_size);
        } else {
            put(rt, member.vector + 4u, member.element_size);
        }
        return word(rt, member.vector + 4u) - member.element_size;
    }
    const u32 table = word(rt, member.index + 8u);
    u32 indexed = 0u;
    if (key >= 0) indexed = word(rt, table) + member.element_size * static_cast<u32>(key);
    // The structure handed to the updater (sp+0x18) and the two surrounding ones; the words at sp+0x38 / sp+0x48 are
    // the original's stale stack slots, so they are read, not invented.
    put(rt, frame + 8u, word(rt, frame + 0x48u));
    put(rt, frame + 0xCu, table);
    put(rt, frame + 0x10u, indexed);
    put(rt, frame + 0x14u, 0u);
    put(rt, frame + 0x3Cu, table);
    put(rt, frame + 0x40u, indexed);
    put(rt, frame + 0x44u, 0u);
    put(rt, frame + 0x4Cu, table);
    put(rt, frame + 0x50u, indexed);
    put(rt, frame + 0x54u, 0u);
    put(rt, frame + 0x18u, word(rt, frame + 0x38u));
    put(rt, frame + 0x1Cu, table);
    put(rt, frame + 0x20u, indexed);
    put(rt, frame + 0x24u, 0u);
    call(rt, ctx, member.update, {frame + 0x60u, member.index, frame + 0x18u});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, frame + 0x28u + offset, word(rt, frame + 0x60u + offset));
    copy_record(rt, indexed, record, member.element_size);
    return indexed;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x0893ECC4 — the curve of the angle f12 (radians per second): revolutions per minute, then a piecewise ramp.

} // namespace
} // namespace new_batch_main_202
} // namespace gt::game

#define MAIN202(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_202::name, gt::ReturnKind::kind)

// ---- from main-session batch 203 (draft fe270df6de3183823d7a8816016a4d5697874415) ----
// Main-session batch 203: eleven functions the earlier batches left written but unverified (the gate could not run
// them with useful inputs: they take objects from outside, jump through vtables, or walk structures the arena never
// held). Written by hand as structured C from `tools.disasm`; four of them (08BDF848, 08A3C930, 08ACFAF0, 08ACFCF8)
// start from the draft of commit 3a91a22 and follow their own asm again.
// No name has evidence, so they keep the recompiler's func_XXXXXXXX names. Every exit leaves v0 as the asm does: a
// call's result where the asm ends with a call, the word it loads where it loads one, the constant it sets otherwise.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_203 {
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
// The same for a callee with float arguments ($f12...) and a float result ($f0); returns the result.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                 std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// A `lw v1, slot(reg); lw v0, 0(v1); jalr v0` (v0 = `v0_before`, the word the callee starts with when it does not
// write v0) or a two-step `lw v0, 0(obj); lw v1, slot(v0); jalr v1` (v0_before = the vtable, v1 = the target).
u32 call_through(Runtime &rt, AllegrexContext &ctx, u32 v0_before, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = v0_before;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The release of a string cell `data` (data - 0xC is the cell, the shared empty one being 0x08D74FD0): the count at
// data - 4 goes down through 08B60804 and, when it reaches 0, 08B8542C frees the cell with `flag`'s address as the
// tag output. v0 is the last call's result; a skipped cell leaves v0 alone.
void release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag_address) {
    const u32 cell = data - 0xCu;
    if (cell == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {cell, flag_address});
    }
}

// --- 0x08AE6BCC ---
// a0 = a list sentinel (its first word is rewritten), a1..a3 = the values, t0 = a count, t1 = a flag. Announces the
// request (08AE6E94), measures it (08AE69A0) and, with the measure's answer added to a3 when t1 is set, clamps the
// result per kind (a2: the twelve table entries at 0x08C919A8) into the node's +0x16. Equal to a3 answers 0
// (08AE6920 when t0 is not positive), otherwise a node is taken from the pool at 0x08D409C0, filled (+0x10 = a1,
// +0x14 = the kind as a half, +0x16 = the clamped half, +0x18 = a3, +0x1C = 0, the two floats) and linked last into
// a0's ring; v0 = the node, or 0.

// --- 0x08B7450C ---
// a0 = a 0x4E8-byte object (copied into the frame first; its +0x74 word decides an alternative set-up) and the
// output array of 0x133 words at +0..+0x4CC, a1 = a table of 0x133 8-byte entries and the words at +0x99C..+0x9A8.
// The table's kind (+0x9A8) is 1 (the entry at the byte table 0x08D72BB4 pointed at by +0x9A0 must be 4: the value
// becomes the frame copy's word at that index plus +0x99C) or 2 (+0x9A4 is passed on) or neither (08B77B04 announces
// it); the fallback reads a length through 08B727A4 and builds the value with 08B73ED0. Then every entry fills one
// output word: tag 2 copies the frame word it names, tag 1 adds +0 of the entry to the built value, tag 3 decodes
// and builds another. v0 is the last tag's leftover.

// --- 0x08C1CA2C ---
// --- 0x08BDF848 ---

// --- 0x08A3C930 ---
// a0 and a1 are unused, a2 = 1, 2 or 3 (which of a3's three objects take part), a3 = three object pointers: builds a
// temporary at sp+0xC (08A3A9D0, 08A3A318, 08A3A320) and takes the code from 08A3A318 (kind 1) or from the slot 0x30
// code of a3 + 4 masked to a byte (kinds 2 and 3, kind 3 also reading the slot 0x54 float of a3 + 8), then calls
// 08A3A520 with the temporary's object, the word at sp+8 and that code. Two reference-counted temporaries (sp+4,
// sp+8) are released and the temporary destroyed. v0 is never written by the body.

// --- 0x08ACFAF0, 0x08ACFCF8 ---

} // namespace
} // namespace new_batch_main_203
} // namespace gt::game

#define MAIN203(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_203::name, gt::ReturnKind::kind)

// ---- from main-session batch 204 (draft be0b6b6add57fdc351f5367ee5d196ede331a4d7) ----
// New batch 204 (main session): emitted functions no src/ file defines or registers, written by hand
// from `tools/disasm` as structured C. Draft batch: no gate was run here (a separate pass verifies),
// so no name has evidence and every function keeps func_XXXXXXXX.
//
// 0x08B754C4, 0x08B75710 and 0x08B75B04 are left out on purpose: they build a 0xA50-byte record
// through 0x08B7470C (which stores sp into the record at +0x74 and ra into +0x4D0), snapshot it,
// compare it with 0x08B73D9C and then reload ra from the snapshot's +0x4D0 — the save/restore shape
// the decomp workflow excludes. 0x08C2E514 (a gcd-cycle rotate whose branch targets enter the middle of
// three loops) and 0x08C76B7C (eight labels that jump into the middle of one another, reading s5 before
// it is set on the first pass) are left for a pass that can afford to be wrong.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_204 {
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
// The same with float arguments ($f12, $f13, ...).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// ---------------------------------------------------------------------------------------------------
// 0x089F3D20 (a0 = object): stores the two vtables (at +0 and +0x38), destroys the eight temporaries at
// +0x24C..+0x268 through 0x08A5B9EC, then releases the eight holders at +0x22C..+0x248: a holder whose
// "empty" sentinel is 0x08D74FD0 is skipped, one that 0x08B60804 takes (result > 0) is skipped, and the
// rest go to 0x08B8542C with a scratch byte of the frame (sp+7 down to sp+0). v0 = 0x089E2430's result.

// ---------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------
// 0x08B42E74 (a0 = object, a1-a3 = three halves, t0/t1 = two words, t2 = a pointer or 0, t3 = a byte,
// the first stack argument = a float's bits): the diagnostic printer. The object's vtable slot 0x98
// answers a count (below 2 gives 0); 0x08B3EBD0(object + 0x154, a2) finds a description whose +0 is the
// bytes to copy out of t2 into a 0x18-byte header; then 0x08B42A90 or 0x08B411D4 (picked by the
// stack argument's sign) prints the header and the copied text.
// v0 = 1 when the chosen printer answered non-zero, 0 otherwise.

// ---------------------------------------------------------------------------------------------------

// 0x08ACF5DC (a0 = object): the object's destructor. The vtable 0x08CD6B38 goes in at +0, the parts at
// +0x5F8 and +0x528 are torn down through 0x08B1BFAC and the one at +0x44C through 0x08AFB0F8; then the
// two 0xD4-byte blocks of [+0x2A4, +0x44C) and the two of [+0xFC, +0x2A4) go through their own vtable
// slot 0, each run from the last one backwards. 0x08B28DC4(object + 0xB8) follows, then the two 0x18-byte
// chunk records at +0x88 and +0xA0 are emptied: the cursor at +4 walks back 8 bytes at a time (down a
// chunk through the record's +0x80/+0x78 pair when it meets the record's own cursor) releasing each
// shared block, and the block at -8 is freed with its +0x80 and +0x84 chains through 0x08B35254.
// 0x08ABCF2C(object) runs last and the function ends in the tail call to 0x08B64654.

// ---------------------------------------------------------------------------------------------------
// 0x08AD45F4 (a0 = object, a1 and a2 = the two words the tail virtual gets after a0): resets the object
// and starts a turn-in animation. The VFPU's matrix 4 (C400, registers 16-19) is the compiler's scratch:
// it is saved at sp+0x40, zeroed for the twelve words the object gets at +0, +0x10 and +0x20 and put back
// at the end. +0x30 is cleared, +0x34/+0x38 take the two floats the table record at
// +0x9C + 0x10 * byte(+0x85) gives (an angle in turns through the small-angle series, then one minus it
// times the record's +0xC), 0x08AD7334 fills the three floats at sp and 0x08AD791C computes the rotation
// from the record's +4 and +0xC. The two rotation columns then go out as VFPU columns: C000 (registers
// 0-3 = the three stack floats and 0) at +0x70 and C010 (registers 1-4, negated) at +0x60, +0x40 and
// +0x50 zeroed, +0x80 takes the vtable entry the call goes through.
// v0 = the virtual's result.

} // namespace
} // namespace new_batch_main_204
} // namespace gt::game

#define NEW204(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_204::name, gt::ReturnKind::kind)

