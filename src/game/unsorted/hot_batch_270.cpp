// Hot batch 270: sixty- and sixty-one-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (sign tests on three probes, per-axis setters, a display-list push of two vectors,
// heap adjustment on float keys, element copies with nested vectors, formatted pushes and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_270 {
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

// 0x089011E4 (a0 = the object, f12 / f13 / f14 = three floats; v0 = -1, 0 or 1): three angles come from 0x089010A0(object, 0) — with f12 = f14,
// then (f12 = f13, f13 = f12's first value), then (f12 = f14, f13 = the same) — giving r1, r2 and r3. When 0 < r1 and r2 < 0 and 0 <= r3 the answer
// is 1; when r1 < 0 and 0 < r2 and r3 <= 0 it is -1; else 0.
void func_089011E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float first = ctx.fpr[12], second = ctx.fpr[13], third = ctx.fpr[14];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{54u, 0x18u}, {52u, 0x10u}, {31u, 0x4u}, {16u, 0x0u}, {55u, 0x1Cu}, {53u, 0x14u}});
    ctx.gpr[16] = object;
    ctx.fpr[22] = first;
    ctx.fpr[20] = second;
    ctx.fpr[21] = third;
    ctx.fpr[12] = third;
    call_set(rt, ctx, 0x089010A0u, {object, 0u});
    const float r1 = ctx.fpr[0];
    ctx.fpr[12] = second;
    ctx.fpr[13] = first;
    call_set(rt, ctx, 0x089010A0u, {object, 0u});
    const float r2 = ctx.fpr[0];
    ctx.fpr[12] = third;
    ctx.fpr[13] = first;
    call_set(rt, ctx, 0x089010A0u, {object, 0u});
    const float r3 = ctx.fpr[0];
    ctx.gpr[2] = 0u;
    if (0.0f < r1 && r2 < 0.0f && 0.0f <= r3) {
        ctx.gpr[2] = 0x1u;
    } else if (r1 < 0.0f && 0.0f < r2 && r3 <= 0.0f) {
        ctx.gpr[2] = 0xFFFFFFFFu;
    }
}
// 0x08A17014 (a1 = object, f12-f15 = four floats): four probes func_08966FB0 / 08966FEC / 08967028 / 08967064 on the object; each
// that returns non-zero calls func_0896A9C4 with the object and a pointer to its float (the 1st, 2nd, 3rd or 4th float).
void func_08A17014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const float x = ctx.fpr[12], y = ctx.fpr[13], z = ctx.fpr[14], w = ctx.fpr[15];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {52u, 0x20u}, {53u, 0x24u}, {54u, 0x28u}, {55u, 0x2Cu}});
    ctx.gpr[16] = object;
    ctx.fpr[20] = x;
    ctx.fpr[21] = y;
    ctx.fpr[22] = z;
    ctx.fpr[23] = w;
    if (call_set(rt, ctx, 0x08966FB0u, {object}) != 0u) {
        put_float(rt, frame.at(0u), x);
        call_set(rt, ctx, 0x0896A9C4u, {object, frame.at(0u), 0u, 0u, 0u});
    }
    if (call_set(rt, ctx, 0x08966FECu, {object}) != 0u) {
        put_float(rt, frame.at(0u), y);
        call_set(rt, ctx, 0x0896A9C4u, {object, 0u, frame.at(0u), 0u, 0u});
    }
    if (call_set(rt, ctx, 0x08967028u, {object}) != 0u) {
        put_float(rt, frame.at(0u), z);
        call_set(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, frame.at(0u), 0u});
    }
    if (call_set(rt, ctx, 0x08967064u, {object}) != 0u) {
        put_float(rt, frame.at(0u), w);
        call_set(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, 0u, frame.at(0u)});
    }
}
// 0x08AC35F0 (a0 = source, a1 = out record, a2 = key): clears out (+0, +8, +0xC, byte +0x58), then grows or shrinks the record
// at source through func_08AC2D10 / 08AC3570 / 08AC2CDC and func_08C7A858 (out as its second argument). Returns 1 when it
// stored the key (count +8 incremented), else 0.
void func_08AC35F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); G[2] = 0u; G[3] = 0u; put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[6]; put(rt, frame.at(0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, G[5], 0u); put(rt, G[5] + 8u, G[2]); put(rt, G[5] + 0xCu, G[3]); store8(G[5] + 0x58u, 0u); G[2] = word(rt, G[4]); G[16] = G[4]; auto finish = [&] { G[2] = G[3]; G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); }; if (static_cast<std::int32_t>(G[2]) < 0) { call_here(rt, ctx, 0x08AC2D10u); G[3] = 0u; if (G[2] == 0u) { finish(); return; } } G[3] = word(rt, G[16] + 8u); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; const bool lt = G[2] != 0u; G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; if (lt) { G[4] = G[16]; call_here(rt, ctx, 0x08AC2D10u); G[3] = 0u; if (G[2] == 0u) { finish(); return; } G[3] = word(rt, G[16] + 8u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; } bool fail = false; if (G[2] != 0u) { G[5] = G[17] - G[3]; G[4] = G[16]; call_here(rt, ctx, 0x08AC3570u); fail = G[2] == 0u; } if (!fail) { G[4] = word(rt, G[16]); G[5] = G[18]; call_here(rt, ctx, 0x08C7A858u); fail = static_cast<std::int32_t>(G[2]) < 0; } if (fail) { G[4] = G[16]; call_here(rt, ctx, 0x08AC2CDCu); G[3] = 0u; } else { G[3] = 1u; if (G[2] != 0u) { G[2] = word(rt, G[16] + 8u); G[2] += 1u; put(rt, G[16] + 8u, G[2]); } else G[3] = 0u; } finish(); } } }
// 0x08AF8750 (a0 = self): when byte +7 is set, func_08B543B4 must accept it (else returns 0). Then, if the sub-object at +0x2C
// has a non-zero +0x18 float, measures the vector from its point to the one func_08B5A6F0 gives; returns 0 when that distance
// times the scale +0x18 is below the projection on the direction (+0xC/+0x10/+0x14), else 1.
void func_08AF8750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = self;
    const u32 flag = load8(self + 7u);
    if (flag != 0u) {
        if (call_set(rt, ctx, 0x08B543B4u, {flag, word(rt, self + 0x28u)}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    const u32 sub = word(rt, self + 0x2Cu);
    if (sub == 0u || float_at(rt, sub + 0x18u) == 0.0f) {
        ctx.gpr[2] = 1u;
        return;
    }
    call_set(rt, ctx, 0x08B5A6F0u, {frame.at(0u), 0x08C92A5Cu});
    const float dx = float_at(rt, frame.at(0u)) - float_at(rt, sub);
    put_float(rt, frame.at(0u), dx);
    const float dy = float_at(rt, frame.at(4u)) - float_at(rt, sub + 4u);
    put_float(rt, frame.at(4u), dy);
    const float dz = float_at(rt, frame.at(8u)) - float_at(rt, sub + 8u);
    put_float(rt, frame.at(8u), dz);
    const float length_sq = psp_mul(dx, dx) + psp_mul(dy, dy) + psp_mul(dz, dz);
    const float along = psp_mul(dx, float_at(rt, sub + 0xCu)) + psp_mul(dy, float_at(rt, sub + 0x10u)) + psp_mul(dz, float_at(rt, sub + 0x14u));
    const float scaled = psp_mul(std::sqrt(length_sq), float_at(rt, sub + 0x18u));
    ctx.gpr[2] = scaled < along ? 0u : 1u;
}
// 0x08B40950 (a0 = self, a1 = pointer to a halfword key, a2 / a3 / t0 = values, t1 = a byte): when func_(vtable +0xA4)(self) is
// non-zero and the key equals the result of vtable +0x90(self), calls vtable +0x98 of self+0xB0 and returns 1. Otherwise, when
// the word at key+8 is not negative, calls vtable +0x68 of self+0xB0 and returns 1 if it is non-zero, else 0.
void func_08B40950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 probe = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 arg4 = ctx.gpr[8];
    const u32 arg5 = ctx.gpr[9] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}});
    ctx.gpr[17] = self;
    if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0xA4u), {self}) == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    const u32 key = load16(probe);
    const u32 probed = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x90u), {self});
    if (key == probed) {
        const u32 sub = word(rt, self + 0xB0u);
        call_indirect(rt, ctx, word(rt, word(rt, sub) + 0x98u), {sub, arg2, arg3, arg4});
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = 1u;
        return;
    }
    const u32 limit = word(rt, probe + 0x8u);
    u32 result = 0u;
    if (static_cast<s32>(limit) >= 0) {
        const u32 sub = word(rt, self + 0xB0u);
        result = call_indirect(rt, ctx, word(rt, word(rt, sub) + 0x68u), {sub, arg2, arg3, arg4, limit, arg5}) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08B556C0 (a0 = from, a1 = to: two 3-float points): if the flags word of the GU state is set, calls func_08B59118 with it;
// then pushes a two-vertex command block into the GU list: the vertices go to the list's data area (from at +4, to at +0x14,
// each with the list's pending word at its start), and a 16-byte command pair is written at the list pointer, which advances.
void func_08B556C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 from = ctx.gpr[4];
    const u32 to = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    ctx.gpr[16] = from;
    ctx.gpr[18] = to;
    ctx.gpr[17] = kGuState;
    const u32 flags = word(rt, kGuFlags);
    if (flags != 0u) call_set(rt, ctx, 0x08B59118u, {kGuState, flags});
    const u32 list = word(rt, kGuState + 0x60u);
    const u32 pending = word(rt, kGuState + 0x2C4u);
    const u32 slot = list - 0x20u;
    put(rt, kGuState + 0x60u, slot);
    const u32 mid = list - 0x10u;
    put(rt, slot, pending);
    put(rt, mid, pending);
    const u32 word0 = 0x10000000u | ((slot >> 24) & 0xFFu) << 16;
    const u32 word1 = 0x01000000u | (slot & 0xFFFFFFu);
    const u32 word2 = 0x1200019Cu;
    const u32 word3 = 0x04010002u;
    put_float(rt, slot + 0x4u, float_at(rt, from));
    put_float(rt, slot + 0x8u, float_at(rt, from + 0x4u));
    put_float(rt, slot + 0xCu, float_at(rt, from + 0x8u));
    put_float(rt, mid + 0x4u, float_at(rt, to));
    put_float(rt, mid + 0x8u, float_at(rt, to + 0x4u));
    put_float(rt, mid + 0xCu, float_at(rt, to + 0x8u));
    const u32 command = word(rt, kGuListPointer);
    put(rt, command, word0);
    put(rt, command + 0x4u, word1);
    put(rt, command + 0x8u, word2);
    put(rt, command + 0xCu, word3);
    put(rt, kGuListPointer, command + 0x10u);
    ctx.gpr[2] = command;
}
// 0x08B96B54 (a0 = self, a1 plus a2..t3 = six words of variadic arguments): copies a2..t3 to the frame at +0x428, passes that
// block to func_08B373EC and func_08B93CD8 (the block's pointers), then appends to self's list through func_08B96974 or
// func_08B9432C and advances self+4 by 4; the last step releases the temporary through func_08B60804 / func_08B93554 when its
// key is not the static record at 0x08D75298.
void func_08B96B54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x440u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x41Cu}, {18u, 0x418u}, {17u, 0x414u}, {16u, 0x410u}});
    const u32 self = ctx.gpr[4];
    const u32 temp = frame.at(0xCu);
    const u32 slot = frame.at(4u);
    const u32 block = frame.at(0x428u);
    put(rt, block, ctx.gpr[6]);
    put(rt, block + 4u, ctx.gpr[7]);
    put(rt, block + 8u, ctx.gpr[8]);
    put(rt, block + 0xCu, ctx.gpr[9]);
    put(rt, block + 0x10u, ctx.gpr[10]);
    put(rt, block + 0x14u, ctx.gpr[11]);
    put(rt, frame.at(8u), block);
    ctx.gpr[4] = temp;
    ctx.gpr[6] = block;
    call_here(rt, ctx, 0x08B373ECu);
    ctx.gpr[5] = temp;
    ctx.gpr[4] = slot;
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B93CD8u);
    // Append the block to self's list (self + 4 is the cursor, self + 8 the end).
    const u32 cursor = word(rt, self + 4u);
    const u32 end = word(rt, self + 8u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = cursor;
    ctx.gpr[6] = slot;
    if (cursor != end) {
        ctx.gpr[4] = cursor;
        ctx.gpr[5] = slot;
        u32 next = cursor;
        if (cursor != 0u) {
            call_here(rt, ctx, 0x08B9432Cu);
            next = word(rt, self + 4u);
        }
        put(rt, self + 4u, next + 4u);
    } else {
        call_here(rt, ctx, 0x08B96974u);
    }
    // Release the temporary unless it is the static record at 0x08D75298.
    const u32 entry = word(rt, frame.at(4u));
    const u32 record = entry - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    if (record != 0x08D75298u) {
        ctx.gpr[4] = entry - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = record;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B93554u);
    }
}

