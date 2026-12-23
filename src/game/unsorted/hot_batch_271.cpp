// Hot batch 271: sixty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a 64-bit cross-multiplied comparison, cursor moves with wrap-around, a recursive matrix chain,
// pointer rebasing after a move, a tag search over records, list scans and handle-guarded calls through temporaries).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_271 {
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

// 0x088E1310 (a0 = the object): when word +0x640 is set, 0x088DBF0C, 0x088DBE80 and 0x088DBC40 run on it. Then a byte at +0x20 set is
// cleared after 0x088DD7D8; otherwise a byte at +0x22 picks 0x088E0CB8, and a byte at +0x23, or word +0x30 == 2 with a byte at +0x1F,
// picks 0x088DDB6C. Otherwise, for each index while 0x088D9F80(object) exceeds it, 0x088D636C(object+4) answers a value that goes
// to 0x088DD144(object, index, value, 0, 0). Every path then runs 0x088E06E8(object) and tail-calls 0x088DF63C.
void func_088E1310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = object;
    if (word(rt, object + 0x640u) != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DBF0Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DBE80u);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DBC40u);
    }
    const auto finish = [&] {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088E06E8u);
        jump(ctx, 0x088DF63Cu);
    };
    if (load8(object + 0x20u) != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DD7D8u);
        store8(object + 0x20u, 0u);
        finish();
        return;
    }
    if (load8(object + 0x22u) != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088E0CB8u);
        finish();
        return;
    }
    if (load8(object + 0x23u) != 0u || (word(rt, object + 0x30u) == 2u && load8(object + 0x1Fu) != 0u)) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DDB6Cu);
        finish();
        return;
    }
    for (u32 index = 0u;; ++index) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088D9F80u);
        ctx.gpr[5] = index;
        if (static_cast<s32>(index) >= static_cast<s32>(ctx.gpr[2])) break;
        ctx.gpr[4] = object + 0x4u;
        call_here(rt, ctx, 0x088D636Cu);
        const u32 value = ctx.gpr[2];
        call_set(rt, ctx, 0x088DD144u, {object, index, value, 0u, 0u});
    }
    finish();
}
void func_0898A220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0u), G[16]); G[16] = word(rt, G[4] + 0x1E0u); G[4] = 0x08CA39B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x089CBFDCu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] - 0xCu); G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x089BD4DCu); G[16] = word(rt, G[17] + 0x1E0u); G[4] = 0x08CA39B4u; G[19] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089CBF68u); G[5] = G[2]; G[4] = G[19]; G[6] = G[18]; call_here(rt, ctx, 0x08968668u); G[5] = G[2]; G[4] = G[17]; if (G[2] != 0u) target = 0x0898A0CCu; else { G[5] = G[18]; target = 0x0898952Cu; } } G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } if (target != 0u) jump(ctx, target); } }
void func_089FB168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); auto &F = ctx.fpr; put(rt, frame.at(0x30u), G[20]); G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); G[20] = G[4]; put(rt, frame.at(0x2Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[6] = word(rt, G[4] + 4u); G[7] = word(rt, G[4]); put_float(rt, frame.at(0u), F[0]); G[2] = G[6] - G[7]; G[16] = sra(G[2], 5); G[3] = G[5] < G[16] ? 1u : 0u; G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); put_float(rt, frame.at(0xCu), F[0]); put_float(rt, frame.at(8u), F[0]); put_float(rt, frame.at(4u), F[0]); if (G[3] != 0u) { G[5] = G[5] << 5; G[5] = G[7] + G[5]; call_here(rt, ctx, 0x08C0DBBCu); } else { G[5] = G[6]; G[7] = frame.at(0u); G[6] = G[19] - G[16]; call_here(rt, ctx, 0x08C0E3B8u); } G[2] = static_cast<std::int32_t>(G[19]) < 2 ? 1u : 0u; G[3] = 1u; G[2] ^= 1u; if (G[16] == G[3] && G[2] != 0u) { G[18] = 1u; G[17] = word(rt, G[20]); while (true) { G[2] = G[18] << 5; G[18] += 1u; G[16] = G[2] + G[17]; G[5] = G[17]; G[4] = G[16]; if (G[16] != G[17]) { call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[17] + 0x10u); put(rt, G[16] + 0x10u, G[3]); } G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; if (G[2] == 0u) break; G[17] = word(rt, G[20]); } } G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x08A08D14 (a0 = the object): 0x0896BDF8(object) runs first. Then the object's word 0 is set to 0x08CBC288, words +0x38 to
// 0x08CBC4C0, and the sub-blocks at +0xE8, +0xF4, +0x100, +0x130, +0x160 and +0x180 are cleared or given their initial values
// (1.0 and 0.5 floats, -1 counts). 0x089FA09C(object+0x10C) runs, and the low 8 bits of the word at +0x1A0 are cleared. v0 = that word.
void func_08A08D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = object;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x0896BDF8u);
    put(rt, object, 0x08CBC288u);
    const u32 a = object + 0xE8u;
    const u32 b = object + 0xF4u;
    const u32 c = object + 0x100u;
    put(rt, object + 0x38u, 0x08CBC4C0u);
    put(rt, a + 0x8u, 0u);
    put(rt, a + 0x4u, 0u);
    put(rt, b + 0x8u, 0u);
    put(rt, b + 0x4u, 0u);
    put(rt, object + 0xE8u, 0u);
    put(rt, object + 0xF4u, 0u);
    put(rt, object + 0x100u, 0u);
    put(rt, c + 0x8u, 0u);
    put(rt, c + 0x4u, 0u);
    ctx.gpr[4] = object + 0x10Cu;
    call_here(rt, ctx, 0x089FA09Cu);
    const u32 p = object + 0x130u;
    const u32 q = object + 0x160u;
    const u32 r = object + 0x180u;
    put(rt, object + 0x11Cu, 0u);
    put(rt, object + 0x120u, 0u);
    put_float(rt, p, 1.0f);
    put(rt, p + 0x10u, 0xFFFFFFFFu);
    put_float(rt, p + 0x4u, 1.0f);
    put_float(rt, p + 0x8u, 1.0f);
    put(rt, p + 0xCu, 0u);
    put(rt, object + 0x150u, 0u);
    put(rt, object + 0x154u, 0u);
    put(rt, object + 0x158u, 0u);
    put_float(rt, q, 0.5f);
    put_float(rt, q + 0x8u, 0.5f);
    put_float(rt, q + 0xCu, 1.0f);
    put(rt, q + 0x10u, 0xFFFFFFFFu);
    put_float(rt, q + 0x4u, 0.5f);
    put(rt, object + 0x180u, 0u);
    put(rt, r + 0x10u, 0xFFFFFFFFu);
    put(rt, r + 0x4u, 0u);
    put(rt, r + 0x8u, 0u);
    put(rt, r + 0xCu, 0u);
    const u32 flags = word(rt, object + 0x1A0u) & ~0xFFu;
    put(rt, object + 0x1A0u, flags);
    ctx.gpr[2] = flags;
}
// 0x08AD3D7C (a0 = the object): its word +4 (the object's own address before a move) gives the displacement delta = object - old; the
// word +4 is then set to the object. With delta 0 it returns the old value. Otherwise words +0x14 and +0x1C are moved by delta when
// nonzero, 0x08AD3CFC(word +0x14 + 0x30*i, delta) runs for each of the count at +0x10, and each nonzero pointer in the array at
// +0x1C (count at +0x18) moves by delta and goes to 0x08AD3CDC. v0 = 0, except the delta-0 return.
void func_08AD3D7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    ctx.gpr[16] = object;
    const u32 old = word(rt, object + 0x4u);
    const u32 delta = object - old;
    ctx.gpr[18] = delta;
    ctx.gpr[2] = old;
    put(rt, object + 0x4u, object);
    if (delta == 0u) return;
    const u32 link = word(rt, object + 0x14u);
    if (link != 0u) put(rt, object + 0x14u, link + delta);
    const u32 count = word(rt, object + 0x10u);
    if (count != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            call_set(rt, ctx, 0x08AD3CFCu, {word(rt, object + 0x14u) + offset, delta});
            ++index;
            offset += 0x30u;
        } while (index < word(rt, object + 0x10u));
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    if (word(rt, object + 0x18u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 index = 0u;
    do {
        const u32 slot = word(rt, object + 0x1Cu) + (index << 2);
        const u32 pointer = word(rt, slot);
        ++index;
        if (pointer != 0u) put(rt, slot, delta + pointer);
        call_set(rt, ctx, 0x08AD3CDCu, {word(rt, slot), delta});
    } while (index < word(rt, object + 0x18u));
    ctx.gpr[2] = 0u;
}
// 0x08ADA778 (a0, a1 = an amount): 0x08AD9E74(a0, 0x08C90C74) answers an object; when it exists the amount
// is clamped through 0x08ADAA90's limits (a negative reading clears it), and a positive amount advances the
// object's +0x38 cursor by it, wrapped with its +0x2C period, and its +0x40 total, between 0x08AEB808 and
// 0x08AEB82C. Answers the clamped amount, or 0.
void func_08ADA778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    u32 amount = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}});
    ctx.gpr[5] = 0x08C90C74u;
    call_here(rt, ctx, 0x08AD9E74u);
    const u32 holder = ctx.gpr[2];
    ctx.gpr[2] = 0u;
    if (holder == 0u) return;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08ADAA90u);
    bool valid;
    if (static_cast<s32>(amount) < static_cast<s32>(ctx.gpr[2])) {
        valid = static_cast<s32>(amount) >= 0;
    } else {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08ADAA90u);
        valid = static_cast<s32>(ctx.gpr[2]) >= 0;
    }
    if (!valid) amount = 0u;
    if (valid) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08ADAA90u);
        if (!(static_cast<s32>(amount) < static_cast<s32>(ctx.gpr[2]))) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08ADAA90u);
            amount = ctx.gpr[2];
        }
    }
    ctx.gpr[2] = amount;
    if (static_cast<s32>(amount) <= 0) return;
    call_here(rt, ctx, 0x08AEB808u);
    const u32 period = word(rt, holder + 0x2Cu);
    u32 cursor = word(rt, holder + 0x38u) + amount;
    if (!(static_cast<s32>(cursor) < static_cast<s32>(period))) {
        cursor -= period;
        while (!(static_cast<s32>(cursor) < static_cast<s32>(period))) cursor -= period;
    }
    const u32 total = word(rt, holder + 0x40u) + amount;
    put(rt, holder + 0x38u, cursor);
    put(rt, holder + 0x40u, total);
    call_here(rt, ctx, 0x08AEB82Cu);
    ctx.gpr[2] = amount;
}
// Fills a table from a NULL-terminated array of 8-byte entries: when the count argument is 0 it counts the
// entries first (one 8-byte step per non-null entry); then for every index below the 16-bit count at +0x1E it
// takes the entry through 0x08C40B9C (array, count, entry) and, when that answers a node, stores the node's
// +4 word at index*4 in the table reached through the argument's +0x14.
void func_08AF92E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument = ctx.gpr[5], second = ctx.gpr[6], third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0x14u}, {16u, 0x0u}});
    ctx.gpr[20] = argument;
    ctx.gpr[19] = second;
    ctx.gpr[18] = object;
    ctx.gpr[17] = third;
    if (second == 0u) return;
    u32 count = third;
    if (third == 0u) {
        count = 0u;
        if (word(rt, second) != 0u) {
            u32 cursor = second, walker = second + 0x8u;
            for (;;) {
                const u32 entry = word(rt, walker);
                cursor += 0x8u;
                walker += 0x8u;
                if (entry == 0u) break;
            }
            count = sra(cursor - second, 3);
        }
        ctx.gpr[17] = count;
    }
    for (u32 index = 0u; index < load16(object + 0x1Eu); ++index) {
        const u32 entry = word(rt, (index << 3) + word(rt, object + 0x58u));
        const u32 node = call_set(rt, ctx, 0x08C40B9Cu, {second, count, entry});
        if (node != 0u) {
            const u32 table = word(rt, argument + 0x14u);
            put(rt, (index << 2) + table, word(rt, node + 0x4u));
        }
    }
    ctx.gpr[2] = 0u;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_271
} // namespace gt::game

#define HOT271(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_271::name, gt::ReturnKind::kind)
HOT271(0x088E1310u, func_088E1310, Word);
// HOT271(0x0898A220u, func_0898A220, Word);  // no comparable synthetic case yet
// HOT271(0x089FB168u, func_089FB168, Word);  // no comparable synthetic case yet
HOT271(0x08A08D14u, func_08A08D14, Word);
HOT271(0x08AD3D7Cu, func_08AD3D7C, Word);
HOT271(0x08ADA778u, func_08ADA778, Word);
HOT271(0x08AF92E8u, func_08AF92E8, Word);
