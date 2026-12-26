// Hot batch 191: twenty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_191 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Fill `count` slots (`step` bytes apart, from dest) with copies of `source` through `construct(dest, source)`; null slots skipped.
void construct_copies(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 construct, u32 step) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) call(rt, ctx, construct, {dest, source});
        dest += step;
    } while (count != done);
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Helpers defined further down (shared by the rewrites around them); declared here because two rewrite batches merged
// into this file put their callers above them.
void build_and_bind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 table, u32 offset);
void release_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot, u32 finish);
void func_089D75D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_and_bind(rt, ctx, 0x08C8CFD8u, 0x8u); }
void func_089D7640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_and_bind(rt, ctx, 0x08C8CFE8u, 0x4u); }
void func_089D8BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_and_bind(rt, ctx, 0x08C8D174u, 0x7Cu); }
void func_0887E290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CC0FE8u, 0x70u, 0x0886A858u);
    jump(ctx, 0x08B64654u);
}
// func_0887E290 with other constants:
void func_08C3F0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CD7000u, 0x4u, 0x08AF20E8u);
    jump(ctx, 0x08B64654u);
}
void func_0887E2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CC1020u, 0x70u, 0x0886A858u);
    jump(ctx, 0x08B64654u);
}
// Shared body of 0x089D75D8, 0x089D7640 and 0x089D8BB8: a temp at sp+4 is set up by 0x08B20920 with `table` as a1; then 0x08B20968
// runs on it with the word at a1+`offset` (a1 = the source record); then 0x08B85EB8 gets this, that result and sp+0. Answers this.
void build_and_bind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 table, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(4u);
    ctx.gpr[4] = temp;
    ctx.gpr[5] = table;
    call_here(rt, ctx, 0x08B20920u);
    ctx.gpr[4] = temp;
    ctx.gpr[5] = word(rt, source + offset);
    call_here(rt, ctx, 0x08B20968u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[2] = self;
}
// 0x089D75D8: builds a temp from the table 0x08C8CFD8 and binds it to this with the word at a1+0x8 (see build_and_bind).
// 0x089D7640: as 0x089D75D8, with the table 0x08C8CFE8 and the word at a1+0x4.
// 0x089D8BB8: as 0x089D75D8, with the table 0x08C8D174 and the word at a1+0x7C.
// Shared body of 0x0887E290, 0x0887E2F8, 0x0887E360, 0x0887E3C8 and 0x0892B974: stamps `vtable` on this, then releases the
// object held at this+slot+4 (if any): its slot-0 function runs on it with the word at this+slot as a1, and both fields are
// cleared. Then `finish` runs on this (a0 = this) inside a 0x10 frame. The caller tail-jumps to 0x08B64654.
void release_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 holder = self + slot;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, vtable);
    const u32 object = word(rt, holder + 4u);
    if (object != 0u) {
        const u32 release = word(rt, word(rt, object));
        ctx.gpr[4] = object;
        ctx.gpr[5] = word(rt, holder);
        call_here(rt, ctx, release);
        put(rt, holder + 4u, 0u);
        put(rt, holder, 0u);
    }
    ctx.gpr[4] = self;
    call_here(rt, ctx, finish);
    ctx.gpr[4] = self;
}
// 0x0887E3C8: as 0x0887E290, with vtable 0x08CC1090.
void func_0887E3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CC1090u, 0x70u, 0x0886A858u);
    jump(ctx, 0x08B64654u);
}
// 0x0892B974: as 0x0887E290, with vtable 0x08CC6740, the object at this+0x260 and `finish` 0x08B22550.
void func_0892B974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC6740u; G[17] = G[4] + 0x260u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x260u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x260u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B22550u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }

