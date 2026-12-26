// Hot batch 326: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <initializer_list>
#include <cmath>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_326 {
namespace {

using namespace gt::game::hot;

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

void insert_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool after);
void destroy_handles(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool base);

// 0x08A06780 / 0x08A068FC share this body: (a0 = the owner, a1 = an index). An index inside the owner's count (its virtual +0x1C8) inserts a
// default 96-byte record (0x089D76A8 builds it on the frame: vtable 0x08CCFF88, scales 1.0, handles -1) into the vector at owner+0xA8 with
// 0x08C11A30 at that record (`after`: the one after it); otherwise the record is appended: copied in place when there is room (two
// 0x0896418C sub-copies), else through 0x08C11600. The frame's record is destroyed by 0x089D6684.
void insert_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool after) {
    const u32 owner = ctx.gpr[4], index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x64u}, {16u, 0x60u}, {31u, 0x70u}, {19u, 0x6Cu}, {18u, 0x68u}});
    ctx.gpr[17] = owner;
    ctx.gpr[16] = index;
    if (static_cast<s32>(index) >= 0) {
        const u32 method = word(rt, word(rt, owner) + 0x1C8u);
        ctx.gpr[3] = word(rt, owner);
        const u32 count = call_set(rt, ctx, method, {});
        ctx.gpr[2] = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
        if (static_cast<s32>(index) < static_cast<s32>(count)) {
            const u32 at = word(rt, owner + 0xA8u) + index * 96u;
            ctx.gpr[2] = index * 96u;
            ctx.gpr[3] = index << 5;
            call_set(rt, ctx, 0x08C11A30u, {owner + 0xA8u, after ? at + 0x60u : at, at});
            return;
        }
    }
    const u32 vec = owner + 0xA8u, temp = frame.at(0u);
    ctx.gpr[18] = vec;
    call_set(rt, ctx, 0x089D76A8u, {temp});
    u32 end = word(rt, vec + 0x4u);
    const u32 capacity_end = word(rt, vec + 0x8u);
    ctx.gpr[2] = capacity_end;
    ctx.gpr[19] = 0x08CD0000u;
    ctx.fpr[0] = 1.0f;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[7] = 0x08CCFF88u;
    put_float(rt, frame.at(0x40u), 1.0f);
    put(rt, frame.at(0x50u), 0xFFFFFFFFu);
    put(rt, frame.at(0x0u), 0x08CCFF88u);
    for (u32 at = 0x20u; at <= 0x2Cu; at += 4u) put_float(rt, frame.at(at), 1.0f);
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    for (u32 at = 0x44u; at <= 0x4Cu; at += 4u) put_float(rt, frame.at(at), 1.0f);
    if (end == capacity_end) {
        call_set(rt, ctx, 0x08C11600u, {vec, end, temp});
    } else {
        ctx.fpr[0] = float_at(rt, frame.at(0xCu));
        if (end != 0u) {
            put_float(rt, end + 0xCu, ctx.fpr[0]);
            put(rt, end + 0x4u, word(rt, frame.at(0x4u)));
            put_float(rt, end + 0x10u, float_at(rt, frame.at(0x10u)));
            put_float(rt, end + 0x14u, float_at(rt, frame.at(0x14u)));
            put(rt, end + 0x8u, word(rt, frame.at(0x8u)));
            put_float(rt, end + 0x18u, float_at(rt, frame.at(0x18u)));
            put_float(rt, end + 0x1Cu, float_at(rt, frame.at(0x1Cu)));
            put(rt, end + 0x0u, 0x08CCFF88u);
            ctx.gpr[17] = end + 0x20u;
            ctx.gpr[16] = end + 0x40u;
            ctx.fpr[1] = float_at(rt, frame.at(0x18u));
            ctx.fpr[0] = float_at(rt, frame.at(0x1Cu));
            call_set(rt, ctx, 0x0896418Cu, {end + 0x20u, frame.at(0x20u)});
            put(rt, end + 0x30u, word(rt, frame.at(0x30u)));
            call_set(rt, ctx, 0x0896418Cu, {end + 0x40u, frame.at(0x40u)});
            put(rt, end + 0x50u, word(rt, frame.at(0x50u)));
            end = word(rt, vec + 0x4u);
        }
        put(rt, vec + 0x4u, end + 0x60u);
    }
    ctx.gpr[2] = 0x08CCFF88u;
    put(rt, temp, 0x08CCFF88u);
    call_set(rt, ctx, 0x089D6684u, {temp});
}

