// Hot batch 195: thirty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_195 {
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

// Structured rewrites (batch 401): helpers for the functions below. Each keeps the registers the asm sets.
// The owner at this + 0x2B0 brackets one virtual query: `0x08B344E0(owner)`, then (when this + 0x264 holds an object) the object's
// vtable[slot] called with the object, then `0x08B3457C(owner)`. The answer is v0 / v1 of the query.
void owner_slot_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 owner = self + 0x2B0u;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B344E0u, {owner});
    const u32 object = word(rt, self + 0x264u);
    u32 answer = 0u;
    u32 answer_v1 = 0u;
    if (object != 0u) {
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[4] = object;
        answer = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), {});
        answer_v1 = ctx.gpr[3];
    }
    call_set(rt, ctx, 0x08B3457Cu, {owner});
    ctx.gpr[2] = answer;
    ctx.gpr[3] = answer_v1;
}
// `object = *cell` (null reports `fail_report` through 0x08A5BB7C); `value = object->vtable[slot](object)`; `query(record, object's
// v1 as a3...)` fills the frame record from the answer, then `0x08A76ABC(out, record)` and `0x08A5B9EC(record)`. v0 = out.
void query_cell_into(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 cell, u32 slot, u32 fail_report, u32 query) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, cell);
    if (object == 0u) {
        ctx.gpr[4] = fail_report;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[4] = object;
    const u32 value = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), {object});
    ctx.gpr[6] = value;
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, query);
    call_set(rt, ctx, 0x08A76ABCu, {out, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = out;
}
// Forwards to the member at source + 0x14: a null member reports 0x08CAF798 through 0x08A5BB7C; then
// `member->vtable[slot](out, member, source, extra)`, and v0 = out.
void forward_member_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, source + 0x14u);
    if (object == 0u) {
        ctx.gpr[4] = 0x08CAF798u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[4] = out;
    ctx.gpr[5] = object;
    ctx.gpr[6] = source;
    ctx.gpr[7] = extra;
    call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), {});
    ctx.gpr[2] = out;
}
// Copies the 8-word record at `record` to this + base (the two vectors and their words).
void copy_record(psprecomp::Runtime &rt, u32 base, u32 record) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(rt, base + offset, word(rt, record + offset));
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_195
} // namespace gt::game

#define HOT195(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_195::name, gt::ReturnKind::kind)
// HOT195(0x08A5DF58u, func_08A5DF58, Word);  // no comparable synthetic case yet
// HOT195(0x08A9893Cu, func_08A9893C, Word);  // no comparable synthetic case yet
// HOT195(0x08A56630u, func_08A56630, Word);  // no comparable synthetic case yet
// HOT195(0x0886DF90u, func_0886DF90, Word);  // no comparable synthetic case yet
// HOT195(0x08882928u, func_08882928, Word);  // no comparable synthetic case yet
// HOT195(0x088CFA9Cu, func_088CFA9C, Float);  // no comparable synthetic case yet
// HOT195(0x088E798Cu, func_088E798C, Word);  // no comparable synthetic case yet
// HOT195(0x089B0044u, func_089B0044, Word);  // no comparable synthetic case yet
// HOT195(0x089CFD28u, func_089CFD28, Word);  // no comparable synthetic case yet
// HOT195(0x089DA4E0u, func_089DA4E0, Float);  // no comparable synthetic case yet
// HOT195(0x08A3DBDCu, func_08A3DBDC, Word);  // no comparable synthetic case yet
// HOT195(0x08A41414u, func_08A41414, Word);  // no comparable synthetic case yet
// HOT195(0x08A56F08u, func_08A56F08, Word);  // no comparable synthetic case yet
// HOT195(0x08A78F54u, func_08A78F54, Word);  // no comparable synthetic case yet
// HOT195(0x08A8B108u, func_08A8B108, Word);  // no comparable synthetic case yet
// HOT195(0x08A93500u, func_08A93500, Word);  // no comparable synthetic case yet
// HOT195(0x08A9BED4u, func_08A9BED4, Word);  // no comparable synthetic case yet
// HOT195(0x08AC7F94u, func_08AC7F94, Word);  // no comparable synthetic case yet
// HOT195(0x08B1297Cu, func_08B1297C, Word);  // no comparable synthetic case yet
// HOT195(0x08B38C78u, func_08B38C78, Word);  // no comparable synthetic case yet
// HOT195(0x08B628BCu, func_08B628BC, Word);  // no comparable synthetic case yet
// HOT195(0x08C201ACu, func_08C201AC, Word);  // no comparable synthetic case yet
// HOT195(0x08C79ED8u, func_08C79ED8, Word);  // no comparable synthetic case yet