// Shared body of 0x089DA558, 0x089DA768 and 0x089DA7D0: when the byte at this+0x8C is set, slot 0x1C8 of this's vtable gives a
// count and the index becomes count - index - 1; then slot 0x1D0 runs on this with the index as a1, and the answer is the float
// at its result + `field`.
void float_slot_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 field) {
    const u32 self = ctx.gpr[4];
    u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 vtable = word(rt, self);
    const u32 reader = word(rt, vtable + 0x1D0u);
    if (load8(self + 0x8Cu) != 0u) {
        call_here(rt, ctx, word(rt, vtable + 0x1C8u));
        index = ctx.gpr[2] - index - 1u;
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = index;
    call_here(rt, ctx, reader);
    ctx.fpr[0] = float_at(rt, ctx.gpr[2] + field);
}
// 0x089DA558: see float_slot_field; the float at +0x14.
void func_089DA558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_slot_field(rt, ctx, 0x14u); }
// 0x089DA768: see float_slot_field; the float at +0x18.
void func_089DA768(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_slot_field(rt, ctx, 0x18u); }
// 0x089DA7D0: see float_slot_field; the float at +0x1C.
void func_089DA7D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_slot_field(rt, ctx, 0x1Cu); }

// Shared body of 0x08C3FE50 and 0x08C40D84: a0 = table base, a1 = entry count (8-byte entries), a2 = key, which is stored at sp+0.
// `search` finds the first entry in [base, end) for the key; if that entry is not the end and the callee 0x08B35FD8 (entry, key)
// answers 0, the entry is the answer, else 0.
void find_keyed_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 search) {
    const u32 base = ctx.gpr[4];
    const u32 end = base + (ctx.gpr[5] << 3);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), ctx.gpr[6]);
    u32 result = 0u;
    if (base != 0u) {
        ctx.gpr[4] = base;
        ctx.gpr[5] = end;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, search);
        const u32 hit = ctx.gpr[2];
        if (hit != end) {
            ctx.gpr[4] = word(rt, hit);
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] == 0u) result = hit;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08B89238 (and 0x08C0D9E0, the same code): copies 0x20-byte records from a0 up to a1 to the buffer at a2 (a2 = 0 skips the
// call): each non-null destination gets 0x0896418C (dest, source) and the word at source+0x10 at dest+0x10. Answers the
// buffer's end.
void copy_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    u32 source = ctx.gpr[4];
    u32 dest = ctx.gpr[6];
    if (source != end) {
        do {
            if (dest != 0u) {
                ctx.gpr[4] = dest;
                ctx.gpr[5] = source;
                call_here(rt, ctx, 0x0896418Cu);
                put(rt, dest + 0x10u, word(rt, source + 0x10u));
            }
            source += 0x20u;
            dest += 0x20u;
        } while (end != source);
    }
    ctx.gpr[2] = dest;
}
// 0x08B89238: see copy_records.
void func_08B89238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_records(rt, ctx); }
// 0x08C0D9E0: see copy_records.
void func_08C0D9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_records(rt, ctx); }

