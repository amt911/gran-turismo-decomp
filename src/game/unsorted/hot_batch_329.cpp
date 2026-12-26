// Hot batch 329: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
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
namespace hot_batch_329 {
namespace {

using namespace gt::game::hot;

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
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

// 0x08B8D028 / 0x08C4F48C share this body: std::vector<T>::_M_insert_aux(a0 = the vector, a1 = the position, a2 = the value) for 2-byte
// (`bytes` 2) and 8-byte elements. With room, the last element is copied one place on, the rest moved back and the value stored at the
// position; full, the storage doubles (0x08B35DA0, at least one element; `limit` elements gives a length error 0x08B5ADDC(message)), the two
// halves are copied around the value (`copy`), the old ones destroyed (`destroy`) and freed (0x08B35254).
struct InsertAux {
    u32 bytes, shift, limit, message, copy, destroy;
};
void insert_aux(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const InsertAux &k) {
    const u32 vec = ctx.gpr[4], position = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}});
    ctx.gpr[18] = position;
    ctx.gpr[17] = value;
    ctx.gpr[16] = vec;
    // One element from `from` to `to`, in the order the asm copies it (2 bytes: low then high; 8 bytes: the high word first).
    auto move_one = [&](u32 from, u32 to) {
        if (k.bytes == 2u) {
            store8(to + 0x0u, load8(from + 0x0u));
            store8(to + 0x1u, load8(from + 0x1u));
        } else {
            const u32 hi = word(rt, from + 0x4u), lo = word(rt, from + 0x0u);
            put(rt, to + 0x4u, hi);
            put(rt, to + 0x0u, lo);
        }
    };
    u32 finish = word(rt, vec + 0x4u);
    if (finish != word(rt, vec + 0x8u)) {
        if (finish != 0u) {
            move_one(finish - k.bytes, finish);
            finish = word(rt, vec + 0x4u);
        }
        const u32 last = finish - k.bytes;
        const u32 count = sra(last - position, k.shift);
        put(rt, vec + 0x4u, finish + k.bytes);
        u32 v0, v1;
        if (k.bytes == 2u) {
            v0 = load8(value + 0x0u);
            v1 = load8(value + 0x1u);
        } else {
            v0 = word(rt, value + 0x0u);
            v1 = word(rt, value + 0x4u);
        }
        u32 to = last, from = last;
        ctx.gpr[2] = last - position;  // v0 when nothing moves; else the last word (8 bytes) or high byte (2 bytes) moved
        for (u32 i = 0u; static_cast<s32>(count) > 0 && i < count; ++i) {
            from -= k.bytes;
            move_one(from, to);
            ctx.gpr[2] = k.bytes == 2u ? load8(from + 0x1u) : word(rt, from + 0x0u);
            to -= k.bytes;
        }
        if (k.bytes == 2u) {
            store8(position + 0x0u, v0);
            store8(position + 0x1u, v1);
        } else {
            put(rt, position + 0x0u, v0);
            put(rt, position + 0x4u, v1);
        }
        return;
    }
    const u32 size = sra(finish - word(rt, vec + 0x0u), k.shift);
    if (size == k.limit) call_set(rt, ctx, 0x08B5ADDCu, {k.message});
    u32 bytes = 0u, storage = 0u;
    bool allocate = true;
    if (size == 0u) {
        bytes = 1u << k.shift;
    } else {
        const u32 doubled = size << 1;
        if (doubled < size) {
            bytes = 0u - k.bytes;
        } else if (doubled == 0u) {
            allocate = false;
        } else {
            bytes = doubled << k.shift;
        }
    }
    ctx.gpr[20] = bytes;
    ctx.gpr[19] = 0u;
    if (allocate) {
        storage = call_set(rt, ctx, 0x08B35DA0u, {bytes});
        ctx.gpr[19] = storage;
    }
    u32 slot = call_set(rt, ctx, k.copy, {word(rt, vec + 0x0u), position, storage, frame.at(0x2u)});
    if (slot != 0u) move_one(value, slot);
    const u32 end = call_set(rt, ctx, k.copy, {position, word(rt, vec + 0x4u), slot + k.bytes, frame.at(0x1u)});
    ctx.gpr[17] = end;
    call_set(rt, ctx, k.destroy, {word(rt, vec + 0x0u), word(rt, vec + 0x4u), frame.at(0u)});
    const u32 old = word(rt, vec + 0x0u);
    if (old != 0u) call_set(rt, ctx, 0x08B35254u, {old});
    ctx.gpr[2] = storage + bytes;
    put(rt, vec + 0x8u, storage + bytes);
    put(rt, vec + 0x4u, end);
    put(rt, vec + 0x0u, storage);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_329
} // namespace gt::game

#define HOT329(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_329::name, gt::ReturnKind::kind)
// HOT329(0x08AD9404u, func_08AD9404, Word);  // no comparable synthetic case yet
// HOT329(0x08A5E4E0u, func_08A5E4E0, Word);  // no comparable synthetic case yet
// HOT329(0x08B8D1C8u, func_08B8D1C8, Word);  // no comparable synthetic case yet
// HOT329(0x08B5CE18u, func_08B5CE18, Word);  // no comparable synthetic case yet
// HOT329(0x089275B0u, func_089275B0, Word);  // no comparable synthetic case yet
// HOT329(0x0892B268u, func_0892B268, Word);  // no comparable synthetic case yet
