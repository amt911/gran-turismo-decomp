// Hot batch 331: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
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
namespace hot_batch_331 {
namespace {

using namespace gt::game::hot;

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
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

// 0x08879E14 / 0x0887A0D8 share this body (a0 = the owner; `attach` differs): a record is read from the owner's stream (a reader on the frame,
// 0x08AB85F0, one value per 0x08AB856C: a name index, a kind, two references resolved by 0x088755B4 / 0x08875584, a flag) and, when the
// reader holds data (+0x10 > 0), a 0x7C-byte object is made (0x08B62344, 0x0887FFBC), linked (0x08875418), named (0x0886C798 + `attach`),
// enabled (0x0886ADEC(object, 1)) and added to the owner's list (0x0886B2E8). The name and the reader's text are released after.
void read_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 attach) {
    const u32 owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {18u, 0x28u}, {31u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {17u, 0x24u}});
    const u32 reader = frame.at(0x8u);
    ctx.gpr[16] = reader;
    ctx.gpr[18] = owner;
    call_set(rt, ctx, 0x08AB85F0u, {reader});
    auto next = [&] { return call_set(rt, ctx, 0x08AB856Cu, {reader}); };
    const u32 name_index = next();
    ctx.gpr[23] = name_index;
    const u32 kind = next();
    ctx.gpr[22] = kind;
    const u32 first = call_set(rt, ctx, 0x088755B4u, {owner, next()});
    ctx.gpr[21] = first;
    const u32 second = call_set(rt, ctx, 0x08875584u, {owner, next()});
    ctx.gpr[20] = second;
    const u32 flag = next();
    ctx.gpr[19] = flag;
    const u32 empty = 0x08D75298u;
    auto release = [&](u32 slot, u32 tag) {
        const u32 data = word(rt, slot), header = data - 0xCu;
        ctx.gpr[4] = data;
        ctx.gpr[16] = header;
        if (header == empty) return;
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu})) > 0) return;
        call_set(rt, ctx, 0x08B93554u, {header, tag});
    };
    if (static_cast<s32>(word(rt, frame.at(0x10u))) > 0) {
        const u32 list = word(rt, owner);
        ctx.gpr[17] = list;
        const u32 object = call_set(rt, ctx, 0x08B62344u, {0x7Cu});
        ctx.gpr[16] = object;
        call_set(rt, ctx, 0x0887FFBCu, {object, kind, list});
        call_set(rt, ctx, 0x08875418u, {owner, object, first, second, flag});
        call_set(rt, ctx, 0x0886C798u, {frame.at(0x4u), word(rt, owner), name_index});
        call_set(rt, ctx, attach, {object, word(rt, frame.at(0x4u))});
        call_set(rt, ctx, 0x0886ADECu, {object, 1u});
        call_set(rt, ctx, 0x0886B2E8u, {word(rt, owner), object});
        ctx.gpr[2] = 0x08D70000u;
        ctx.gpr[17] = empty;
        release(frame.at(0x4u), frame.at(0x1u));
    } else {
        ctx.gpr[2] = empty;
    }
    release(frame.at(0x8u), frame.at(0u));
}