// Shared body of 0x08B08D84 and 0x08B08EB4: the lock is the word at this+0x1A8, taken as in the original's ll/sc (modelled as
// plain loads and stores, as the emitter does). If it was free, the low byte of a1 goes to this+`offset`, and the lock is
// released when it still reads 1. Answers 1.
void store_byte_under_lock(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 lock = object + 0x1A8u;
    const u32 value = ctx.gpr[5] & 0xFFu;
    if (word(rt, lock) == 0u) {
        put(rt, lock, 1u);
        store8(object + offset, value);
        if (word(rt, lock) == 1u) put(rt, lock, 0u);
    }
    ctx.gpr[2] = 1u;
}
// Shared body of 0x089F7CB4 and 0x089F7EFC: the index is the count at this+0xA4 (when the byte at this+0x8C is set, the slot-0x1C8
// result minus it, less one). The answer is the word at this+0xA8 plus index << 6 plus `tail`.
u32 record_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 tail) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 index = 0u;
    if (load8(self + 0x8Cu) != 0u) {
        call_here(rt, ctx, word(rt, word(rt, self) + 0x1C8u));
        index = ctx.gpr[2] - word(rt, self + 0xA4u) - 1u;
    } else {
        index = word(rt, self + 0xA4u);
    }
    ctx.gpr[3] = index << 6;
    return word(rt, self + 0xA8u) + ctx.gpr[3] + tail;
}
// 0x088EEEB8 (a0 = the object): 0x08B344E0 on the object's +0x8 part; then 0x088EED18 on each of the four 0x90-byte entries of the
// table at the word at +0x4 (a0 = that word plus the entry offset); last 0x08B3457C is tail-called with a0 = the +0x8 part.
void func_088EEEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 8u; G[17] = G[4]; G[4] = G[19]; G[18] = 0x240u; G[16] = 0u; call_here(rt, ctx, 0x08B344E0u); do { G[4] = word(rt, G[17] + 4u); G[4] += G[16]; G[16] += 0x90u; call_here(rt, ctx, 0x088EED18u); } while (G[16] != G[18]); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// 0x0885E430 (a0 = the object): 0x08916474 on the object, 0x08916194 on its result, then 0x088C7F64 (a0 = the first result) and
// 0x088C78B4 on that result; 0x088D7214 (a1 = 1) and 0x088DAFBC (a1 = 0) take the word at (the object's word at +0x0) +0x5AC; last
// the word at +0x7C of the word at +0x3F50 of the object's word is passed to 0x088D4D24, tail-called.
void func_0885E430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08916474u); G[4] = G[2]; call_here(rt, ctx, 0x08916194u); call_here(rt, ctx, 0x088C7F64u); G[4] = G[2]; call_here(rt, ctx, 0x088C78B4u); G[2] = word(rt, G[16]); G[5] = 1u; G[4] = word(rt, G[2] + 0x5ACu); call_here(rt, ctx, 0x088D7214u); G[3] = word(rt, G[16]); G[5] = 0u; G[4] = word(rt, G[3] + 0x5ACu); call_here(rt, ctx, 0x088DAFBCu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x3F50u); G[4] = word(rt, G[3] + 0x7Cu); } G[16] = s0; jump(ctx, 0x088D4D24u); }
// 0x08869D70 (a0 = the object): 0x08869CCC(object, 0) and 0x08869CE8(object, 0); then 0x0886BFC0 and 0x0886BF44 (a1 = 0) on the object's
// word at +0x4 plus 0x4238; then 0x0886B600(that address, 0) four times.
void func_08869D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08869CCCu); G[5] = 0u; G[4] = G[16]; call_here(rt, ctx, 0x08869CE8u); G[4] = word(rt, G[16] + 4u); G[17] = 4u; G[4] += 0x4238u; call_here(rt, ctx, 0x0886BFC0u); G[4] = word(rt, G[16] + 4u); G[5] = 0u; G[4] += 0x4238u; call_here(rt, ctx, 0x0886BF44u); do { G[17] -= 1u; call_here(rt, ctx, 0x0886B600u); } while (G[17] != 0u); } G[16] = s0; G[17] = s1; }
// 0x08885E48 (a0 = the object): stores 0x08CC16E8 as the object's word at +0x0 and calls 0x0888598C(object); if the handle at +0xC is
// set, 0x08885CEC and then 0x08B64654 are called on it; then the handle is cleared, the word at +0x0 becomes 0x08CBF428, and
// 0x08B64654 is tail-called with a0 = the object.
void func_08885E48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC16E8u; G[17] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0888598Cu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08885CECu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = 0x08CBF428u; put(rt, G[17] + 0xCu, 0u); G[4] = G[17]; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// 0x089BF568 (a0 = the object, f12 = a value): calls 0x08B344E0 on the object's +0x2B0 sub-object with f12 and stores the value
// at +0x244; when the pointer at +0x264 is set, calls its vtable slot +0x6C with that pointer (and f12). Tail-calls 0x08B3457C.
void func_089BF568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x2B0u; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[2] = word(rt, G[16] + 0x264u); put_float(rt, G[16] + 0x244u, ctx.fpr[20]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x6Cu); call_here(rt, ctx, G[3]); } G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
// 0x089EDEDC (a0 = the object, a1 = a point count): sets the byte at obj+0xA68 to 1, then for each pair of neighbouring 8-byte
// points from obj+0x268 (count - 1 pairs) stores the distance between them at obj+0xA6C + 4 * i; then clears the byte.
// v0 = the address of the last point (obj+0x268 when there are no pairs).
void func_089EDEDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const s32 pairs = static_cast<s32>(ctx.gpr[5]) - 1;
    store8(object + 0xA68u, 1u);
    const u32 base = object + 0x268u;
    ctx.gpr[2] = base;
    if (pairs > 0) {
        u32 point = base;
        u32 dest = object + 0xA6Cu;
        for (s32 i = 0; i < pairs; ++i) {
            const u32 next = point + 8u;
            const float x0 = float_at(rt, point);
            const float y0 = float_at(rt, point + 4u);
            const float dx = float_at(rt, next) - x0;
            const float dy = float_at(rt, next + 4u) - y0;
            const float dx_sq = dx * dx;
            const float dy_sq = dy * dy;
            ctx.fpr[0] = __builtin_sqrtf(dx_sq + dy_sq);
            put_float(rt, dest, ctx.fpr[0]);
            point = next;
            dest += 4u;
        }
        ctx.gpr[2] = point;
        ctx.gpr[3] = point;
    }
    store8(object + 0xA68u, 0u);
}
// 0x08A2703C (a0 = the object): status = the result of the callback at obj+0x30 (called with the object) when it is set, else 0.
// Calls 0x08B344E0(object), stores status as a byte at obj+0x2D; when status is nonzero sets the word at obj+0x34 to 1000000.
// Sets the byte at obj+0x2C to 1 and tail-calls 0x08B3457C.
void func_08A2703C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[2] = word(rt, G[4] + 0x30u); G[16] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, G[2]); G[17] = G[2]; } G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; store8(G[16] + 0x2Du, G[17]); if (G[17] != 0u) { G[2] = 0xF4240u; put(rt, G[16] + 0x34u, G[2]); G[2] = 1u; store8(G[16] + 0x2Cu, G[2]); } } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// 0x08A3D720 (a0 = the object, a1 and a2 = two arguments): calls 0x08B0B36C(a1, a2, sp, sp+4). A nonzero result goes to
// 0x08A44D9C(object, result, the word at sp+4, the byte at sp); zero goes to 0x08A44960(object, 0x08CF6ED8). Returns the object.
// 0x08A3DB74 (a0 = the object): sets its first word to 0x08CD13B0 and calls 0x08A3D718 with its +0x14 word. When the link at
// +0x14 +4 is set, its vtable's first method is called with (link, the +0x14 word); the link and the +0x14 word are then cleared.
// Tail-calls 0x08A780B0(object).
void func_08A3DB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD13B0u; G[16] = G[4]; G[17] = G[4] + 0x14u; G[4] = word(rt, G[4] + 0x14u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A3D718u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
// 0x08A562F0 (a0 = an object, a1 = a record whose word +0x14 is a handle): when the handle is zero, calls 0x08A5BB7C(0x08CAF798)
// first. Then calls the handle's vtable +0x128 method with (handle, record) and object as its a0. Returns the object.
void func_08A562F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = 0x08CAF798u; G[16] = word(rt, G[5] + 0x14u); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[6] = G[17]; G[2] = word(rt, G[3] + 0x128u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A60FB0 (a0 = an object): calls 0x08A60D90(buffer), whose word at the buffer is the handle (a zero handle first calls
// 0x08A5BB7C(0x08CB01D8)). Then 0x08A60BF4(handle); when its result is not the object, calls 0x08A5BAD8(object, word at the result).
// Last calls 0x08A5B9EC(buffer). The buffer is a 0x20-byte local frame.
void func_08A60FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A60D90u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB01D8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A60BF4u); G[4] = G[17]; if (G[2] != G[17]) { G[5] = word(rt, G[2]); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x08ABD724: calls 0x08ABD78C, then 0x08B0E9B8 (with a0 = 0). Returns the pair (v0, v1) of the smaller result: the second call's
// result replaces the first when its v1 is lower, or equal with a lower v0 (unsigned compares).
void func_08ABD724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    u32 low = call_set(rt, ctx, 0x08ABD78Cu, {});
    u32 high = ctx.gpr[3];
    const u32 otherLow = call_set(rt, ctx, 0x08B0E9B8u, {0u});
    const u32 otherHigh = ctx.gpr[3];
    const bool keepFirst = otherHigh < high || (otherHigh == high && otherLow < low);
    if (!keepFirst) {
        low = otherLow;
        high = otherHigh;
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}
// 0x08AEEE50 (a0 = an object, a1 and a2 = two arguments): calls 0x08AEEEF4 with its arguments unchanged, then 0x08AEED10(object, 1,
// a1, a2, 0, 0, 0), then 0x08AEEFD4(object, 1). Returns the v0 of the last call.
void func_08AEEE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08AEEEF4u); G[6] = G[16]; G[7] = G[17]; G[4] = G[18]; G[8] = 0u; G[9] = 0u; G[10] = 0u; G[5] = 1u; call_here(rt, ctx, 0x08AEED10u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08AEEFD4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AF0910 (a0 = an argument): for each index i below the count word at +0x544 of the table at 0x08D41AD0 (read again after each
// call), calls 0x08AF07C8(i, argument). The count is read first, so none is called when it is not positive.
void func_08AF0910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D41AD0u; G[17] = G[4]; G[3] = word(rt, G[2] + 0x544u); G[16] = 0u; if (static_cast<std::int32_t>(G[3]) > 0) { G[18] = G[2]; G[4] = G[16]; do { G[5] = G[17]; call_here(rt, ctx, 0x08AF07C8u); G[2] = word(rt, G[18] + 0x544u); G[16] += 1u; G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16]; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AF4294 (a0 = an object, a1 = a record whose word +4 or +8 names a call target): when the word at +4 is nonzero, calls the vtable +8
// method of it with (object, it). Otherwise, when the word at +8 is nonzero, does the same with it; when both are zero, calls
// 0x08B4E648(buffer) and 0x08B4E734(object, buffer) with a 0x50-byte local buffer. Returns the object.
void func_08AF4294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[2] = G[5]; G[5] = word(rt, G[5] + 4u); G[16] = G[4]; if (G[5] == 0u) G[5] = word(rt, G[2] + 8u); if (G[5] != 0u) { G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4E648u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4E734u); } G[2] = G[16]; } G[16] = s0; }
// 0x08B090A8 (a0 = an object, a1 = a bypass flag, a2 = a half word): with the flag set nothing happens and v0 is left alone. Otherwise it takes
// the lock word at *(a0) + 0x1A8 (`ll`/`sc` modelled as one attempt, which leaves a taken lock alone): the word becomes 1, the half goes to
// *(a0) + 0x3C, and when the lock still reads 1 it is cleared again; v0 = 1 on every path that reached the lock.
// 0x08AFA410 (a0 = an object, a1-a3 and t0 = four words): passes them to 0x08AFA3F0, then tail-calls 0x08B5293C with a0 = a0 + 0x2C and the
// same four words in a1-a3 and t0.
// 0x08B05788 (a0 = an object, a1 = an entry, a2 = a half word): with the signed half at a1 + 0xE4 already non-negative it is only returned.
// Otherwise the next index comes from a0 + 0x34 (which becomes one more) and is written into that half, the half at table[a0 + 0x24] + 2 * index
// is set to a2 and the 24-byte record at a0 + 0xC + 24 * index is cleared; v0 = the index.
// 0x08B16C5C (a0 = an object with a vtable, a1 = a target object): calls vtable entry 0xA0(object), hands its answer to 0x08B17A98, then calls
// vtable entry 0xB0(object, converted) and stores the answer at a1 + 0xA8; the tail call to 0x08B17AA8 gets the converted value in a0.
// 0x08B171D8 (a0 = an object): installs the vtable at 0x08CD91A0 and destroys the six members at a0 + 0x19B0, 0x1984, 0x1958, 0x192C, 0x1900
// and 0x18D4 through 0x08B28BE0; then calls 0x08B17FD8 on the object and tail-calls 0x08B64654 with a0 = the object.
// 0x08B174D4: registers 0x08D6112C through 0x08B1728C, then releases the two allocations at 0x08D62B40 and 0x08D62B3C through 0x08B1B99C,
// clearing each pointer as it is released.
void func_08B174D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08D6112Cu; call_here(rt, ctx, 0x08B1728Cu); G[2] = word(rt, 0x08D62B40u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B40u, 0u); } G[2] = word(rt, 0x08D62B3Cu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B3Cu, 0u); } } G[16] = s0; G[17] = s1; }
// 0x08B319FC (no arguments; v0 = a state code): asks 0x08C7AEF0 for a state in a 0x20-byte frame; a negative answer maps to 3 when it is
// 0x80410B08 and 0 otherwise, and a non-negative one maps the frame's word to 1, 2, 0 or 4 when it is 1, 2, 0 or anything else.
void func_08B319FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C7AEF0u); G[3] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 0x80410B08u; G[4] = G[3] == G[2] ? 3u : 0u; } else { G[3] = word(rt, frame.at(0u)); G[2] = 1u; G[4] = 1u; if (G[3] != G[2]) { G[2] = 2u; G[4] = 2u; if (G[3] != G[2]) G[4] = G[3] != 0u ? 4u : 0u; } } G[2] = G[4]; } }
// 0x08B6594C (a0 = an object, a1 = a structure, a2 = a word): passes the object and the structure's member at a1 + 0x6C to 0x08B5C450, that
// member and a2 to 0x08B5D1E0, and the structure with 1 to 0x08B6534C; v0 = a0.
void func_08B6594C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5] + 0x6Cu; G[18] = G[5]; G[5] = G[16]; G[17] = G[6]; G[19] = G[4]; call_here(rt, ctx, 0x08B5C450u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B5D1E0u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08B6534Cu); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08B85860 (a0 = an object, a1 = a pointer to a value): reads the value; when it is missing it reports through 0x08A5BB7C(0x08C97BA4),
// then has the value's vtable entry 0x5C fill the 0x20-byte buffer at sp, appends that buffer to a0 + 0x14 through 0x08A6A23C and releases it
// through 0x08A69D68.
void func_08B85860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x14u; G[4] = 0x08C97BA4u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A6A23Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; }
namespace {
} // namespace

