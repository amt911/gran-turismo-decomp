// Main-session batch 199 (draft, UNVERIFIED): 440-460 byte functions written by hand from `tools.disasm` as structured C.
// Delay slots are read as "before the branch / call" (a value stored there is the one from before the call), `v0` ends as
// the asm leaves it, and every callee-saved register the original keeps a value in is set where the asm sets it. No names:
// none has evidence beyond what its comment says.
//
// Skipped on purpose:
//   0x08B57F2C - a VFPU 4x4 matrix inverse (lv.q / wm32-style prefix tricks, vtfm4, vrcp, vmscl on quaternion pairs). Its
//                intermediate VFPU layouts are what the vfpu helpers cannot model yet (same reason as func_08B54104 in
//                new_batch_16_p16.cpp); a portable rewrite would be a guess.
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
namespace new_batch_main_199_p16 {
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
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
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

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The `ll/sc` decrement: leaves a0 = the old value, v1 = the address and v0 = 1 (the successful `sc`); true when the old
// value was 1 (the count reached zero).
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}
// Releases a libstdc++ copy-on-write string rep at `text` (its rep is 0xC before the data, the count at -4): nothing for
// the empty rep 0x08D75298, else func_08B60804(&count, -1) and, when the old count was not positive, func_08B93554(rep,
// frame). v0 = the empty rep / the count step / the free call's result.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 text, u32 frame_base) {
    const u32 rep = text - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    if (rep == 0x08D75298u) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B93554u, {rep, frame_base});
}

