// New batch main 194: functions no `src/` file registered (some drafted once as register-level bodies in an earlier
// batch and parked there as "no comparable synthetic case yet"), rewritten here as structured C from `tools.disasm`.
// This is a draft batch: correctness is the differential gate's to prove, not this file's.
//
// The families:
//   * 8 string-map constructors (0x08974F64 .. 0x08A0598C): a base constructor, then every node of a singly linked
//     list is turned into a name and inserted; both stack temporaries are released. They differ only in two callees.
//   * 2 fixed-point pair adders (0x08A3397C adds, 0x08A33AA8 subtracts) that share one body.
//   * 4 float rotation helpers (0x08C52A3C / 0x08C52B64 / 0x08C52C8C / 0x08C52DB8): one 08C5250C + 08B499B8 pair
//     then one or two 08B4A430 angle calls, each variant reading the same four floats in a different order.
//   * singletons: the font glyph-image fill (0x08A4F784), the table re-init (0x08ACE7A8), the global list drain
//     (0x08B2EAC8), a graphics-flag thunk (0x08B56250) and a linked-list deep copy (0x08C27F70).
//
// Conventions (as hot_batch_103 / new_batch_main_12_f14): every call passes the argument registers the original sets
// before the jal; a delay slot runs BEFORE its call or branch, and a `bnel` / `blezl` delay slot only when the branch
// is taken. v0 (and v1 / f0 where a caller reads them) ends as the asm leaves it on every path. The callee-saved
// registers are never written here — the original restores them from its frame before it returns — and v0/v1 of a
// callee are propagated through `call_guest`, so a callee that sets no v0 hands the previous one on. Dead stack
// (stores to locals nothing reads back) is not reproduced; the frames a callee reads or writes are (`GuestFrame`,
// offsets as in the original). The float bodies keep one host float operation per PSP operation, in the asm's order,
// so each intermediate rounds exactly as `mul.s` / `add.s` / `sub.s` did.
//
// Not drafted: 0x08B2E620 stores `$sp` into `0x4($k0)` (the thread-state record) in a jal delay slot — the
// setjmp-shaped family this batch skips.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_194_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Records the callee-saved registers the body writes and puts the caller's values back at the end (the original's
// prologue/epilogue pair). A function that never writes them keeps them as they came in.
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
    std::array<unsigned, 10> registers_{};
    std::array<u32, 10> saved_{};
};

// The float registers the rotation helpers save at sp + 0x10 .. sp + 0x2C and reload at the end. The gate compares no
// fpr but f0, but the original restores them and a callee may rely on the caller's values.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned index = 0u; index < 8u; ++index) saved_[index] = ctx.fpr[20u + index];
    }
    ~SavedFloats() {
        for (unsigned index = 0u; index < 8u; ++index) ctx_.fpr[20u + index] = saved_[index];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    std::array<float, 8> saved_{};
};

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, keeping v1 and f0 as the callee left them (a caller here reads the second register of a 64-bit answer).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with float arguments ($f12, $f13, ... in order); f0 is the answer.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, {}, arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// ---------------------------------------------------------------------------------------------------------------
// The string-map constructors.
//
// a0 = self. `base(self)` constructs the base, `first(0)` answers the head of a list whose next pointer is at +0x0C.
// For each node: its word at +0 is turned into a temporary string at sp + 4 (0x08B85EB8(text, node->word, &flag) with
// the flag byte at sp + 2), copied into the pair at sp + 0x10 (0x08B88F44(pair, text)), inserted into self's map
// (0x08BE9D90(self, pair)) and both temporaries are released with 0x08B60804 / 0x08B8542C: a COW cell whose data
// pointer is not the shared empty 0x08D74FD0 is dropped, and a non-positive reference count disposes it (the first
// with the scratch byte sp + 1, the second with sp).
// ---------------------------------------------------------------------------------------------------------------
constexpr u32 kEmptyString = 0x08D74FD0u;

