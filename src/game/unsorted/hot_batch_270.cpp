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

// 0x08AC35F0 (a0 = source, a1 = out record, a2 = key): clears out (+0, +8, +0xC, byte +0x58), then grows or shrinks the record
// at source through func_08AC2D10 / 08AC3570 / 08AC2CDC and func_08C7A858 (out as its second argument). Returns 1 when it
// stored the key (count +8 incremented), else 0.
void func_08AC35F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); G[2] = 0u; G[3] = 0u; put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[6]; put(rt, frame.at(0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, G[5], 0u); put(rt, G[5] + 8u, G[2]); put(rt, G[5] + 0xCu, G[3]); store8(G[5] + 0x58u, 0u); G[2] = word(rt, G[4]); G[16] = G[4]; auto finish = [&] { G[2] = G[3]; G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); }; if (static_cast<std::int32_t>(G[2]) < 0) { call_here(rt, ctx, 0x08AC2D10u); G[3] = 0u; if (G[2] == 0u) { finish(); return; } } G[3] = word(rt, G[16] + 8u); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; const bool lt = G[2] != 0u; G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; if (lt) { G[4] = G[16]; call_here(rt, ctx, 0x08AC2D10u); G[3] = 0u; if (G[2] == 0u) { finish(); return; } G[3] = word(rt, G[16] + 8u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; } bool fail = false; if (G[2] != 0u) { G[5] = G[17] - G[3]; G[4] = G[16]; call_here(rt, ctx, 0x08AC3570u); fail = G[2] == 0u; } if (!fail) { G[4] = word(rt, G[16]); G[5] = G[18]; call_here(rt, ctx, 0x08C7A858u); fail = static_cast<std::int32_t>(G[2]) < 0; } if (fail) { G[4] = G[16]; call_here(rt, ctx, 0x08AC2CDCu); G[3] = 0u; } else { G[3] = 1u; if (G[2] != 0u) { G[2] = word(rt, G[16] + 8u); G[2] += 1u; put(rt, G[16] + 8u, G[2]); } else G[3] = 0u; } finish(); } } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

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

} // namespace hot_batch_270
} // namespace gt::game

#define HOT270(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_270::name, gt::ReturnKind::kind)
// HOT270(0x08AC35F0u, func_08AC35F0, Word);  // no comparable synthetic case yet
HOT270(0x08B96B54u, func_08B96B54, Word);
HOT270(0x088AB5D0u, func_088AB5D0, Word);