// 0x08C66D44: see record_call (the callee is 0x08C66844 with t0 = 0x4C).
void func_08C66D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0x4Cu; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C66844u); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08C6843C: the same as 0x08C66D44 (see record_call) with the callee 0x08C67F3C and t0 = 0.
void func_08C6843C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0u; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C67F3Cu); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08C7978C (a0 = this, a1 = a source object with two base sub-objects): this+0 gets the source's first vtable word and the word at
// (source + 0xC) is stored at this + (that vtable's word at -0xC), then 0x08C786B4 is called on (this + 8, that word). Then the same for
// the source's second vtable (+4) and word (+8), with this+4 cleared.
void func_08C7978C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[3] = word(rt, G[2] - 0xCu); put(rt, G[4], G[2]); G[4] += 8u; G[3] = G[16] + G[3]; put(rt, G[3], G[5]); call_here(rt, ctx, 0x08C786B4u); G[2] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); G[3] = word(rt, G[2] - 0xCu); put(rt, G[16], G[2]); G[3] = G[16] + G[3]; put(rt, G[16] + 4u, 0u); put(rt, G[3], G[4]); } G[16] = s0; G[17] = s1; }
// 0x08C7A688 (a0 = this, a1 = a source object): this+0 gets the source's vtable word; this + (that vtable's word at -0xC) gets the source's
// word at +0x20; this+8 gets the source's word at +0x24; then 0x08C786B4 is called on (this + 0xC, the +0x20 word), and 0x08C553B0 on
// (this, source + 4). v0 and v1 are the last callee's.
void func_08C7A688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x24u); G[5] = word(rt, G[5] + 0x20u); G[2] = word(rt, G[3] - 0xCu); put(rt, G[4], G[3]); G[2] = G[4] + G[2]; put(rt, G[2], G[5]); G[4] += 0xCu; put(rt, G[16] + 8u, G[6]); call_here(rt, ctx, 0x08C786B4u); G[4] = G[16]; G[5] = G[17] + 4u; call_here(rt, ctx, 0x08C553B0u); } G[16] = s0; G[17] = s1; G[18] = s2; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_191
} // namespace gt::game