// 0x08B99974 / 0x08B9A0C0 share this body: a destructor (a0 = the object). The string at +0x30 is released (shared count 0x08B60804 on its
// header, freed by 0x08B93554 unless it is the empty string 0x08D75298); the two handles at +0x14..+0x24 (pairs, last first) drop a use and a
// weak count (ll / sc decrements) calling the held object's virtual +8 / +0xC when each reaches zero; the two strings at +0xC / +0x10 are released
// last first; the vtables 0x08CBFCF8, 0x08CBFD38, 0x08CBFB70 are set on the way. `base`: 0x08B64654 destroys the base class after.
void destroy_handles(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool base) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {16u, 0x10u}, {31u, 0x28u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}});
    const u32 empty = 0x08D75298u;
    ctx.gpr[21] = empty;
    ctx.gpr[20] = self;
    auto release = [&](u32 data, u32 tag) {
        const u32 header = data - 0xCu;
        ctx.gpr[16] = header;
        ctx.gpr[4] = data - 0x4u;
        if (header == empty) return;
        const u32 left = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        ctx.gpr[4] = header;
        ctx.gpr[5] = tag;
        if (static_cast<s32>(left) > 0) return;
        call_set(rt, ctx, 0x08B93554u, {header, tag});
    };
    put(rt, self + 0x0u, 0x08CBFCF8u);
    release(word(rt, self + 0x30u), frame.at(0x1u));
    put(rt, self + 0x0u, 0x08CBFD38u);
    const u32 handles = self + 0x14u;
    ctx.gpr[19] = handles;
    ctx.gpr[18] = 1u;
    // ll / sc: the decrement always succeeds here (nothing else runs); true when the count was 1.
    auto drop = [&](u32 address) {
        const u32 old = word(rt, address);
        put(rt, address, old - 1u);
        ctx.gpr[4] = old;
        ctx.gpr[2] = 1u;
        return old == 1u;
    };
    u32 pair = self + 0x24u;
    for (;;) {
        const bool done = pair == handles;
        pair -= 8u;
        ctx.gpr[17] = pair;
        if (done) break;
        const u32 held = word(rt, pair + 0x4u);
        ctx.gpr[16] = held;
        ctx.gpr[3] = held + 0x4u;
        if (held == 0u) continue;
        if (!drop(held + 0x4u)) continue;
        const u32 dispose = word(rt, word(rt, held) + 0x8u);
        ctx.gpr[3] = word(rt, held);
        ctx.gpr[2] = dispose;
        call_set(rt, ctx, dispose, {held});
        ctx.gpr[3] = held + 0x8u;
        if (!drop(held + 0x8u)) continue;
        const u32 destroy = word(rt, word(rt, held) + 0xCu);
        ctx.gpr[3] = word(rt, held);
        ctx.gpr[2] = destroy;
        call_set(rt, ctx, destroy, {held});
    }
    const u32 strings = self + 0xCu;
    ctx.gpr[18] = strings;
    for (u32 at = handles; at != strings;) {
        const u32 slot = at - 0x4u;
        ctx.gpr[17] = slot;
        ctx.gpr[2] = word(rt, slot);
        ctx.gpr[5] = 0xFFFFFFFFu;
        release(word(rt, slot), frame.at(0u));
        at = slot;
        ctx.gpr[3] = at;
    }
    ctx.gpr[2] = 0x08CBFB70u;
    put(rt, self + 0x0u, 0x08CBFB70u);
    if (base) call_set(rt, ctx, 0x08B64654u, {self});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_326
} // namespace gt::game

#define HOT326(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_326::name, gt::ReturnKind::kind)
// HOT326(0x089AA1C0u, func_089AA1C0, Word);  // no comparable synthetic case yet
// HOT326(0x08A816C4u, func_08A816C4, Word);  // no comparable synthetic case yet
// HOT326(0x08AE6268u, func_08AE6268, Word);  // no comparable synthetic case yet
// HOT326(0x08B0BB3Cu, func_08B0BB3C, Word);  // no comparable synthetic case yet
// HOT326(0x08B4665Cu, func_08B4665C, Word);  // no comparable synthetic case yet
