// Main-session batch 1077 (draft, unverified): func_08C426A0, the script byte-code interpreter. One call executes one opcode
// (jump table D_08CD74A4, 0x49 entries) at *cursor and returns 1 to go on, 0 for the end opcode.
// a0 = script object, a3 = context (+4 = sound/command object with a vtable, +0xC = float data pool, +0x28 = flags),
// t0 = address of the cursor cell, t1 = mode. Operands are little-endian bytes after the opcode.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1077 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_at(Runtime &rt, u32 a) { return byte_at(rt, a) | (byte_at(rt, a + 1u) << 8); }
u32 word_at(Runtime &rt, u32 a) { return half_at(rt, a) | (half_at(rt, a + 2u) << 16); }
u32 sext16(u32 v) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(v))); }
float bits_float(u32 v) { return std::bit_cast<float>(v); }

// A guest call with a0.. and f12.. set like the original sets them; v0 / v1 / f0 stay in the context.
GuestResult cg(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> ints, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 v : ints) {
        if (reg <= 11u) ctx.gpr[reg++] = v;
    }
    unsigned freg = 12u;
    for (const float v : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = v;
    }
    const GuestResult r = call_guest(rt, ctx, target, ints, floats);
    ctx.gpr[2] = r.v0;
    ctx.gpr[3] = r.v1;
    ctx.fpr[0] = r.f0;
    return r;
}
// lw v1, 0(obj); lw v0, slot(v1); jalr v0.
GuestResult vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> ints, std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 fn = word(rt, table + slot);
    ctx.gpr[3] = table;
    unsigned reg = 4u;
    for (const u32 v : ints) {
        if (reg <= 11u) ctx.gpr[reg++] = v;
    }
    unsigned freg = 12u;
    for (const float v : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = v;
    }
    return call_indirect(rt, ctx, fn, ints, floats);
}

struct SavedRegs {
    AllegrexContext &ctx;
    u32 s[4];
    float f20;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), s{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19]}, f20(c.fpr[20]) {}
    ~SavedRegs() {
        for (int i = 0; i < 4; ++i) ctx.gpr[16 + i] = s[i];
        ctx.fpr[20] = f20;
    }
};

// The shared tail of the jump-table opcodes: *cursor = entry; the entry is a signed 16-bit offset from its end.
void take_jump(Runtime &rt, u32 cell, u32 entry) {
    put(rt, cell, entry);
    put(rt, cell, entry + 2u + sext16(half_at(rt, entry)));
}

} // namespace
} // namespace new_batch_main_1077
} // namespace gt::game

#define NEW1077(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1077::name, gt::ReturnKind::kind)