// --- the graphics library's state block set up (no arguments) ----------------------------------------------------------
// 0x08B5A344: a flag at 0x08D6E0F0 and the block at 0x08D6CE00 cleared with 0x08B36018, the fields 0x400/density/table of
// the display list filled, a loop writing 0xC0..0xCB as bytes 0xC0..0xCB of 0x08D6D048 (an index table at +0x3C of each
// 4-byte word), four more commands (0x08C7AC00, 0x08C7AC40, 0x08C7AC30, 0x08C7AC50, 0x08C7AAB0, 0x08B84B5C, 0x08C7AC38),
// and two buffers handed to 0x08B56B70 and 0x08B59C90 with the second one's word +0x2C rounded up to a multiple of 0x2000.
void func_08B5A344(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D6CE00u;
    constexpr u32 kTable = 0x08D6D048u;
    GuestFrame frame(ctx, 0x20u);
    // The prologue's `sw $s1, 0x14($sp)`, `sw $s0, 0x10($sp)`, `sw $ra, 0x18($sp)`: the caller's values go to the frame.
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x18u), ctx.gpr[31]);
    ctx.gpr[17] = 0x08D70000u;  // s1 = the relocated lui, s0 = state block: the callees see them
    ctx.gpr[16] = kState;
    rt.memory().store8(0x08D6E0F0u, 1u);  // the `sb` in the first jal's delay slot
    call_set(rt, ctx, 0x08C7A9B0u, {0u, 0x4000u});
    call_set(rt, ctx, 0x08B36018u, {ctx.gpr[16], 0u, 0x12F0u});
    const float density = float_at(rt, 0x08CB620Cu);
    put(rt, ctx.gpr[16] + 0x70u, 0x20u);
    put(rt, ctx.gpr[16] + 0xC0u, 4u);
    put_float(rt, ctx.gpr[16] + 0x13Cu, density);
    put(rt, ctx.gpr[16] + 0x78u, 2u);
    put(rt, ctx.gpr[16] + 0xF8u, 1u);
    put(rt, ctx.gpr[16] + 0xFCu, 0u);
    put(rt, ctx.gpr[16] + 0x64u, 0u);
    put_float(rt, ctx.gpr[16] + 0xC4u, density);
    put(rt, ctx.gpr[16] + 0x138u, 0u);
    put(rt, ctx.gpr[16] + 0x74u, 0u);
    for (u32 index = 0xC0u; index != 0xCCu; ++index) put(rt, kTable + (index - 0xC0u) * 4u, index << 24);
    ctx.gpr[16] = ctx.gpr[17] - 0x3200u;  // `addiu $s0, $s1, 0x900` (relocated) after the loop
    rt.memory().store8(ctx.gpr[16] + 0x25Du, static_cast<std::uint8_t>(-1));  // `addiu $v1, $zero, -1`
    rt.memory().store8(ctx.gpr[16] + 0x255u, 1u);
    put(rt, ctx.gpr[16] + 0x278u, 0u);
    put(rt, ctx.gpr[16] + 0x27Cu, 0u);
    put(rt, ctx.gpr[16] + 0x12E0u, 0u);
    put(rt, ctx.gpr[16] + 0x12E4u, 0u);
    call_set(rt, ctx, 0x08C7AC00u, {0u, 0x1E0u, 0x110u});
    call_set(rt, ctx, 0x08C7AC40u, {0x08C95980u, 0u, 0xFFFFFFFFu, 0u});
    call_set(rt, ctx, 0x08C7AC30u);
    put(rt, ctx.gpr[16] + 0x2Cu, ctx.gpr[2]);
    call_set(rt, ctx, 0x08C7AC50u);
    put(rt, ctx.gpr[16] + 0x28u, ctx.gpr[2]);
    put(rt, ctx.gpr[16] + 0x4Cu, 1u);  // the next jal's delay slot
    call_set(rt, ctx, 0x08C7AAB0u, {ctx.gpr[16], 0x08CB5774u, 0x300u, 0u, 0u});
    put(rt, ctx.gpr[16] + 0x20u, 0u);
    put(rt, ctx.gpr[16] + 0x24u, 0u);  // the next jal's delay slot
    call_set(rt, ctx, 0x08B84B5Cu, {0u, 0x08B5A330u, ctx.gpr[16]});
    put(rt, frame.at(0u), 0x08B5A2F8u);
    put(rt, frame.at(4u), ctx.gpr[16]);
    put(rt, frame.at(8u), 0x08B5A314u);
    put(rt, frame.at(0xCu), ctx.gpr[16]);
    call_set(rt, ctx, 0x08C7AC38u, {frame.at(0u)});
    put(rt, ctx.gpr[16] + 0x30u, ctx.gpr[2]);
    call_set(rt, ctx, 0x08B56B70u, {0x08D6D0E0u});
    s32 span = signed_of(word(rt, ctx.gpr[16] + 0x2Cu));
    if (span < 0) span += 0x1FFFu;  // `slti` + `movn`
    call_set(rt, ctx, 0x08B59C90u, {0x08D6DE70u, word(rt, ctx.gpr[16] + 0x28u), static_cast<u32>(span >> 13) - 1u});
    // The epilogue reloads from the frame.
    ctx.gpr[31] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}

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
// func_08879190(self = a0): decodes the bit string func_08AB856C builds from the two words at 0x08C8981C (with self and 2
// through func_08875658) onto self's target: func_0886B2F4(self[0]) -> func_0886A950(name 0x08CA008C) must both answer,
// then func_0886A9A0(self[0]'s object, 2) gives the target; the byte count at frame +0x14 must be 2 or more, then for
// every character up to frame +8 (the string is the word at frame +4 indexed by the running index >> 2) a hex digit,
// A-F or a-f is decoded (digit, a letter minus 0x37, lowercase minus 0x57) and its bit (index & 3) is passed to
// func_088852D0(target, string + index, bit); a zero character ends it, a negative word frame +4 calls
// func_088852C4(target, frame +8 != 0) instead. The temporary string at frame +0xC is released at the end.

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
} // namespace new_batch_main_199_p16
} // namespace gt::game

#define MAIN199(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_199_p16::name, gt::ReturnKind::kind)
MAIN199(0x08B5A344u, func_08B5A344, Word);