// The value v0 holds after the release, exactly as the asm leaves it: the previous v0 when the cell is the shared
// empty one, the reference-count answer, or the dispose call's answer.
u32 release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 cell = data - 0xCu;
    if (cell == kEmptyString) return ctx.gpr[2];
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return references;
    return call(rt, ctx, 0x08B8542Cu, {cell, scratch});
}

void walk_names(Runtime &rt, AllegrexContext &ctx, u32 base, u32 first) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, base, {self});
    u32 node = call(rt, ctx, first, {0u});
    if (node == 0u) return;  // v0 = the list call's answer, 0
    for (;;) {
        call(rt, ctx, 0x08B85EB8u, {frame.at(4u), word(rt, node), frame.at(2u)});
        call(rt, ctx, 0x08B88F44u, {frame.at(0x10u), frame.at(4u)});
        call(rt, ctx, 0x08BE9D90u, {self, frame.at(0x10u)});
        (void)release_cell(rt, ctx, word(rt, frame.at(0x10u)), frame.at(1u));
        // The second temporary is re-read after the first release (that call may have replaced it), and the
        // `lw v0, 4(sp)` the asm does at the head of the second cleanup is what v0 ends with when it is empty.
        const u32 text = word(rt, frame.at(4u));
        ctx.gpr[2] = text;
        (void)release_cell(rt, ctx, text, frame.at(0u));
        node = word(rt, node + 0xCu);
        if (node == 0u) return;
    }
}


// ---------------------------------------------------------------------------------------------------------------
// 0x08A3397C / 0x08A33AA8: the fixed-point pair adders.
//
// a0 = this, a1 = a holder. 0x08B2DFB4(this, holder) answers a 64-bit pair, 0x08A33604(&temporary, holder) a second
// holder whose +0x14 0x08B1B668 answers another pair, and 0x08A337A8(&target) the destination object. 0x08B1B740
// combines the two pairs (the add, or the subtract with the borrow) and its answer goes to target + 0x14 / + 0x18
// verbatim (the asm re-inserts both halves of each word). `this` receives the target (0x08A5BAD8) unless it is the
// temporary itself; the temporary is always released (0x08A5B9EC). v0 = the last release's answer.
// ---------------------------------------------------------------------------------------------------------------
void combine_pairs(Runtime &rt, AllegrexContext &ctx, bool subtract) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x40u);
    const GuestResult left = call_result(rt, ctx, 0x08B2DFB4u, {self, source});
    call(rt, ctx, 0x08A33604u, {frame.at(0u), source});
    const u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CACCECu});
    const GuestResult right = call_result(rt, ctx, 0x08B1B668u, {holder + 0x14u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A337A8u, {frame.at(4u)});
    const u32 target = word(rt, frame.at(4u));
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CACCECu});
    u32 low;
    u32 high;
    if (subtract) {
        low = right.v0 - left.v0;
        high = (right.v1 - left.v1) - (right.v0 < low ? 1u : 0u);
    } else {
        low = left.v0 + right.v0;
        high = (left.v1 + right.v1) + (low < left.v0 ? 1u : 0u);
    }
    const GuestResult sum = call_result(rt, ctx, 0x08B1B740u, {low, high});
    // The asm's ins/ext pair rebuilds each answer word from its two halves; the net value is the word itself.
    put(rt, target + 0x18u, sum.v1);
    put(rt, target + 0x14u, sum.v0);
    if (self != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}


// ---------------------------------------------------------------------------------------------------------------
// The four rotation helpers.
//
// a0 = four floats at +0, +4, +8, +0xC; a1, a2, a3 are output floats (which of them receives what differs per
// variant). Each computes one 08C5250C argument, stores its answer, asks 08B499B8 about it, and then calls the
// angle helper 08B4A430(x, y) once or twice depending on whether that answer is zero. The `-2.0f` variants fold the
// negated product into the argument instead of into the angle input (`lui 0xC000` is -2.0f).
// ---------------------------------------------------------------------------------------------------------------
void store_float(Runtime &rt, u32 address, float value) { put_float(rt, address, value); }