// 0x08BDDFDC / 0x08BDEC3C / 0x08C4F79C share this body: std::vector<T>::operator=(a0 = this, a1 = other) for 2- and 8-byte elements. Too small
// a capacity: new storage (0x08B35DA0) filled by `copy`, the old elements destroyed (`destroy`) and freed (0x08B35254). Enough elements: the
// first ones assigned and the rest destroyed (`destroy_tail`). Fewer: the existing ones assigned and the rest copied in (`copy`). v0 = this.
struct VecAssign {
    u32 bytes, shift, copy, destroy, destroy_tail;
};
void vector_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const VecAssign &k) {
    const u32 self = ctx.gpr[4], other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[16] = self;
    ctx.gpr[2] = self;
    if (other == self) return;
    // count elements from `from` to `to`, in the asm's order (2 bytes: low then high; 8 bytes: both words read, then stored).
    auto assign = [&](u32 from, u32 to, u32 count) {
        for (u32 i = 0u; i < count; ++i, from += k.bytes, to += k.bytes) {
            if (k.bytes == 2u) {
                store8(to + 0x0u, load8(from + 0x0u));
                store8(to + 0x1u, load8(from + 0x1u));
            } else {
                const u32 lo = word(rt, from + 0x0u), hi = word(rt, from + 0x4u);
                put(rt, to + 0x0u, lo);
                put(rt, to + 0x4u, hi);
            }
        }
        return to;
    };
    u32 begin = word(rt, other + 0x0u), end = word(rt, other + 0x4u);
    ctx.gpr[18] = begin;
    ctx.gpr[19] = end;
    const u32 count = sra(end - begin, k.shift);
    ctx.gpr[17] = count;
    u32 grown;
    if (sra(word(rt, self + 0x8u) - word(rt, self + 0x0u), k.shift) < count) {
        const u32 bytes = count == 0u ? 0u : count << k.shift;
        const u32 storage = count == 0u ? 0u : call_set(rt, ctx, 0x08B35DA0u, {bytes});
        ctx.gpr[21] = bytes;
        ctx.gpr[20] = storage;
        call_set(rt, ctx, k.copy, {begin, end, storage, frame.at(0u)});
        call_set(rt, ctx, k.destroy, {word(rt, self + 0x0u), word(rt, self + 0x4u), frame.at(0x3u)});
        const u32 old = word(rt, self + 0x0u);
        if (old != 0u) call_set(rt, ctx, 0x08B35254u, {old});
        put(rt, self + 0x8u, storage + bytes);
        put(rt, self + 0x0u, storage);
        grown = bytes;
    } else {
        const u32 first = word(rt, self + 0x0u), last = word(rt, self + 0x4u);
        const u32 size = sra(last - first, k.shift);
        if (!(size < count)) {
            const u32 stop = static_cast<s32>(count) > 0 ? assign(begin, first, count) : first;
            call_set(rt, ctx, k.destroy_tail, {stop, word(rt, self + 0x4u), frame.at(0x2u)});
        } else {
            if (static_cast<s32>(size) > 0) {
                assign(begin, first, size);
                begin = word(rt, other + 0x0u);
                end = word(rt, other + 0x4u);
            }
            const u32 now_first = word(rt, self + 0x0u), now_last = word(rt, self + 0x4u);
            call_set(rt, ctx, k.copy, {begin + ((now_last - now_first) & ~(k.bytes - 1u)), end, now_last, frame.at(0x1u)});
        }
        grown = count << k.shift;
    }
    ctx.gpr[3] = grown;
    put(rt, self + 0x4u, word(rt, self + 0x0u) + grown);
    ctx.gpr[2] = self;
}

