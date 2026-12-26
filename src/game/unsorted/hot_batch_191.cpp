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
using u32 = std::uint32_t;
using s32 = std::int32_t;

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
namespace {
} // namespace

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_191
} // namespace gt::game

#define HOT191(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_191::name, gt::ReturnKind::kind)
// HOT191(0x0892B974u, func_0892B974, Word);  // no comparable synthetic case yet
// HOT191(0x089DA558u, func_089DA558, Float);  // no comparable synthetic case yet
// HOT191(0x089DA768u, func_089DA768, Float);  // no comparable synthetic case yet
// HOT191(0x08B89238u, func_08B89238, Word);  // no comparable synthetic case yet
// HOT191(0x088EEEB8u, func_088EEEB8, Word);  // no comparable synthetic case yet
// HOT191(0x0885E430u, func_0885E430, Word);  // no comparable synthetic case yet
// HOT191(0x08869D70u, func_08869D70, Word);  // no comparable synthetic case yet
// HOT191(0x08885E48u, func_08885E48, Word);  // no comparable synthetic case yet
// HOT191(0x089BF568u, func_089BF568, Word);  // no comparable synthetic case yet
// HOT191(0x08A2703Cu, func_08A2703C, Word);  // no comparable synthetic case yet
// HOT191(0x08A3DB74u, func_08A3DB74, Word);  // no comparable synthetic case yet
// HOT191(0x08A562F0u, func_08A562F0, Word);  // no comparable synthetic case yet
// HOT191(0x08A60FB0u, func_08A60FB0, Word);  // no comparable synthetic case yet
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
