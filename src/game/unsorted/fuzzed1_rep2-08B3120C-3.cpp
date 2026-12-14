// New batch main 193 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools/disasm` as structured C. DRAFT: not verified by the differential gate yet, so nothing below is
// registered as done.
//
// The helpers cover the shapes the batch repeats: a guest call that leaves v0 / v1 / f0 / a1 as the original's `jal`
// leaves them, the compiler's indirect call, and the two families (twelve holder constructors that differ only in the
// vtable word they store, three convert-and-assign members). No names: none has evidence.
//
// Two quirks kept on purpose:
// - 0x08C15E8C passes the *advanced* copy pointer to its trailing call: the original advances a0 by 0x2C per record in
//   the loop's delay slot and only the `count <= 0` path leaves a0 = this.
// - 0x08C15E8C's record count is the compiler's fixed-point divide by 11 (`mult` by 0xBA2E8BA3, `mflo`), exact only
//   when the byte distance is a multiple of 11 words; a plain divide would differ on the garbage synthetic inputs.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_193_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The callee-saved registers the body writes are set where the original sets them (a callee may read them) and the
// caller's values come back when the body ends, as the original's prologue / epilogue pair does.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers)
        : ctx_(ctx), count_(registers.size()) {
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

// A guest call with the argument registers written as the original writes them before its `jal` (a0-a3, t0-t3 in
// order); afterwards v0, v1, f0 and a1 hold what the callee left, as after a `jal` (a callee that never writes v0 hands
// the previous one on, and a1 is whatever the callee leaves in it).
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call(rt, ctx, target, arguments).v0;
}
// The compiler's `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 starts as the callee's own address, v1 as the vtable.
GuestResult call_member(Runtime &rt, AllegrexContext &ctx, u32 table, u32 slot, std::initializer_list<u32> arguments) {
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call(rt, ctx, function, arguments);
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// --- the convert-and-assign family (three members) ----------------------------------------------------------------
// a0 = the output object, a2 > 0 selects "set": the value is converted (ctor, convert) and handed to `set` together with
// the answer of a3's object virtual +0x3C (its truth when the member takes a flag); a2 <= 0 selects "get": the converted
// value becomes text at sp+0, the caller's object is assigned from it and the temporary released. v0 ends as the last
// call leaves it (the "set" path tail-calls, the "get" path returns the release's result).
void convert_and_assign(Runtime &rt, AllegrexContext &ctx, u32 ctor, u32 convert, u32 message, u32 second_message,
                        u32 set, u32 get, bool flag) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 other = ctx.gpr[7];
    u32 passed = 0u;
    u32 answer = 0u;
    {
        SavedRegisters saved(ctx, {16u, 17u, 18u, 19u});
        GuestFrame frame(ctx, 0x30u);
        ctx.gpr[17] = output;  // s1 = a0
        ctx.gpr[18] = other;   // s2 = a3
        if (mode > 0) {
            const u32 temporary = frame.at(8u);  // s3 = sp + 8
            ctx.gpr[19] = temporary;
            call(rt, ctx, ctor, {temporary, ctx.gpr[5]});  // a1 is still the caller's
            const u32 object = word(rt, temporary);
            ctx.gpr[16] = object;  // s0
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
            const u32 converted = call_value(rt, ctx, convert, {object});
            ctx.gpr[17] = converted;  // the jal's delay slot: s1 = v0 (before the release call)
            call(rt, ctx, 0x08A5B9ECu, {temporary});
            const u32 target = word(rt, other);  // lw s0, 0(s2)
            ctx.gpr[16] = target;
            if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {second_message});
            const GuestResult result = call_member(rt, ctx, word(rt, target), 0x3Cu, {target});
            passed = converted;
            answer = flag ? (result.v0 != 0u ? 1u : 0u) : result.v0;
        } else {
            const u32 temporary = frame.at(4u);  // s2 = sp + 4
            ctx.gpr[18] = temporary;
            call(rt, ctx, ctor, {temporary, ctx.gpr[5]});
            const u32 object = word(rt, temporary);
            ctx.gpr[16] = object;
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
            const u32 converted = call_value(rt, ctx, convert, {object});
            ctx.gpr[16] = converted;  // addu s0, v0
            call(rt, ctx, 0x08A5B9ECu, {temporary});
            const u32 text = call_value(rt, ctx, get, {converted});
            call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
            if (output != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
    }
    if (mode > 0) tail_call(ctx, set, {passed, answer});
}


// --- holder constructors (twelve members) -------------------------------------------------------------------------
// a0 = self, a1 = text, a2 / a3 / t0 = three pairs. 0x08A69B3C(&temp, text) builds a temporary, 0x08A5BC20(0x2C, 4)
// allocates the holder and 0x08A98220(holder, &temp) initialises it; the vtable goes in word 0, a2[0] -> +0x14,
// a2[1] -> +0x18, a3[1] -> +0x20, a3[0] -> +0x1C, t0[1] -> +0x28, t0[0] -> +0x24. 0x08A69D68(&temp) finishes the
// temporary, 0x08A5D414(&slot, &temp) moves the holder into the caller's slot, 0x08A7C5C8(self, &slot) takes it and
// 0x08A5B9EC(&slot) releases it. The original's 0x08B867AC / zero test picks values that are both plain copies of a2's
// words (its third branch stores 0 where a2[1] is 0), so the stores below are the plain ones.
void make_holder(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 pair = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 fourth = ctx.gpr[8];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 30u});
    GuestFrame frame(ctx, 0x50u);
    const u32 temporary = frame.at(8u);  // s0 = sp + 8
    const u32 slot = frame.at(4u);       // s4 = sp + 4
    ctx.gpr[16] = temporary;
    ctx.gpr[20] = slot;
    const u32 first = word(rt, pair);
    const u32 second = word(rt, pair + 4u);
    const u32 third_first = word(rt, third);
    const u32 fourth_first = word(rt, fourth);
    const u32 third_second = word(rt, third + 4u);
    const u32 fourth_second = word(rt, fourth + 4u);
    ctx.gpr[18] = first;          // s2
    ctx.gpr[19] = second;         // s3
    ctx.gpr[23] = third_first;    // s7
    ctx.gpr[30] = fourth_first;   // fp
    ctx.gpr[21] = third_second;   // s5
    ctx.gpr[22] = fourth_second;  // s6
    call(rt, ctx, 0x08A69B3Cu, {temporary, text});
    const u32 object = call_value(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    ctx.gpr[17] = object;  // s1, the jal's delay slot
    call(rt, ctx, 0x08A98220u, {object, temporary});
    put(rt, object, vtable);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x20u, third_second);
    put(rt, object + 0x1Cu, third_first);
    put(rt, object + 0x28u, fourth_second);
    put(rt, frame.at(0u), object);  // the delay slot of the finishing call
    put(rt, object + 0x24u, fourth_first);
    call(rt, ctx, 0x08A69D68u, {temporary});
    call(rt, ctx, 0x08A5D414u, {slot, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {self, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}


// --- singletons ----------------------------------------------------------------------------------------------------
// 0x088F9B68 (a0 = a fresh record, a1 = the owner): stores the two vtables 0x08CC3F38 (at +0) and 0x08CC3F68 (at
// word(a0 + 8)), allocates 0x4C bytes (0x08B62344) as the sub-record: its vtables 0x08CC3F68 / 0x08CC3FA0 / 0x08CC3FBC,
// words +8..+0x10 and byte +0x14 cleared, nine words from +0x1C zeroed and 0x08B1C2BC(+0x40) run; the sub-record goes to
// word(a0 + 8). The lazily initialised global object at 0x08D76148 (guard struct 0x08D76138, 0x08B6441C / 0x08B64494)
// becomes its vtable 0x08CC4060, that address goes to a0 + 0xC and a1 to word(*(a0 + 8) + 0x10). v0 = the sub-record.

// 0x08BA9388 (a0 = first slot, a1 = end, a2 = source): assigns the source's 8-byte shared slot (a raw word, then the
// counted pointer at +4, whose count at +4 rises) to every slot of [a0, a1); each replaced pointer's count at +4 falls
// and, at zero, the object's virtual +8 runs and its count at +8 falls the same way (virtual +0xC at zero). The counts
// are the PSP's ll/sc pair, a plain add in a single-threaded run.

// 0x08C15E8C (a0 = this, a1 = a copy destination, a2 = a pointer into the vector): the 0x2C-byte records between a2 and
// word(this + 4) are copied to a1 (words at +0 and +4, eight floats at +8..+0x24, the word at +0x28), then
// 0x08C15E7C(the advanced copy pointer, word(this + 4), sp) runs and the vector's end word +4 drops by a2 - a1 with its
// low 2 bits cleared. v0 = a1.

// 0x088B0520 (a0 = a container): under the lock at a0 + 0x20, 0x088AFB3C walks the nodes of the container (the end is
// a0 + 0xC): each node takes 0x08B5F444(node, end), releases the counted block at +0x18 (count at +8, virtual +0xC at
// zero) and the shared block at +0x10, and 0x08B35254(node) finishes it while the count at a0 + 0x1C falls. The lock is
// dropped with 0x08B34B24.

// 0x08B3120C (a0 = this): a frame of word(this + 0x10) 16-byte entries is taken on the stack (plus one word), zeroed
// with 0x08B36018 and its first word set to the count; under the lock at this + 0x8FC the sixteen records at +0x928
// (stride 0x98, up to +0x980) whose first two words are not both zero are collected as three words each, up to the
// count. 0x08B308FC(this, sp, the distance of the collected part, 4, 1, 1) takes them, sp = fp restoring the frame.
void func_08B3120C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x10u);
    const u32 stride = count << 4;
    GuestFrame frame(ctx, 0x30u + stride + 0x20u);
    // The prologue stores the caller's ra, fp, s5..s0 at prologue_sp + 0x2C..0x10 (memory, not registers). The body's
    // stores can reach that area (count 0 writes past its empty entry table) and the epilogue reloads from it.
    const u32 prologue_sp = frame.at(stride + 0x20u);
    put(rt, prologue_sp + 0x2Cu, ctx.gpr[31]);
    put(rt, prologue_sp + 0x28u, ctx.gpr[30]);
    put(rt, prologue_sp + 0x24u, ctx.gpr[21]);
    put(rt, prologue_sp + 0x20u, ctx.gpr[20]);
    put(rt, prologue_sp + 0x1Cu, ctx.gpr[19]);
    put(rt, prologue_sp + 0x18u, ctx.gpr[18]);
    put(rt, prologue_sp + 0x14u, ctx.gpr[17]);
    put(rt, prologue_sp + 0x10u, ctx.gpr[16]);
    const u32 base = frame.at(0u);       // s3, the top of the dynamic part
    const u32 entry_size = stride + 4u;  // s5
    const u32 lock = self + 0x8FCu;      // s4
    ctx.gpr[30] = prologue_sp;  // fp = the prologue's sp
    ctx.gpr[20] = lock;
    ctx.gpr[18] = 0u;    // s2, the collected count
    ctx.gpr[17] = self;  // s1
    ctx.gpr[21] = entry_size;
    call(rt, ctx, 0x08B36018u, {base, 0u, entry_size});
    const u32 stored_count = word(rt, self + 0x10u);
    ctx.gpr[19] = base;
    put(rt, base, stored_count);
    u32 cursor = base + 4u;  // s0
    ctx.gpr[16] = cursor;
    ctx.gpr[3] = stored_count;  // lw v1, 0x10(s1) before the lock call: v1 is the count, not the previous callee's v1
    call(rt, ctx, 0x08B344E0u, {lock});
    u32 collected = 0u;
    const u32 last = self + 0x980u;
    ctx.gpr[7] = last;  // a3, set before the loop and still live at the call below
    for (u32 record = self;;) {
        // The loop leaves the registers the original's loop leaves: a0 = first word, a1 = second word, a2 = the record,
        // v0 = first | second (then the third word on the collect path). The call to 0x08B3457C reads a1, a2, a3 and v0.
        const u32 first = word(rt, record + 0x928u);
        const u32 second = word(rt, record + 0x92Cu);
        ctx.gpr[4] = first;
        ctx.gpr[5] = second;
        ctx.gpr[6] = record;
        ctx.gpr[2] = first | second;
        if ((first | second) != 0u) {
            const u32 third_word = word(rt, record + 0x930u);
            const u32 stored_count = word(rt, self + 0x10u);
            ctx.gpr[3] = stored_count;  // v1, reloaded by the original on this path
            ctx.gpr[2] = third_word;
            ++collected;
            ctx.gpr[18] = collected;
            put(rt, cursor, first);
            put(rt, cursor + 4u, second);
            put(rt, cursor + 8u, third_word);
            if (collected == stored_count) {
                ctx.gpr[16] = cursor + 0x10u;  // the beq's delay slot still advances s0
                break;
            }
            cursor += 0x10u;
            ctx.gpr[16] = cursor;
        }
        record += 0x98u;
        ctx.gpr[6] = record;  // the original advances a2 before its loop-back test
        if (record == last) break;
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[4] = self;  // the blez's delay slot (addu a0, s1, zero) runs on both paths
    if (collected > 0u) {
        const u32 size = entry_size - ((word(rt, self + 0x10u) - collected) << 4);
        put(rt, base, collected);
        call(rt, ctx, 0x08B308FCu, {self, base, size, 4u, 1u, 1u});
    }
    // Epilogue: ra, fp and s5..s0 come back from the save area as the original's loads read them.
    ctx.gpr[31] = word(rt, prologue_sp + 0x2Cu);
    ctx.gpr[30] = word(rt, prologue_sp + 0x28u);
    ctx.gpr[21] = word(rt, prologue_sp + 0x24u);
    ctx.gpr[20] = word(rt, prologue_sp + 0x20u);
    ctx.gpr[19] = word(rt, prologue_sp + 0x1Cu);
    ctx.gpr[18] = word(rt, prologue_sp + 0x18u);
    ctx.gpr[17] = word(rt, prologue_sp + 0x14u);
    ctx.gpr[16] = word(rt, prologue_sp + 0x10u);
}

// 0x08AC0F08 (a0 = this, a1 = ?, a2 = ?, a3 = a pair, t0 = a block, t1 = a flag byte): 0x08B0EA48(0) allocates. With an
// allocation, byte(allocated + 0x68) = 1, word + 0x7C = 0, the a3 pair goes to (allocated + 0xF8) + 0x28 / +0x2C, the
// flag byte to +0x10C, the block's four words to allocated + 0x6C..+0x78, then
// 0x08B0DE84(allocated, a2, block[2], block[3]) runs and 0x08B0E560(this, allocated) finishes (tail call). Without one,
// block[2] takes over (tail call with block[3]) when it is nonzero, else v0 = block + 8.

} // namespace
} // namespace new_batch_main_193_f1
} // namespace gt::game

#define MAIN193(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_193_f1::name, gt::ReturnKind::kind)
MAIN193(0x08B3120Cu, func_08B3120C, Word);