void func_08C752BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0x0u), G[16]); G[8] = G[6]; G[19] = G[4]; G[18] = G[7]; G[16] = word(rt, G[4] + 0x0u); G[3] = word(rt, G[16] + 0xFFFFFFF4u); G[2] = G[3] < G[5] ? 1u : 0u; { const bool tk = G[2] != 0u; G[17] = G[5]; if (tk) goto L_08C753E0; } G[2] = 0x3FFF0000u; G[2] = G[2] | 0xFFFCu; G[2] = G[2] - G[3]; G[2] = G[2] < G[7] ? 1u : 0u; if (G[2] != 0u) { G[4] = 0x08CB0000u; goto L_08C753EC; } G[2] = G[6] < G[16] ? 1u : 0u; { const bool tk = G[2] != 0u; G[4] = G[19]; if (tk) goto L_08C75334; } G[2] = G[16] + G[3]; G[2] = G[2] < G[6] ? 1u : 0u; { const bool tk = G[2] != 0u; G[5] = G[17]; if (tk) goto L_08C75338; } G[2] = word(rt, G[16] + 0xFFFFFFFCu); { const bool tk = static_cast<std::int32_t>(G[2]) <= 0; if (tk) goto L_08C75360; } L_08C75334: ; G[5] = G[17]; L_08C75338: ; G[7] = G[8]; G[8] = G[18]; G[6] = 0u; tail = 0x08C74D38u; goto exit_; L_08C75360: ; G[6] = 0u; G[7] = G[18]; G[16] = G[8] - G[16]; call_here(rt, ctx, 0x08C74B68u); G[2] = word(rt, G[19] + 0x0u); G[5] = G[2] + G[16]; G[3] = G[5] + G[18]; G[16] = G[2] + G[17]; G[2] = G[16] < G[3] ? 1u : 0u; { const bool tk = G[2] != 0u; G[2] = G[5] < G[16] ? 1u : 0u; if (tk) goto L_08C753C0; } G[2] = 0x1u; { const bool tk = G[18] != G[2]; G[4] = G[16]; if (tk) goto L_08C753F4; } G[2] = load8(G[5] + 0x0u); store8(G[16] + 0x0u, G[2]); L_08C753A0: ; G[2] = G[19]; L_08C753A4: ; goto exit_; L_08C753C0: ; { const bool tk = G[2] != 0u; G[17] = G[16] - G[5]; if (tk) goto L_08C75404; } G[2] = 0x1u; { const bool tk = G[18] != G[2]; G[4] = G[16]; if (tk) goto L_08C75438; } G[2] = load8(G[3] + 0x0u); store8(G[16] + 0x0u, G[2]); goto L_08C753A0; L_08C753E0: ; G[4] = 0x08CB0000u; G[4] = 0x08CB58F0u; call_here(rt, ctx, 0x08B5AEDCu); L_08C753EC: ; G[4] = 0x08CB58F0u; call_here(rt, ctx, 0x08B5ADDCu); L_08C753F4: ; G[6] = G[18]; call_here(rt, ctx, 0x08B79A88u); G[2] = G[19]; goto L_08C753A4; L_08C75404: ; G[2] = 0x1u; { const bool tk = G[17] != G[2]; G[4] = G[16]; if (tk) goto L_08C7545C; } G[2] = load8(G[5] + 0x0u); store8(G[16] + 0x0u, G[2]); G[6] = G[18] - G[17]; L_08C7541C: ; G[2] = 0x1u; G[5] = G[16] + G[18]; { const bool tk = G[6] != G[2]; G[4] = G[16] + G[17]; if (tk) goto L_08C7544C; } G[2] = load8(G[5] + 0x0u); store8(G[4] + 0x0u, G[2]); goto L_08C753A0; L_08C75438: ; G[5] = G[3]; G[6] = G[18]; call_here(rt, ctx, 0x08B79A88u); G[2] = G[19]; goto L_08C753A4; L_08C7544C: ; call_here(rt, ctx, 0x08B79A88u); G[2] = G[19]; goto L_08C753A4; L_08C7545C: ; G[6] = G[17]; call_here(rt, ctx, 0x08B79A88u); G[6] = G[18] - G[17]; goto L_08C7541C;  exit_: ; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } } if (tail != 0u) jump(ctx, tail); } }
// dst = B * A for two 3x3 float matrices (row-major, 9 floats each): dst[3r+c] = B[3r]*A[c] + B[3r+1]*A[3+c] + B[3r+2]*A[6+c],
// summed left to right. Entries are stored column by column, each read from memory just before its store, as the
// original does, so dst overlapping a or b gives the same result. The original leaves f0..f4 holding its last operands.
void func_08B4D24C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4], a = ctx.gpr[5], b = ctx.gpr[6];
    auto &F = ctx.fpr;
    auto entry = [&](u32 r, u32 c) {
        const float t0 = psp_mul(float_at(rt, a + 4u * c), float_at(rt, b + 4u * (3u * r)));
        const float t1 = psp_mul(float_at(rt, a + 4u * (3u + c)), float_at(rt, b + 4u * (3u * r + 1u)));
        const float t2 = psp_mul(float_at(rt, a + 4u * (6u + c)), float_at(rt, b + 4u * (3u * r + 2u)));
        return (t0 + t1) + t2;
    };
    for (u32 c = 0; c < 3u; ++c) {
        for (u32 r = 0; r < 3u; ++r) {
            const float value = entry(r, c);
            if (r == 2u && c == 2u) {
                // last block's registers, read before the final store
                F[3] = float_at(rt, b + 0x20u);
                F[4] = float_at(rt, b + 0x1Cu);
                F[2] = psp_mul(float_at(rt, a + 0x14u), F[4]);
                F[0] = psp_mul(float_at(rt, a + 0x20u), F[3]);
                F[1] = value;
            }
            put_float(rt, dst + 4u * (3u * r + c), value);
        }
    }
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_331
} // namespace gt::game

#define HOT331(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_331::name, gt::ReturnKind::kind)
// HOT331(0x08B94ED0u, func_08B94ED0, Word);  // no comparable synthetic case yet
// HOT331(0x08C752BCu, func_08C752BC, Word);  // no comparable synthetic case yet
// HOT331(0x0884D1E0u, func_0884D1E0, Word);  // no comparable synthetic case yet
// HOT331(0x089B80ACu, func_089B80AC, Word);  // no comparable synthetic case yet
// HOT331(0x089DC10Cu, func_089DC10C, Word);  // no comparable synthetic case yet
HOT331(0x08B4D24Cu, func_08B4D24C, Word);
// HOT331(0x08C2F130u, func_08C2F130, Word);  // no comparable synthetic case yet
// HOT331(0x08B1837Cu, func_08B1837C, Word);  // no comparable synthetic case yet
// HOT331(0x0887B980u, func_0887B980, Word);  // no comparable synthetic case yet