void func_088AB5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], first = ctx.gpr[5], second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x5Cu}, {18u, 0x58u}, {16u, 0x50u}, {31u, 0x60u}, {17u, 0x54u}});
    ctx.gpr[19] = first;
    ctx.gpr[18] = second;
    ctx.gpr[16] = self;
    u32 flags = word(rt, self + 0x10u);
    u32 count = word(rt, self + 0x14u);
    const u32 object = word(rt, self + 0x1Cu);
    ctx.gpr[17] = object;
    if (static_cast<s32>(count) < 0) {
        const float span_x = float_at(rt, self) + float_at(rt, self + 0x8u);
        const float span_y = float_at(rt, self + 0x4u) + float_at(rt, self + 0xCu);
        const float top = float_at(rt, self + 0x18u) + 1.0f;
        put(rt, frame.at(0x48u), 0xFFFFFFFFu);
        put_float(rt, frame.at(0x8u), psp_mul(span_x, 0.5f));
        put_float(rt, frame.at(0xCu), top);
        put_float(rt, frame.at(0x10u), psp_mul(span_y, 0.5f));
        put(rt, frame.at(0x44u), 0u);
        if (call_set(rt, ctx, 0x088FAB84u, {object, frame.at(0x14u), frame.at(0x8u)}) == 0u) return;
        flags = word(rt, frame.at(0x44u));
        count = word(rt, frame.at(0x48u));
    }
    ctx.fpr[15] = float_at(rt, self + 0xCu);
    ctx.fpr[12] = float_at(rt, self);
    ctx.fpr[13] = float_at(rt, self + 0x4u);
    ctx.fpr[14] = float_at(rt, self + 0x8u);
    put(rt, frame.at(0x4u), count);
    put(rt, frame.at(0x0u), flags);
    call_set(rt, ctx, 0x088FACE8u, {object, frame.at(0x0u), first, second});
}

