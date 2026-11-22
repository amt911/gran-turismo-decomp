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