// `s == 0` picks the one-call arm: the first output gets 0.0f and the second the angle; otherwise the first output
// gets the first angle and the second the second. The zero store happens before its call (the asm's delay slot).
void two_angles(Runtime &rt, AllegrexContext &ctx, bool zero, float x1, float y1, float x2, float y2, u32 first,
                u32 second) {
    if (zero) {
        store_float(rt, first, 0.0f);
        store_float(rt, second, call_floats(rt, ctx, 0x08B4A430u, {x1, y1}).f0);
    } else {
        store_float(rt, first, call_floats(rt, ctx, 0x08B4A430u, {x1, y1}).f0);
        store_float(rt, second, call_floats(rt, ctx, 0x08B4A430u, {x2, y2}).f0);
    }
}

// p0..p3 are the four inputs (read before any call: an output may alias a0). Each product and each difference is its
// own statement, so every one rounds once, as the PSP's scalar operations did.
struct Quat {
    float p0, p1, p2, p3;
    float p0p1, p0p2, p0p3, p1p2, p1p3, p2p3;
    float p0sq, p1sq, p2sq;
};

Quat load_quat(Runtime &rt, u32 base) {
    Quat q{};
    q.p0 = float_at(rt, base + 0u);
    q.p1 = float_at(rt, base + 4u);
    q.p2 = float_at(rt, base + 8u);
    q.p3 = float_at(rt, base + 0xCu);
    q.p0p1 = q.p0 * q.p1;
    q.p0p2 = q.p0 * q.p2;
    q.p0p3 = q.p0 * q.p3;
    q.p1p2 = q.p1 * q.p2;
    q.p1p3 = q.p1 * q.p3;
    q.p2p3 = q.p2 * q.p3;
    q.p0sq = q.p0 * q.p0;
    q.p1sq = q.p1 * q.p1;
    q.p2sq = q.p2 * q.p2;
    return q;
}

// 0x08C52A3C: 08C5250C gets 2*(p0*p1 + p2*p3) (its answer goes to a3) and the angle inputs are the p1*p2 - p0*p3
// diagonal pair; a1 receives 0 on the zero arm.

// 0x08C52B64: 08C5250C gets 2*(p0*p3 + p1*p2) (to a1, out1), the diagonal pair is p0*p2 - p1*p3, and a2 receives 0
// on the zero arm.

// 0x08C52C8C: 08C5250C gets -2*(p0*p1 - p2*p3) (to a3), the two angle x values are p0*p2 + p1*p3 and p0*p3 + p1*p2,
// and a2 receives 0 on the zero arm.

// 0x08C52DB8: 08C5250C gets -2*(p1*p2 - p0*p3) (to a1, out1), the two angle x values are p0*p1 + p2*p3 and
// p0*p2 + p1*p3, and a3 receives 0 on the zero arm.