// 0x088AB5D0 (a0 = the object, a1 and a2 = two values for the second call): with the object's word +0x14 below zero a box is centred first — its floats at
// +0 and +8 added and halved into frame +8, +4 and +0xC added and halved into frame +0x10, and +0x18 plus 1.0 into frame +0xC, with -1 at frame +0x48 and 0 at
// frame +0x44 — and 0x088FAB84(object's word +0x1C, sp + 0x14, sp + 8) is asked; a zero answer ends the function, otherwise its frame +0x44 word is kept and
// frame +0x48 becomes the count. Then the object's floats at +0xC, +0, +4, +8 go to f15, f12, f13, f14 and 0x088FACE8(object's word +0x1C, sp, a1, a2) runs with
// the kept words at frame +0 and +4.
// 0x088CFCD4 (a0 = self): finds an entry through func_088DA788(word[self], word[self+0x10]) and returns 1 when the entry's
// float keys pass the tests below, else 0. With the flags the tests use func_088FE2FC / 088FE518 / 088FDC18 and func_088FB144;
// returns 1 when the last distance-like result is positive.
void func_088CFCD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {18u, 0x8u}});
    ctx.gpr[16] = self;
    const u32 entry = call_set(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)});
    ctx.gpr[17] = entry;
    u32 result = 0u;
    if (word(rt, entry + 0x14u) == word(rt, entry + 0x18u) && !(float_at(rt, entry) < float_at(rt, entry + 0xCu))) {
        const u32 handle = call_set(rt, ctx, 0x088FE2FCu, {word(rt, self + 0xCu)});
        ctx.gpr[18] = handle;
        if (handle != 0u) {
            if (load8(self + 0x95u) != 0u) {
                if (static_cast<s32>(word(rt, entry + 0x18u)) >= 2) {
                    const u32 owner = call_set(rt, ctx, 0x088FE518u, {word(rt, self + 0xCu)});
                    ctx.fpr[12] = 0.0f;
                    ctx.fpr[13] = float_at(rt, entry + 0x4u);
                    ctx.fpr[14] = float_at(rt, entry);
                    const u32 distance = call_set(rt, ctx, 0x088FB144u, {owner});
                    result = static_cast<s32>(distance) > 0 ? 1u : 0u;
                }
            } else {
                const u32 owner = call_set(rt, ctx, 0x088FE518u, {word(rt, self + 0xCu)});
                call_set(rt, ctx, 0x088FDC18u, {handle});
                ctx.fpr[12] = ctx.fpr[0];
                ctx.fpr[13] = float_at(rt, entry + 0x4u);
                ctx.fpr[14] = float_at(rt, entry);
                const u32 distance = call_set(rt, ctx, 0x088FB144u, {owner});
                result = static_cast<s32>(distance) > 0 ? 1u : 0u;
            }
        }
    }
    ctx.gpr[2] = result;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_270
} // namespace gt::game

#define HOT270(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_270::name, gt::ReturnKind::kind)
HOT270(0x089011E4u, func_089011E4, Word);
HOT270(0x08A17014u, func_08A17014, Word);
// HOT270(0x08AC35F0u, func_08AC35F0, Word);  // no comparable synthetic case yet
HOT270(0x08AF8750u, func_08AF8750, Word);
HOT270(0x08B40950u, func_08B40950, Word);
HOT270(0x08B556C0u, func_08B556C0, Word);
HOT270(0x08B96B54u, func_08B96B54, Word);
HOT270(0x088AB5D0u, func_088AB5D0, Word);
HOT270(0x088CFCD4u, func_088CFCD4, Word);