#define HOT191(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_191::name, gt::ReturnKind::kind)
HOT191(0x089D75D8u, func_089D75D8, Word);
HOT191(0x089D7640u, func_089D7640, Word);
HOT191(0x089D8BB8u, func_089D8BB8, Word);
HOT191(0x0887E290u, func_0887E290, Word);
HOT191(0x08C3F0A0u, func_08C3F0A0, Word);
HOT191(0x0887E2F8u, func_0887E2F8, Word);
HOT191(0x0887E3C8u, func_0887E3C8, Word);
// HOT191(0x0892B974u, func_0892B974, Word);  // no comparable synthetic case yet
// HOT191(0x089DA558u, func_089DA558, Float);  // no comparable synthetic case yet
// HOT191(0x089DA768u, func_089DA768, Float);  // no comparable synthetic case yet
HOT191(0x089DA7D0u, func_089DA7D0, Float);
// HOT191(0x08B89238u, func_08B89238, Word);  // no comparable synthetic case yet
HOT191(0x08C0D9E0u, func_08C0D9E0, Word);
// HOT191(0x088EEEB8u, func_088EEEB8, Word);  // no comparable synthetic case yet
// HOT191(0x0885E430u, func_0885E430, Word);  // no comparable synthetic case yet
// HOT191(0x08869D70u, func_08869D70, Word);  // no comparable synthetic case yet
// HOT191(0x08885E48u, func_08885E48, Word);  // no comparable synthetic case yet
// HOT191(0x089BF568u, func_089BF568, Word);  // no comparable synthetic case yet
HOT191(0x089EDEDCu, func_089EDEDC, Word);
// HOT191(0x08A2703Cu, func_08A2703C, Word);  // no comparable synthetic case yet
// HOT191(0x08A3DB74u, func_08A3DB74, Word);  // no comparable synthetic case yet
// HOT191(0x08A562F0u, func_08A562F0, Word);  // no comparable synthetic case yet
// HOT191(0x08A60FB0u, func_08A60FB0, Word);  // no comparable synthetic case yet
HOT191(0x08ABD724u, func_08ABD724, DoubleWord);
// HOT191(0x08AEEE50u, func_08AEEE50, Word);  // no comparable synthetic case yet
// HOT191(0x08AF0910u, func_08AF0910, Word);  // no comparable synthetic case yet
// HOT191(0x08AF4294u, func_08AF4294, Word);  // no comparable synthetic case yet
// HOT191(0x08B174D4u, func_08B174D4, Word);  // no comparable synthetic case yet
// HOT191(0x08B319FCu, func_08B319FC, Word);  // no comparable synthetic case yet
// HOT191(0x08B6594Cu, func_08B6594C, Word);  // no comparable synthetic case yet
// HOT191(0x08B85860u, func_08B85860, Word);  // no comparable synthetic case yet
// HOT191(0x08C66D44u, func_08C66D44, DoubleWord);  // no comparable synthetic case yet
// HOT191(0x08C6843Cu, func_08C6843C, DoubleWord);  // no comparable synthetic case yet
// HOT191(0x08C7978Cu, func_08C7978C, Word);  // no comparable synthetic case yet
// HOT191(0x08C7A688u, func_08C7A688, Word);  // no comparable synthetic case yet