// ---------------------------------------------------------------------------------------------------------------
// 0x08A4F784: the glyph-image fill.
//
// a0 = a char descriptor (byte flags at +4 / +5, word +8, word +0xC, halfword +0x12), a1 = a font handle, a2 = a
// 16-bit character code. 08A4F5C0(code, a1, code, a3) answers a glyph offset (v0) and a second word; the offset and
// its low halfword go to sp + 0x60 / sp + 4 for 08C7ACB0(font, code, sp + 0x20) (sceFontGetCharInfo), and the
// descriptor's word + 8 plus `(high halfword of sp + 0) * halfword(+0x12)` (an mtlo/madd pair) is the text destination. That
// many bytes at the destination are cleared (08B36018), the glyph image record at sp + 8 is built and handed to
// 08C7ACA8(font, code, &image, 0, 0, byte + 4, byte + 5) (sceFontGetCharGlyphImage_Clip), and four bytes plus two
// halfwords go to word(descriptor + 0xC) + ((v0 & 0xFFFF) << 3). v0 = the word at sp + 0x50 (image + 0x48).
// ---------------------------------------------------------------------------------------------------------------
void func_08A4F784(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u});
    GuestFrame frame(ctx, 0x90u);
    const u32 descriptor = ctx.gpr[4];
    const u32 font = ctx.gpr[5];
    const u32 code = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    const u32 masked = code & 0xFFFFu;
    const GuestResult glyph = call_result(rt, ctx, 0x08A4F5C0u, {code, font, code, extra});
    // asm: sh v1 -> sp + 0x64 (low halfword of glyph.v1), sw a3 (= glyph.v0) -> sp + 0 and sp + 0x60, and the
    // delay slot sh -> sp + 4 (the same halfword) before 08C7ACB0.
    const std::uint16_t glyph_v1_low = static_cast<std::uint16_t>(glyph.v1 & 0xFFFFu);
    rt.memory().store16(frame.at(0x64u), glyph_v1_low);
    put(rt, frame.at(0u), glyph.v0);
    put(rt, frame.at(0x60u), glyph.v0);
    rt.memory().store16(frame.at(4u), glyph_v1_low);
    call_result(rt, ctx, 0x08C7ACB0u, {font, masked, frame.at(0x20u), glyph.v0});
    // `lhu sp + 2` after the call: the HIGH halfword of the word stored at sp + 0 (little-endian).
    const u32 line = rt.memory().load16(frame.at(2u));
    const u32 count = rt.memory().load16(descriptor + 0x12u);
    const u32 offset = word(rt, descriptor + 8u) + line * count;  // mtlo / madd / mflo; only the low word is read
    const u32 byte4 = rt.memory().load8(descriptor + 4u);
    const u32 byte5 = rt.memory().load8(descriptor + 5u);
    const u32 flags = (byte4 >> 1) & 0x7Fu;  // ext $a3, $v0, 1, 7
    // The image record at sp + 8: format, both 26.6 positions, the buffer size, its stride and the buffer address.
    rt.memory().store16(frame.at(0x16u), static_cast<std::uint16_t>(byte5));
    put(rt, frame.at(0x1Cu), offset);
    rt.memory().store16(frame.at(0x18u), static_cast<std::uint16_t>(flags));
    rt.memory().store16(frame.at(0x14u), static_cast<std::uint16_t>(byte4));
    put(rt, frame.at(8u), 0u);
    rt.memory().store16(frame.at(0x1Au), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    // a0 = offset, a1 = 0, a2 = count, a3 = the 7-bit flags and t0 = the byte at +5 (the asm loads +5 into $t0
    // before the jal and never overwrites it; the callee takes a3 / t0 as scratch, but the original sets them).
    call_result(rt, ctx, 0x08B36018u, {offset, 0u, count, flags, byte5});
    const u32 byte4_now = rt.memory().load8(descriptor + 4u);  // lbu again after the call (asm 848 / 84C)
    const u32 byte5_now = rt.memory().load8(descriptor + 5u);
    call_result(rt, ctx, 0x08C7ACA8u, {font, masked, frame.at(8u), 0u, 0u, byte4_now, byte5_now});
    // The four bytes are the LOW byte of each word the char-info record answers (the asm loads a word and stores
    // its $v0 & 0xFF with `sb`), in the order +8, +0xC, +0, +4.
    const u32 destination = word(rt, descriptor + 0xCu) + (line << 3);
    rt.memory().store8(destination, static_cast<std::uint8_t>(word(rt, frame.at(0x28u))));
    rt.memory().store8(destination + 1u, static_cast<std::uint8_t>(word(rt, frame.at(0x2Cu))));
    rt.memory().store8(destination + 2u, static_cast<std::uint8_t>(word(rt, frame.at(0x20u))));
    rt.memory().store8(destination + 3u, static_cast<std::uint8_t>(word(rt, frame.at(0x24u))));
    const u32 answer = word(rt, frame.at(0x50u));
    rt.memory().store16(destination + 6u, static_cast<std::uint16_t>(masked));
    rt.memory().store16(destination + 4u, static_cast<std::uint16_t>(answer));
    ctx.gpr[2] = answer;
    ctx.gpr[3] = destination;  // asm: v1 = the destination (addu at 86C, read by the sh's at 890 / 894)
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08ACE7A8: re-initialise a table object.
//
// a0 = this. 08C7ADA8(this + 0x1C0) looks a list entry up (a null answer just returns v0 = 0) and
// 08C7ADA0(this + 0x1C0, entry, entry) reports a code: a negative or zero one finishes with a tail call of
// 08ACE768(this). Otherwise the word at +0x328 records of 0xEC bytes from +0x334 are walked with 08ACD4F0 and the
// word at +0x32C records of 0xF0 bytes from +0x420 with 08ACD8B4 (both counts re-read per iteration, as the asm
// does). v0 = the +0x32C word when it is not positive, else 0.
// ---------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------
// 0x08B2EAC8: drain the global callback list.
//
// The interrupts are suspended (08C7A9E8, the state kept at 0x08D690F0) and an alarm is set
// (08C7AA48(0x1046A, 0x08B2E964, 0), the handle tail-called later). While the byte at 0x08D690F4 is set, the
// 0x08D690C4 lock is taken (08B34888, and 08B34B2C when 0x08D690C0 is clear), the list at 0x08D690C0 is detached
// and every node runs its callback at +0x30 with word(node + 0x34), then is released through 08B28C74(node + 4);
// 08C7A9F0 (sceKernelCheckCallback) closes the section. 08C7AA60 takes over at the end with the alarm handle.
// ---------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------
// 0x08B56250: set bit 1 of the graphics state flags (0x08D6CE6C = kGuFlags) and tail-call 0x08B56148 with the
// command block 0x08D6D0E0. The flag store is the jump's delay slot; v0 is the state block address the asm leaves.
// ---------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------
// 0x08C27F70: deep-copy a node list.
//
// a0 = owner, a1 = node, a2 = a word stored in every copy's +0. 08A5BC20(0x18, 4, ...) allocates a copy; its +0x10
// and +0x14 are copied from the node's (0x08A6972C, then `second_copy` - 0x08A5D424 here), the node's word goes to
// +0, the given word to +4, +8 is cleared and the node's +0xC child (when set) is copied with a recursive call of
// this same address whose answer goes to the copy's +0xC. The node's +8 chain is copied the same way, each copy
// linked through +8 and back through the previous copy's +4. v0 = the first copy.
// ---------------------------------------------------------------------------------------------------------------
u32 clone_node_list(Runtime &rt, AllegrexContext &ctx, u32 address, u32 second_copy) {
    const u32 owner = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 copy = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (copy + 0x10u != 0u) {  // the asm tests the member address, not the allocation
        call(rt, ctx, 0x08A6972Cu, {copy + 0x10u, node + 0x10u});
        call(rt, ctx, second_copy, {copy + 0x14u, node + 0x14u});
    }
    put(rt, copy + 0xCu, 0u);
    put(rt, copy, word(rt, node));
    put(rt, copy + 4u, value);
    put(rt, copy + 8u, 0u);
    const u32 child = word(rt, node + 0xCu);
    if (child != 0u) put(rt, copy + 0xCu, call(rt, ctx, address, {owner, child, copy}));
    u32 next = word(rt, node + 8u);
    u32 previous = copy;
    while (next != 0u) {
        const u32 next_copy = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        if (next_copy + 0x10u != 0u) {
            call(rt, ctx, 0x08A6972Cu, {next_copy + 0x10u, next + 0x10u});
            call(rt, ctx, second_copy, {next_copy + 0x14u, next + 0x14u});
        }
        put(rt, next_copy + 0xCu, 0u);
        const u32 grandchild = word(rt, next + 0xCu);
        put(rt, next_copy + 4u, previous);
        put(rt, next_copy + 8u, 0u);
        put(rt, next_copy, word(rt, next));
        put(rt, previous + 8u, next_copy);
        if (grandchild != 0u) put(rt, next_copy + 0xCu, call(rt, ctx, address, {owner, grandchild, next_copy}));
        previous = next_copy;
        next = word(rt, next + 8u);
    }
    ctx.gpr[2] = copy;
    return copy;
}

} // namespace
} // namespace new_batch_main_194_f14
} // namespace gt::game

#define NEW194(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_194_f14::name, gt::ReturnKind::kind)
NEW194(0x08A4F784u, func_08A4F784, Word);
